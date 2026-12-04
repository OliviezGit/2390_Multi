import unittest
from QualificationProgress import (boot_observation, trial_summary, update_points,
                                   dst_boot_expectation, reviewed_dst_resume, REVIEWED_PREDECESSOR,
                                   evaluate_dst_boot, dst_incomplete_owner, dst_trial_pass,
                                   evaluate_msw_boot, msw_boot_expectation, msw_trial_pass)

CUTS = ('fdr', 'erase_request', '10', '50', '90', 'before_validation')


def recovered():
    return dict(status='REVIEW', restoration='PASS', recovery_status='PASS', functional_status='REVIEW')


class QualificationProgressTest(unittest.TestCase):
    def test_partial_not_not_run(self):
        r = trial_summary({'DST_fdr': dst_pass_case()}, 'DST', CUTS)
        self.assertEqual((r['status'], r['recovered']), ('NOT_COMPLETED', 1))
        self.assertEqual(r['trials'], {'fdr': 'PASS'})

    def test_old_msw_recovery_alone_cannot_pass(self):
        r = trial_summary({'MSW_' + c: recovered() for c in CUTS}, 'MSW', CUTS)
        self.assertEqual((r['status'], r['recovery_status']), ('FAIL', 'PASS'))
        self.assertEqual(r['physical_flash_busy'], 'NOT_MEASURED')

    def test_failed_even_after_restoration(self):
        r = trial_summary({'DST_10': dict(recovered(), functional_status='FAIL')}, 'DST', CUTS)
        self.assertEqual(r['status'], 'FAIL')

    def test_unknown_restoration_fails(self):
        r = trial_summary({'MSW_50': dict(status='ABORTED', restoration='UNKNOWN')}, 'MSW', CUTS)
        self.assertEqual(r['status'], 'FAIL')

    def test_no_trials(self):
        self.assertEqual(trial_summary({}, 'MSW', CUTS)['status'], 'NOT_RUN')

    def test_old_evidence_not_upgraded(self):
        r = trial_summary({'DST_fdr': dict(status='REVIEW', restoration='PASS', functional_status='PASS')}, 'DST', CUTS)
        self.assertEqual(r['status'], 'FAIL')
        self.assertEqual(r['recovered'], 0)

    def test_fdr_requires_nominal(self):
        self.assertEqual(boot_observation('fdr', True, 0), 'REVIEW')
        self.assertEqual(boot_observation('fdr', True, 0, 'PASS'), 'PASS')
        self.assertEqual(boot_observation('fdr', True, 0, 'FAIL'), 'FAIL')

    def test_incomplete_business_fails(self):
        for cut in ('10', '50', '90'):
            self.assertEqual(boot_observation(cut, True, 0), 'FAIL')
            self.assertEqual(boot_observation(cut, False, 0), 'PASS')
            self.assertEqual(boot_observation(cut, False, 1), 'REVIEW')

    def test_unknown_stage_remains_review(self):
        for cut in ('erase_request', 'before_validation'):
            self.assertEqual(boot_observation(cut, True, 0), 'REVIEW')
            self.assertEqual(boot_observation(cut, False, 0), 'REVIEW')

    def test_phase_failure_preserved(self):
        report = dict(points={'1': {'status':'PASS'}, '4': {'status':'REVIEW'}, '5': {'status':'BLOCKED'}, '7': {'status':'REVIEW'}},
                      steps={'python': {'status':'PASS'}, 'cunit': {'status':'FAIL'}}, status='ABORTED')
        update_points(report, CUTS)
        self.assertEqual(report['points']['6']['status'], 'FAIL')
        self.assertEqual(report['qualification_status'], 'FAIL')

    def test_sync_failure_preserved(self):
        report = dict(points={'1': {'status':'PASS'}, '4': {'status':'REVIEW'}, '5': {'status':'BLOCKED'}, '7': {'status':'REVIEW'}},
                      steps={'sync': {'status':'FAIL'}}, status='ABORTED')
        update_points(report, CUTS)
        self.assertEqual(report['points']['4']['status'], 'FAIL')
        self.assertEqual(report['qualification_status'], 'FAIL')

    def test_pc_only_not_complete(self):
        report = dict(points={'1': {'status':'PASS'}, '4': {'status':'REVIEW'}, '5': {'status':'BLOCKED'}, '7': {'status':'REVIEW'}},
                      steps={k: {'status':'PASS'} for k in ('python', 'cunit')})
        update_points(report, CUTS)
        self.assertEqual(report['points']['6'], dict(status='NOT_COMPLETED', pc='PASS', hw='NOT_RUN'))
        self.assertEqual(report['qualification_status'], 'BLOCKED')

    def test_dst_useful_geometry(self):
        for count, expected in ((4064, 'INHIBIT'), (16384, 'INHIBIT'),
                                (20479, 'INHIBIT'), (20480, 'NOMINAL_OR_INHIBIT'),
                                (32640, 'NOMINAL_OR_INHIBIT'), (32768, 'NOMINAL_OR_INHIBIT')):
            record = dict(transferred=count, target_progress=dict(
                transfer_acknowledged_bytes=count, erase_acknowledged=2))
            self.assertEqual(dst_boot_expectation('90', record, (16384, 16384), 4096), expected)

    def test_dst_invalid_progress_stays_unknown(self):
        record = dict(transferred=32640, target_progress=dict(
            transfer_acknowledged_bytes=32640, erase_acknowledged=1))
        self.assertEqual(dst_boot_expectation('90', record, (16384, 16384), 4096), 'UNKNOWN')
        record['target_progress']['erase_acknowledged'] = 2
        record['transferred'] = 32768
        self.assertEqual(dst_boot_expectation('90', record, (16384, 16384), 4096), 'UNKNOWN')

    def test_dst_padding_requires_positive_nominal_evidence(self):
        e = 'NOMINAL_OR_INHIBIT'
        self.assertEqual(boot_observation('90', True, 0, expectation=e), 'REVIEW')
        self.assertEqual(boot_observation('90', True, 0, 'PASS', e), 'PASS')
        self.assertEqual(boot_observation('90', True, 0, 'FAIL', e), 'FAIL')
        self.assertEqual(boot_observation('90', False, 0, expectation=e), 'REVIEW')
        self.assertEqual(boot_observation('90', True, 1, 'PASS', e), 'REVIEW')
        self.assertEqual(boot_observation('90', True, 0, expectation='INHIBIT'), 'FAIL')

    def reviewed_fixture(self):
        old = dict(REVIEWED_PREDECESSOR, UdsInterruption='unchanged')
        new = {k: ('new' if k in REVIEWED_PREDECESSOR else v) for k,v in old.items()}
        binding = dict(reference={'dst_sha256':'ref'}, criteria_sha256=new)
        previous = dict(classification='BENCH_ONLY', status='ABORTED',
            error='Post-cut functional CAN/UDS anomaly; nominal restoration confirmed',
            binding=dict(binding, criteria_sha256=old),
            steps={'python':{'status':'PASS'}, 'cunit':{'status':'PASS'}}, cases={})
        for name in ('DST_fdr', 'DST_erase_request', 'DST_10', 'DST_50', 'DST_90'):
            case = recovered()
            case['after'] = {'verdict': {'status':'PASS'}}
            for k in ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst'):
                case[k] = {'status':'PASS'}
            previous['cases'][name] = case
        failed = previous['cases']['DST_90']
        failed.update(status='FAIL', functional_status='FAIL',
            boot_after_cut={'business_observed': True},
            injection={'cut': dict(transferred=32640, target_progress=dict(
                transfer_acknowledged_bytes=32640, erase_acknowledged=2))})
        return previous, binding

    def test_reviewed_resume_retries_failed_case_and_python(self):
        previous, binding = self.reviewed_fixture()
        cases, steps = reviewed_dst_resume(previous, binding)
        self.assertEqual(set(cases), {'DST_fdr','DST_erase_request','DST_10','DST_50'})
        self.assertEqual(set(steps), {'cunit'})
        self.assertEqual(previous['cases']['DST_90']['status'], 'FAIL')

    def test_reviewed_resume_rejects_unrestored_trial(self):
        previous, binding = self.reviewed_fixture()
        previous['cases']['DST_90']['restoration'] = 'UNKNOWN'
        with self.assertRaises(ValueError):
            reviewed_dst_resume(previous, binding)

    def test_reviewed_resume_rejects_unrelated_criteria_change(self):
        previous, binding = self.reviewed_fixture()
        binding['criteria_sha256']['UdsInterruption'] = 'changed'
        with self.assertRaises(ValueError):
            reviewed_dst_resume(previous, binding)

    def test_reviewed_resume_rejects_reference_change(self):
        previous, binding = self.reviewed_fixture()
        binding['reference'] = {'dst_sha256':'different'}
        with self.assertRaises(ValueError):
            reviewed_dst_resume(previous, binding)


# Synthetic evidence uses the native BMS_MultiC diagnostic wire contract.
# No CAN adapter, debugger, file programming or relay is accessed by these tests.
REFERENCE_UDS = {
    'F180': '62f180' + '00' * 16,
    'F181': '62f181' + '11' * 16,
    'F182': '62f182' + '22' * 16,
}
EMPTY_TRAP = '62fd10' + bytes([0, 1] + [0] * 18).hex()


def dst_sample(dtcs=(), *, nominal=False, core=None):
    """Return a synthetic complete settled UDS and DM1 observation."""
    uds = dict(REFERENCE_UDS, FD10=EMPTY_TRAP)
    if not nominal:
        uds['F182'] = '7f2222'
    if core is not None:
        uds['FD10'] = '62fd10' + bytes([1 << core, 2, 4, 0, core, 4, 6, 27] + [0] * 12).hex()
    return dict(uds=uds, dm1=[list(dtcs), list(dtcs)], frames=[])


def dst_pass_case():
    """Return a restored trial with the new complete binary evidence."""
    sample = dst_sample(nominal=True)
    verdict = evaluate_dst_boot(sample, REFERENCE_UDS, True, 'NOMINAL_REQUIRED')
    case = dict(status='PASS', functional_status='PASS', recovery_status='PASS', restoration='PASS',
                boot_after_cut=dict(dst_verdict=verdict, settled_can=sample, functional_status='PASS'),
                after={'verdict': {'status': 'PASS'}})
    for key in ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst'):
        case[key] = {'status': 'PASS'}
    return case


class DstRestartTest(unittest.TestCase):
    """Exercise the approved binary DST functional contract and its evidence gates."""

    def verdict(self, data, business=False, expectation='UNKNOWN', **kwargs):
        """Evaluate one synthetic observation with the same reference as the runner."""
        result = evaluate_dst_boot(data, REFERENCE_UDS, business, expectation, **kwargs)
        self.assertIn(result['status'], ('PASS', 'FAIL'))
        return result['status']

    def test_nominal_for_every_permitted_flash_state(self):
        """No erase, uncertain erase, and complete useful windows can be nominal."""
        for expectation in ('NOMINAL_REQUIRED', 'UNKNOWN', 'NOMINAL_OR_INHIBIT'):
            with self.subTest(expectation=expectation):
                self.assertEqual(self.verdict(dst_sample(nominal=True), True, expectation), 'PASS')

    def test_invalid_app01_app02_sync_and_pair(self):
        """A matching Dataset DTC and denied F182 permit the degraded branch."""
        for spn in (9000, 9001, 9002, 9003, 9004, 9005, 9008, 9009, 9010, 9011, 9012,
                    9013, 9016, 9017, 9018):
            with self.subTest(spn=spn):
                self.assertEqual(self.verdict(dst_sample([(spn, 31)])), 'PASS')
        self.assertEqual(self.verdict(dst_sample([(9003, 31), (9017, 31)])), 'PASS')

    def test_native_ecc_cause_and_consequence(self):
        """A retained DIE must match the locked owner and its specific read DTC."""
        for core in (0, 1):
            with self.subTest(core=core):
                self.assertEqual(self.verdict(dst_sample([(9088 + core, 31), (9001 + core*8, 31)],
                    core=core), incomplete_owner=core, expectation='INHIBIT'), 'PASS')
                self.assertEqual(self.verdict(dst_sample([(9088 + core, 31)], core=core)), 'FAIL')
                self.assertEqual(self.verdict(dst_sample([(9001 + core*8, 31)], core=core)), 'FAIL')
                self.assertEqual(self.verdict(dst_sample([(9088 + core, 31), (9001 + core*8, 31)])), 'FAIL')

    def test_invalid_without_dtc_or_wrong_dtc(self):
        """An unrelated, reserved, wrong-FMI or inconsistent DTC cannot pass."""
        for dtcs in ([], [(54, 31)], [(9006, 31)], [(9014, 31)], [(9002, 1)],
                     [(9000, 31), (9002, 31)], [(9016, 31), (9018, 31)]):
            with self.subTest(dtcs=dtcs):
                self.assertEqual(self.verdict(dst_sample(dtcs)), 'FAIL')
        sample = dst_sample([(9002, 31)])
        sample['dm1'][1] = [(9004, 31)]
        self.assertEqual(self.verdict(sample), 'FAIL')

    def test_business_gate(self):
        """Invalid Dataset must inhibit business CAN, including early traffic."""
        self.assertEqual(self.verdict(dst_sample([(9002, 31)]), True), 'FAIL')
        self.assertEqual(self.verdict(dst_sample([(9002, 31)]), early_business=True), 'FAIL')
        self.assertEqual(self.verdict(dst_sample(nominal=True), False), 'FAIL')
        self.assertEqual(self.verdict(dst_sample([(9002, 31)], nominal=True), True), 'FAIL')

    def test_no_application_diagnostics_or_wrong_identity(self):
        """No communication, a timeout or changed MSW identity is a failure."""
        self.assertEqual(self.verdict({}), 'FAIL')
        for did in ('F180', 'F181', 'F182'):
            with self.subTest(did=did):
                sample = dst_sample([(9002, 31)])
                sample['uds'].pop(did)
                self.assertEqual(self.verdict(sample), 'FAIL')
                sample['uds'][did] = '7f2231'
                self.assertEqual(self.verdict(sample), 'FAIL')
        sample = dst_sample([(9002, 31)])
        sample['dm1'] = []
        self.assertEqual(self.verdict(sample), 'FAIL')

    def test_can_error_is_not_a_pass(self):
        """Do not discard CAN errors while switching capture windows."""
        sample = dst_sample([(9002, 31)])
        self.assertEqual(self.verdict(sample, early_can_errors=1), 'FAIL')
        sample['frames'] = [{'error': True}]
        self.assertEqual(self.verdict(sample), 'FAIL')

    def test_incomplete_useful_owner(self):
        """Use useful bytes rather than the percentage of padded FLASH."""
        for count, owner in ((0, 0), (4064, 0), (4095, 0), (4096, 1), (16384, 1),
                             (20479, 1), (20480, None), (32640, None), (32768, None)):
            with self.subTest(count=count):
                progress = dict(transferred=count, target_progress=dict(
                    transfer_acknowledged_bytes=count, erase_acknowledged=2))
                self.assertEqual(dst_incomplete_owner(progress, (16384, 16384), 4096), owner)
        self.assertEqual(dst_incomplete_owner({}, (16384, 16384), 4096), None)
        self.assertEqual(self.verdict(dst_sample(nominal=True), True, 'INHIBIT'), 'FAIL')
        self.assertEqual(self.verdict(dst_sample([(9010, 31)]), expectation='INHIBIT', incomplete_owner=0), 'FAIL')
        self.assertEqual(self.verdict(dst_sample([(9002, 31)]), expectation='INHIBIT', incomplete_owner=0), 'PASS')
        self.assertEqual(self.verdict(dst_sample([(9010, 31)]), expectation='INHIBIT', incomplete_owner=1), 'PASS')

    def test_fdr_cut_must_preserve_nominal(self):
        """Before any DST erase, a degraded boot is not an allowed outcome."""
        self.assertEqual(self.verdict(dst_sample([(9002, 31)]), expectation='NOMINAL_REQUIRED'), 'FAIL')

    def test_recovery_and_readback_are_mandatory(self):
        """Every successful trial includes the existing complete restoration checks."""
        case = dst_pass_case()
        self.assertTrue(dst_trial_pass(case))
        for key in ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst', 'after', 'boot_after_cut'):
            with self.subTest(key=key):
                changed = dict(case)
                changed.pop(key)
                self.assertFalse(dst_trial_pass(changed))
        for key in ('functional_status', 'status', 'restoration', 'recovery_status'):
            with self.subTest(key=key):
                self.assertFalse(dst_trial_pass(dict(case, **{key: 'FAIL'})))

    def test_all_six_binary_results(self):
        """Physical FLASH BUSY metadata cannot downgrade a passed functional trial."""
        cases = {'DST_' + cut: dst_pass_case() for cut in CUTS}
        point = trial_summary(cases, 'DST', CUTS)
        self.assertEqual(point['status'], 'PASS')
        self.assertEqual(point['recovered'], 6)
        self.assertEqual(set(point['trials'].values()), {'PASS'})
        self.assertEqual(point['physical_flash_busy'], 'NOT_MEASURED')
        cases['DST_erase_request']['boot_after_cut']['dst_verdict'] = {'status': 'FAIL'}
        point = trial_summary(cases, 'DST', CUTS)
        self.assertEqual(point['status'], 'FAIL')
        self.assertEqual(point['trials']['erase_request'], 'FAIL')
        self.assertEqual(point['recovered'], 6)

    def test_old_evidence_cannot_pass_new_contract(self):
        """A historic functional PASS without captured diagnostics is insufficient."""
        point = trial_summary({'DST_fdr': dict(recovered(), status='PASS', functional_status='PASS')}, 'DST', CUTS)
        self.assertEqual(point['status'], 'FAIL')
        self.assertEqual(point['trials'], {'fdr': 'FAIL'})
        self.assertEqual(point['not_executed'], list(CUTS[1:]))


class DstInterruptionIntegrationTest(unittest.TestCase):
    """Exercise the actual interruption runner with all bench I/O substituted."""

    def run_trial(self, cut, sample, *, diagnostic_error=None, recovery_mismatch=False,
                  kind='DST', recovery_proof=True):
        """Return the native report, caught failure and mock programming objects."""
        from pathlib import Path
        from types import SimpleNamespace
        from unittest.mock import Mock, patch
        import QualificationFinal as qualification

        # All hardware and file inputs are replaced at the runner boundary.
        args = SimpleNamespace(relay_id='TEST', fdr=None, can_channel=3,
            can_global_index=2, can_shared=False, vector_dll_dir=None,
            dm1_seconds=3.0, kind=[kind], cut=[cut])
        ref = dict(dst='DST.hex', dst_sha256='digest', expected_uds=REFERENCE_UDS,
                   references={'MSW.BMS_MultiC.hex': 'digest'})
        source = dict(profile='profile.json', boot_identity={'serial': 'TEST'})
        report = dict(cases={}, binding={'fdr_sha256': 'digest'})
        save = Mock()
        power = Mock(initial={'K30': True, 'K15': True})
        nominal = dst_sample(nominal=True)
        pass_read = {'status': 'PASS'}
        bus = Mock(frames=[], dm1=[], error_count=0)

        def start_window():
            """Clear the synthetic bus exactly like a native capture window."""
            bus.frames = []
            bus.dm1 = []
            bus.error_count = 0

        def pump(seconds):
            """Emit startup DM1 only in the post-cut observation window."""
            if seconds in (5.0, qualification.runner.RESTART_DM1_TIMEOUT):
                bus.dm1 = [set(map(tuple, x)) for x in sample.get('dm1', [])]

        bus.start_window.side_effect = start_window
        bus.pump.side_effect = pump
        inject = Mock()
        inject.compare_segments.return_value = pass_read
        recover = Mock()
        recover.compare_segments.side_effect = [
            {'status': 'FAIL'} if recovery_mismatch else pass_read, pass_read]
        counts = ({'10': 4064, '50': 16384, '90': 32640, 'before_validation': 32768}
                  if kind == 'DST' else {'10': 4, '50': 16, '90': 29, 'before_validation': 32})

        def programmer(*values):
            """Supply the intentional cut and the subsequent native recovery doubles."""
            record = values[5]
            if len(values) == 11:
                def stop_at_cut():
                    """Record the acknowledged transfer prefix and signal the confirmed cut."""
                    record['cut'] = dict(status='RELAY_OFF_CONFIRMED', transferred=counts.get(cut, 0),
                        target_progress=dict(transfer_acknowledged_bytes=counts.get(cut, 0),
                                             erase_acknowledged=2 if cut in counts else 0))
                    if kind == 'MSW':
                        record['cut'] = msw_cut_record(cut)
                    raise qualification.IntentionalCut(cut)
                inject.program.side_effect = stop_at_cut
                return inject
            def authenticate():
                """Record native recovery proof; omit it in a regression test."""
                if recovery_proof:
                    record.update(connect='PASS', security='PASS',
                                  boot_identity={'session': 2, 'serial': 'TEST'})
            def program():
                """Model the native reprogramming and validation acknowledgements."""
                authenticate()
                record['image_validation'] = 'PASS'
            def reset():
                """Record the bootloader reset acknowledgement."""
                record['reset_ack'] = 'PASS'
            recover.identify_and_unlock.side_effect = authenticate
            recover.program.side_effect = program
            recover.reset.side_effect = reset
            return recover

        # Use the real interruption acquisition/evaluation path and mock only the native
        # nominal checks and data acquisition, with no possible relay access.
        data = dict(sample)
        if data.get('uds', {}).get('F182') == REFERENCE_UDS['F182']:
            data['frames'] = [dict(direction='RX', id='18FF001A', extended=True,
                                   error=False, remote=False)]
        captured = Mock(side_effect=[nominal, diagnostic_error or data, nominal])
        with patch.multiple(qualification,
                select_key_json=Mock(return_value=Path('profile.json')),
                load_boot_profile=Mock(return_value={'tx': 1, 'rx': 2}),
                select_fdr=Mock(return_value=Path('FDR.hex')),
                complete_image=Mock(side_effect=[((0, bytes(16384)),),
                    ((0x801FC000, bytes(16384)), (0x804FC000, bytes(16384)))]),
                msw_plan=Mock(return_value=(((0, bytes(32)),), ((0, 16384),))),
                open_can=Mock(side_effect=[bus, Mock(), Mock()]),
                BenchPower=Mock(return_value=power), require_outputs=Mock(),
                InterruptProgrammer=Mock(side_effect=programmer)):
            with patch.multiple(qualification.runner,
                    sha=Mock(return_value='digest'), wait_dm1=Mock(return_value=True),
                    capture_did_window=captured,
                    nominal_ecc_sample=Mock(return_value={'status': 'PASS', 'errors': []})):
                failure = None
                try:
                    qualification.run_interruptions(args, ref, source, save, report)
                except RuntimeError as exc:
                    failure = str(exc)
        return report['cases'][kind + '_' + cut], failure, recover, captured

    def test_six_cut_paths_and_both_erase_outcomes(self):
        """Exercise every DST cut through capture, restoration and binary verdict."""
        cases = [('fdr', dst_sample(nominal=True)), ('erase_request', dst_sample(nominal=True)),
                 ('erase_request', dst_sample([(9002, 31)])),
                 ('10', dst_sample([(9001, 31), (9088, 31)], core=0)),
                 ('50', dst_sample([(9010, 31)])),
                 ('90', dst_sample(nominal=True)), ('before_validation', dst_sample(nominal=True))]
        for cut, sample in cases:
            with self.subTest(cut=cut, response=sample['uds']['F182']):
                record, failure, recovery, capture = self.run_trial(cut, sample)
                self.assertIsNone(failure)
                self.assertTrue(dst_trial_pass(record))
                self.assertEqual(record['status'], 'PASS')
                self.assertEqual(recovery.program.called, cut != 'fdr')
                recovery.reset.assert_called_once()
                self.assertEqual(capture.call_count, 3)

    def test_bad_diagnostic_restored_before_stop(self):
        """An invalid diagnostic verdict must stop only after nominal restoration."""
        record, failure, recovery, capture = self.run_trial('erase_request', dict(uds={}, dm1=[], frames=[]))
        self.assertIn('nominal restoration confirmed', failure)
        self.assertEqual((record['status'], record['functional_status'], record['restoration']),
                         ('FAIL', 'FAIL', 'PASS'))
        recovery.program.assert_called_once()
        recovery.reset.assert_called_once()
        self.assertEqual(capture.call_count, 3)

    def test_capture_exception_restored_before_stop(self):
        """A CAN acquisition error is recorded, then the authorized recovery runs."""
        record, failure, recovery, _ = self.run_trial('10', dst_sample([(9002, 31)]),
                                                        diagnostic_error=TimeoutError('synthetic timeout'))
        self.assertIn('nominal restoration confirmed', failure)
        self.assertEqual(record['status'], 'FAIL')
        self.assertEqual(record['restoration'], 'PASS')
        self.assertIn('TimeoutError: synthetic timeout', record['boot_after_cut']['dst_verdict']['errors'])
        recovery.program.assert_called_once()
        recovery.reset.assert_called_once()

    def test_readback_failure_cannot_pass_or_reset(self):
        """No successful trial or reset may follow a failed restoration readback."""
        record, failure, recovery, capture = self.run_trial('90', dst_sample(nominal=True),
                                                            recovery_mismatch=True)
        self.assertIn('Post-recovery FLASH mismatch', failure)
        self.assertEqual(record['status'], 'FAIL')
        self.assertEqual(record['restoration'], 'UNKNOWN')
        self.assertFalse(dst_trial_pass(record))
        recovery.reset.assert_not_called()
        self.assertEqual(capture.call_count, 2)


    def test_msw_six_cut_paths_and_both_uncertain_outcomes(self):
        """Every MSW cut must restore and produce a binary verdict."""
        nominal = dst_sample(nominal=True)
        silent = msw_silent_sample()
        cases = [('fdr', nominal), ('erase_request', nominal), ('erase_request', silent),
                 ('10', silent), ('50', silent), ('90', silent),
                 ('before_validation', nominal), ('before_validation', silent)]
        for cut, sample in cases:
            with self.subTest(cut=cut, active=bool(sample['dm1'])):
                record, failure, recovery, capture = self.run_trial(cut, sample, kind='MSW')
                self.assertIsNone(failure)
                self.assertTrue(msw_trial_pass(record))
                self.assertEqual(record['status'], 'PASS')
                self.assertEqual(recovery.program.called, cut != 'fdr')
                recovery.reset.assert_called_once()
                self.assertEqual(capture.call_count, 3)

    def test_msw_active_incomplete_restored_before_stop(self):
        """An incomplete MSW may not release the application gate."""
        record, failure, recovery, _ = self.run_trial('10', dst_sample(nominal=True), kind='MSW')
        self.assertIn('nominal restoration confirmed', failure)
        self.assertEqual((record['status'], record['restoration']), ('FAIL', 'PASS'))
        recovery.reset.assert_called_once()

    def test_msw_capture_error_still_recovers(self):
        """Transport failures must not be interpreted as expected silence."""
        record, failure, recovery, _ = self.run_trial('50', msw_silent_sample(), kind='MSW',
                                                        diagnostic_error=RuntimeError('CAN closed'))
        self.assertIn('nominal restoration confirmed', failure)
        self.assertEqual((record['status'], record['restoration']), ('FAIL', 'PASS'))
        recovery.reset.assert_called_once()

    def test_msw_missing_authenticated_recovery_fails(self):
        """Readbacks alone cannot replace the native boot identity and access proof."""
        record, failure, _, _ = self.run_trial('90', msw_silent_sample(), kind='MSW', recovery_proof=False)
        self.assertIsNotNone(failure)
        self.assertFalse(msw_trial_pass(record))
        self.assertEqual(record['status'], 'FAIL')

    def test_msw_bad_readback_cannot_reset_or_pass(self):
        """Preserve the existing stop on uncertain restoration."""
        record, failure, recovery, _ = self.run_trial('90', msw_silent_sample(), kind='MSW', recovery_mismatch=True)
        self.assertIn('Post-recovery FLASH mismatch', failure)
        self.assertEqual((record['status'], record['restoration']), ('FAIL', 'UNKNOWN'))
        recovery.reset.assert_not_called()


def msw_cut_record(cut):
    """Model an acknowledged native cut for a 32-byte synthetic MSW."""
    count = {'10': 4, '50': 16, '90': 29, 'before_validation': 32}.get(cut, 0)
    erase = (0, 0, 0) if cut == 'fdr' else (1, 1, 0) if cut == 'erase_request' else (1, 1, 1)
    return dict(status='RELAY_OFF_CONFIRMED', stage=cut, transferred=count, total=32,
                target_progress=dict(zip(('erase_attempted', 'erase_submitted', 'erase_acknowledged'), erase),
                    transfer_acknowledged_bytes=count, validation_attempted=False, validation_acknowledged=False))


def msw_silent_sample():
    """Represent four completed native UDS read timeouts and no application CAN."""
    return dict(uds={did + '_error': 'No complete UDS response for ' + did
                     for did in ('F180', 'F181', 'F182', 'FD10')}, dm1=[], frames=[])


class MswRestartTest(unittest.TestCase):
    """Check MSW cut progress and binary functional verdicts without hardware."""

    def evaluate(self, sample, expectation, *, early_business=False, business=False, early_dm1=(), early_errors=0):
        """Use exactly the observed inputs accepted by the native evaluator."""
        return evaluate_msw_boot(dict(dm1=list(early_dm1), error_count=early_errors), sample,
                                 REFERENCE_UDS, expectation, early_business, business)['status']

    def test_all_progress_points(self):
        """The cut must match its acknowledged native programming phase."""
        for cut, expected in zip(CUTS, ('NOMINAL_REQUIRED', 'NOMINAL_OR_INHIBIT', 'INHIBIT', 'INHIBIT',
                                        'INHIBIT', 'NOMINAL_OR_INHIBIT')):
            self.assertEqual(msw_boot_expectation(cut, msw_cut_record(cut), 32, 1), expected)
        for key in ('erase_acknowledged', 'validation_attempted', 'transfer_acknowledged_bytes'):
            record = msw_cut_record('50')
            record['target_progress'].pop(key)
            self.assertEqual(msw_boot_expectation('50', record, 32, 1), 'INVALID')

    def test_fdr_and_uncertain_cut_results(self):
        """FDR must remain nominal; both proven branches are valid for uncertain cuts."""
        nominal, silent = dst_sample(nominal=True), msw_silent_sample()
        self.assertEqual(self.evaluate(nominal, 'NOMINAL_REQUIRED', business=True), 'PASS')
        self.assertEqual(self.evaluate(silent, 'NOMINAL_REQUIRED'), 'FAIL')
        self.assertEqual(self.evaluate(nominal, 'NOMINAL_OR_INHIBIT', business=True), 'PASS')
        self.assertEqual(self.evaluate(silent, 'NOMINAL_OR_INHIBIT'), 'PASS')
        self.assertEqual(self.evaluate(silent, 'INVALID'), 'FAIL')
        # Observed native MSW erase-request restart: BRBL F180 is still
        # readable, but the application-specific DIDs are unsupported.
        boot = dict(uds=dict(F180=REFERENCE_UDS['F180'], F181='7f2231',
                             F182='7f2231', FD10='7f2231'), dm1=[], frames=[])
        self.assertEqual(self.evaluate(boot, 'NOMINAL_OR_INHIBIT'), 'PASS')
        self.assertEqual(self.evaluate(boot, 'INHIBIT'), 'PASS')
        self.assertEqual(self.evaluate(boot, 'NOMINAL_REQUIRED'), 'FAIL')
        self.assertEqual(self.evaluate(boot, 'INHIBIT', early_business=True), 'FAIL')
        boot['uds']['F180'] = '62f180' + 'ff' * 16
        self.assertEqual(self.evaluate(boot, 'INHIBIT'), 'FAIL')

    def test_incomplete_and_inconsistent_application(self):
        """Partial software and any transient application activity cannot pass."""
        self.assertEqual(self.evaluate(msw_silent_sample(), 'INHIBIT'), 'PASS')
        self.assertEqual(self.evaluate(dst_sample(nominal=True), 'INHIBIT', business=True), 'FAIL')
        self.assertEqual(self.evaluate(msw_silent_sample(), 'INHIBIT', early_business=True), 'FAIL')
        self.assertEqual(self.evaluate(msw_silent_sample(), 'INHIBIT', early_dm1=[[]]), 'FAIL')
        self.assertEqual(self.evaluate(dst_sample([(9002, 31)]), 'NOMINAL_OR_INHIBIT'), 'FAIL')

    def test_silence_requires_successful_acquisition(self):
        """Silence is not a missing or malformed response record."""
        self.assertEqual(self.evaluate({}, 'INHIBIT'), 'FAIL')
        self.assertEqual(self.evaluate(msw_silent_sample(), 'INHIBIT', early_errors=1), 'FAIL')
        sample = msw_silent_sample()
        sample['uds']['F181_error'] = 'Invalid ISO-TP sequence'
        self.assertEqual(self.evaluate(sample, 'INHIBIT'), 'FAIL')
        sample = dict(uds={did: '7f2231' for did in ('F180', 'F181', 'F182', 'FD10')}, dm1=[], frames=[])
        self.assertEqual(self.evaluate(sample, 'INHIBIT'), 'PASS')

    def test_binary_msw_summary(self):
        """All six completed, authenticated and restored trials aggregate to PASS."""
        cases = {}
        for cut in CUTS:
            case = dst_pass_case()
            expectation = msw_boot_expectation(cut, msw_cut_record(cut), 32, 1)
            sample = msw_silent_sample() if expectation == 'INHIBIT' else dst_sample(nominal=True)
            business = expectation != 'INHIBIT'
            case['boot_after_cut'] = dict(functional_status='PASS', settled_can=sample,
                msw_verdict=evaluate_msw_boot(dict(dm1=[], error_count=0), sample, REFERENCE_UDS,
                                             expectation, False, business))
            case['recovery'] = dict(connect='PASS', security='PASS', reset_ack='PASS',
                boot_identity={'session': 2, 'serial': 'TEST'}, image_validation='NOT_NEEDED' if cut == 'fdr' else 'PASS')
            cases['MSW_' + cut] = case
        result = trial_summary(cases, 'MSW', CUTS)
        self.assertEqual(result['status'], 'PASS')
        self.assertEqual(set(result['trials'].values()), {'PASS'})
        self.assertEqual(result['physical_flash_busy'], 'NOT_MEASURED')
        cases['MSW_90']['recovery'].pop('security')
        self.assertEqual(trial_summary(cases, 'MSW', CUTS)['trials']['90'], 'FAIL')


if __name__ == '__main__':
    unittest.main()
