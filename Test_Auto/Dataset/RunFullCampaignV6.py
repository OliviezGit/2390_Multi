#!/usr/bin/env python3
"""Final Dataset TTC2038 evidence closure; never opens CAN, TRACE32 or relays."""
import argparse
from collections import Counter
import csv
from datetime import datetime
import hashlib
import json
from pathlib import Path
import sys
import subprocess
import re
import zipfile

HERE = Path(__file__).resolve().parent
GENERATED = HERE / 'Generated'
BASELINE = '2d349830538c3b1d6208367991da31aa530a25a8b00994df790ba215b1e1cdc0'
DELAYS = [200, 100, 50, 20, 10, 0]
DIDS = ['F180', 'F181', 'F182']  # BMS_MultiC reference profile only
TRIALS = {k + '_' + s for k in ('DST', 'MSW') for s in
          ('fdr', 'erase_request', '10', '50', '90', 'before_validation')}
REVIEW_TRIALS = {'DST_erase_request', 'MSW_erase_request', 'MSW_before_validation'}
BLOCKED = {
    'App01_missing': ('COVERED_FUNCTIONAL', 'erased_FDS0'),
    'App02_missing': ('COVERED_FUNCTIONAL', 'erased_FDS1'),
    'active_dtc': ('COVERED', 'standard matrix CAN DM1'),
    'uds_f182_and_dm1': ('COVERED', 'standard matrix CAN UDS/DM1'),
    'cyclic_business_execution': ('LIMITATION', 'CAN business and runtime gates observed; no instruction trace'),
    'rejected_import_no_write': ('REVIEW', 'no independent pre-import RAM snapshot for each core'),
    'stale_sync_and_counter_wrap': ('REVIEW', 'functional invalidation demonstrated; stale/wrap HW not proven'),
    'independent_core_reset': ('NOT_APPLICABLE_TO_CAMPAIGN', 'no independent core reset contract in V5 scope'),
}
# Fixed coverage index for the 70 documentary references in the TTC2038 plan.
# A linked evidence family is not automatic proof of every requirement.
GROUPS = [
    (1, 8, 'Architecture / independence', 'native build references; complementary MSW/DST preservation'),
    (9, 18, 'Generation / integrity', 'Python; CUnit; standard matrix; workbook and DBMX references'),
    (19, 28, 'Multicore', 'CUnit; standard matrix; sync functional report'),
    (29, 37, 'Diagnosis / inhibition', 'standard CAN/UDS/DM1; sync; ECC'),
    (38, 44, 'Persistence', 'CUnit; native NvMem warm/cold and restoration'),
    (45, 50, 'Lifecycle', 'complementary K15/K30/warm reset; CUnit'),
    (51, 60, 'ECC / recovery', 'fresh erased/lifecycle/FD10; recovery and readback'),
    (61, 64, 'Interrupted programming', '12 native trials; 9 functional PASS; 3 REVIEW; 12 restored'),
    (65, 65, 'Diagnostic load', '18000 individually verified UDS transactions'),
    (66, 70, 'Automation / evidence', 'PC/HW execution, V5 preflight, hashes, archive and recovery'),
]


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def load(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def validate_uds(u):
    """Check every scheduled read and its ISO-TP response, not only counters."""
    require(u.get('classification') == 'READ_ONLY_UDS_LOAD_SWEEP' and
            u.get('state') == 'COMPLETED' and u.get('label') == 'V5' and
            u.get('requested_sequences_per_stage') == 1000 and u.get('sequence') == DIDS and
            u.get('delays_ms') == DELAYS and [s['delay_ms'] for s in u['stages']] == DELAYS,
            'Unexpected load profile')
    payloads, result = {}, []
    for stage in u['stages']:
        delay = stage['delay_ms']
        samples = stage['samples']
        require(stage['status'] == 'PASS' and len(samples) == stage['attempts'] == stage['positive'] == 3000
                and stage['dm1_snapshots'] > 0 and stage['error_frames'] == 0
                and not stage['monitored_dtcs'] and not stage['all_dm1_dtcs'], 'Load stage not clean')
        for i, sample in enumerate(samples):
            did = DIDS[i % 3]
            payload = bytes.fromhex(sample['payload'])
            require(sample['sequence'] == i // 3 + 1 and sample['did'] == did
                    and sample['status'] == 'POSITIVE' and sample['error'] is None
                    and len(payload) == 19 and payload[:3] == bytes.fromhex('62' + did)
                    and sample['flow_controls'] == 1 and 0 < sample['transaction_ms'] <= 3000,
                    f'Invalid UDS sample: {delay}/{i}')
            frames = sample['response_frames']
            require(len(frames) == 3 and all(f['direction'] == 'RX' and f['id'] == '18DAF41A'
                    and f['extended'] is True and not f['error'] and not f['remote'] for f in frames),
                    'Invalid response frames')
            a, b, d = (bytes.fromhex(f['data']) for f in frames)
            require(len(a) == len(b) == len(d) == 8 and a[:2] == b'\x10\x13'
                    and b[0] == 0x21 and d[0] == 0x22
                    and (a[2:] + b[1:] + d[1:])[:19] == payload, 'ISO-TP payload mismatch')
            require(payloads.setdefault(did, payload) == payload, 'DID payload changed')
            tx = sample['request_frames']
            require(len(tx) == 2 and all(f['id'] == '18DA1AF4' and f['direction'] == 'TX' for f in tx)
                    and bytes.fromhex(tx[0]['data'])[:4] == bytes.fromhex('0322' + did)
                    and bytes.fromhex(tx[1]['data'])[:3] == b'\x30\x00\x00', 'Request/FC mismatch')
        require(all(stage['summary'][did]['attempts'] == stage['summary'][did]['successful'] == 1000
                    and stage['summary'][did]['failed'] == 0 for did in DIDS), 'DID counters differ')
        result.append(dict(delay_ms=delay, requests=3000, status='PASS',
                           requests_per_second=stage['requests_per_second'], transaction=stage['transaction'],
                           dm1_snapshots=stage['dm1_snapshots']))
    return result


def validate_summary(q):
    require(q['classification'] == 'BENCH_ONLY' and q['campaign'] == 'V5'
            and q['status'] == 'COMPLETE_WITH_RESERVATIONS' and not q['errors'], 'V5 not completed')
    require(set(q['trials']) == TRIALS and all(v['verified'] is True and
            v['recovery'] == v['restoration'] == 'PASS' and v['functional'] in ('PASS', 'REVIEW')
            and v['status'] not in ('FAIL', 'ABORTED') for v in q['trials'].values()), 'Trial not restored')
    require({n for n, v in q['trials'].items() if v['functional'] == 'REVIEW'} == REVIEW_TRIALS,
            'Changed functional REVIEW set')
    require(dict(Counter(q['matrix'].values())) == q['matrix_counts'] ==
            {'PASS': 14, 'BLOCKED': 8, 'PC_ONLY': 6, 'HW_COMPLEMENTARY': 4}
            and {n for n,v in q['matrix'].items() if v == 'BLOCKED'} == set(BLOCKED), 'Matrix changed')
    require(len(q['complementary']) == 15 and all(v['status'] == 'PASS' for v in q['complementary'].values())
            and q['sync']['sync_loss_after_ack']['functional'] == 'PASS'
            and q['nvm']['uds_nvm_persistence']['status'] == 'PASS'
            and len(q['fresh_ecc']) == 6 and all(v['status'] == 'PASS' for v in q['fresh_ecc'].values())
            and q['resume_nominal']['status'] == 'PASS' and q['load_sweep']['status'] == 'PASS'
            and q['load_sweep']['requests'] == 18000, 'Missing functional evidence')
    require(all(q['steps'][n]['status'] == 'PASS' and q['steps'][n]['returncode'] == 0 for n in
            ('python', 'cunit', 'prepare_matrix', 'standard_matrix', 'archive_matrix', 'complementary')),
            'Missing native step')


def verify_full(q):
    """Reuse the unchanged V5 native evidence validators. No hardware calls."""
    import FinishQualification as c
    import RunFullCampaign as v5
    checked = {}
    def check(item):
        p = Path(item['path']).resolve()
        require(p.is_relative_to(GENERATED.resolve()) and p.is_file(), 'Evidence missing/outside Generated: ' + str(p))
        require(sha(p) == item['sha256'], 'Evidence digest mismatch: ' + str(p))
        checked[str(p)] = item['sha256']
        return p
    for item in q['evidence'].values():
        check(item)
    predecessor = q['hw_predecessor']
    check(predecessor)
    for group in (q['executions'], predecessor['previous_executions']):
        for item in group.values():
            check({'path': item['log'], 'sha256': item['log_sha256']})
            for report in item['reports']:
                check(report)
    check({'path': q['sync_first_attempt']['report'], 'sha256': q['sync_first_attempt']['sha256']})
    summary = {'steps': {}, 'evidence': {}}
    data = c.inspect_qualification(q['evidence']['qualification']['path'], q['evidence']['readback']['path'], summary)
    c.ready_for_hw(data, summary)  # despite name, this helper only verifies files
    c.inspect_hw(data, summary)
    for field in ('steps', 'points', 'references', 'trials', 'matrix', 'matrix_counts', 'complementary', 'sync'):
        require(summary[field] == q[field], 'Native evidence differs: ' + field)
    def report(name):
        return check(q['executions'][name]['reports'][0])
    require(c.native_hw(report('nvm'), q['references'], {'uds_nvm_persistence'}) == q['nvm'], 'NvMem differs')
    require(v5.ecc_evidence(report('erased'), report('ecc_lifecycle'), report('ecc_review'), q['references'])
            == q['fresh_ecc'], 'ECC differs')
    observations = {}
    for name in sorted(REVIEW_TRIALS):
        b = data['cases'][name]['boot_after_cut']
        observations[name] = {k: b.get(k) for k in ('functional_status', 'business_observed',
                              'application_expectation', 'expected_inhibit', 'nominal_error')}
        observations[name]['can_error_count'] = b.get('can', {}).get('error_count')
        observations[name]['dm1'] = b.get('can', {}).get('dm1')
        progress = data['cases'][name].get('injection', {}).get('cut', {}).get('target_progress', {})
        observations[name]['target_progress'] = {k: progress.get(k) for k in
            ('erase_attempted', 'erase_acknowledged', 'transfer_acknowledged_bytes',
             'validation_attempted', 'validation_acknowledged')}
    return {'verified_files': checked, 'review_observations': observations}


def requirement_rows():
    rows = dict(re.findall(r'^\| (DST-REQ-\d{2}) \| (.+?) \|$',
                           (HERE / 'Dataset_Requirements.md').read_text(encoding='utf-8'), re.M))
    require(set(rows) == {f'DST-REQ-{i:02}' for i in range(1, 71)}, 'Requirements index incomplete')
    return rows


def write_report(out, result, tests):
    out.mkdir(parents=True, exist_ok=False)
    j = out / 'QualificationV6.json'
    j.write_text(json.dumps(result, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
    testlog = out / 'V6Tests.txt'
    testlog.write_text(tests, encoding='utf-8')
    trace = out / 'Dataset_Traceability.csv'
    reqs = requirement_rows()
    with trace.open('w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f, delimiter=';')
        w.writerow(['Documentary requirement', 'Requirement', 'Domain', 'Evidence family', 'Evidence status (not requirement PASS)'])
        for lo, hi, domain, evidence in GROUPS:
            for n in range(lo, hi + 1):
                key = f'DST-REQ-{n:02}'
                w.writerow([key, reqs[key], domain, evidence, result['evidence_status']])
    md = out / 'QualificationV6.md'
    lines = ['# TTC2038 — Dataset V6', '', 'Campaign closure: ' + result['status'],
             'Evidence: ' + result['evidence_status'], '',
             'V5 native verdicts unchanged. No new hardware operation.', '',
             '## Fixed dispositions of standard BLOCKED cases', '', '| Case | Disposition | Evidence / limit |', '|---|---|---|']
    for n, (state, reason) in result.get('dispositions', {}).items():
        lines.append(f'| {n} | {state} | {reason} |')
    lines += ['', '## Preserved interruption observations', '', *['- ' + n + ': ' + v['functional'] + '; recovery/restoration ' + v['recovery'] + '/' + v['restoration'] for n,v in sorted(result.get('trials', {}).items()) if v['functional'] == 'REVIEW'],
              '', '## Remaining evidence limits', '', *['- ' + s for s in result['limitations']],
              '', '## Errors', '', *['- ' + s for s in result['errors']]]
    md.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    archive = out / 'QualificationV6.zip'
    files = [j, trace, md, testlog, HERE / 'Dataset_Requirements.md']
    with zipfile.ZipFile(archive, 'x', compression=zipfile.ZIP_DEFLATED) as z:
        for p in files:
            z.write(p, p.name)
        z.writestr('SHA256.json', json.dumps({p.name: sha(p) for p in files}, indent=2))
    archive.with_suffix('.zip.sha256').write_text(sha(archive) + '  ' + archive.name + '\n', encoding='ascii')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--v5-report', type=Path, required=True)
    ap.add_argument('--uds-report', type=Path)
    ap.add_argument('--summary-only', action='store_true', help='Review uploaded pair only; not full closure')
    ap.add_argument('--output', type=Path)
    a = ap.parse_args(argv)
    result = dict(campaign='V6', status='INCOMPLETE', evidence_status='NOT_VERIFIED', errors=[],
                  scope='TTC2038 Dataset / BMS_MultiC reference', limitations=[
        'Physical FLASH BUSY/voltage and exact ECC reset count not measured; no physical claim.',
        'Sync RAM invalidation functional PASS, not physical MATCH transport interruption.',
        'FD10 write protection demonstrated at level 13; other levels not runtime verified.',
        'TRACE32 logical Down/TriState, not measured electrical isolation.',
        'Vehicle-level FTTI and safety approval not evaluated by this Dataset campaign.'])
    tests = ''
    try:
        test = subprocess.run([sys.executable, '-B', '-m', 'unittest', 'discover', '-s', str(HERE / 'V6Tests'), '-v'],
                              cwd=HERE, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors='replace')
        tests = test.stdout + test.stderr
        require(test.returncode == 0 and re.search(r'Ran [1-9]\d* tests?', tests), 'V6 regression tests failed or absent')
        result['requirements_sha256'] = sha(HERE / 'Dataset_Requirements.md')
        result['v6_tests'] = 'PASS'
        require(sha(a.v5_report) == BASELINE, 'Not the frozen V5 report (SHA256 differs)')
        q = load(a.v5_report)
        validate_summary(q)
        u = a.uds_report or a.v5_report.with_name('UDS-LOAD-V5.json')
        require(sha(u) == q['evidence']['uds_load_sweep']['sha256'], 'UDS SHA256 mismatch')
        result.update(v5_sha256=BASELINE, uds_sha256=sha(u), native_status=q['native_qualification_status'],
                      trials=q['trials'], matrix=q['matrix'], complementary=q['complementary'],
                      nvm=q['nvm'], sync=q['sync'], ecc=q['fresh_ecc'], references=q['references'],
                      uds=validate_uds(load(u)), dispositions=BLOCKED)
        if a.summary_only:
            result.update(status='SUMMARY_REVIEW', evidence_status='V5_SUMMARY_AND_UDS_VERIFIED')
        else:
            result['native_audit'] = verify_full(q)
            result.update(status='CLOSED_WITH_REVIEW', evidence_status='NATIVE_EVIDENCE_VERIFIED')
    except (OSError, ValueError, RuntimeError, KeyError, TypeError, ImportError, zipfile.BadZipFile) as exc:
        result['errors'].append(str(exc))
    out = a.output or GENERATED / 'Archives' / ('V6-' + datetime.now().strftime('%Y%m%d-%H%M%S-%f'))
    write_report(out, result, tests)
    print('V6:', result['status'], out / 'QualificationV6.json')
    # Review is explicit; never claim all 70 documentary requirements PASS.
    return 3 if result['status'] in ('CLOSED_WITH_REVIEW', 'SUMMARY_REVIEW') else 2


if __name__ == '__main__':
    sys.exit(main())
