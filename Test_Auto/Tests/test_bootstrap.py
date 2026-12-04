import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from Core.Configuration import load_manifest
from Dataset.DatasetCases import plan
from MATCH.Discovery import discover
from RunFullCampaign import main
from contextlib import redirect_stdout
from io import StringIO


class BootstrapTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        evidence = {}
        for key, name in [('build_configuration', 'test.mk'), ('linker', 'test.ld'), ('elf', 'test.elf')]:
            data = key.encode()
            (self.root / name).write_bytes(data)
            evidence[key] = {'path': name, 'sha256': hashlib.sha256(data).hexdigest()}
        self.raw = {'schema_version': 1, 'target': 'TTC2038', 'match_version': 'fixture', 'evidence': evidence, 'applications': [{'name': 'ArbitraryApp', 'core': 0, 'fds': {'start': '0x1000', 'end': '0x2000'}}], 'synchronization': False}
        self.path = self.root / 'manifest.json'

    def load(self):
        self.path.write_text(json.dumps(self.raw), encoding='utf-8')
        return load_manifest(self.path, self.root)

    def test_single_app(self):
        self.assertEqual(plan(self.load())[-1]['status'], 'NOT_APPLICABLE')

    def test_multi_app(self):
        self.raw['target'] = 'TTC2390'
        self.raw['synchronization'] = True
        for i in range(1, 6):
            self.raw['applications'].append({'name': f'Other{i}', 'core': i, 'fds': {'start': (i+1)*4096, 'end': (i+2)*4096}})
        self.assertEqual(len(plan(self.load())), 29)
        self.assertEqual(plan(self.load())[-1]['status'], 'NOT_TESTED')

    def test_overlap(self):
        self.raw['applications'].append({'name': 'Other', 'core': 1, 'fds': {'start': 5000, 'end': 9000}})
        with self.assertRaises(ValueError):
            self.load()

    def test_stale_evidence(self):
        (self.root / 'test.ld').write_text('changed')
        with self.assertRaises(ValueError):
            self.load()

    def test_unknown_target(self):
        self.raw['target'] = 'Unknown'
        with self.assertRaises(ValueError):
            self.load()

    def test_discovery_only(self):
        self.assertEqual(discover(self.root)['status'], 'CANDIDATES_ONLY')
        self.assertFalse(discover(self.root)['hardware_allowed'])

    def test_hardware_disabled(self):
        with redirect_stdout(StringIO()):
            self.assertEqual(main(['--execute']), 2)
            self.assertEqual(main(['--resume']), 2)

    def test_sync_single_app_rejected(self):
        self.raw['synchronization'] = True
        with self.assertRaises(ValueError):
            self.load()

    def test_duplicate_app(self):
        self.raw['applications'].append(self.raw['applications'][0])
        with self.assertRaises(ValueError):
            self.load()


if __name__ == '__main__':
    unittest.main()
