"""Pure verdict aggregation for the TTC2038 bench qualification.

Protocol recovery, physical measurement and Safety approval are independent.
No function in this module touches CAN, TRACE32, FLASH or power supplies.
"""


def dst_boot_expectation(cut, record, sector_sizes, useful_size):
    """Classify the useful application window, not the padded physical sector.

    TransferData acknowledgements cover an ordered prefix of the two FDS
    sectors. They are protocol evidence, not proof of physical FLASH BUSY.
    """
    if cut == 'fdr':
        return 'NOMINAL_REQUIRED'
    if cut == 'erase_request':
        return 'UNKNOWN'
    progress = record.get('target_progress', {})
    count = progress.get('transfer_acknowledged_bytes')
    if (len(sector_sizes) != 2 or not all(n >= useful_size > 0 for n in sector_sizes)
            or not isinstance(count, int) or not 0 <= count <= sum(sector_sizes)
            or count != record.get('transferred')
            or progress.get('erase_acknowledged') != len(sector_sizes)):
        return 'UNKNOWN'
    remaining = count
    for size in sector_sizes:
        if remaining < useful_size:
            return 'INHIBIT'
        remaining -= min(remaining, size)
    # Both application windows acknowledged. Padding may remain erased;
    # The binary DST evaluator requires a live, nominal or degraded application.
    return 'NOMINAL_OR_INHIBIT'


# The BMS_MultiC diagnostic profile is fixed by the native MATCH ERR tables.
# Include reserved SPNs in the filter so an unsupported Dataset code cannot
# accidentally be interpreted as a nominal or unrelated diagnostic.
_DST_DM1_SPNS = frozenset(range(9000, 9019)) | {9088, 9089}
_DST_OWNER_SPNS = (frozenset(range(9000, 9006)), frozenset(range(9008, 9014)))
_DST_SYNC_SPNS = frozenset(range(9016, 9019))
_DST_TRAP_SPNS = frozenset((9088, 9089))


def dst_incomplete_owner(record, sector_sizes, useful_size):
    """Return the first incomplete useful window (0/1), or None if not proven.

    record is the acknowledged transfer progress, sector_sizes and useful_size
    are byte counts. Only a complete erase acknowledgment and consistent
    ordered transfer prefix establish the incomplete owner. No target access.
    """
    if dst_boot_expectation('10', record, sector_sizes, useful_size) != 'INHIBIT':
        return None
    remaining = record['target_progress']['transfer_acknowledged_bytes']
    for owner, size in enumerate(sector_sizes):
        if remaining < useful_size:
            return owner
        remaining -= min(remaining, size)
    return None


def evaluate_dst_boot(data, expected_uds, business, expectation, *,
                      incomplete_owner=None, early_business=False, early_can_errors=0):
    """Evaluate stabilized DST restart evidence using the BMS_MultiC profile.

    data contains the captured UDS responses, complete DM1 snapshots and CAN
    frames. expected_uds is the nominal reference. business is the observed
    native business-message flag for the settled window. expectation describes
    only acknowledged useful bytes (not padding or physical FLASH BUSY).
    incomplete_owner is the first demonstrably incomplete FDS, if known.
    Early observations prevent transient business traffic or errors being lost
    when the settled window is opened. Return PASS or FAIL with explicit reasons;
    do not infer valid calibration from silence or a positive identity alone.
    """
    errors = []
    mode = 'UNDETERMINED'
    observed = set()
    uds = data.get('uds', {})
    frames = data.get('frames', [])
    snapshots = data.get('dm1', [])

    # The intact application and its diagnostic service must be reachable.
    for did in ('F180', 'F181'):
        if not expected_uds.get(did) or uds.get(did) != expected_uds[did]:
            errors.append(did + ': missing or incorrect reference identity')
    if not expected_uds.get('F182') or not expected_uds['F182'].startswith('62f182'):
        errors.append('Missing nominal DST identity reference')
    if early_can_errors or any(frame.get('error') for frame in frames):
        errors.append('CAN error frames observed')
    if type(business) is not bool or type(early_business) is not bool:
        errors.append('Business CAN observation missing')
    if expectation not in ('NOMINAL_REQUIRED', 'INHIBIT', 'NOMINAL_OR_INHIBIT', 'UNKNOWN'):
        errors.append('Invalid useful-window expectation')
    if incomplete_owner not in (None, 0, 1):
        errors.append('Invalid incomplete FDS owner')

    # Require complete DM1 and consistent Dataset-specific DTCs after startup.
    filtered = []
    try:
        for snapshot in snapshots:
            filtered.append({(spn, fmi) for spn, fmi in snapshot if spn in _DST_DM1_SPNS})
    except (TypeError, ValueError):
        errors.append('Malformed DM1 snapshot')
    if not filtered:
        errors.append('No complete DM1 after restart')
    else:
        observed = filtered[0]
        if any(snap != observed for snap in filtered):
            errors.append('Dataset DM1 changed in the settled window')
    codes = {spn for spn, _ in observed}
    supported = _DST_OWNER_SPNS[0] | _DST_OWNER_SPNS[1] | _DST_SYNC_SPNS | _DST_TRAP_SPNS
    if not codes <= supported or any(fmi != 31 for _, fmi in observed):
        errors.append('Unexpected Dataset SPN or FMI')
    if any(len(codes & group) > 1 for group in (*_DST_OWNER_SPNS, _DST_SYNC_SPNS)):
        errors.append('Conflicting Dataset statuses in DM1')

    # FD10 distinguishes a native ECC lock from an ordinary invalid block.
    # Its wire layout and DIE classification match the existing ECC bench test.
    trap = b''
    try:
        payload = bytes.fromhex(uds.get('FD10', ''))
        if len(payload) == 23 and payload[:3] == b'\x62\xfd\x10':
            trap = payload[3:]
    except (TypeError, ValueError):
        pass
    f182 = uds.get('F182')
    if f182 == expected_uds.get('F182') and isinstance(f182, str) and f182.startswith('62f182'):
        mode = 'NOMINAL'
        if expectation == 'INHIBIT' or incomplete_owner is not None:
            errors.append('Nominal identity despite an incomplete useful Dataset window')
        if observed:
            errors.append('Dataset DTC present in nominal mode')
        if business is not True:
            errors.append('Nominal Dataset without business CAN')
        if trap != bytes([0, 1] + [0] * 18):
            errors.append('Nominal FD10 is not empty')
    elif f182 == '7f2222':
        mode = 'DEGRADED'
        if expectation == 'NOMINAL_REQUIRED':
            errors.append('Degraded Dataset although no DST erase was requested')
        if business is not False or early_business:
            errors.append('Business CAN observed with invalid Dataset')
        if not observed:
            errors.append('Invalid Dataset without corresponding Dataset DTC')
        if incomplete_owner in (0, 1) and not codes & _DST_OWNER_SPNS[incomplete_owner]:
            errors.append('Missing DTC for the incomplete FDS owner')
        if codes & _DST_TRAP_SPNS or (trap and trap[0]):
            mode = 'DEGRADED_ECC'
            # Native cold-boot ECC policy reports one locked FDS and its read
            # error. An App01 lock must not require a separate App02 fault.
            mask = trap[0] if trap else 0
            core = {1: 0, 2: 1}.get(mask)
            if (core is None or trap[1] != 2 or trap[2] in (0, 13)
                    or trap[4:8] != bytes([core, 4, 6, 27])):
                errors.append('FD10 does not report a valid retained DIE/FDS lock')
            elif observed != {(9088 + core, 31), (9001 + 8 * core, 31)}:
                errors.append('ECC DM1 does not match the FD10 FDS lock')
    else:
        errors.append('F182 missing or inconsistent with nominal/degraded contract')

    return dict(status='FAIL' if errors else 'PASS', mode=mode,
                errors=errors, dataset_dm1=sorted(observed),
                incomplete_owner=incomplete_owner, business_observed=business)


def dst_trial_pass(case):
    """Require new binary DST evidence and complete native restoration.

    case is a native trial record; an older REVIEW or missing diagnostic
    capture cannot pass. Readbacks cover the addressed MSW and both FDS sectors.
    """
    boot = case.get('boot_after_cut', {})
    verdict = boot.get('dst_verdict', {})
    return (case.get('status') == case.get('functional_status') == 'PASS'
            and case.get('recovery_status') == case.get('restoration') == 'PASS'
            and verdict.get('status') == boot.get('functional_status') == 'PASS'
            and verdict.get('errors') == [] and isinstance(boot.get('settled_can'), dict)
            and case.get('after', {}).get('verdict', {}).get('status') == 'PASS'
            and all(case.get(k, {}).get('status') == 'PASS' for k in
                    ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst')))


def dst_trial_summary(cases, cuts):
    """Aggregate binary DST test results separately from execution progress.

    Only executed cases receive PASS/FAIL. Missing cases are listed explicitly
    and keep a partial campaign incomplete; physical instrumentation is metadata.
    """
    selected = {cut: cases.get('DST_' + cut) for cut in cuts}
    statuses = {cut: 'PASS' if dst_trial_pass(item) else 'FAIL'
                for cut, item in selected.items() if item is not None}
    missing = [cut for cut, item in selected.items() if item is None]
    recovered = sum(item.get('recovery_status') == item.get('restoration') == 'PASS'
                    for item in selected.values() if item is not None)
    status = ('FAIL' if 'FAIL' in statuses.values() else 'NOT_RUN' if not statuses
              else 'NOT_COMPLETED' if missing else 'PASS')
    return dict(status=status, recovered=recovered, total=len(cuts), trials=statuses,
                not_executed=missing, recovery_status='PASS' if recovered == len(cuts) else 'NOT_COMPLETED',
                physical_flash_busy='NOT_MEASURED',
                reason='DST functional restart, full readback and nominal restoration')


def boot_observation(cut, business, error_count, nominal_status=None, expectation=None):
    """Historical CAN evaluation; fresh trials use binary DST/MSW evaluators."""
    if expectation == 'NOMINAL_OR_INHIBIT':
        if business and nominal_status == 'FAIL':
            return 'FAIL'
        if business and nominal_status == 'PASS' and not error_count:
            return 'PASS'
        return 'REVIEW'
    if expectation == 'UNKNOWN':
        return 'REVIEW'
    if expectation == 'INHIBIT':
        return 'FAIL' if business else ('REVIEW' if error_count else 'PASS')
    if cut == 'fdr':
        if nominal_status == 'FAIL':
            return 'FAIL'
        return 'PASS' if nominal_status == 'PASS' and business and not error_count else 'REVIEW'
    if cut in ('10', '50', '90') and business:
        return 'FAIL'
    if error_count:
        return 'REVIEW'
    if cut in ('10', '50', '90'):
        return 'PASS'  # bounded CAN inhibition only, not a physical safety proof
    return 'REVIEW'  # erase request / before validation: actual FLASH state unknown


def msw_boot_expectation(cut, record, total, pages):
    """Classify the native acknowledged MSW progress, not physical FLASH BUSY."""
    progress = record.get('target_progress', {})
    count = progress.get('transfer_acknowledged_bytes')
    if (type(total) is not int or total <= 0 or type(pages) is not int or pages <= 0
            or record.get('stage') != cut or record.get('total') != total
            or type(count) is not int or count != record.get('transferred')
            or not 0 <= count <= total or progress.get('validation_attempted') is not False
            or progress.get('validation_acknowledged') is not False):
        return 'INVALID'
    erase = tuple(progress.get(k) for k in ('erase_attempted', 'erase_submitted', 'erase_acknowledged'))
    if cut == 'fdr' and erase == (0, 0, 0) and count == 0:
        return 'NOMINAL_REQUIRED'
    if cut == 'erase_request' and erase == (1, 1, 0) and count == 0:
        return 'NOMINAL_OR_INHIBIT'
    if erase != (pages, pages, pages):
        return 'INVALID'
    if cut == 'before_validation' and count == total:
        return 'NOMINAL_OR_INHIBIT'
    if cut in ('10', '50', '90') and int(cut)*total <= count*100 and count < total:
        return 'INHIBIT'
    return 'INVALID'


def evaluate_msw_boot(early, data, expected_uds, expectation, early_business, business):
    """Check nominal application or bounded application silence after an MSW cut.

    No application DM1 is required in the inhibited branch. Read-only probes
    may return the reference BRBL identity on F180. Application-specific
    DIDs must be negative or time out; transport/decoding errors are not silence.
    A successful observation must still be followed by verified BRBL recovery.
    """
    errors = []
    uds = data.get('uds', {})
    active = bool(early.get('dm1') or data.get('dm1') or early_business or business
                  or any(str(uds.get(did, '')).startswith('62')
                         for did in ('F181', 'F182', 'FD10')))
    if expectation not in ('NOMINAL_REQUIRED', 'INHIBIT', 'NOMINAL_OR_INHIBIT'):
        errors.append('Invalid acknowledged MSW cut progress')
    if early.get('error_count') != 0 or any(f.get('error') for f in data.get('frames', [])):
        errors.append('CAN error frames observed')
    if type(early_business) is not bool or type(business) is not bool:
        errors.append('Missing business CAN observation')
    if active:
        mode = 'NOMINAL'
        if expectation == 'INHIBIT':
            errors.append('Application active with incomplete MSW transfer')
        nominal = evaluate_dst_boot(data, expected_uds, business, 'NOMINAL_REQUIRED',
                                    early_business=early_business)
        errors.extend(nominal['errors'])
    else:
        mode = 'NO_APPLICATION_CAN'
        if expectation == 'NOMINAL_REQUIRED':
            errors.append('Application absent before any MSW erase')
        for did in ('F180', 'F181', 'F182', 'FD10'):
            reply = uds.get(did)
            error = uds.get(did + '_error')
            # F180 identifies the BRBL even when the MSW cannot start.
            if (did == 'F180' and isinstance(reply, str) and len(reply) == 38
                    and reply.startswith('62f180') and reply == expected_uds.get(did)
                    and error is None):
                continue
            # Native CanEvidence returns negative 22 responses or records the
            # precise no-complete-response timeout. Other failures are not silence.
            if (isinstance(reply, str) and len(reply) == 6 and reply.startswith('7f22')
                    and all(c in '0123456789abcdef' for c in reply) and error is None):
                continue
            if reply is None and isinstance(error, str) and error.startswith('No complete UDS response for ' + did):
                continue
            errors.append(did + ': missing or invalid silence evidence')
    return dict(status='FAIL' if errors else 'PASS', mode=mode, errors=errors,
                application_expectation=expectation, business_observed=business)


def msw_trial_pass(case):
    """Require binary boot evidence, authenticated recovery and full restoration."""
    boot = case.get('boot_after_cut', {})
    verdict = boot.get('msw_verdict', {})
    recovery = case.get('recovery', {})
    identity = recovery.get('boot_identity', {})
    return (case.get('status') == case.get('functional_status') == 'PASS'
            and case.get('recovery_status') == case.get('restoration') == 'PASS'
            and verdict.get('status') == boot.get('functional_status') == 'PASS'
            and verdict.get('errors') == [] and isinstance(boot.get('settled_can'), dict)
            and all(recovery.get(k) == 'PASS' for k in ('connect', 'security', 'reset_ack'))
            and identity.get('session') == 2 and bool(identity.get('serial'))
            and recovery.get('image_validation') == ('NOT_NEEDED' if verdict.get('application_expectation')
                                                       == 'NOMINAL_REQUIRED' else 'PASS')
            and case.get('after', {}).get('verdict', {}).get('status') == 'PASS'
            and all(case.get(k, {}).get('status') == 'PASS' for k in
                    ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst')))


def trial_summary(cases, kind, cuts):
    """Aggregate binary interruption verdicts; unexecuted cases remain progress."""
    if kind == 'DST':
        return dst_trial_summary(cases, cuts)
    if kind != 'MSW':
        raise ValueError('Unknown interruption image kind')
    selected = {cut: cases.get('MSW_' + cut) for cut in cuts}
    statuses = {cut: 'PASS' if msw_trial_pass(item) else 'FAIL'
                for cut, item in selected.items() if item is not None}
    missing = [cut for cut, item in selected.items() if item is None]
    recovered = sum(item.get('recovery_status') == item.get('restoration') == 'PASS'
                    for item in selected.values() if item is not None)
    status = ('FAIL' if 'FAIL' in statuses.values() else 'NOT_RUN' if not statuses
              else 'NOT_COMPLETED' if missing else 'PASS')
    return dict(status=status, recovered=recovered, total=len(cuts), trials=statuses,
                not_executed=missing, recovery_status='PASS' if recovered == len(cuts) else 'NOT_COMPLETED',
                physical_flash_busy='NOT_MEASURED',
                reason='MSW functional restart, authenticated BRBL recovery and full restoration')


def phase_status(steps, names):
    states = [steps.get(name, {}).get('status', 'NOT_RUN') for name in names]
    if 'FAIL' in states:
        return 'FAIL'
    if 'BLOCKED' in states:
        return 'BLOCKED'
    if all(x == 'PASS' for x in states):
        return 'PASS'
    if all(x == 'NOT_RUN' for x in states):
        return 'NOT_RUN'
    if all(x in ('PASS', 'REVIEW') for x in states):
        return 'REVIEW'
    return 'NOT_COMPLETED'


def update_points(report, cuts):
    """Update derived points on success and abort; preserve measured evidence."""
    points = report['points']
    for key, kind in (('2', 'DST'), ('3', 'MSW')):
        points[key] = trial_summary(report.get('cases', {}), kind, cuts)
    steps = report.get('steps', {})
    sync_status = steps.get('sync', {}).get('status')
    if sync_status in ('FAIL', 'BLOCKED') and points.get('4', {}).get('status') != 'FAIL':
        points['4'] = dict(points.get('4', {}), status=sync_status)
    pc = phase_status(steps, ('python', 'cunit'))
    hw = phase_status(steps, ('prepare_matrix', 'standard_matrix', 'archive_matrix', 'complementary'))
    states = (pc, hw)
    if 'FAIL' in states:
        status = 'FAIL'
    elif 'BLOCKED' in states:
        status = 'BLOCKED'
    elif states == ('PASS', 'PASS'):
        status = 'PASS'
    elif all(x in ('PASS', 'REVIEW') for x in states):
        status = 'REVIEW'
    else:
        status = 'NOT_COMPLETED'
    points['6'] = dict(status=status, pc=pc, hw=hw)
    states = {v['status'] for v in points.values()}
    report['qualification_status'] = next((x for x in ('FAIL', 'BLOCKED', 'REVIEW', 'NOT_COMPLETED', 'NOT_RUN') if x in states), 'PASS')
    if report.get('status') == 'ABORTED' and report['qualification_status'] == 'PASS':
        report['qualification_status'] = 'NOT_COMPLETED'


# Narrow migration from the reviewed predecessor. No generic bypass of
# criteria binding or unknown restoration is allowed.
REVIEWED_PREDECESSOR = {
    'QualificationFinal.py': 'b2577e4932b8965eb335d95e1744214ebb62f82e58a8f9884b7b16bc01c516b6',
    'QualificationProgress.py': 'c3011700716cc6465011633223160a9e6482135b6d16ed4cb6b622860a3828e2',
    'tests/test_qualification_progress.py': '1de47b12d656acebd2ec995ede9f3633180e6c1ce58ea3af6b19c97c4eb402d9',
}


def reviewed_dst_resume(previous, binding):
    """Retain four unaffected restored trials; repeat DST_90 with the revised historical criterion."""
    old = previous.get('binding', {})
    if any(old.get(k) != v for k, v in binding.items() if k != 'criteria_sha256'):
        raise ValueError('Reviewed resume reference differs')
    old_criteria = old.get('criteria_sha256', {})
    current = binding['criteria_sha256']
    if (set(old_criteria) != set(current)
            or any(old_criteria.get(k) != v for k, v in REVIEWED_PREDECESSOR.items())
            or any(old_criteria[k] != current[k] for k in current if k not in REVIEWED_PREDECESSOR)):
        raise ValueError('Not the reviewed predecessor criteria')
    keep = ('DST_fdr', 'DST_erase_request', 'DST_10', 'DST_50')
    cases = previous.get('cases', {})
    if (previous.get('classification') != 'BENCH_ONLY'
            or previous.get('status') != 'ABORTED'
            or set(cases) != set(keep) | {'DST_90'}
            or previous.get('error') != 'Post-cut functional CAN/UDS anomaly; nominal restoration confirmed'):
        raise ValueError('Not the reviewed DST_90 stop')
    for name, case in cases.items():
        if (case.get('restoration') != 'PASS' or case.get('recovery_status') != 'PASS'
                or case.get('after', {}).get('verdict', {}).get('status') != 'PASS'
                or any(case.get(k, {}).get('status') != 'PASS'
                       for k in ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst'))):
            raise ValueError('Unverified restoration: ' + name)
    failed = cases['DST_90']
    if (failed.get('functional_status') != 'FAIL'
            or failed.get('boot_after_cut', {}).get('business_observed') is not True
            or dst_boot_expectation('90', failed['injection']['cut'], (16384, 16384), 4096)
                != 'NOMINAL_OR_INHIBIT'):
        raise ValueError('Unexpected DST_90 evidence')
    if any(cases[n].get('functional_status') not in ('PASS', 'REVIEW') for n in keep):
        raise ValueError('An earlier trial is not recoverable')
    steps = previous.get('steps', {})
    if set(steps) != {'python', 'cunit'} or phase_status(steps, ('python', 'cunit')) != 'PASS':
        raise ValueError('Previous PC evidence incomplete')
    # CUnit executable/source is unchanged by the host-only correction.
    # Python must rerun; the prior failed trial remains in the source report.
    return {n: cases[n] for n in keep}, {'cunit': steps['cunit']}
