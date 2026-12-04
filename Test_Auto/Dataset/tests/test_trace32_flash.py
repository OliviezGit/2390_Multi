"""Offline regression for guarded native FLASH staging."""
import unittest
from pathlib import Path
from unittest.mock import Mock, patch
import RunDatasetTests as runner

class Trace32FlashTest(unittest.TestCase):
    def make_debugger(self, reject=False):
        dbg=Mock()
        scripts=[]
        mode=["OFF"]
        def cmm(path,timeout):
            if "tc36x.cmm" in path:
                scripts.append(path)
                return
            body=Path(path.strip('"')).read_text()
            scripts.append(body)
            if " /Erase" in body:
                mode[0]="OFF" if reject else "REPROGRAM"
            elif " OFF" in body or " CANCEL" in body:
                mode[0]="OFF"
        def fnc(expression):
            if ".TYPE(" in expression: return "TARGET"
            if ".SIZE(" in expression: return 0x4000
            if ".STATE(" in expression: return "reprog"
            if "ProgramMODE()" in expression: return mode[0]
            raise AssertionError(expression)
        dbg.cmm.side_effect=cmm
        dbg.fnc.side_effect=fnc
        return dbg,scripts

    def test_explicit_noncached_access(self):
        dbg,scripts=self.make_debugger()
        block=bytes(0x4000)
        with patch.object(runner,"sector_binary",return_value=block), patch.object(runner,"read_bytes",return_value=block):
            runner.program_pair(dbg,Path("."))
        commands=[c.args[0] for c in dbg.cmd.call_args_list]
        for address in ("A01FC000","A04FC000"):
            self.assertTrue(any("FLASH.ReProgram C:0x"+address in c for c in scripts))
            self.assertTrue(any(c.startswith("Data.LOAD.Binary ") and c.endswith("C:0x"+address) for c in commands))
        self.assertEqual(scripts.count("FLASH.ReProgram OFF\nENDDO\n"),2)

    def test_inactive_mode_prevents_data_load(self):
        dbg,scripts=self.make_debugger(reject=True)
        with patch.object(runner,"sector_binary",return_value=bytes(0x4000)):
            with self.assertRaises(RuntimeError):
                runner.program_pair(dbg,Path("."))
        self.assertFalse(any(c.args[0].startswith("Data.LOAD.Binary") for c in dbg.cmd.call_args_list))
        self.assertIn("FLASH.ReProgram CANCEL\nENDDO\n",scripts)
        self.assertNotIn("FLASH.ReProgram OFF\nENDDO\n",scripts)
