#!/usr/bin/env python3
"""Close the existing bench qualification without changing its native criteria.

Default: report only, no target access. Explicit --execute-hw requires an
isolated bench, connected TRACE32 and restored K30/K15 ON. The original
QualificationFinal.py and native runner remain the sole hardware executors.
"""
import argparse
from collections import Counter
from datetime import datetime
import hashlib
import json
import re
from pathlib import Path
import subprocess
import sys
import time
import zipfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RESULTS = HERE / 'Generated' / 'Results'
CUTS = ('fdr', 'erase_request', '10', '50', '90', 'before_validation')
TRIALS = {kind + '_' + cut for kind in ('DST', 'MSW') for cut in CUTS}
STANDARD = {'dst_only_preservation', 'msw_only_preservation', 'vehicle_mode_restart',
            'kl15_shutdown_restart', 'fast_kl15_restart', 'battery_cut_restart',
            'restart_App01_crc', 'restart_App02_crc', 'warm_reset_nominal',
            'warm_reset_App01_crc', 'warm_reset_App02_crc', 'blank_FDS0',
            'blank_FDS1', 'blank_FDS0_FDS1', 'interrupted_DST_between_sectors'}
RESERVES = [
    'Activite FLASH BUSY et tension physique pendant les coupures non mesurees.',
    'Nombre exhaustif de resets internes non mesure.',
    'Reset independant des CPU non qualifie via MATCH.',
    'Injection RAM != interruption physique de la synchronisation MATCH.',
    'ECC: resultat fonctionnel uniquement; FD10 protege au niveau teste.',
    'FTTI, sorties physiques et approbation Safety restent hors de ce verdict.'
]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def load(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def evidence(summary, label, path, expected=None):
    path = Path(path).resolve()
    digest = sha(path)
    require(expected is None or digest == expected, 'SHA256 non conforme: ' + str(path))
    summary['evidence'][label] = dict(path=str(path), sha256=digest)
    return path


def verified(summary, label, path, expected):
    require(isinstance(expected, str) and len(expected) == 64,
            'Empreinte absente: ' + label)
    return evidence(summary, label, path, expected)


def trial_ok(case):
    return (case.get('status') not in ('FAIL', 'ABORTED')
            and case.get('restoration') == case.get('recovery_status') == 'PASS'
            and case.get('functional_status') in ('PASS', 'REVIEW')
            and case.get('after', {}).get('verdict', {}).get('status') == 'PASS'
            and all(case.get(k, {}).get('status') == 'PASS' for k in
                    ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst')))


def inspect_qualification(qpath, readback, summary):
    q = load(evidence(summary, 'qualification', qpath))
    require(q.get('classification') == 'BENCH_ONLY', 'Classification qualification invalide')
    binding = q['binding']
    r = load(verified(summary, 'readback', readback, binding['readback_sha256']))
    require(r.get('reference') == binding['reference'], 'References readback differentes')
    require(r.get('status') == 'COMPLETED' and r.get('restoration') == 'PASS'
            and r.get('verification_status') == 'PASS', 'Readback incomplet')
    x = r['flash_readback']
    sectors = x.get('sectors', [])
    require(x.get('status') == 'PASS' and x.get('bytes_read') == 32768
            and [(s.get('address'), s.get('bytes_read')) for s in sectors]
                == [('801FC000', 16384), ('804FC000', 16384)]
            and all(s.get('status') == 'PASS' and s.get('mismatches') == 0
                    and isinstance(s.get('expected_sha256'), str)
                    and len(s['expected_sha256']) == 64
                    and s['expected_sha256'] == s.get('actual_sha256') for s in sectors),
            'Readback FLASH non conforme')
    source = load(verified(summary, 'recovery', r['source']['path'], binding['recovery_sha256']))
    require(r['source']['sha256'] == binding['recovery_sha256']
            and source.get('reference') == binding['reference']
            and source.get('status') == 'COMPLETED' and source.get('restoration') == 'PASS'
            and source.get('functional_status') == 'PASS'
            and all(source.get(k) == 'PASS' for k in
                    ('connect', 'security', 'fdr_validation', 'dst_validation', 'reset_ack')),
            'Preuve de recuperation invalide')
    summary['qualification_execution'] = q.get('status', 'UNKNOWN')
    summary['native_qualification_status'] = q.get('qualification_status', 'UNKNOWN')
    summary['points'] = q.get('points', {})
    summary['references'] = binding['reference']['references']
    summary['trials'] = {name: dict(status=q.get('cases', {}).get(name, {}).get('status', 'NOT_RUN'),
                           functional=q.get('cases', {}).get(name, {}).get('functional_status', 'NOT_RUN'),
                           recovery=q.get('cases', {}).get(name, {}).get('recovery_status', 'NOT_RUN'),
                           restoration=q.get('cases', {}).get(name, {}).get('restoration', 'NOT_RUN'),
                           verified=trial_ok(q.get('cases', {}).get(name, {})))
                         for name in sorted(TRIALS)}
    for name, step in q.get('steps', {}).items():
        summary['steps'][name] = dict(status=step.get('status', 'UNKNOWN'),
                                     returncode=step.get('returncode'))
        for field, digest in [('log', 'sha256'), ('report', 'report_sha256'),
                              ('artifact', 'artifact_sha256')]:
            if step.get(field):
                verified(summary, name + ':' + field, step[field], step.get(digest))
        if step.get('status') == 'PASS':
            require(step.get('log') and step.get('returncode') == 0,
                    'PASS sans log/retour zero: ' + name)
    if 'reviewed_resume' in q:
        item = q['reviewed_resume']
        verified(summary, 'reviewed_predecessor', item['path'], item['sha256'])
    for name in ('python', 'cunit'):
        step = q.get('steps', {}).get(name, {})
        if name == 'python' and step.get('status') == 'PASS':
            require(step.get('tests_run', 0) > step.get('tests_skipped', 0), 'Python vide')
            summary['steps'][name]['tests_run'] = step['tests_run']
    return q


def native_hw(path, refs, required):
    data = load(path)
    require(data.get('classification') == 'BENCH_ONLY' and data.get('scope') == 'selected'
            and data.get('references') == refs and data.get('status') == 'COMPLETED'
            and data.get('restoration') == 'PASS', 'Rapport HW non restaure ou incompatible: ' + str(path))
    require(set(data.get('selected', [])) == set(required), 'Selection HW inattendue: ' + str(path))
    results = data['results']
    require(all(n in results for n in required) and results.get('restoration', {}).get('status') == 'PASS',
            'Resultats HW incomplets: ' + str(path))
    require(all(item.get('status') in ('PASS', 'REVIEW', 'BLOCKED', 'FAIL') for item in results.values()),
            'Verdict HW inconnu: ' + str(path))
    return {n: dict(status=results[n]['status'], detail=results[n].get('detail', ''),
                    functional=results[n].get('functional_status')) for n in sorted(required)}


def inspect_hw(q, summary):
    steps = q.get('steps', {})
    refs = summary['references']
    archive = steps.get('archive_matrix', {})
    if archive.get('status') == 'PASS':
        require('archive_matrix:artifact' in summary['evidence'], 'Archive standard absente')
        with zipfile.ZipFile(archive['artifact']) as z:
            names = z.namelist()
            manifests = [n for n in names if n.count('/') == 1 and n.endswith('/manifest.json')]
            require(len(manifests) == 1, 'Manifest archive ambigu')
            prefix = manifests[0].rsplit('/', 1)[0] + '/'
            manifest = json.loads(z.read(prefix + 'manifest.json'))
            results = json.loads(z.read(prefix + 'results.json'))
            state = json.loads(z.read(prefix + 'run_state.json'))
            require(manifest.get('classification') == 'BENCH_ONLY' and manifest.get('files') == refs
                    and bool(manifest['cases']) and set(results) == set(manifest['cases'])
                    and state.get('status') == 'COMPLETED' and state.get('restoration') == 'PASS',
                    'Archive standard incompatible')
            for n, item in manifest['cases'].items():
                if 'blocked' not in item:
                    require(results[n].get('status') == 'PASS' and results[n].get('can') == 'PASS',
                            'Cas standard non valide: ' + n)
                else:
                    require(results[n].get('status') in ('PC_ONLY', 'HW_COMPLEMENTARY', 'BLOCKED'),
                            'Exclusion standard invalide: ' + n)
            summary['matrix'] = {n: item['status'] for n, item in sorted(results.items())}
            summary['matrix_counts'] = dict(Counter(summary['matrix'].values()))
    for phase, selection in [('complementary', STANDARD), ('sync', {'sync_loss_after_ack'})]:
        if steps.get(phase, {}).get('report'):
            require(phase + ':report' in summary['evidence'], 'Rapport non verifie: ' + phase)
            summary[phase] = native_hw(steps[phase]['report'], refs, selection)


def inspect_ecc(q, summary):
    """Inventory the existing reviewed ECC evidence; do not rerun erase tests."""
    summary['ecc'] = {'status': 'REVIEW', 'notes': []}
    try:
        doc = evidence(summary, 'ecc:review_document', HERE / 'ECC_Qualification.md')
        content = doc.read_text(encoding='utf-8-sig')
        ref = q['binding']['reference']
        require(all(d in content for d in (ref['references']['MSW.BMS_MultiC.hex'],
                    ref['references']['TTC2038.elf'], ref['references']['Excel-DST.hex'],
                    ref['dst_sha256'], q['binding']['fdr_sha256'])), 'Bilan ECC lie a une autre reference')
        entries = re.findall(r'^(HW-\S+\.json|RecoveryUDS-\S+\.json)\s+([0-9a-f]{64})\s*$',
                             content, re.MULTILINE)
        require(len(entries) >= 5, 'Inventaire ECC historique incomplet')
        for name, digest in entries:
            path = verified(summary, 'ecc:' + name, RESULTS / name, digest)
            if name.startswith('HW-') and '.ecc-review-' not in name:
                require(load(path).get('references') == summary['references'], 'Reference ECC incompatible: ' + name)
        summary['ecc']['status'] = 'DOCUMENTED_HASH_VERIFIED'
        summary['ecc']['notes'].append('Bilan fonctionnel historique et empreintes verifies; pas de nouvelle qualification ECC.')
    except (OSError, ValueError, KeyError) as exc:
        summary['ecc']['notes'].append(str(exc))


def ready_for_hw(q, summary):
    require(q.get('status') == 'COMPLETED', 'Campagne UDS non terminee; aucune nouvelle operation HW')
    require(set(q.get('cases', {})) == TRIALS and all(v['verified'] for v in summary['trials'].values()),
            'Les 12 interruptions doivent etre restaurees et sans FAIL')
    require(all(q.get('steps', {}).get(n, {}).get('status') == 'PASS' for n in ('python', 'cunit')),
            'Tests PC non valides')
    criteria = q['binding']['criteria_sha256']
    require(set(criteria) == {'QualificationFinal.py', 'UdsInterruption.py', 'UdsDstRecovery.py',
            'CanEvidence.py', 'RunDatasetTests.py', 'BenchImage.py', 'DatasetCases.py',
            'PrepareDatasetTests.py', 'VerifyDatasetResults.py', 'ArchiveDatasetEvidence.py',
            'QualificationProgress.py', 'tests/test_qualification_progress.py'},
            'Liste de criteres inconnue; revue requise')
    for name, digest in criteria.items():
        require(sha(HERE / name) == digest, 'Criteres modifies: ' + name)
    # Same reference preflight as QualificationFinal, including before a
    # standalone NvMem run when the HW matrix is already complete.
    build = ROOT / 'C0_C/_debug/cen_hw/TTC2038'
    files = {'MSW.BMS_MultiC.hex': build / 'TTC2038.hex',
             'TTC2038.elf': build / 'TTC2038.elf',
             'Calibration.xlsm': ROOT / 'Dataset/Calibration.BMS_MultiC.xlsm',
             'C0.dbmx': ROOT / 'XML/C0.dbmx',
             'Excel-DST.hex': ROOT / 'Dataset/Output/DST.BMS_MultiC.hex'}
    require(set(summary['references']) == set(files), 'Reference native incomplete')
    for name, path in files.items():
        require(sha(path) == summary['references'][name], 'Reference modifiee: ' + str(path))


def resolve_nvm_profile(args, summary, security=None):
    """Use an explicitly supplied profile or the hash-verified recovery choice.

    Never search for or try arbitrary credentials. Validate the existing local
    level-13 key table before any HW reset; native UDS still authenticates it.
    Only the profile filename and validation verdict enter the closure report.
    """
    record = summary['nvm_profile'] = dict(status='RUNNING', level=13)
    try:
        if security is None:
            import UdsBenchSecurity as security
        if args.uds_key_json is not None:
            candidate = args.uds_key_json.resolve()
            record['selection'] = 'explicit'
        else:
            source = summary['evidence']['recovery']
            require(sha(source['path']) == source['sha256'], 'Recovery report changed')
            name = load(source['path']).get('profile')
            require(isinstance(name, str) and bool(name) and '/' not in name
                    and chr(92) not in name and Path(name).name == name,
                    'No verified BRBL profile; supply --uds-key-json')
            candidate = security.BRBL_JSON_DIR / name
            record['selection'] = 'verified_recovery'
        selected = security.select_key_json(security.BRBL_JSON_DIR, candidate)
        security.load_key(security.BRBL_JSON_DIR, selected, level=13)
        record.update(status='PASS', profile=selected.name)
        return selected
    except (Exception, KeyboardInterrupt) as exc:
        record.update(status='BLOCKED', error=str(exc) or type(exc).__name__)
        raise RuntimeError('BRBL preflight blocked; no new HW action: '
                           + record['error']) from exc


def trace32_preflight(args, summary, native=None, connect=None):
    """Initialize the existing MATCH debug setup before the new HW matrix.

    Call only after ready_for_hw has validated the restored UDS evidence and
    current native references. No programming, no relay switching, no retry
    after a readback mismatch or an uncertain debugger state.
    """
    record = summary['trace32_preflight'] = dict(status='RUNNING')
    try:
        if native is None:
            import RunDatasetTests as native
        if connect is None:
            import lauterbach.trace32.rcl as t32
            connect = t32.connect
        relay = native.BenchPower(args.relay_id)
        record['relay_initial'] = relay.initial
        require(relay.initial == {'K30': True, 'K15': True},
                'K30/K15 must already be ON; no automatic power action')
        build = ROOT / 'C0_C/_debug/cen_hw/TTC2038'
        msw, _ = native.p.read_hex(build / 'TTC2038.hex')
        dbg = connect(node='127.0.0.1', port=native.TRACE32_PORT, protocol='TCP')
        record['before'] = native.target_state(dbg)
        require(record['before']['power'] is True, 'TRACE32 VTref OFF')
        # CORE.select and ELF resolution alone can succeed after unplugging
        # the probe. Reuse the native, previously tested setup (one reset).
        print('TRACE32 closure preflight: native MATCH init, no FLASH writes', flush=True)
        native.initialize_target(dbg, build)
        time.sleep(native.RUNTIME_SETTLE)
        record['verified_target'] = native.verify_hot_attach(dbg)
        record['after'] = native.target_state(dbg)
        require(record['after']['power'] is True
                and record['after'].get('STATE.TARGET()', '').strip().lower() == 'running',
                'TRACE32 target not running after initialization')
        dbg.cmd('CORE.select 0.')
        native.confirm_msw(dbg, msw)
        record.update(status='PASS', msw_readback='PASS', msw_bytes=len(msw))
        print('TRACE32 closure preflight: MSW READBACK PASS', flush=True)
    except (Exception, KeyboardInterrupt) as exc:
        record.update(status='BLOCKED', error=str(exc) or repr(exc), error_type=type(exc).__name__)
        raise RuntimeError('TRACE32 preflight blocked; no FLASH programming: '
                           + record['error']) from exc


def run_new(command, pattern, summary, name):
    before = set(RESULTS.glob(pattern))
    print('\nExecution :', name, flush=True)
    code = subprocess.run(command, cwd=ROOT, check=False, stdin=subprocess.DEVNULL).returncode
    created = set(RESULTS.glob(pattern)) - before
    require(len(created) == 1, 'Nombre de nouveaux rapports inattendu: ' + name)
    path = created.pop()
    evidence(summary, name + ':new_report', path)
    summary['executions'][name] = dict(returncode=code, report=str(path))
    return code, path


def hw_attempted(summary):
    return (bool(summary.get('matrix')) and set(summary.get('complementary', {})) == STANDARD
            and 'sync_loss_after_ack' in summary.get('sync', {}))


def verdict(summary):
    states = [v['status'] for v in summary['steps'].values()]
    states += [v['status'] for group in ('complementary', 'sync', 'nvm')
               for v in summary.get(group, {}).values()]
    states += [v['status'] for v in summary.get('trials', {}).values()]
    if 'FAIL' in states or any(v.get('functional') == 'FAIL' for group in ('sync', 'complementary', 'nvm', 'trials')
                               for v in summary.get(group, {}).values()):
        return 'FAIL'
    if summary['errors'] or summary.get('qualification_execution') != 'COMPLETED':
        return 'INCOMPLETE'
    if not hw_attempted(summary) or set(summary.get('nvm', {})) != {'uds_nvm_persistence'}:
        return 'INCOMPLETE'
    if not all(summary['steps'].get(n, {}).get('status') == 'PASS' for n in
               ('python', 'cunit', 'prepare_matrix', 'standard_matrix', 'archive_matrix')):
        return 'INCOMPLETE'
    if set(summary.get('trials', {})) != TRIALS or not all(v['verified'] for v in summary['trials'].values()):
        return 'INCOMPLETE'
    if (any(v['status'] != 'PASS' for v in summary['complementary'].values())
            or summary['nvm']['uds_nvm_persistence']['status'] != 'PASS'
            or summary['sync']['sync_loss_after_ack'].get('functional') != 'PASS'
            or summary.get('ecc', {}).get('status') != 'DOCUMENTED_HASH_VERIFIED'):
        return 'REVIEW'
    return 'COMPLETE_WITH_RESERVATIONS'


def markdown(s):
    def cell(value):
        return str(value if value is not None else '-').replace('|', '/').replace('\n', ' ')
    lines = ['# BMS_MultiC — Rapport de cloture', '', '**BENCH_ONLY — ' + s['status'] + '**', '',
             'Date: ' + s['date'], '', 'Verdict Safety: NON QUALIFIE.', '',
             '## Etapes', '', '| Etape | Verdict |', '|---|---|']
    for name, item in s['steps'].items():
        lines.append(f'| {cell(name)} | {cell(item["status"])} |')
    if 'nvm_profile' in s:
        item = s['nvm_profile']
        lines.append(f'| BRBL preflight | {cell(item["status"])} |')
    if 'trace32_preflight' in s:
        item = s['trace32_preflight']
        lines.append(f'| TRACE32 preflight | {cell(item["status"])} |')
    lines += ['', '## Interruptions UDS', '', '| Essai | Fonctionnel | Recuperation | Restauration |', '|---|---|---|---|']
    for name, item in s.get('trials', {}).items():
        lines.append('| ' + ' | '.join(cell(v) for v in (name, item['functional'], item['recovery'], item['restoration'])) + ' |')
    lines += ['', '## Matrice standard', '', '| Cas | Verdict |', '|---|---|']
    for name, state in s.get('matrix', {}).items():
        lines.append(f'| {cell(name)} | {cell(state)} |')
    for group in ('complementary', 'sync', 'nvm'):
        lines += ['', '## ' + group, '', '| Cas | Verdict | Fonctionnel | Detail |', '|---|---|---|---|']
        for name, item in s.get(group, {}).items():
            lines.append('| ' + ' | '.join(cell(v) for v in (name, item['status'], item['functional'], item['detail'])) + ' |')
        if not s.get(group):
            lines.append('| Non execute ou non verifie | NOT_RUN | - | - |')
    lines += ['', '## Sept points de qualification natifs', '', '| Point | Verdict | Detail |', '|---|---|---|']
    for name, item in s.get('points', {}).items():
        lines.append('| ' + ' | '.join(cell(v) for v in (name, item.get('status'), item.get('reason', item.get('limitation', '')))) + ' |')
    lines += ['', '## ECC historique', '', s.get('ecc', {}).get('status', 'NOT_VERIFIED'), ''] + ['- ' + cell(n) for n in s.get('ecc', {}).get('notes', [])]
    lines += ['', '## Reserves', ''] + ['- ' + r for r in s['reserves']]
    lines += ['', '## Anomalies ou blocages', ''] + (['- ' + cell(e) for e in s['errors']] or ['- Aucun blocage de l\'orchestrateur.'])
    lines += ['', '## Inventaire des preuves (SHA256)', '', '| Preuve | SHA256 | Chemin local |', '|---|---|---|']
    for name, item in s['evidence'].items():
        lines.append('| ' + ' | '.join(cell(v) for v in (name, item['sha256'], item['path'])) + ' |')
    return '\n'.join(lines) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--readback', type=Path, required=True)
    ap.add_argument('--resume', type=Path, required=True)
    ap.add_argument('--execute-hw', action='store_true')
    ap.add_argument('--relay-id', default='HURTM')
    ap.add_argument('--can-global-index', type=int, default=2)
    ap.add_argument('--can-shared', action='store_true')
    ap.add_argument('--vector-dll-dir', type=Path)
    ap.add_argument('--fdr', type=Path)
    ap.add_argument('--uds-key-json', type=Path, help='Authorized local profile; default: verified recovery profile (no prompt)')
    ap.add_argument('--nvm-report', type=Path, help='Reuse an explicit completed same-reference native NvMem report')
    args = ap.parse_args()
    stamp = datetime.now().strftime('%Y%m%d-%H%M%S-%f')
    summary = dict(classification='BENCH_ONLY', date=datetime.now().astimezone().isoformat(),
                   evidence={}, steps={}, executions={}, errors=[], reserves=RESERVES)
    out = HERE / 'Generated' / 'Archives' / ('Closure-' + stamp)
    out.mkdir(parents=True, exist_ok=False)
    try:
        q = inspect_qualification(args.resume, args.readback, summary)
        inspect_hw(q, summary)
        inspect_ecc(q, summary)
        if args.nvm_report:
            evidence(summary, 'nvm:report', args.nvm_report)
            summary['nvm'] = native_hw(args.nvm_report, summary['references'], {'uds_nvm_persistence'})
        if args.execute_hw:
            ready_for_hw(q, summary)
            # Resolve the profile before the first target reset, not after the HW matrix.
            nvm_profile = None if args.nvm_report else resolve_nvm_profile(args, summary)
            common = ['--relay-id', args.relay_id, '--can-global-index', str(args.can_global_index)]
            if args.can_shared:
                common.append('--can-shared')
            if args.vector_dll_dir:
                common += ['--vector-dll-dir', str(args.vector_dll_dir.resolve())]
            if not hw_attempted(summary):
                trace32_preflight(args, summary)
                command = [sys.executable, '-B', str(HERE / 'QualificationFinal.py'), '--readback',
                           str(args.readback.resolve()), '--resume', str(args.resume.resolve()), '--execute-hw'] + common
                if args.fdr:
                    command += ['--fdr', str(args.fdr.resolve())]
                code, path = run_new(command, 'QualificationFinal-*.json', summary, 'qualification_hw')
                q = inspect_qualification(path, args.readback, summary)
                inspect_hw(q, summary)
                inspect_ecc(q, summary)
                require(code == 0 and q.get('status') == 'COMPLETED' and hw_attempted(summary),
                        'Qualification HW incomplete ou echec; aucune nouvelle programmation')
            require(all(summary['steps'].get(n, {}).get('status') == 'PASS' for n in
                        ('prepare_matrix', 'standard_matrix', 'archive_matrix')),
                    'Matrice standard incomplete')
            require(not any(v['status'] in ('FAIL', 'BLOCKED') for v in summary['complementary'].values())
                    and not any(v['status'] == 'FAIL' or v.get('functional') == 'FAIL' for v in summary['sync'].values()),
                    'Anomalie HW; pas de test NvMem supplementaire')
            if not args.nvm_report:
                ready_for_hw(q, summary)
                command = [sys.executable, '-B', str(HERE / 'RunDatasetTests.py'), '--final-hw', '--program',
                           '--case', 'uds_nvm_persistence'] + common
                command += ['--uds-key-json', str(nvm_profile)]
                code, path = run_new(command, 'HW-*.json', summary, 'nvm')
                evidence(summary, 'nvm:report', path)
                summary['nvm'] = native_hw(path, summary['references'], {'uds_nvm_persistence'})
                require((code == 0) == (summary['nvm']['uds_nvm_persistence']['status'] == 'PASS'),
                        'Code retour NvMem incoherent')
    except (Exception, KeyboardInterrupt) as exc:
        summary['errors'].append(str(exc) or type(exc).__name__)
    finally:
        summary['status'] = verdict(summary)
        report = out / 'QualificationClosure.json'
        report.write_text(json.dumps(summary, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
        (out / 'QualificationClosure.md').write_text(markdown(summary), encoding='utf-8')
        # Index only; do not copy credentials, raw UDS traces or project files.
        with zipfile.ZipFile(out / 'QualificationClosure.zip', 'x', zipfile.ZIP_DEFLATED) as z:
            for name in ('QualificationClosure.json', 'QualificationClosure.md'):
                z.write(out / name, name)
        archive = out / 'QualificationClosure.zip'
        (out / 'QualificationClosure.zip.sha256').write_text(sha(archive) + '  ' + archive.name + '\n', encoding='ascii')
        print('\nCloture :', summary['status'], '\nRapport :', report, '\nDossier :', out, flush=True)
        for error in summary['errors']:
            print('BLOCAGE :', error, flush=True)
    return {'COMPLETE_WITH_RESERVATIONS': 0, 'FAIL': 1, 'INCOMPLETE': 2, 'REVIEW': 3}[summary['status']]


if __name__ == '__main__':
    sys.exit(main())
