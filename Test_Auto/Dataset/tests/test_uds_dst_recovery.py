"""Offline guards for the independent DST recovery path."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock
import BenchImage as image
import UdsDstRecovery as r


class RecoveryTests(unittest.TestCase):
    def test_boot_xtea_known_zero_vector(self):
        self.assertEqual(r.boot_xtea(bytes(8),(0,0,0,0)).hex(),"d8d4e9ded91e13f7")

    def test_geometry_and_max_block(self):
        self.assertEqual(r.block_length(bytes.fromhex("74201000"),32),4064)
        self.assertEqual(r.block_length(bytes.fromhex("74200102"),32),256)
        with self.assertRaises(ValueError):
            r.block_length(bytes.fromhex("741010"),32)

    def test_fdr_and_dst_image_exact_regions(self):
        with tempfile.TemporaryDirectory() as tmp:
            d=Path(tmp)
            f=d/"TTC_2038_Flash_Driver_new.hex"
            lo,hi=r.FDR_RANGE
            image.write_hex(f,{a:0 for a in range(lo,hi)})
            self.assertEqual(r.select_fdr(d),f.resolve())
            self.assertEqual(len(r.complete_image(f,(r.FDR_RANGE,),"FDR")[0][1]),0x4000)
            image.write_hex(f,{lo:0})
            with self.assertRaises(ValueError):
                r.complete_image(f,(r.FDR_RANGE,),"FDR")
            (d/"TTC_2038_Flash_Driver_other.hex").write_text("bad")
            with self.assertRaises(ValueError):
                r.select_fdr(d)
            self.assertEqual(r.select_fdr(d,f),f.resolve())

    def test_profile_boot_key_index_and_can_direction(self):
        with tempfile.TemporaryDirectory() as tmp:
            p=Path(tmp)/"test.json"
            p.write_text(json.dumps(dict(sec_key_table=[{"sec_key":[0]*4},{"sec_key":[1,2,3,4]}],
                secure_acc_settings={"req_seed_sub_func":0x61,"send_key_sub_func":0x62,"seed_key_len":8},
                dynamic_addr_enable=True,
                can_config={"uds_on_can_rx_id":{"extended":1,"id":0x18DA1AF1},
                            "uds_on_can_tx_id":{"extended":1,"id":0x18DAF11A}})))
            q=r.load_boot_profile(p)
            self.assertEqual(q["words"],(1,2,3,4))
            self.assertEqual(q["tx"],0x18DA1AF1)
            self.assertEqual(q["rx"],0x18DAF11A)
            self.assertTrue(q["dynamic"])
            cfg=json.loads(p.read_text())
            cfg["can_config"]["can_fd_enable"]=True
            p.write_text(json.dumps(cfg))
            with self.assertRaisesRegex(ValueError,"CAN FD enabled"):
                r.load_boot_profile(p)
            cfg["can_config"]["can_fd_enable"]=False
            cfg["sec_key_table"][1]["sec_key"]=[]
            p.write_text(json.dumps(cfg))
            with self.assertRaisesRegex(ValueError,"invalid boot level 1 key entry"):
                r.load_boot_profile(p)

    def programmer(self):
        fdr=((r.FDR_RANGE[0],bytes(0x4000)),)
        dst=tuple((a,bytes(b-a)) for a,b in image.FDS)
        can=Mock()
        record={}
        p=r.DstBootProgrammer(can,dict(tx=1,rx=2),fdr,dst,record,Mock())
        return p,record

    def test_reject_outside_regions(self):
        p,record=self.programmer()
        with self.assertRaises(ValueError):
            p.erase(0x80000000,0x4000)
        with self.assertRaises(ValueError):
            p.download(0x80060000,bytes(0x4000),32)
        p.can._exchange_payload.assert_not_called()
        self.assertFalse(record["flash_started"])

    def test_fdr_validation_failure_prevents_dst_erase(self):
        p,record=self.programmer()
        p.identify_and_unlock=Mock()
        p.erase=Mock()
        p.download=Mock()
        p.request=Mock(side_effect=RuntimeError("FDR refused"))
        with self.assertRaises(RuntimeError):
            p.program()
        p.erase.assert_called_once_with(r.FDR_RANGE[0],0x4000)
        self.assertFalse(record["flash_started"])

    def test_program_sequence_fdr_before_dst(self):
        p,record=self.programmer()
        calls=[]
        p.identify_and_unlock=Mock()
        p.erase=lambda a,n:calls.append(("erase",a))
        p.download=lambda a,d,pg:calls.append(("download",a))
        p.request=lambda data,prefix,*args,**kwargs:calls.append(("request",data)) or prefix
        p.program()
        self.assertEqual(calls,[
            ("erase",0x70104000),("download",0x70104000),("request",b"\x31\x01\xff\x01"),
            ("erase",0x801fc000),("erase",0x804fc000),
            ("download",0x801fc000),("download",0x804fc000),
            ("request",b"\x31\x01\xff\x01"),("request",b"\x11\x01")])
        self.assertEqual(record["dst_validation"],"PASS")
