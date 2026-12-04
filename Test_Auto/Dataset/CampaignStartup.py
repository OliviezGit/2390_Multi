"""V7 initial reference load and strictly limited recovery of a startup lock."""
from pathlib import Path
import os
import re


def require(ok, message):
    if not ok:
        raise ValueError(message)


def reference_hashes(root, sha):
    build = root / 'C0_C/_debug/cen_hw/TTC2038'
    paths = {'MSW.BMS_MultiC.hex': build / 'TTC2038.hex',
             'TTC2038.elf': build / 'TTC2038.elf',
             'Calibration.xlsm': root / 'Dataset/Calibration.BMS_MultiC.xlsm',
             'C0.dbmx': root / 'XML/C0.dbmx',
             'Excel-DST.hex': root / 'Dataset/Output/DST.BMS_MultiC.hex'}
    return {name: sha(path) for name, path in paths.items()}


def claim_failed_start(lock, guard, path, stopped_owner, load, sha):
    """Only the known pre-programming MSW mismatch may release a stale lock.

    Keep the common lock present throughout; a second exclusive lock excludes
    the old resume entry points. Never recover a partially programmed target.
    """
    path = Path(path).resolve()
    require(path.parent.parent == (lock.parent / 'Archives').resolve()
            and path.parent.name.startswith('V5-') and path.name == 'QualificationV5.json',
            'Expected the original failed startup report under Generated/Archives')
    old = load(path)
    prefix = 'TRACE32 preflight blocked; no FLASH programming: MSW readback mismatch at '
    errors = old.get('errors', [])
    require(old.get('campaign') == 'V5' and old.get('status') == 'INCOMPLETE'
            and old.get('classification') == 'BENCH_ONLY' and old.get('hardware_started') is True
            and len(errors) == 1 and errors[0].startswith(prefix)
            and old.get('trace32_preflight', {}).get('status') == 'BLOCKED'
            and old.get('isolation', {}).get('preflight', {}).get('status') == 'PASS',
            'Not the known pre-programming MSW mismatch; lock retained')
    steps = old.get('executions', {})
    require(set(steps) == {'closure_tests', 'v5_tests'}, 'Other operations were attempted; lock retained')
    for name, step in steps.items():
        log = Path(step['log']).resolve()
        require(log == path.parent / (name + '.txt') and step.get('status') == 'PASS'
                and step.get('returncode') == 0 and step.get('reports') == []
                and sha(log) == step['log_sha256'], 'Startup test evidence changed')
    # The report must be newer than the rejected lock, and no other resume may run.
    require(lock.stat().st_mtime <= path.stat().st_mtime, 'Lock is newer than the failed report')
    with guard.open('x', encoding='ascii') as f:
        f.write(str(os.getpid()))
    try:
        owner = stopped_owner(lock)
        witness = path.parent / 'StartupRejected.lock'
        with witness.open('x', encoding='ascii') as f:
            f.write(owner)
        temp = lock.with_name(lock.name + '.v7-new')
        with temp.open('x', encoding='ascii') as f:
            f.write(str(os.getpid()))
        temp.replace(lock)
    except BaseException:
        guard.unlink()
        raise
    return {'path': str(path), 'sha256': sha(path), 'previous_pid': owner,
            'reason': 'Pre-programming MSW mismatch; no prior result reused'}


def load_reference(child, common, refs, load, native_hw):
    """Native initialization explicitly programs the current MSW and DST."""
    report = child('initial_reference', 'RunDatasetTests.py', common +
                   ['--final-hw', '--program', '--load-msw', '--case', 'warm_reset_nominal'], 'HW-*.json')
    data = load(report)
    require(data.get('initial_programming') is True, 'Initial reference load not demonstrated')
    result = native_hw(report, refs, {'warm_reset_nominal'})
    require(result['warm_reset_nominal']['status'] == 'PASS'
            and data['results']['initialisation']['status'] == 'PASS',
            'Initial reference / nominal verification failed')
    return result
