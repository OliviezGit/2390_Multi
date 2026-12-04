"""Offline tests; deliberately separate from in-progress qualification discovery."""
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock, patch

spec = importlib.util.spec_from_file_location('closure', Path(__file__).parents[1] / 'FinishQualification.py')
c = importlib.util.module_from_spec(spec)
spec.loader.exec_module(c)


def sample():
    return dict(steps={n: {'status': 'PASS'} for n in ('python', 'cunit', 'prepare_matrix', 'standard_matrix', 'archive_matrix')},
                trials={n: dict(status='REVIEW', functional='PASS', verified=True) for n in c.TRIALS},
                matrix={'nominal_excel': 'PASS'}, complementary={n: {'status': 'PASS'} for n in c.STANDARD},
                sync={'sync_loss_after_ack': {'status': 'REVIEW', 'functional': 'PASS'}},
                nvm={'uds_nvm_persistence': {'status': 'PASS'}}, ecc={'status': 'DOCUMENTED_HASH_VERIFIED'}, qualification_execution='COMPLETED', errors=[])


class ClosureTests(unittest.TestCase):
    def test_complete_is_not_safety_pass(self):
        self.assertEqual(c.verdict(sample()), 'COMPLETE_WITH_RESERVATIONS')

    def test_missing_ecc_evidence_is_review(self):
        s = sample(); s.pop('ecc')
        self.assertEqual(c.verdict(s), 'REVIEW')

    def test_sync_unproven_is_review(self):
        s = sample(); s['sync']['sync_loss_after_ack']['functional'] = 'BLOCKED'
        self.assertEqual(c.verdict(s), 'REVIEW')

    def test_missing_trial(self):
        s = sample(); s['trials'].pop('DST_90')
        self.assertEqual(c.verdict(s), 'INCOMPLETE')

    def test_missing_nvm(self):
        s = sample(); s.pop('nvm')
        self.assertEqual(c.verdict(s), 'INCOMPLETE')

    def test_nvm_blocked(self):
        s = sample(); s['nvm']['uds_nvm_persistence']['status'] = 'BLOCKED'
        self.assertEqual(c.verdict(s), 'REVIEW')

    def test_sync_functional_failure(self):
        s = sample(); s['sync']['sync_loss_after_ack']['functional'] = 'FAIL'
        self.assertEqual(c.verdict(s), 'FAIL')

    def test_complementary_blocked(self):
        s = sample(); s['complementary']['fast_kl15_restart']['status'] = 'BLOCKED'
        self.assertEqual(c.verdict(s), 'REVIEW')

    def test_aborted_cannot_close(self):
        s = sample(); s['qualification_execution'] = 'ABORTED'
        self.assertEqual(c.verdict(s), 'INCOMPLETE')

    def test_error_cannot_close(self):
        s = sample(); s['errors'].append('missing archive')
        self.assertEqual(c.verdict(s), 'INCOMPLETE')

    def test_restoration_proof_required(self):
        r = dict(status='REVIEW', recovery_status='PASS', restoration='PASS', functional_status='PASS',
                 after={'verdict': {'status': 'PASS'}})
        r.update({n: {'status': 'PASS'} for n in ('baseline_msw', 'baseline_dst', 'after_msw', 'after_dst')})
        self.assertTrue(c.trial_ok(r))
        r['after_dst']['status'] = 'FAIL'
        self.assertFalse(c.trial_ok(r))

    def test_changed_evidence(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'data'; p.write_bytes(b'old')
            digest = c.sha(p); p.write_bytes(b'new')
            with self.assertRaises(ValueError):
                c.verified({'evidence': {}}, 'log', p, digest)

    def test_wrong_native_reference_or_scope(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'native.json'
            data = dict(classification='BENCH_ONLY', scope='selected', references={'x': 'y'},
                        status='COMPLETED', restoration='PASS', selected=['uds_nvm_persistence'],
                        results={'uds_nvm_persistence': {'status': 'PASS'}, 'restoration': {'status': 'PASS'}})
            p.write_text(json.dumps(data))
            self.assertEqual(c.native_hw(p, {'x': 'y'}, {'uds_nvm_persistence'})['uds_nvm_persistence']['status'], 'PASS')
            with self.assertRaises(ValueError):
                c.native_hw(p, {'x': 'z'}, {'uds_nvm_persistence'})
            with self.assertRaises(ValueError):
                c.native_hw(p, {'x': 'y'}, {'sync_loss_after_ack'})
            data['restoration'] = 'UNKNOWN'; p.write_text(json.dumps(data))
            with self.assertRaises(ValueError):
                c.native_hw(p, {'x': 'y'}, {'uds_nvm_persistence'})

    def test_missing_or_unrestored_trial_blocks_hardware(self):
        s = sample(); s['trials']['DST_90']['verified'] = False
        q = dict(status='COMPLETED', cases={n: {} for n in c.TRIALS})
        with self.assertRaises(ValueError):
            c.ready_for_hw(q, s)

    def preflight_fixture(self):
        args = Mock(relay_id='HURTM')
        native = Mock(TRACE32_PORT=20000, RUNTIME_SETTLE=5.0)
        native.BenchPower.return_value.initial = {'K30': True, 'K15': True}
        native.p.read_hex.return_value = ({0x80060000: 0xA5}, None)
        native.target_state.return_value = {'power': True, 'STATE.TARGET()': 'running'}
        native.verify_hot_attach.return_value = {'cores': {'App01': {}, 'App02': {}}}
        connect = Mock()
        return args, native, connect

    def test_trace32_native_init_and_readback(self):
        args, native, connect = self.preflight_fixture()
        summary = {}
        with patch.object(c.time, 'sleep'):
            c.trace32_preflight(args, summary, native, connect)
        dbg = connect.return_value
        native.initialize_target.assert_called_once_with(dbg, c.ROOT / 'C0_C/_debug/cen_hw/TTC2038')
        native.verify_hot_attach.assert_called_once_with(dbg)
        native.confirm_msw.assert_called_once_with(dbg, {0x80060000: 0xA5})
        self.assertEqual(summary['trace32_preflight']['status'], 'PASS')

    def test_trace32_power_off_blocks_reset(self):
        args, native, connect = self.preflight_fixture()
        native.target_state.return_value = {'power': False}
        summary = {}
        with self.assertRaises(RuntimeError):
            c.trace32_preflight(args, summary, native, connect)
        native.initialize_target.assert_not_called()
        native.confirm_msw.assert_not_called()
        self.assertEqual(summary['trace32_preflight']['status'], 'BLOCKED')

    def test_trace32_relay_off_blocks_connection(self):
        args, native, connect = self.preflight_fixture()
        native.BenchPower.return_value.initial = {'K30': True, 'K15': False}
        with self.assertRaises(RuntimeError):
            c.trace32_preflight(args, {}, native, connect)
        connect.assert_not_called()
        native.initialize_target.assert_not_called()

    def test_trace32_msw_access_error_blocks_matrix(self):
        args, native, connect = self.preflight_fixture()
        native.confirm_msw.side_effect = RuntimeError('MemoryReadAccessError')
        summary = {}
        with patch.object(c.time, 'sleep'), self.assertRaises(RuntimeError):
            c.trace32_preflight(args, summary, native, connect)
        native.initialize_target.assert_called_once()
        self.assertEqual(summary['trace32_preflight']['status'], 'BLOCKED')
        self.assertIn('MemoryReadAccessError', summary['trace32_preflight']['error'])

    def test_trace32_core_access_error_blocks_readback(self):
        args, native, connect = self.preflight_fixture()
        native.verify_hot_attach.side_effect = RuntimeError('CORE_ID inaccessible')
        with patch.object(c.time, 'sleep'), self.assertRaises(RuntimeError):
            c.trace32_preflight(args, {}, native, connect)
        native.confirm_msw.assert_not_called()

    def test_trace32_not_running_blocks_readback(self):
        args, native, connect = self.preflight_fixture()
        native.target_state.side_effect = [{'power': True}, {'power': True, 'STATE.TARGET()': 'stopped'}]
        with patch.object(c.time, 'sleep'), self.assertRaises(RuntimeError):
            c.trace32_preflight(args, {}, native, connect)
        native.confirm_msw.assert_not_called()

    def profile_fixture(self, base, profile='approved.json'):
        source = base / 'recovery.json'
        source.write_text(json.dumps({'profile': profile}))
        summary = {'evidence': {'recovery': {'path': str(source), 'sha256': c.sha(source)}}}
        security = Mock(BRBL_JSON_DIR=base)
        security.select_key_json.side_effect = lambda directory, path: path
        return Mock(uds_key_json=None), summary, security, source

    def test_profile_reuse_verified_recovery(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            args, summary, security, _ = self.profile_fixture(base)
            self.assertEqual(c.resolve_nvm_profile(args, summary, security), base / 'approved.json')
            security.select_key_json.assert_called_once_with(base, base / 'approved.json')
            security.load_key.assert_called_once_with(base, base / 'approved.json', level=13)
            self.assertEqual(summary['nvm_profile']['status'], 'PASS')

    def test_profile_explicit_override(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            args, summary, security, _ = self.profile_fixture(base)
            args.uds_key_json = base / 'explicit.json'
            self.assertEqual(c.resolve_nvm_profile(args, summary, security), args.uds_key_json)
            self.assertEqual(summary['nvm_profile']['selection'], 'explicit')

    def test_profile_source_tampered(self):
        with tempfile.TemporaryDirectory() as d:
            args, summary, security, source = self.profile_fixture(Path(d))
            source.write_text('{}')
            with self.assertRaises(RuntimeError):
                c.resolve_nvm_profile(args, summary, security)
            security.select_key_json.assert_not_called()
            self.assertEqual(summary['nvm_profile']['status'], 'BLOCKED')

    def test_profile_missing_or_unsafe_name(self):
        with tempfile.TemporaryDirectory() as d:
            for name in (None, '', '../outside.json', 'sub' + chr(92) + 'key.json'):
                args, summary, security, _ = self.profile_fixture(Path(d), name)
                with self.assertRaises(RuntimeError):
                    c.resolve_nvm_profile(args, summary, security)
                security.select_key_json.assert_not_called()

    def test_profile_invalid_level_table(self):
        with tempfile.TemporaryDirectory() as d:
            args, summary, security, _ = self.profile_fixture(Path(d))
            security.load_key.side_effect = ValueError('invalid table')
            with self.assertRaises(RuntimeError):
                c.resolve_nvm_profile(args, summary, security)
            self.assertEqual(summary['nvm_profile']['status'], 'BLOCKED')

    def test_child_cannot_wait_for_console_input(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            def run(command, **kwargs):
                self.assertEqual(kwargs['stdin'], c.subprocess.DEVNULL)
                (base / 'HW-new.json').write_text('{}')
                return Mock(returncode=0)
            summary = {'evidence': {}, 'executions': {}}
            with patch.object(c, 'RESULTS', base), patch.object(c.subprocess, 'run', side_effect=run):
                code, path = c.run_new(['native'], 'HW-*.json', summary, 'nvm')
            self.assertEqual(code, 0)
            self.assertEqual(path.name, 'HW-new.json')

    def test_offline_error_report_no_subprocess(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            with patch.object(c, 'HERE', base), patch.object(c.subprocess, 'run') as run, patch('sys.argv', ['FinishQualification.py', '--readback', str(base/'missing'), '--resume', str(base/'missing')]):
                self.assertEqual(c.main(), 2)
                run.assert_not_called()
            reports = list(base.glob('Generated/Archives/Closure-*/QualificationClosure.json'))
            self.assertEqual(len(reports), 1)
            self.assertEqual(json.loads(reports[0].read_text())['status'], 'INCOMPLETE')


if __name__ == '__main__':
    unittest.main()
