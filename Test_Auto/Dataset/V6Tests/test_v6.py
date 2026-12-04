"""Offline V6 tests. No native hardware modules or device actions."""
import copy
from pathlib import Path
import tempfile
import sys
from unittest.mock import Mock, patch
import unittest
import zipfile
import RunFullCampaignV6 as v


def uds_fixture():
    stages = []
    samples = []
    for i in range(3000):
        did = v.DIDS[i % 3]
        payload = bytes.fromhex('62' + did) + bytes(16)
        frames = [b'\x10\x13' + payload[:6], b'\x21' + payload[6:13], b'\x22' + payload[13:] + b'\xcc']
        samples.append(dict(sequence=i//3+1, did=did, status='POSITIVE', payload=payload.hex(),
                            error=None, flow_controls=1, transaction_ms=40,
                            response_frames=[dict(direction='RX', id='18DAF41A', data=f.hex(),
                                                  extended=True, remote=False, error=False) for f in frames],
                            request_frames=[dict(direction='TX', id='18DA1AF4', data='0322'+did+'cccccccc'),
                                            dict(direction='TX', id='18DA1AF4', data='300000cccccccccc')]))
    for delay in v.DELAYS:
        stages.append(dict(delay_ms=delay, status='PASS', samples=copy.deepcopy(samples),
                           attempts=3000, positive=3000, dm1_snapshots=10, error_frames=0,
                           monitored_dtcs=[], all_dm1_dtcs=[], requests_per_second=25,
                           transaction={}, summary={did: dict(attempts=1000, successful=1000, failed=0)
                                                    for did in v.DIDS}))
    return dict(classification='READ_ONLY_UDS_LOAD_SWEEP', state='COMPLETED', label='V5',
                requested_sequences_per_stage=1000, sequence=v.DIDS, delays_ms=v.DELAYS, stages=stages)


class V6Tests(unittest.TestCase):
    def test_requirements_exact_coverage(self):
        self.assertEqual(len(v.requirement_rows()), 70)
        self.assertEqual([n for lo,hi,*_ in v.GROUPS for n in range(lo,hi+1)], list(range(1,71)))

    def test_all_samples(self):
        self.assertEqual(sum(r['requests'] for r in v.validate_uds(uds_fixture())), 18000)

    def test_corrupt_response(self):
        u = uds_fixture()
        u['stages'][0]['samples'][0]['response_frames'][1]['data'] = '2101000000000000'
        with self.assertRaisesRegex(ValueError, 'ISO-TP'):
            v.validate_uds(u)

    def test_missing_sample(self):
        u = uds_fixture()
        u['stages'][0]['samples'].pop()
        with self.assertRaises(ValueError):
            v.validate_uds(u)

    def test_timeout_not_hidden(self):
        u = uds_fixture()
        u['stages'][0]['samples'][0]['status'] = 'TIMEOUT'
        with self.assertRaises(ValueError):
            v.validate_uds(u)

    def test_unstable_identity(self):
        u = uds_fixture()
        s = u['stages'][0]['samples'][3]
        s['payload'] = s['payload'][:-2] + '01'
        s['response_frames'][2]['data'] = '22000000000001cc'
        with self.assertRaisesRegex(ValueError, 'DID payload changed'):
            v.validate_uds(u)

    def test_dtc_not_hidden(self):
        u = uds_fixture()
        u['stages'][0]['monitored_dtcs'] = [55]
        with self.assertRaises(ValueError):
            v.validate_uds(u)

    def test_blocked_dispositions(self):
        self.assertEqual(len(v.BLOCKED), 8)
        self.assertEqual(v.BLOCKED['rejected_import_no_write'][0], 'REVIEW')
        self.assertEqual(v.BLOCKED['stale_sync_and_counter_wrap'][0], 'REVIEW')
        self.assertEqual(len(v.REVIEW_TRIALS), 3)

    def native_fixture(self, base):
        def evidence(name):
            p = base / name
            p.write_text(name)
            return dict(path=str(p), sha256=v.sha(p))
        executions = {}
        for name in ('nvm', 'erased', 'ecc_lifecycle', 'ecc_review'):
            log = evidence(name + '.txt')
            executions[name] = dict(log=log['path'], log_sha256=log['sha256'],
                                    reports=[evidence(name + '.json')])
        q = dict(evidence={name:evidence(name+'.json') for name in ('qualification','readback')},
                 executions=executions, hw_predecessor=dict(**evidence('predecessor.json'), previous_executions={}),
                 sync_first_attempt=dict(report=str(base/'predecessor.json'), sha256=v.sha(base/'predecessor.json')),
                 nvm={'uds_nvm_persistence': {'status':'PASS'}}, fresh_ecc={'erased_FDS0': {'status':'PASS'}})
        fields = ('steps','points','references','trials','matrix','matrix_counts','complementary','sync')
        q.update({k: {} for k in fields})
        native, v5 = Mock(), Mock()
        def inspect(path, readback, summary):
            summary.update({k:q[k] for k in fields})
            return {'cases': {n: {'boot_after_cut': {'functional_status':'REVIEW', 'can': {'error_count':0}}}
                              for n in v.REVIEW_TRIALS}}
        native.inspect_qualification.side_effect = inspect
        native.native_hw.return_value = q['nvm']
        v5.ecc_evidence.return_value = q['fresh_ecc']
        return q, native, v5

    def test_native_link_audit(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            q, native, v5 = self.native_fixture(base)
            with patch.object(v, 'GENERATED', base), patch.dict(sys.modules, {'FinishQualification':native,'RunFullCampaign':v5}):
                audit = v.verify_full(q)
                self.assertEqual(len(audit['verified_files']), 11)
                self.assertEqual(set(audit['review_observations']), v.REVIEW_TRIALS)
                native.ready_for_hw.assert_called_once()
                native.inspect_hw.assert_called_once()
                v5.ecc_evidence.assert_called_once()
                (base/'nvm.json').write_text('tampered')
                with self.assertRaisesRegex(ValueError,'digest mismatch'):
                    v.verify_full(q)
                self.assertEqual(native.ready_for_hw.call_count,1)

    def test_native_link_missing(self):
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            q, native, v5 = self.native_fixture(base)
            (base/'readback.json').unlink()
            with patch.object(v, 'GENERATED', base), patch.dict(sys.modules, {'FinishQualification':native,'RunFullCampaign':v5}):
                with self.assertRaisesRegex(ValueError,'missing'):
                    v.verify_full(q)
                native.inspect_qualification.assert_not_called()

    def test_archive_preserves_not_verified(self):
        with tempfile.TemporaryDirectory() as d:
            out = Path(d)/'V6'
            v.write_report(out, dict(status='INCOMPLETE', evidence_status='NOT_VERIFIED',
                                     limitations=[], errors=['missing']), 'Ran 9 tests')
            self.assertEqual(v.load(out/'QualificationV6.json')['status'], 'INCOMPLETE')
            with zipfile.ZipFile(out/'QualificationV6.zip') as z:
                self.assertIn('SHA256.json', z.namelist())
                self.assertIn('Dataset_Requirements.md', z.namelist())
            self.assertNotIn('COVERED_FUNCTIONAL', (out/'QualificationV6.md').read_text(encoding='utf-8'))


if __name__ == '__main__':
    unittest.main()
