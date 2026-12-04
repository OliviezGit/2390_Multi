#!/usr/bin/env python3
"""Fresh V5 BENCH_ONLY campaign, no interactive input, native runners only."""
import argparse
from contextlib import contextmanager
from datetime import datetime
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time
from types import SimpleNamespace
import zipfile

import FinishQualification as c

HERE, ROOT, RESULTS = c.HERE, c.ROOT, c.RESULTS
GENERATED = HERE / 'Generated'
ERASED = {'erased_FDS0', 'erased_FDS1', 'erased_FDS0_FDS1'}
ECC = {'ecc_degraded_FDS0', 'ecc_degraded_FDS1', 'ecc_fd10_ro'}
PROFILE_SOURCE = 'RecoveryUDS-20261203-213856-039781.json'
PROFILE_SHA = '32ffc2b5e24eb93850ed6521ecad1a43a7b70649a34b4f450b47129461f1dc32'


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def select_profile(args, security, recovery):
    """Previous approved profile is configuration only, not a reused verdict."""
    if args.uds_key_json is None:
        source = RESULTS / PROFILE_SOURCE
        require(c.sha(source) == PROFILE_SHA, 'Approved profile source missing/changed; use --uds-key-json')
        name = c.load(source).get('profile')
        require(isinstance(name, str) and name and '/' not in name and chr(92) not in name,
                'Invalid approved profile filename')
        candidate = security.BRBL_JSON_DIR / name
    else:
        candidate = args.uds_key_json.resolve()
    selected = security.select_key_json(security.BRBL_JSON_DIR, candidate)
    security.load_key(security.BRBL_JSON_DIR, selected, level=13)
    recovery.load_boot_profile(selected)
    return selected


def require_flash_idle(dbg):
    """FLASH.ProgramMODE() returns an empty string when no mode is active.

    Lauterbach General Function Reference, p. 171. OFF is also accepted
    for compatibility; any active or unrecognized mode blocks the test.
    """
    raw = dbg.fnc('FLASH.ProgramMODE()')
    require(isinstance(raw, str) and raw.strip().upper() in ('', 'OFF'),
            'FLASH mode not idle: ' + repr(raw))
    return raw


def down_state(state, powered):
    """The status bar reports power down for a de-energized target."""
    mode = state.get('STATE.TARGET()')
    return isinstance(mode, str) and state.get('power') is powered and mode.strip().lower() in (
        ('system down',) if powered else ('system down', 'power down'))


def isolate(dbg, native, summary, name, powered=True):
    """Documented TriCore Down/TriState, not a physical unplug witness."""
    rec = summary['isolation'][name] = {'status': 'RUNNING', 'before': native.target_state(dbg)}
    require(rec['before'].get('power') is powered,
            'TRACE32 initial power mismatch: ' + repr(rec['before']))
    dbg.cmd('SYStem.Option.DOWNMODE TriState')
    dbg.cmd('SYStem.Down')
    rec['after'] = native.target_state(dbg)
    require(down_state(rec['after'], powered),
            'TRACE32 not Down at expected power state: ' + repr(rec['after']))
    rec.update(status='PASS', physical_disconnect='NOT_MEASURED')


def assert_down(dbg, native):
    state = native.target_state(dbg)
    require(down_state(state, True),
            'TRACE32 not powered/Down; stop without further programming: ' + repr(state))


@contextmanager
def session(native, t32, start=False):
    """Release the RCL socket before a native child uses its own connection."""
    if start:
        dbg = native.connect_trace32(t32, SimpleNamespace(port=native.TRACE32_PORT, protocol='TCP',
              trace32_exe=native.TRACE32_EXE, trace32_config=native.TRACE32_CONFIG, start_timeout=native.TRACE32_START_TIMEOUT))
    else:
        dbg = t32.connect(node='127.0.0.1', port=native.TRACE32_PORT, protocol='TCP')
    try:
        yield dbg
    finally:
        dbg.disconnect()


def check_down(native, t32):
    with session(native, t32) as dbg:
        assert_down(dbg, native)


def run_step(out, summary, save, name, command, pattern=None, allowed=(0,), search_dir=None):
    """Capture a fresh report only; EOF on stdin and no automatic retry."""
    directory = RESULTS if search_dir is None else search_dir
    before = set(directory.glob(pattern)) if pattern else set()
    log = out / (name + '.txt')
    rec = summary['executions'][name] = {'status': 'RUNNING', 'log': str(log)}
    save()
    start = time.monotonic()
    env = os.environ.copy()
    env['PYTHONPATH'] = str(HERE) + os.pathsep + env.get('PYTHONPATH', '')
    print('\n' + summary.get('campaign', 'V5') + ':', name, flush=True)
    with log.open('x', encoding='utf-8') as stream:
        with subprocess.Popen(command, cwd=ROOT, env=env, stdin=subprocess.DEVNULL,
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              text=True, errors='replace', bufsize=1) as proc:
            for line in proc.stdout:
                print(line, end='', flush=True)
                stream.write(line)
            code = proc.wait()
    rec.update(returncode=code, seconds=round(time.monotonic()-start, 3), log_sha256=c.sha(log))
    created = set(directory.glob(pattern)) - before if pattern else set()
    rec['reports'] = [{'path': str(p), 'sha256': c.sha(p)} for p in sorted(created)]
    rec['status'] = 'PASS' if code == 0 else 'REVIEW' if code in allowed else 'FAIL'
    save()
    require(code in allowed, name + ' failed; inspect log; no further HW action')
    require(not pattern or len(created) == 1, name + ': expected exactly one fresh report')
    return next(iter(created)) if pattern else None


def ecc_evidence(erased, lifecycle, review, refs):
    er = c.native_hw(erased, refs, ERASED)
    lc = c.native_hw(lifecycle, refs, ECC)
    e, l, r = (c.load(p) for p in (erased, lifecycle, review))
    require(r.get('source_sha256') == c.sha(lifecycle) and r.get('references') == refs
            and r.get('classification') == 'BENCH_ONLY', 'ECC review not bound to fresh report')
    result = {}
    for name in sorted(ERASED):
        functional = e['results'][name]['ecc_recovery']['functional_status']
        require(er[name]['status'] in ('PASS', 'REVIEW') and functional == 'PASS', name + ': functional ECC failed')
        result[name] = {'status': 'PASS', 'native_status': er[name]['status'], 'physical_resets': 'NOT_MEASURED'}
    for name in sorted(ECC - {'ecc_fd10_ro'}):
        item = l['results'][name]
        steps = item['steps']
        values = {k: steps[k]['status'] for k in ('initial_degraded', 'DIAG-B4a')}
        values['DIAG-B4b'] = r['results'][name]['DIAG-B4b']['status']
        values['DIAG-B5'] = steps['DIAG-B5']['functional_status']
        values['DIAG-B7'] = item['DIAG-B7']['status']
        require(lc[name]['status'] in ('PASS', 'REVIEW') and 'FAIL' not in values.values(), name + ': ECC failure')
        result[name] = {'status': 'PASS' if set(values.values()) == {'PASS'} else 'REVIEW', 'native_status': lc[name]['status'], 'steps': values}
    ro = r['results']['ecc_fd10_ro']['DIAG-B8']['status']
    require(lc['ecc_fd10_ro']['status'] != 'FAIL' and ro != 'FAIL', 'FD10 write protection failed')
    result['ecc_fd10_ro'] = {'status': 'PASS' if ro == 'PASS' and lc['ecc_fd10_ro']['status'] in ('PASS', 'REVIEW') else 'REVIEW',
                            'native_status': lc['ecc_fd10_ro']['status'], 'level': 13}
    return result


def consolidate_functional(summary, sync_record):
    """Close only the frozen functional campaign using verified native evidence.

    Keep execution routing, physical characterization and raw native statuses
    separate from test verdicts. Do not execute another case or infer coverage
    for a test that was never part of the executable matrix.
    """
    native_matrix = dict(summary['matrix'])
    summary['native_matrix'] = native_matrix
    summary['native_matrix_counts'] = dict(summary['matrix_counts'])
    standard = {'nominal_excel', 'nominal_nondefault', 'revision_mismatch',
                'pair_mismatch_same_revision'} | {
        app + '_' + fault for app in ('App01', 'App02')
        for fault in ('blank', 'crc', 'schema', 'compat_id', 'range')}
    # The archive verifier has checked RAM, FLASH, UDS and complete DM1 for
    # each executable standard case. Aliases must not increase the test count.
    matrix = summary['matrix'] = {
        name: 'PASS' if native_matrix.get(name) == 'PASS' else 'FAIL'
        for name in sorted(standard)}
    summary['matrix_counts'] = {status: sum(v == status for v in matrix.values())
                                for status in ('PASS', 'FAIL')}
    standard_ok = all(v == 'PASS' for v in matrix.values())
    ecc = summary['fresh_ecc']
    for item in ecc.values():
        item['consolidation_input_status'] = item['status']
        item['status'] = 'PASS' if item['status'] == 'PASS' else 'FAIL'
    pc_ok = summary['steps'].get('cunit', {}).get('status') == 'PASS'
    aliases = {
        'App01_missing': (ecc.get('erased_FDS0', {}).get('status') == 'PASS', ['erased_FDS0']),
        'App02_missing': (ecc.get('erased_FDS1', {}).get('status') == 'PASS', ['erased_FDS1']),
        'active_dtc': (standard_ok, sorted(standard)),
        'uds_f182_and_dm1': (standard_ok, sorted(standard)),
        'cyclic_business_execution': (standard_ok and pc_ok,
                                      sorted(standard) + ['CUnit: CAN transmission permission']),
    }
    summary['matrix_coverage'] = {
        name: {'status': 'PASS' if ok else 'FAIL', 'evidence': sources}
        for name, (ok, sources) in aliases.items()}
    summary['matrix_coverage']['cyclic_business_execution']['scope'] = (
        'Application gates and observable CAN business traffic, not instruction trace')
    # These three entries were never executable standard cases. Retain the
    # original exclusions and coverage limits instead of inventing test results.
    limits = {
        'independent_core_reset': 'No independent CPU reset in the frozen Dataset campaign; coordinated warm reset is tested.',
        'rejected_import_no_write': 'Existing rejected-state RAM/CAN and CUnit evidence; exhaustive before/after parameter and NvMem comparison not demonstrated.',
        'stale_sync_and_counter_wrap': 'Existing PC synchronization and target publication-loss tests; U8 counter rollover not separately demonstrated.',
    }
    summary['matrix_routing'] = {
        name: {'route': 'SCOPE_LIMIT' if name in limits else state,
               'detail': limits.get(name, 'Executed or covered in the existing PC/complementary phase')}
        for name, state in sorted(native_matrix.items())
        if name not in standard and name not in aliases}

    # The native functional checks are already recorded for both directions;
    # an unobserved injection is not a functional PASS, even after a retry.
    checks = {'receiver_latched', 'both_gates_closed', 'dm1_compat',
              'can_business_inhibited', 'clean_can', 'no_f182'}
    injections = sync_record.get('injections', [])
    sync = summary['sync']['sync_loss_after_ack']
    sync_ok = (sync.get('status') in ('PASS', 'REVIEW')
               and sync.get('functional') == 'PASS'
               and sync_record.get('functional_status') == 'PASS'
               and len(injections) == 2
               and {(item.get('owner'), item.get('consumer')) for item in injections}
                   == {('App01', 'App02'), ('App02', 'App01')}
               and all(item.get('functional_status') == 'PASS'
                       and item.get('restoration', {}).get('status') == 'PASS'
                       and set(item.get('functional_checks', {})) == checks
                       and all(value is True for value in item['functional_checks'].values())
                       for item in injections))
    sync_status = 'PASS' if sync_ok else 'FAIL'
    sync['native_status'] = sync['status']
    sync['native_functional'] = sync.get('functional')
    sync.update(status=sync_status, functional=sync_status)
    step = summary['steps']['sync']
    step['native_status'] = step['status']
    step['status'] = sync_status
    # Keep the actual native return code, which may be 1 for a native REVIEW.
    summary['native_points'] = {key: dict(item) for key, item in summary['points'].items()}
    summary['points']['4'].update(status=sync_status, functional_status=sync_status)
    summary['points']['5'].update(status='NOT_MEASURED', scope='physical_characterization')
    summary['points']['7'].update(status='NOT_EVALUATED', scope='vehicle_safety')

    trials = summary.get('trials', {})
    required_steps = ('python', 'cunit', 'prepare_matrix', 'standard_matrix',
                      'archive_matrix', 'complementary', 'sync')
    ok = (standard_ok and sync_ok and pc_ok
          and all(item['status'] == 'PASS' for item in summary['matrix_coverage'].values())
          and set(ecc) == ERASED | ECC and all(item['status'] == 'PASS' for item in ecc.values())
          and set(trials) == c.TRIALS
          and all(item.get('status') == item.get('functional') == 'PASS'
                  and item.get('verified') is True for item in trials.values())
          and set(summary.get('complementary', {})) == c.STANDARD
          and all(item['status'] == 'PASS' for item in summary['complementary'].values())
          and summary.get('nvm', {}).get('uds_nvm_persistence', {}).get('status') == 'PASS'
          and all(summary['steps'].get(name, {}).get('status') == 'PASS' for name in required_steps)
          and summary.get('load_sweep', {}).get('status') == 'PASS')
    summary['functional_status'] = 'PASS' if ok else 'FAIL'
    summary['status'] = 'COMPLETE_WITH_RESERVATIONS' if ok else 'FAIL'


def functional_markdown(summary):
    """Expose coverage aliases and non-executed scope without duplicate tests."""
    if 'functional_status' not in summary:
        return ''
    lines = ['\n## Frozen functional qualification',
             '\nFunctional verdict: **' + summary['functional_status'] + '**',
             '\n### Coverage aliases (not additional tests)',
             '| Check | Verdict | Native evidence |', '|---|---|---|']
    for name, item in sorted(summary.get('matrix_coverage', {}).items()):
        lines.append('| ' + ' | '.join((name, item['status'], ', '.join(item['evidence']))) + ' |')
    lines += ['\n### Execution routing and coverage limits (no test verdict)',
              '| Entry | Route | Detail |', '|---|---|---|']
    for name, item in sorted(summary.get('matrix_routing', {}).items()):
        lines.append('| ' + ' | '.join((name, item['route'], item['detail'])) + ' |')
    lines.append('\nRaw native matrix, points and observation statuses are retained in the JSON report.')
    return '\n'.join(lines) + '\n'


def duplicate_archive(folder, archive):
    """Exact byte-identical complete matrix only, no deletion on uncertainty."""
    def linked(p):
        return p.is_symlink() or getattr(os.path, 'isjunction', lambda _: False)(p)
    require(folder.is_dir() and not linked(folder) and archive.is_file() and not linked(archive)
            and not linked(archive.parent), 'Missing matrix/ZIP or link')
    checksum = archive.with_suffix('.zip.sha256').read_text(encoding='ascii').split()
    require(checksum == [c.sha(archive), archive.name], 'ZIP checksum mismatch')
    paths = sorted(folder.rglob('*'))
    require(not any(linked(p) for p in paths), 'Link/junction in matrix')
    stamps = {p: (p.stat().st_size, p.stat().st_mtime_ns) for p in paths if p.is_file()}
    prefix = folder.name + '/'
    with zipfile.ZipFile(archive) as z:
        inv = json.loads(z.read(prefix + 'ARCHIVE_SHA256.json'))
        state = json.loads(z.read(prefix + 'run_state.json'))
        manifest = json.loads(z.read(prefix + 'manifest.json'))
        require(inv['classification'] == manifest['classification'] == 'BENCH_ONLY'
                and inv['campaign_token'] == manifest['token']
                and inv['restoration'] == state['restoration'] == 'PASS'
                and state['status'] == 'COMPLETED', 'Archive not completed/restored')
        hashes = inv['sha256']
        files = {prefix + p.relative_to(folder).as_posix(): p for p in paths if p.is_file()}
        require(set(files) == set(hashes) and len(z.namelist()) == len(hashes)+1
                and set(z.namelist()) == set(hashes) | {prefix + 'ARCHIVE_SHA256.json'}, 'Archive contents differ')
        for name, path in files.items():
            with z.open(name) as stream:
                digest = hashlib.file_digest(stream, 'sha256').hexdigest()
            require(digest == hashes[name] == c.sha(path), 'Archive differs: ' + name)
    require(sorted(folder.rglob('*')) == paths and all((p.stat().st_size, p.stat().st_mtime_ns)==stamp
            for p, stamp in stamps.items()) and c.sha(archive)==checksum[0], 'Matrix/ZIP changed during cleanup')
    return sum(p.stat().st_size for p in files.values())


def cleanup(summary):
    """Only redundant completed Campaign_Final folders; keep all evidence ZIPs and reports."""
    for folder in sorted(GENERATED.glob('Campaign_Final-*')):
        archive = GENERATED / 'Archives' / (folder.name + '.zip')
        try:
            size = duplicate_archive(folder, archive)
            shutil.rmtree(folder)
            summary['cleanup'].append({'folder': str(folder), 'status': 'REMOVED_DUPLICATE', 'bytes': size})
        except (OSError, ValueError, RuntimeError, KeyError, zipfile.BadZipFile) as exc:
            summary['cleanup'].append({'folder': str(folder), 'status': 'KEPT_OR_PARTIAL', 'reason': str(exc)})


def previous_preparation(path):
    """Only the pre-recovery isolation failure can be resumed automatically."""
    path = Path(path).resolve()
    require(path.name == 'QualificationV5.json' and path.parent.name.startswith('V5-')
            and path.parent.parent == (GENERATED / 'Archives').resolve(), 'Invalid V5 predecessor path')
    require(not (path.parent / 'PreparedResume.started').exists(), 'Preparation resume already attempted; inspect bench')
    old = c.load(path)
    require(old.get('classification') == 'BENCH_ONLY' and old.get('campaign') == 'V5'
            and old.get('status') == 'INCOMPLETE' and old.get('hardware_started') is True
            and old.get('errors') == ['TRACE32 not Down; no further UDS operation'],
            'Only the original pre-UDS isolation stop is supported')
    steps = old.get('executions', {})
    require(set(steps) == {'closure_tests', 'v5_tests', 'prepare_recovery'},
            'Predecessor includes other or missing operations')
    for name, item in steps.items():
        log = Path(item['log']).resolve()
        require(item.get('status') == 'PASS' and item.get('returncode') == 0
                and log == path.parent / (name + '.txt') and c.sha(log) == item['log_sha256'],
                'Predecessor step not verified: ' + name)
    reports = steps['prepare_recovery']['reports']
    require(len(reports) == 1, 'Expected one preparation report')
    setup = Path(reports[0]['path']).resolve()
    require(setup.parent == RESULTS.resolve() and setup.name.startswith('Recovery-')
            and setup.suffix == '.json' and c.sha(setup) == reports[0]['sha256'],
            'Preparation report changed or outside Results')
    entry = old.get('isolation', {}).get('uds_entry', {})
    require(entry.get('status') == 'RUNNING' and entry.get('before', {}).get('power') is False
            and entry.get('after', {}).get('power') is False, 'Previous power-off evidence missing')
    # The original failure is explained only by the documented unpowered state.
    require(down_state(entry['after'], False), 'Previous TRACE32 status is not the expected power-down state')
    return old, setup


def matrix_sync_gate(summary):
    """Only restored, inconclusive sync may coexist with independent tests."""
    require(c.hw_attempted(summary)
            and all(v['status'] == 'PASS' for v in summary['complementary'].values()),
            'HW matrix/complementary incomplete')
    sync = summary['sync']['sync_loss_after_ack']
    pair = (sync.get('status'), sync.get('functional'))
    require(pair in (('PASS', 'PASS'), ('REVIEW', 'PASS'), ('BLOCKED', 'BLOCKED'),
                     ('REVIEW', 'BLOCKED'), ('BLOCKED', 'PASS')),
            'Sync functional failure or unknown verdict: ' + repr(pair))
    return pair[1] == 'PASS'


def previous_hw(path):
    """Resume only a complete, restored matrix stopped at the former sync gate."""
    path = Path(path).resolve()
    require(path.name == 'QualificationV5.json' and path.parent.name.startswith('V5-')
            and path.parent.parent == (GENERATED / 'Archives').resolve(),
            'Invalid V5 predecessor path')
    require(not (path.parent / 'HwResume.started').exists(),
            'HW resume already attempted; inspect bench')
    old = c.load(path)
    require(old.get('classification') == 'BENCH_ONLY' and old.get('campaign') == 'V5'
            and old.get('status') == 'INCOMPLETE' and old.get('hardware_started') is True
            and old.get('errors') == ['HW matrix/sync incomplete'],
            'Only the previous restored HW matrix/sync stop is supported')
    expected = {'closure_tests': None, 'v5_tests': None, 'recovery': 'RecoveryUDS-',
                'readback': 'RecoveryReadback-', 'pc_uds': 'QualificationFinal-',
                'matrix_complementary_sync': 'QualificationFinal-'}
    steps = old.get('executions', {})
    require(set(steps) in (set(expected), set(expected) | {'prepare_recovery'}),
            'Predecessor includes other or missing operations')
    if 'prepare_recovery' in steps:
        expected['prepare_recovery'] = 'Recovery-'
    reports = {}
    for name, prefix in expected.items():
        item = steps[name]
        log = Path(item['log']).resolve()
        require(item.get('status') == 'PASS' and item.get('returncode') == 0
                and log == path.parent / (name + '.txt') and c.sha(log) == item['log_sha256'],
                'Predecessor step not verified: ' + name)
        entries = item['reports']
        require(len(entries) == (1 if prefix else 0), 'Unexpected predecessor reports: ' + name)
        if prefix:
            report = Path(entries[0]['path']).resolve()
            require(report.parent == RESULTS.resolve() and report.name.startswith(prefix)
                    and report.suffix == '.json' and c.sha(report) == entries[0]['sha256'],
                    'Predecessor report changed: ' + name)
            reports[name] = report
    require(len(set(reports.values())) == len(reports), 'Predecessor reports not distinct')
    require(not matrix_sync_gate(old), 'Predecessor sync is not the expected inconclusive stop')
    return old, reports


def previous_uds(path):
    """Claim only the reviewed, restored interruption stop with intact evidence."""
    from QualificationFinal import MSW_REVIEWED_SHA256
    path = Path(path).resolve()
    require(path.name == 'QualificationV7.json' and path.parent.name.startswith('V7-')
            and path.parent.parent == (GENERATED / 'Archives').resolve(),
            'Invalid V7 UDS predecessor path')
    require(not (path.parent / 'UdsResume.started').exists(),
            'UDS resume already attempted; inspect bench')
    old = c.load(path)
    require(old.get('classification') == 'BENCH_ONLY' and old.get('campaign') == 'V7'
            and old.get('status') == 'INCOMPLETE' and old.get('hardware_started') is True
            and old.get('errors') == ['pc_uds failed; inspect log; no further HW action'],
            'Not the reviewed restored interruption stop')
    expected = {'closure_tests': None, 'v5_tests': None, 'v7_tests': None,
                'initial_reference': 'HW-', 'prepare_recovery': 'Recovery-',
                'recovery': 'RecoveryUDS-', 'readback': 'RecoveryReadback-', 'pc_uds': 'QualificationFinal-'}
    steps = old['executions']
    require(set(steps) == set(expected), 'Unexpected predecessor operations')
    reports = {}
    for name, prefix in expected.items():
        item = steps[name]
        log = Path(item['log']).resolve()
        require(item.get('status') == ('FAIL' if name == 'pc_uds' else 'PASS')
                and (item.get('returncode') != 0 if name == 'pc_uds' else item.get('returncode') == 0)
                and log == path.parent / (name + '.txt') and c.sha(log) == item['log_sha256'],
                'Predecessor step not verified: ' + name)
        entries = item['reports']
        require(len(entries) == (1 if prefix else 0), 'Unexpected predecessor reports: ' + name)
        if prefix:
            report = Path(entries[0]['path']).resolve()
            require(report.parent == RESULTS.resolve() and report.name.startswith(prefix)
                    and report.suffix == '.json' and c.sha(report) == entries[0]['sha256'],
                    'Predecessor report changed: ' + name)
            reports[name] = report
    require(len(set(reports.values())) == len(reports), 'Predecessor reports not distinct')
    require(c.sha(reports['pc_uds']) == MSW_REVIEWED_SHA256, 'Not the reviewed MSW report')
    return old, reports


def verify_completed_matrix(data, summary):
    """Never use the native resume to rerun an unvalidated matrix."""
    c.ready_for_hw(data, summary)
    require(all(data.get('steps', {}).get(n, {}).get('status') == 'PASS'
                for n in ('prepare_matrix', 'standard_matrix', 'archive_matrix', 'complementary')),
            'Native matrix/complementary not complete')
    return matrix_sync_gate(summary)


def nominal_resume(args, summary, native, qualification, t32, ref):
    """Re-establish verified nominal after host restart, without FLASH writes."""
    from CanEvidence import open_can
    require(native.BenchPower(args.relay_id).initial == {'K30': True, 'K15': True},
            'HW resume requires K30/K15 ON')
    record = summary['resume_nominal'] = {'status': 'RUNNING'}
    # Nominal CAN/FD10 before reading programmed FLASH or resetting.
    def sample():
        can = open_can(native.CAN_CHANNEL, native.UDS_TX_ID, native.UDS_RX_ID,
                       native.DM1_SOURCE, args.vector_dll_dir,
                       global_index=args.can_global_index, bitrate=native.CAN_BITRATE,
                       shared=args.can_shared)
        try:
            data = native.capture_did_window(can, native.DM1_SECONDS, (0xFD10,), True)
            verdict = native.nominal_ecc_sample(data, ref['expected_uds'])
            require(verdict['status'] == 'PASS', 'Resume nominal CAN/UDS failed: ' + repr(verdict))
            return verdict
        finally:
            can.close()
    with session(native, t32, start=True) as dbg:
        require(native.target_power(dbg), 'Resume VTref OFF')
        record['flash_mode'] = require_flash_idle(dbg)
        record['before_can'] = sample()
        c.trace32_preflight(args, summary, native, lambda **kwargs: dbg)
        record['after_can'] = sample()
        dst = Path(ref['dst'])
        require(c.sha(dst) == ref['dst_sha256'], 'Resume DST reference changed')
        blocks = qualification.complete_image(dst, native.p.FDS, 'DST')
        for lo, block in blocks:
            require(native.read_bytes(dbg, lo, lo + len(block)) == block,
                    'Resume FDS readback mismatch at ' + hex(lo))
        record.update(status='PASS', msw_readback='PASS', fds_readback='PASS',
                      fds_bytes=sum(len(block) for _, block in blocks))


def stopped_owner(lock):
    """Do not remove the previous lock or resume a live Windows process."""
    import ctypes
    require(os.name == 'nt', 'Prepared resume requires the Windows bench')
    owner = lock.read_text(encoding='ascii').strip()
    require(owner.isascii() and owner.isdecimal() and 0 < int(owner) < 2**32,
            'Invalid V5 lock owner')
    kernel = ctypes.WinDLL('kernel32', use_last_error=True)
    kernel.OpenProcess.argtypes = [ctypes.c_ulong, ctypes.c_int, ctypes.c_ulong]
    kernel.OpenProcess.restype = ctypes.c_void_p
    kernel.CloseHandle.argtypes = [ctypes.c_void_p]
    handle = kernel.OpenProcess(0x1000, False, int(owner))
    if handle:
        kernel.CloseHandle(handle)
        raise RuntimeError('Previous V5 PID still exists; do not resume')
    require(ctypes.get_last_error() == 87, 'Cannot prove previous V5 PID is absent')
    return owner


def main(campaign='V5'):
    require(campaign in ('V5', 'V7'), 'Unsupported campaign')
    fresh = campaign == 'V7'
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--execute', action='store_true', required=True, help='Authorize isolated sacrificial bench; no questions')
    ap.add_argument('--relay-id', default='HURTM')
    ap.add_argument('--can-global-index', type=int, default=2)
    ap.add_argument('--can-shared', action='store_true')
    ap.add_argument('--uds-key-json', type=Path)
    ap.add_argument('--fdr', type=Path)
    ap.add_argument('--load-sweep', action='store_true', help='Also run 18000 read-only UDS requests')
    ap.add_argument('--vector-dll-dir', type=Path)
    resume = ap.add_mutually_exclusive_group()
    resume.add_argument('--resume-prepared', type=Path, help='Resume exact pre-UDS isolation stop; no repeat erase')
    resume.add_argument('--resume-hw', type=Path, help='Resume restored matrix/sync stop; retain all earlier tests')
    resume.add_argument('--resume-uds', type=Path, help='Resume the reviewed V7 MSW stop without repeating validated interruptions')
    if fresh:
        ap.add_argument('--recover-startup-lock', type=Path,
                        help='Archive only a proven failed pre-programming startup lock')
    args = ap.parse_args()
    if fresh:
        if args.resume_prepared or args.resume_hw:
            ap.error('V7 is a fresh campaign; no previous test results accepted')
        if args.uds_key_json is None:
            ap.error('V7 requires the explicit local --uds-key-json profile')
        args.load_sweep = True
        import CampaignStartup as startup
    if args.resume_uds and (not fresh or args.recover_startup_lock):
        ap.error('--resume-uds requires V7 and excludes startup-lock recovery')
    GENERATED.mkdir(parents=True, exist_ok=True)
    RESULTS.mkdir(parents=True, exist_ok=True)
    lock = GENERATED / 'V5.lock'
    resume_lock = GENERATED / 'V5.resume.lock'
    old = setup = hw_old = hw_reports = uds_old = uds_reports = None
    claimed = None
    resuming = bool(args.resume_prepared or args.resume_hw or args.resume_uds)
    if resuming:
        # The old lock stays in place to exclude fresh launches. A second
        # exclusive lock serializes prepared resumes. No hardware yet.
        try:
            if args.resume_prepared:
                old, setup = previous_preparation(args.resume_prepared)
            elif args.resume_uds:
                uds_old, uds_reports = previous_uds(args.resume_uds)
                require(lock.stat().st_mtime <= args.resume_uds.stat().st_mtime,
                        'Lock is newer than reviewed UDS predecessor')
            else:
                hw_old, hw_reports = previous_hw(args.resume_hw)
            owner = stopped_owner(lock)
            with resume_lock.open('x', encoding='ascii') as f:
                f.write(str(os.getpid()))
        except (OSError, RuntimeError, ValueError, KeyError, TypeError) as exc:
            ap.error('V5 resume blocked: ' + str(exc))
    else:
        try:
            if fresh and lock.exists() and args.recover_startup_lock:
                claimed = startup.claim_failed_start(lock, resume_lock, args.recover_startup_lock,
                                                     stopped_owner, c.load, c.sha)
            else:
                require(not resume_lock.exists(), 'Another campaign/resume lock exists')
                with lock.open('x', encoding='ascii') as f:
                    f.write(str(os.getpid()))
        except (OSError, RuntimeError, ValueError, KeyError, TypeError) as exc:
            ap.error('Campaign startup blocked: ' + str(exc))
    out = GENERATED / 'Archives' / (campaign + '-' + datetime.now().strftime('%Y%m%d-%H%M%S-%f'))
    out.mkdir(parents=True, exist_ok=False)
    summary = dict(classification='BENCH_ONLY', campaign=campaign, date=datetime.now().astimezone().isoformat(),
                   status='RUNNING', steps={}, evidence={}, executions={}, errors=[], reserves=c.RESERVES +
                   ['TRACE32 Down/TriState commanded; physical probe separation not independently verified.',
                    'Native active-write cut timing is separate characterization; no physical BUSY claim.'],
                   isolation={}, cleanup=[], hardware_started=resuming)
    if claimed is not None:
        summary['startup_lock_recovery'] = claimed
    if hw_old is not None:
        summary['hw_predecessor'] = {'path': str(args.resume_hw.resolve()),
            'sha256': c.sha(args.resume_hw), 'lock_owner': owner,
            'previous_executions': hw_old['executions'],
            'previous_sync': hw_old['sync']}
    if old is not None:
        summary['prepared_predecessor'] = {'path': str(args.resume_prepared.resolve()),
            'sha256': c.sha(args.resume_prepared), 'lock_owner': owner,
            'preparation': str(setup), 'preparation_sha256': c.sha(setup),
            'previous_executions': old['executions']}
    if uds_old is not None:
        summary['uds_predecessor'] = {'path': str(args.resume_uds.resolve()),
            'sha256': c.sha(args.resume_uds), 'lock_owner': owner,
            'previous_executions': uds_old['executions']}
    def save():
        tmp = out / ('Qualification' + campaign + '.tmp')
        tmp.write_text(json.dumps(summary, indent=2, ensure_ascii=False)+'\n', encoding='utf-8')
        tmp.replace(out / ('Qualification' + campaign + '.json'))
    def child(name, script, flags, pattern=None, allowed=(0,)):
        return run_step(out, summary, save, name, [sys.executable, '-B', str(HERE/script)] + flags, pattern, allowed)
    try:
        import RunDatasetTests as native
        import UdsBenchSecurity as security
        import UdsDstRecovery as recovery
        import QualificationFinal as qualification
        import lauterbach.trace32.rcl as t32
        profile = select_profile(args, security, recovery)
        fdr = recovery.select_fdr(recovery.BRBL, args.fdr)
        recovery.complete_image(fdr, (recovery.FDR_RANGE,), 'FDR')
        summary['profile'] = profile.name
        summary['fdr_sha256'] = c.sha(fdr)
        qualification.msw_plan(ROOT/'C0_C/_debug/cen_hw/TTC2038/TTC2038.hex')
        require((HERE/'ClosureTests/test_finish_qualification.py').is_file() and (HERE/'V5Tests/test_full_campaign.py').is_file(), 'Missing host test suites')
        run_step(out, summary, save, 'closure_tests', [sys.executable, '-B', '-m', 'unittest', 'discover',
                 '-s', str(HERE/'ClosureTests'), '-v'])
        run_step(out, summary, save, 'v5_tests', [sys.executable, '-B', '-m', 'unittest', 'discover',
                 '-s', str(HERE/'V5Tests'), '-v'])
        if fresh:
            run_step(out, summary, save, 'v7_tests', [sys.executable, '-B', '-m', 'unittest', 'discover',
                     '-s', str(HERE/'V7Tests'), '-v'])
            summary['startup_references'] = startup.reference_hashes(ROOT, c.sha)
            save()
        common = ['--relay-id', args.relay_id, '--can-global-index', str(args.can_global_index)]
        if args.can_shared:
            common += ['--can-shared']
        if args.vector_dll_dir:
            common += ['--vector-dll-dir', str(args.vector_dll_dir.resolve())]
        key = ['--uds-key-json', str(profile)]
        fdr_arg = ['--fdr', str(fdr)]
        if hw_old is not None:
            require(hw_old['profile'] == profile.name and hw_old['fdr_sha256'] == c.sha(fdr),
                    'Previous BRBL profile/FDR differs')
            # Recheck the source bytes immediately before using the reports.
            for name, path in hw_reports.items():
                require(c.sha(path) == hw_old['executions'][name]['reports'][0]['sha256'],
                        'Predecessor report changed during resume: ' + name)
            r = hw_reports['readback']
            q = hw_reports['matrix_complementary_sync']
            data = c.inspect_qualification(q, r, summary)
            c.inspect_hw(data, summary)
            verify_completed_matrix(data, summary)
            require(data['binding']['fdr_sha256'] == c.sha(fdr), 'Native FDR differs')
            previous = c.load(hw_reports['pc_uds'])
            require(previous.get('binding') == data['binding'] and previous.get('cases') == data['cases']
                    and previous.get('status') == 'COMPLETED'
                    and all(previous['steps'].get(n) == data['steps'].get(n) for n in ('python', 'cunit')),
                    'Previous PC/UDS evidence differs from final native report')
            source = c.load(r)['source']
            require(Path(source['path']).resolve() == hw_reports['recovery']
                    and source['sha256'] == c.sha(hw_reports['recovery']),
                    'Previous recovery report does not match readback')
            nominal_resume(args, summary, native, qualification, t32, data['binding']['reference'])
            save()
            marker = args.resume_hw.resolve().parent / 'HwResume.started'
            with marker.open('x', encoding='utf-8') as f:
                f.write(str(out / ('Qualification' + campaign + '.json')))
        elif uds_old is not None:
            require(uds_old['profile'] == profile.name and uds_old['fdr_sha256'] == c.sha(fdr),
                    'Previous BRBL profile/FDR differs')
            for name, path in uds_reports.items():
                require(c.sha(path) == uds_old['executions'][name]['reports'][0]['sha256'],
                        'Predecessor report changed: ' + name)
            r = uds_reports['readback']
            previous = c.inspect_qualification(uds_reports['pc_uds'], r, summary)
            ref = previous['binding']['reference']
            require(summary['startup_references'] == ref['references']
                    and previous['binding']['fdr_sha256'] == c.sha(fdr),
                    'Resume reference differs')
            source = c.load(r)['source']
            require(Path(source['path']).resolve() == uds_reports['recovery']
                    and source['sha256'] == c.sha(uds_reports['recovery']),
                    'Resume recovery source differs')
            qualification.current_reference(ref)
            binding = dict(previous['binding'])
            binding['criteria_sha256'] = {name: c.sha(HERE / name) for name in binding['criteria_sha256']}
            plan = qualification.msw_plan(ROOT/'C0_C/_debug/cen_hw/TTC2038/TTC2038.hex')
            qualification.reviewed_msw_resume(previous, binding, plan)
            require(c.sha(uds_reports['pc_uds']) == qualification.MSW_REVIEWED_SHA256,
                    'Reviewed report changed')
            nominal_resume(args, summary, native, qualification, t32, ref)
            with session(native, t32) as dbg:
                require_flash_idle(dbg)
                isolate(dbg, native, summary, 'uds_resume')
            save()
            with (args.resume_uds.resolve().parent / 'UdsResume.started').open('x', encoding='utf-8') as marker:
                marker.write(str(out / ('Qualification' + campaign + '.json')))
            q = child('pc_uds', 'QualificationFinal.py', common+fdr_arg+
                      ['--readback', str(r), '--resume', str(uds_reports['pc_uds']),
                       '--reviewed-resume-sha256', qualification.MSW_REVIEWED_SHA256,
                       '--execute-pc', '--execute-uds', '--kind', 'MSW',
                       '--cut', '10', '50', '90', 'before_validation'], 'QualificationFinal-*.json')
        else:
            if old is None:
                require(native.BenchPower(args.relay_id).initial == {'K30': True, 'K15': True}, 'Start with known nominal K30/K15 ON')
                if not fresh:
                    cleanup(summary)
                if fresh:
                    with session(native, t32, start=True) as dbg:
                        require(native.target_power(dbg), 'VTref OFF')
                        summary['flash_mode_initial'] = require_flash_idle(dbg)
                    summary['hardware_started'] = True
                    save()
                    summary['initial_reference'] = startup.load_reference(
                        child, common, summary['startup_references'], c.load, c.native_hw)
                    require(startup.reference_hashes(ROOT, c.sha) == summary['startup_references'],
                            'Reference changed during initial programming')
                    save()
                with session(native, t32, start=True) as dbg:
                    require(native.target_power(dbg), 'VTref OFF')
                    summary['flash_mode_initial'] = require_flash_idle(dbg)
                    summary['hardware_started'] = True
                    save()
                    isolate(dbg, native, summary, 'preflight')
                    c.trace32_preflight(args, summary, native, lambda **kwargs: dbg)
                    summary['initial_trace32_preflight'] = summary.pop('trace32_preflight')
                setup = child('prepare_recovery', 'RunDatasetTests.py', common+['--final-hw','--program','--case','erased_FDS1','--prepare-can-recovery'], 'Recovery-*.json')
            else:
                require(old['profile'] == profile.name and old['fdr_sha256'] == c.sha(fdr),
                        'Previous BRBL profile/FDR differs')
                require(c.sha(setup) == summary['prepared_predecessor']['preparation_sha256'],
                        'Preparation changed during resume')
                # Keep the existing preparation and never rerun the native erase.
                print('V5: resuming prepared FDS recovery, no repeat erase', flush=True)
            ref = native.recovery_verification_reference(setup)
            qualification.current_reference(ref)
            with session(native, t32) as dbg:
                require(native.BenchPower(args.relay_id).initial == {'K30': False, 'K15': False}, 'Recovery preparation outputs not OFF')
                require(not native.target_power(dbg), 'Recovery preparation VTref still ON')
                require_flash_idle(dbg)
                isolate(dbg, native, summary, 'uds_entry', powered=False)
            save()
            if args.resume_prepared:
                marker = args.resume_prepared.resolve().parent / 'PreparedResume.started'
                with marker.open('x', encoding='utf-8') as f:
                    f.write(str(out / ('Qualification' + campaign + '.json')))
            rec = child('recovery', 'RunDatasetTests.py', common+key+fdr_arg+['--recover-dst-uds',str(setup),'--program'], 'RecoveryUDS-*.json')
            check_down(native, t32)
            r = child('readback', 'RunDatasetTests.py', common+key+['--verify-dst-flash-uds',str(rec)], 'RecoveryReadback-*.json')
            require(qualification.valid_readback(c.load(r)), 'Fresh readback invalid')
            check_down(native, t32)
            q = child('pc_uds', 'QualificationFinal.py', common+fdr_arg+['--readback',str(r),'--execute-pc','--execute-uds'], 'QualificationFinal-*.json')
        if hw_old is None:
            data = c.inspect_qualification(q, r, summary)
            c.ready_for_hw(data, summary)
            with session(native, t32) as dbg:
                assert_down(dbg, native)
                c.trace32_preflight(args, summary, native, lambda **kwargs: dbg)
            q = child('matrix_complementary_sync', 'QualificationFinal.py', common+fdr_arg+['--readback',str(r),'--resume',str(q),'--execute-hw'], 'QualificationFinal-*.json')
            data = c.inspect_qualification(q, r, summary)
            c.inspect_hw(data, summary)
            c.ready_for_hw(data, summary)
        sync_pass = matrix_sync_gate(summary)
        if not sync_pass:
            # One retry of the native sync-only stage. All PC, interruption,
            # matrix and complementary evidence must be verified before reuse.
            verify_completed_matrix(data, summary)
            summary['sync_first_attempt'] = dict(report=str(q), sha256=c.sha(q), result=summary['sync'])
            save()
            q = child('sync_retry', 'QualificationFinal.py', common+fdr_arg+
                      ['--readback',str(r),'--resume',str(q),'--execute-hw'], 'QualificationFinal-*.json')
            data = c.inspect_qualification(q, r, summary)
            c.inspect_hw(data, summary)
            sync_pass = verify_completed_matrix(data, summary)
            if not sync_pass:
                summary['reserves'].append('Sync functional evidence BLOCKED after one restored retry; independent tests continue.')
                print(campaign + ': synchronization remains BLOCKED; nominal restored; continue independent tests', flush=True)
            save()
        nvm = child('nvm', 'RunDatasetTests.py', common+key+['--final-hw','--program','--case','uds_nvm_persistence'], 'HW-*.json')
        summary['nvm'] = c.native_hw(nvm, summary['references'], {'uds_nvm_persistence'})
        require(summary['nvm']['uds_nvm_persistence']['status']=='PASS', 'NvMem not PASS')
        e = child('erased', 'RunDatasetTests.py', common+['--final-hw','--program','--case','erased'], 'HW-*.json', (0,1))
        for name, item in c.native_hw(e, summary['references'], ERASED).items():
            require(item['status'] in ('PASS','REVIEW') and c.load(e)['results'][name]['ecc_recovery']['functional_status']=='PASS', 'Erased functional failure')
        lc = child('ecc_lifecycle', 'RunDatasetTests.py', common+key+['--final-hw','--program','--case','ecc_remaining'], 'HW-*.json', (0,1))
        c.native_hw(lc, summary['references'], ECC)
        rv = child('ecc_review', 'RunDatasetTests.py', ['--review-ecc-report',str(lc)], lc.stem+'.ecc-review-*.json', (0,1))
        summary['fresh_ecc'] = ecc_evidence(e, lc, rv, summary['references'])
        summary['ecc'] = {'status': 'FRESH_' + campaign, 'notes': ['New erased/lifecycle/FD10 reports; historical ECC verdicts not reused.']}
        summary['status'] = 'COMPLETE_WITH_RESERVATIONS' if sync_pass and all(v['status']=='PASS' for v in summary['fresh_ecc'].values()) else 'REVIEW'
        if args.load_sweep:
            diag_flags = ['--can-global-index', str(args.can_global_index)]
            if args.can_shared:
                diag_flags += ['--can-shared']
            if args.vector_dll_dir:
                diag_flags += ['--vector-dll-dir', str(args.vector_dll_dir.resolve())]
            diag = out/('UDS-LOAD-' + campaign + '.json')
            child('uds_load_sweep', 'DiagnoseUds.py', diag_flags+['--load-sweep','--count','1000','--mode','sequence',
                  '--label',campaign,'--output',str(diag)], allowed=(0,1))
            report = c.load(c.evidence(summary, 'uds_load_sweep', diag))
            stages = report['stages']
            require(report['state']=='COMPLETED' and report['requested_sequences_per_stage']==1000 and [x['delay_ms'] for x in stages]==[200,100,50,20,10,0]
                    and all(len(x['samples'])==3000 for x in stages), 'Load sweep incomplete')
            summary['load_sweep'] = {'status': 'FAIL' if any(x['status']=='FAIL' for x in stages) else ('PASS' if all(x['status']=='PASS' for x in stages) else 'REVIEW'),
                                     'requests': 18000, 'stages': {str(x['delay_ms']):x['status'] for x in stages}}
            if summary['load_sweep']['status']=='FAIL':
                summary['status']='FAIL'
            elif summary['load_sweep']['status']=='REVIEW':
                summary['status']='REVIEW'
        else:
            summary['load_sweep'] = {'status':'NOT_REQUESTED'}
        if fresh:
            # Final consolidation reads only the already verified native report.
            sync_evidence = summary['evidence']['sync:report']
            require(c.sha(sync_evidence['path']) == sync_evidence['sha256'],
                    'Native synchronization report changed before consolidation')
            sync_record = c.load(sync_evidence['path'])['results']['sync_loss_after_ack']
            consolidate_functional(summary, sync_record)
        else:
            cleanup(summary)
    except (Exception, KeyboardInterrupt) as exc:
        summary['errors'].append(str(exc) or type(exc).__name__)
        summary['status'] = 'INCOMPLETE'
        print('STOP ' + campaign + ':', summary['errors'][-1], flush=True)
    finally:
        save()
        md = c.markdown(summary).replace('## ECC historique', '## ECC ' + campaign)
        if fresh:
            md += functional_markdown(summary)
        md += '\n## ' + campaign + ' - fresh ECC\n' + '\n'.join('- '+k+': '+v['status'] for k,v in summary.get('fresh_ecc',{}).items())
        md += '\n\n## UDS load sweep\n' + json.dumps(summary.get('load_sweep', {'status':'NOT_RUN'}), ensure_ascii=False) + '\n'
        md += '\n\n## ' + campaign + ' - execution and cleanup\n```json\n'+json.dumps({k:summary[k] for k in ('executions','isolation','cleanup')}, indent=2, ensure_ascii=False)+'\n```\n'
        (out/('Qualification' + campaign + '.md')).write_text(md, encoding='utf-8')
        with zipfile.ZipFile(out/('Qualification' + campaign + '.zip'),'x',zipfile.ZIP_DEFLATED) as z:
            for name in (('Qualification' + campaign + '.json'),('Qualification' + campaign + '.md')):
                z.write(out/name,name)
        (out/('Qualification' + campaign + '.zip.sha256')).write_text(c.sha(out/('Qualification' + campaign + '.zip'))+('  Qualification' + campaign + '.zip\n'),encoding='ascii')
        if not summary['hardware_started'] or summary['status'] in ('COMPLETE_WITH_RESERVATIONS', 'REVIEW', 'FAIL'):
            lock.unlink()
        else:
            print('V5.lock preserved: inspect target and prove nominal before another campaign.', flush=True)
        if resuming or claimed is not None:
            resume_lock.unlink()
        print(campaign + ':',summary['status'],out/('Qualification' + campaign + '.json'),flush=True)
    return {'COMPLETE_WITH_RESERVATIONS':0,'REVIEW':3,'INCOMPLETE':2,'FAIL':1}[summary['status']]


if __name__ == '__main__':
    sys.exit(main())
