import hashlib
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock
import CampaignStartup as s


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load(path):
    return json.loads(Path(path).read_text())


class StartupTests(unittest.TestCase):
    def test_native_initial_load(self):
        child = Mock(return_value='new.json')
        inspect = Mock(return_value={'warm_reset_nominal': {'status': 'PASS'}})
        report = {'initial_programming': True, 'results': {'initialisation': {'status': 'PASS'}}}
        s.load_reference(child, ['--relay-id', 'HURTM'], {'msw': 'hash'}, Mock(return_value=report), inspect)
        child.assert_called_once_with('initial_reference', 'RunDatasetTests.py', ['--relay-id', 'HURTM', '--final-hw', '--program', '--load-msw', '--case', 'warm_reset_nominal'], 'HW-*.json')
        inspect.assert_called_once_with('new.json', {'msw': 'hash'}, {'warm_reset_nominal'})

    def test_failed_load_blocks(self):
        with self.assertRaises(ValueError):
            s.load_reference(Mock(), [], {}, Mock(return_value={'initial_programming': False}), Mock())

    def fixture(self, root):
        lock = root/'V5.lock'
        lock.write_text('1234')
        guard = root/'V5.resume.lock'
        folder = root/'Archives'/'V5-test'
        folder.mkdir(parents=True)
        path = folder/'QualificationV5.json'
        steps = {}
        for name in ('closure_tests', 'v5_tests'):
            log = folder/(name+'.txt')
            log.write_text('OK')
            steps[name] = dict(log=str(log), status='PASS', returncode=0, reports=[], log_sha256=sha(log))
        old = dict(campaign='V5', status='INCOMPLETE', classification='BENCH_ONLY', hardware_started=True,
                   errors=['TRACE32 preflight blocked; no FLASH programming: MSW readback mismatch at 0x80060000'],
                   trace32_preflight={'status': 'BLOCKED'}, isolation={'preflight': {'status': 'PASS'}}, executions=steps)
        path.write_text(json.dumps(old))
        return lock, guard, path, old

    def test_claim_only_pre_programming(self):
        with tempfile.TemporaryDirectory() as d:
            lock, guard, path, old = self.fixture(Path(d))
            owner = Mock(return_value='1234')
            result = s.claim_failed_start(lock, guard, path, owner, load, sha)
            self.assertEqual(result['previous_pid'], '1234')
            self.assertEqual((path.parent/'StartupRejected.lock').read_text(), '1234')
            self.assertTrue(lock.exists() and guard.exists())
            self.assertNotEqual(lock.read_text(), '1234')

    def test_after_erase_refused(self):
        with tempfile.TemporaryDirectory() as d:
            lock, guard, path, old = self.fixture(Path(d))
            old['executions']['prepare_recovery'] = {}
            path.write_text(json.dumps(old))
            owner = Mock()
            with self.assertRaises(ValueError):
                s.claim_failed_start(lock, guard, path, owner, load, sha)
            owner.assert_not_called()
            self.assertEqual(lock.read_text(), '1234')

    def test_live_owner_refused(self):
        with tempfile.TemporaryDirectory() as d:
            lock, guard, path, old = self.fixture(Path(d))
            with self.assertRaises(RuntimeError):
                s.claim_failed_start(lock, guard, path, Mock(side_effect=RuntimeError('alive')), load, sha)
            self.assertFalse(guard.exists())
            self.assertEqual(lock.read_text(), '1234')

    def test_existing_guard_refused(self):
        with tempfile.TemporaryDirectory() as d:
            lock, guard, path, old = self.fixture(Path(d))
            guard.write_text('5678')
            with self.assertRaises(FileExistsError):
                s.claim_failed_start(lock, guard, path, Mock(), load, sha)
            self.assertEqual(guard.read_text(), '5678')

if __name__ == '__main__':
    unittest.main()
