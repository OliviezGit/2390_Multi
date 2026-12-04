"""Host-only checks of CAN safety guards; no Vector DLL or hardware required."""
from types import SimpleNamespace
import unittest
from unittest.mock import patch, Mock
from CanEvidence import CanEvidence, UDS_INTER_REQUEST_SECONDS

class FakeBus:
    def __init__(self):
        self.sent=[]
        self.closed=False
    def send(self,msg,timeout):
        self.sent.append(msg)
    def recv(self,timeout):
        return SimpleNamespace(arbitration_id=31,data=b"",timestamp=0,
                               is_extended_id=False,is_error_frame=True,is_remote_frame=False)
    def shutdown(self):
        self.closed=True

class CanSafetyTest(unittest.TestCase):
    def test_error_burst_closes_port(self):
        bus=FakeBus()
        evidence=CanEvidence(bus,SimpleNamespace,max_errors=2)
        self.assertIsNone(evidence.receive(0))
        with self.assertRaises(RuntimeError):
            evidence.receive(0)
        self.assertTrue(bus.closed)
        self.assertIn("valid RX=0",evidence.summary())
        with self.assertRaises(RuntimeError):
            evidence.send([3,0x22,0xf1,0x81])
        self.assertEqual(bus.sent,[])


class DidEvidenceTest(unittest.TestCase):
    def test_preflight_reads_boot_and_application(self):
        evidence=CanEvidence(FakeBus(),SimpleNamespace)
        evidence.check_bus=lambda:None
        boot=bytes.fromhex("62 F1 80 67 D3 E7 83 00 00 00 05 00 00 00 04 00 00 00 00")
        msw=bytes([0x43]+[1]*15)
        calls=[]
        def read(did):
            calls.append(did)
            return {0xF180:boot,0xF181:b"\x62\xf1\x81"+msw}[did]
        evidence.read_did=read
        evidence.preflight(msw)
        self.assertEqual(calls,[0xF180,0xF181])
        self.assertEqual(evidence.boot_reference,boot)


    def test_inter_request_gap_does_not_change_timeout_or_retry(self):
        evidence=CanEvidence(FakeBus(),SimpleNamespace)
        evidence.pump=Mock()
        evidence._read_did=Mock(side_effect=[b"first",TimeoutError("timeout"),b"third"])
        with patch("CanEvidence.time.monotonic",
                   side_effect=[0.9,1.0,1.01,1.2,2.0,2.01,2.2,3.0]):
            self.assertEqual(evidence.read_did(0xF180),b"first")
            with self.assertRaises(TimeoutError):
                evidence.read_did(0xF181,3.0)
            self.assertEqual(evidence.read_did(0xF182),b"third")
        self.assertEqual([c.args for c in evidence._read_did.call_args_list],
                         [(0xF180,None),(0xF181,3.0),(0xF182,None)])
        self.assertEqual(evidence.pump.call_count,2)
        for call in evidence.pump.call_args_list:
            self.assertAlmostEqual(call.args[0],0.19)
        self.assertEqual(UDS_INTER_REQUEST_SECONDS, 0.200)

    def test_no_gap_if_previous_transaction_already_settled(self):
        evidence=CanEvidence(FakeBus(),SimpleNamespace)
        evidence._last_uds_end=1.0
        evidence.pump=Mock()
        evidence._read_did=Mock(return_value=b"response")
        with patch("CanEvidence.time.monotonic",
                   side_effect=[1.3,1.3,1.4]):
            self.assertEqual(evidence.read_did(0xF181),b"response")
        evidence.pump.assert_not_called()


class VectorDllDiscoveryTest(unittest.TestCase):
    def test_explicit_directory_overrides_environment(self):
        from pathlib import Path
        from CanEvidence import vector_dll_directories
        self.assertEqual(vector_dll_directories("chosen", environ={"VECTOR_XL_DLL_DIR": "other"}), [Path("chosen")])

    def test_environment_override(self):
        from pathlib import Path
        from CanEvidence import vector_dll_directories
        self.assertEqual(vector_dll_directories(environ={"VECTOR_XL_DLL_DIR": "chosen"}), [Path("chosen")])

    def test_installed_and_historical_locations(self):
        from pathlib import Path
        from tempfile import TemporaryDirectory
        from CanEvidence import vector_dll_directories
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            local = root / "repo" / "Test_Auto" / "Dataset"
            installed = root / "Programs" / "Vector" / "custom" / "bin"
            installed.mkdir(parents=True)
            (installed / "vxlapi64.dll").touch()
            dirs = vector_dll_directories(environ={"SystemRoot": str(root / "Windows"),
                                                  "ProgramFiles": str(root / "Programs")},
                                          script_dir=local)
            self.assertIn(root / "Windows" / "System32", dirs)
            self.assertIn(installed, dirs)
            self.assertIn(local, dirs)
            self.assertIn(root / "repo" / "Dataset" / "verification" / "TRACE32", dirs)
            self.assertLess(dirs.index(installed), dirs.index(local))
            self.assertEqual(len(dirs), len(set(dirs)))


class VectorSharedTest(unittest.TestCase):
    def config(self, active=True, bitrate=500000, mode=1):
        return SimpleNamespace(is_on_bus=active,
            bus_params=SimpleNamespace(can=SimpleNamespace(bitrate=bitrate,can_op_mode=mode)))

    def test_shared_preflight(self):
        from CanEvidence import check_shared_channel
        self.assertEqual(check_shared_channel(self.config(),500000),500000)
        for cfg in (None,self.config(active=False),self.config(bitrate=250000),
                    self.config(mode=2)):
            with self.assertRaises(RuntimeError):
                check_shared_channel(cfg,500000)

    def test_shared_open_no_init_access_and_no_config_override(self):
        import sys
        from CanEvidence import open_can
        bus=Mock(permission_mask=0,channel_info="VN1640 CAN3")
        factory=Mock(return_value=bus)
        module=SimpleNamespace(Bus=factory,Message=Mock())
        configs=[dict(channel_index=2,serial=503,hw_type=1,hw_index=0,
                      hw_channel=2,vector_channel_config=self.config())]
        with patch.dict(sys.modules,{"can":module,
                    "can.interfaces.vector":SimpleNamespace(VectorBus=Mock())}), \
             patch("CanEvidence.list_can",return_value=configs):
            evidence=open_can(3,1,2,3,global_index=2,shared=True)
        self.assertEqual(evidence.vector_mode,"shared")
        factory.assert_called_once_with(interface="vector",app_name=None,channel=2,
             bitrate=None,timing=None,fd=False,listen_only=False,
             receive_own_messages=False,ignore_config=True)

    def test_shared_open_rejects_unexpected_init_access(self):
        import sys
        from CanEvidence import open_can
        bus=Mock(permission_mask=4)
        module=SimpleNamespace(Bus=Mock(return_value=bus),Message=Mock())
        configs=[dict(channel_index=2,serial=503,hw_type=1,hw_index=0,
                      hw_channel=2,vector_channel_config=self.config())]
        with patch.dict(sys.modules,{"can":module,
                    "can.interfaces.vector":SimpleNamespace(VectorBus=Mock())}), \
             patch("CanEvidence.list_can",return_value=configs):
            with self.assertRaises(RuntimeError):
                open_can(3,1,2,3,global_index=2,shared=True)
        bus.shutdown.assert_called_once()


class BenchWriteTest(unittest.TestCase):
    def test_write_only_allowlisted_u8_and_no_retry(self):
        can=CanEvidence(FakeBus(),SimpleNamespace)
        can._exchange_did=Mock(return_value=bytes.fromhex("6e0022"))
        self.assertEqual(can.write_u8_did(0x22,9),bytes.fromhex("6e0022"))
        can._exchange_did.assert_called_once_with(0x22,0x2E,b"\x09",10.0)
        for did,value in ((0xF182,1),(0x22,256),(0x22,-1)):
            with self.assertRaises(ValueError):
                can.write_u8_did(did,value)
        self.assertEqual(can._exchange_did.call_count,1)


class SecurityBenchTest(unittest.TestCase):
    def test_xtea_word_order_known_zero_vector(self):
        from UdsBenchSecurity import seed_key
        self.assertEqual(seed_key(bytes(8),(0,0,0,0)).hex(),"f7131ed9dee9d4d8")

    def test_authorize_native_session_and_no_seed_in_report(self):
        from UdsBenchSecurity import authorize
        can=Mock()
        can.security_request.side_effect=[bytes.fromhex("5003003201f4"),
            bytes.fromhex("670d1122334455667788"),bytes.fromhex("670e")]
        result=authorize(can,(0,0,0,0))
        self.assertEqual(result["status"],"PASS")
        self.assertEqual(can.security_request.call_args_list[0].args[0],bytes.fromhex("1003"))
        self.assertEqual(can.security_request.call_args_list[1].args[0],bytes.fromhex("270d"))
        self.assertEqual(len(can.security_request.call_args_list[2].args[0]),10)
        self.assertNotIn("1122334455667788",str(result))

    def test_refused_key_not_retried(self):
        from UdsBenchSecurity import authorize
        can=Mock()
        can.security_request.side_effect=[bytes.fromhex("5003"),
            bytes.fromhex("670d1122334455667788"),bytes.fromhex("7f2735")]
        self.assertEqual(authorize(can,(0,0,0,0))["status"],"BLOCKED")
        self.assertEqual(can.security_request.call_count,3)


class BrblJsonSelectionTest(unittest.TestCase):
    def test_numbered_menu_sorted_and_invalid_choice_reprompts(self):
        import tempfile
        from pathlib import Path
        from UdsBenchSecurity import select_key_json
        with tempfile.TemporaryDirectory() as tmp:
            directory=Path(tmp)
            for name in ("Zulu.JSON","alpha.json","notes.txt"):
                (directory/name).touch()
            with patch("builtins.input",side_effect=["x","9","2"]) as ask, patch("builtins.print") as out:
                selected=select_key_json(directory)
            self.assertEqual(selected.name,"Zulu.JSON")
            self.assertEqual(ask.call_count,3)
            lines=[call.args[0] for call in out.call_args_list]
            self.assertLess(lines.index("  1: alpha.json"),lines.index("  2: Zulu.JSON"))
            self.assertNotIn("  3: notes.txt",lines)

    def test_single_file_still_requires_selection(self):
        import tempfile
        from pathlib import Path
        from UdsBenchSecurity import select_key_json
        with tempfile.TemporaryDirectory() as tmp:
            directory=Path(tmp)
            path=directory/"one.json"
            path.touch()
            with patch("builtins.input",return_value="1") as ask, patch("builtins.print"):
                self.assertEqual(select_key_json(directory),path.resolve())
            ask.assert_called_once()

    def test_explicit_file_skips_menu(self):
        import tempfile
        from pathlib import Path
        from UdsBenchSecurity import select_key_json
        with tempfile.TemporaryDirectory() as tmp:
            directory=Path(tmp)
            path=directory/"one.json"
            path.touch()
            with patch("builtins.input") as ask, patch("builtins.print"):
                self.assertEqual(select_key_json(directory,path),path.resolve())
            ask.assert_not_called()

    def test_cancel_or_missing_file_never_selects(self):
        import tempfile
        from pathlib import Path
        from UdsBenchSecurity import select_key_json
        with tempfile.TemporaryDirectory() as tmp:
            directory=Path(tmp)
            with self.assertRaisesRegex(ValueError,"No JSON"):
                select_key_json(directory)
            (directory/"one.json").touch()
            with patch("builtins.input",return_value="0"), patch("builtins.print"):
                with self.assertRaisesRegex(ValueError,"cancelled"):
                    select_key_json(directory)


class BrblProjectDirectoryTest(unittest.TestCase):
    def test_project_json_dir_is_not_cwd_or_campaign_temp(self):
        import os
        import tempfile
        from pathlib import Path
        import UdsBenchSecurity as security
        expected=Path(security.__file__).resolve().parents[2]/"Brbl"/"Custom_Json"
        before=Path.cwd()
        with tempfile.TemporaryDirectory() as tmp:
            try:
                os.chdir(tmp)
                self.assertEqual(security.BRBL_JSON_DIR,expected)
                self.assertNotEqual(security.BRBL_JSON_DIR.parent,Path.cwd())
            finally:
                os.chdir(before)



class TrapDidWriteProbeTest(unittest.TestCase):
    def test_full_length_write_with_block_size_one(self):
        can=CanEvidence(FakeBus(),SimpleNamespace)
        can.send=Mock()
        can.receive=Mock(side_effect=[(can.rx,b"\x30\x01\x00")]*3+
                                    [(can.rx,b"\x03\x7f\x2e\x31")])
        observed=b"\x62\xfd\x10"+bytes(range(20))
        self.assertEqual(can.write_trap_did_probe(observed),b"\x7f\x2e\x31")
        frames=[bytes(x.args[0]) for x in can.send.call_args_list]
        self.assertEqual([x[0] for x in frames],[0x10,0x21,0x22,0x23])
        self.assertEqual(frames[0][1],23)
        self.assertEqual(frames[0][2:]+b"".join(x[1:] for x in frames[1:]),
                         b"\x2e\xfd\x10"+observed[3:])

    def test_probe_rejects_bad_did_or_length(self):
        can=CanEvidence(FakeBus(),SimpleNamespace)
        can.send=Mock()
        for value in (b"\x62\xfd\x11"+bytes(20),b"\x62\xfd\x10"+bytes(19)):
            with self.assertRaises(ValueError):
                can.write_trap_did_probe(value)
        can.send.assert_not_called()
