import unittest
from unittest.mock import Mock
import QualificationFinal as q
import UdsInterruption as u


class FinalTests(unittest.TestCase):
    def test_readback_requires_both_sectors(self):
        report=dict(classification="BENCH_ONLY",scope="uds_dst_readback",
            status="COMPLETED",restoration="PASS",verification_status="PASS",
            flash_readback=dict(status="PASS",bytes_read=32768,sectors=[
                dict(address=a,bytes_read=16384,status="PASS",mismatches=0,
                     expected_sha256="a"*64,actual_sha256="a"*64)
                for a in ("801FC000","804FC000")]))
        self.assertTrue(q.valid_readback(report))
        report["flash_readback"]["sectors"][1]["mismatches"]=1
        self.assertFalse(q.valid_readback(report))

    def programmer(self,cut):
        # Exercise the production constructor and exact memory geometry;
        # do not bypass the initialization of the interruption evidence.
        fdr=((u.FDR_RANGE[0],bytes(u.FDR_RANGE[1]-u.FDR_RANGE[0])),)
        dst=tuple((a,bytes(b-a)) for a,b in u.image.FDS)
        p=u.InterruptProgrammer(Mock(),dict(tx=1,rx=2),fdr,dst,((),()),
                                {},Mock(),"test-serial",Mock(),"DST",cut)
        outputs={"K30":True,"K15":True}
        def relay_set(name,on,record):
            outputs[name]=on
            record.setdefault("relay",[]).append(dict(relay_readback=dict(outputs)))
        p.relay.set.side_effect=relay_set
        return p

    def test_cut_aborts_after_both_relay_off(self):
        p=self.programmer("50")
        p.transferred=p.total//2
        progress=p.record["target_progress"]
        progress.update(erase_attempted=2,erase_submitted=2,erase_acknowledged=2,
                        transfer_acknowledged_bytes=p.transferred)
        with self.assertRaises(u.IntentionalCut):
            p.power_cut("50")
        cut=p.record["cut"]
        self.assertEqual(cut["status"],"RELAY_OFF_CONFIRMED")
        self.assertEqual(cut["physical_flash_busy"],"NOT_MEASURED")
        self.assertEqual(cut["transferred"],16384)
        self.assertEqual(cut["target_progress"],progress)
        self.assertIsNot(cut["target_progress"],progress)
        self.assertEqual([(c.args[0],c.args[1]) for c in p.relay.set.call_args_list],
                         [("K30",False),("K15",False)])
        p.persist.assert_called_once_with()

    def test_other_stage_does_not_cut(self):
        p=self.programmer("90")
        p.power_cut("50")
        p.relay.set.assert_not_called()
        p.persist.assert_not_called()
        self.assertNotIn("cut",p.record)

    def test_fdr_cut_has_no_target_flash_requests(self):
        p=self.programmer("fdr")
        p.identify_and_unlock=Mock()
        p.erase=Mock()
        p.download=Mock()
        p.request=Mock()
        with self.assertRaises(u.IntentionalCut):
            p.program()
        p.erase.assert_called_once_with(u.FDR_RANGE[0],0x4000)
        self.assertEqual(p.record["fdr_validation"],"PASS")
        self.assertFalse(p.record["flash_started"])
        self.assertEqual(p.record["cut"]["target_progress"]["erase_submitted"],0)
        self.assertEqual(p.record["cut"]["target_progress"]["transfer_acknowledged_bytes"],0)

    def test_erase_request_cut_precedes_ack(self):
        p=self.programmer("erase_request")
        p.identify_and_unlock=Mock()
        p.erase=Mock()
        p.download=Mock()
        def request(payload,prefix):
            hook=p.can.boot_sent_hook
            if callable(hook):
                hook(payload)
            return prefix
        p.can.boot_sent_hook=None
        p.request=Mock(side_effect=request)
        with self.assertRaises(u.IntentionalCut):
            p.program()
        progress=p.record["cut"]["target_progress"]
        self.assertTrue(p.record["flash_started"])
        self.assertEqual(progress["erase_attempted"],1)
        self.assertEqual(progress["erase_submitted"],1)
        self.assertEqual(progress["erase_acknowledged"],0)
        self.assertEqual(progress["transfer_acknowledged_bytes"],0)
        self.assertIsNone(p.can.boot_sent_hook)
