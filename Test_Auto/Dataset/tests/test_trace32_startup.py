"""Offline contract checks for the native initialization and RCL connection."""
import unittest
from unittest.mock import Mock, patch
from types import SimpleNamespace
from pathlib import Path
import RunDatasetTests as runner

class Trace32StartupTest(unittest.TestCase):
    def test_existing_tcp_session_uses_integer_port(self):
        api=Mock()
        args=SimpleNamespace(protocol="TCP",port=20000,start_timeout=1)
        with patch.object(runner,"tcp_ready",return_value=True):
            self.assertIs(runner.connect_trace32(api,args),api.connect.return_value)
        api.connect.assert_called_once_with(node="127.0.0.1",port=20000,protocol="TCP")

    def test_native_cmm_uses_supported_signature(self):
        dbg=Mock()
        with patch("builtins.input",side_effect=AssertionError("Interactive input forbidden")):
            runner.initialize_target(dbg,Path("."))
        args, kwargs=dbg.cmm.call_args
        self.assertIn("PREPAREONLY=1 CPU=TC367DP DUALPORT=1",args[0])
        self.assertEqual(kwargs,{"timeout":120})
        self.assertFalse(any("FLASH.ReProgram" in str(c) for c in dbg.cmd.call_args_list))

    def test_missing_native_script_stops_before_commands(self):
        dbg=Mock()
        with patch.object(runner,"ROOT",Path("__nonexistent_trace32_root__")):
            with self.assertRaises(FileNotFoundError):
                runner.initialize_target(dbg,Path("."))
        dbg.cmm.assert_not_called()
        dbg.cmd.assert_not_called()
