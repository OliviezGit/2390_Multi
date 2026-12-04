"""Host-only regression tests for the independent read-only diagnostic."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock
from DiagnoseUds import diagnose, transport_phase, response_status, summarize, load_sweep, timing_summary
from CanEvidence import CanEvidence


def frame(direction, data):
    return dict(direction=direction, id="18DA1AF4" if direction=="TX" else "18DAF41A",
                data=data, extended=True, error=False, remote=False)


class UdsDiagnosticTest(unittest.TestCase):
    def test_transport_stages(self):
        tx = frame("TX", "0322f181cccccccc")
        ff = frame("RX", "101362f181430101")
        fc = frame("TX", "300000cccccccccc")
        cf = frame("RX", "2101010101010101")
        self.assertEqual(transport_phase([tx])["phase"], "NO_RESPONSE_OBSERVED")
        self.assertEqual(transport_phase([tx,ff])["phase"], "FIRST_FRAME_NO_FC")
        self.assertEqual(transport_phase([tx,ff,fc])["phase"], "FIRST_FRAME_AFTER_FC_NO_CF")
        self.assertEqual(transport_phase([tx,ff,fc,cf])["phase"], "MULTIFRAME_CF_OBSERVED")
        self.assertEqual(transport_phase([tx,frame("RX","037f2222cccccccc")])["phase"],
                         "SINGLE_FRAME_OBSERVED")

    def test_response_shape(self):
        self.assertEqual(response_status(0xF181,bytes.fromhex("62f181")+bytes(16)), "POSITIVE")
        self.assertEqual(response_status(0xF182,bytes.fromhex("7f2222")), "EXPECTED_CNC")
        self.assertEqual(response_status(0xF181,bytes.fromhex("7f2222")), "UNEXPECTED_RESPONSE")
        self.assertEqual(response_status(0xF181,bytes.fromhex("62f181")), "UNEXPECTED_RESPONSE")

    def test_summary_includes_all_failures(self):
        samples = [dict(did="F181",status=s) for s in ("POSITIVE","TIMEOUT","UNEXPECTED_RESPONSE")]
        self.assertEqual(summarize(samples)["F181"]["failed"],2)
        self.assertEqual(summarize(samples)["F181"]["attempts"],3)

    def test_no_retry_and_native_dm1(self):
        can = Mock(timeout=3.0, tx=0x18DA1AF4, rx=0x18DAF41A, closed=False)
        can.frames = []
        can.dm1 = [{(55,31),(9010,31)}]
        can.read_did.side_effect = [TimeoutError("missing"),bytes.fromhex("7f2222")]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)/"report.json"
            result = diagnose(can,1,(0xF181,0xF182),path)
            self.assertEqual(can.read_did.call_count,2)
            self.assertEqual(result["summary"]["F181"]["failed"],1)
            self.assertEqual(result["native_dtcs"][0]["spn"],55)
            self.assertEqual(json.loads(path.read_text())["state"],"COMPLETED")
            with self.assertRaises(FileExistsError):
                diagnose(can,1,(0xF181,),path)


    def test_load_sweep_no_dm1_pause_or_retry(self):
        can=Mock(timeout=3.0,tx=0x18DA1AF4,rx=0x18DAF41A,closed=False,
                 uds_inter_request_seconds=0.2,uds_verbose=True)
        can.dm1=[]
        can.frames=[]
        delays=[]
        def read(did):
            delays.append(can.uds_inter_request_seconds)
            can.dm1.append(set())
            can.last_uds_timing={"host_gap_ms":can.uds_inter_request_seconds*1000,
                                 "transaction_ms":35.0}
            return bytes([0x62,did>>8,did&255])+bytes(16)
        can.read_did.side_effect=read
        with tempfile.TemporaryDirectory() as tmp:
            result=load_sweep(can,2,(0xF180,0xF181,0xF182),Path(tmp)/"sweep.json",
                              delays=(200,0))
        self.assertEqual(delays,[0.2]*6+[0.0]*6)
        self.assertEqual([s["status"] for s in result["stages"]],["PASS","PASS"])
        self.assertEqual(result["stages"][1]["host_gap"]["maximum_ms"],0.0)
        can.pump.assert_not_called()
        can.start_window.assert_not_called()
        self.assertEqual(can.uds_inter_request_seconds,0.2)
        self.assertTrue(can.uds_verbose)

    def test_load_requires_positive_and_dm1(self):
        can=Mock(timeout=3.0,tx=0x18DA1AF4,rx=0x18DAF41A,closed=False,
                 uds_inter_request_seconds=0.2,uds_verbose=True)
        can.frames=[]
        can.dm1=[]
        can.read_did.side_effect=[bytes.fromhex("7f2222"),bytes.fromhex("62f182")+bytes(16)]
        with tempfile.TemporaryDirectory() as tmp:
            result=load_sweep(can,1,(0xF182,),Path(tmp)/"sweep.json",delays=(10,0))
        self.assertEqual([s["status"] for s in result["stages"]],["FAIL","REVIEW"])
        self.assertEqual(can.read_did.call_count,2)

    def test_load_timing_summary(self):
        self.assertIsNone(timing_summary([None]))
        self.assertEqual(timing_summary([0,10,20,30])["median_ms"],15)
        self.assertEqual(timing_summary([0,10,20,30])["p95_ms"],30)

    def test_configurable_pacing_preserves_default_and_fc_parser(self):
        can=CanEvidence(Mock(),Mock())
        self.assertEqual(can.uds_inter_request_seconds,0.2)
        can._read_did=Mock(return_value=b"response")
        can.pump=Mock()
        from unittest.mock import patch
        with patch("CanEvidence.time.monotonic",side_effect=[1.0,1.2,1.3]):
            can._last_uds_end=1.0
            self.assertEqual(can.read_did(0xF180),b"response")
        can.pump.assert_called_once_with(0.2)
        self.assertAlmostEqual(can.last_uds_timing["host_gap_ms"],200)
        can.uds_inter_request_seconds=0
        can.pump.reset_mock()
        with patch("CanEvidence.time.monotonic",side_effect=[1.3,1.3,1.4]):
            can.read_did(0xF181)
        can.pump.assert_not_called()
        self.assertAlmostEqual(can.last_uds_timing["host_gap_ms"],0)


    def test_progress_line_counts_every_attempt(self):
        from DiagnoseUds import progress_line
        from collections import Counter
        line=progress_line(200,1,6,100,3000,Counter(POSITIVE=97,TIMEOUT=2),25)
        for value in ("[1/6]", "100/3000", "3.3%", "OK=97", "TIMEOUT=2",
                      "OTHER=1", "4.0 req/s", "725 s"):
            self.assertIn(value,line)

    def test_progress_does_not_add_can_wait_or_retry(self):
        from unittest.mock import patch
        can=Mock(timeout=3.0,tx=0x18DA1AF4,rx=0x18DAF41A,closed=False,
                 uds_inter_request_seconds=0.2,uds_verbose=True)
        can.dm1=[]
        can.frames=[]
        def read(did):
            can.dm1.append(set())
            can.last_uds_timing={"host_gap_ms":0,"transaction_ms":35}
            return bytes([0x62,did>>8,did&255])+bytes(16)
        can.read_did.side_effect=read
        with tempfile.TemporaryDirectory() as tmp, patch("builtins.print") as printer:
            result=load_sweep(can,3,(0xF180,),Path(tmp)/"sweep.json",
                              delays=(0,),progress_every=1)
        self.assertEqual(result["stages"][0]["status"],"PASS")
        self.assertEqual(can.read_did.call_count,3)
        can.pump.assert_not_called()
        lines=[str(c.args[0]) for c in printer.call_args_list if c.args]
        self.assertEqual(sum("UDS [1/1]" in line for line in lines),3)
