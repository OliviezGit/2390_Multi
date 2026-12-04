"""Synthetic tests of the observed APDB envelope and dynamic code coverage."""
import hashlib
import unittest
import zlib

from MATCH.Apdb import verify_apdb


def vi(n):
    out = bytearray()
    while n >= 128:
        out.append((n & 127) | 128)
        n >>= 7
    out.append(n)
    return bytes(out)


def descriptor(start, data):
    d = b'\x08'+vi(start)+b'\x10'+vi(len(data))+b'\x18'+vi(zlib.crc32(data))
    return b'\x4a'+vi(len(d))+d


class ApdbTests(unittest.TestCase):
    def setUp(self):
        self.regions = {'pflash_apdb':{'start':0x1000,'end':0x1100},
                        'pflash_app0':{'start':0x1100,'end':0x1200},
                        'pflash_taskcfg0':{'start':0x1200,'end':0x1300},
                        'pflash_fds0':{'start':0x1300,'end':0x1400},
                        'pflash_app2':{'start':0x2000,'end':0x2100},
                        'pflash_taskcfg2':{'start':0x2100,'end':0x2200}}
        self.image = dict(enumerate(b'abc',0x1100))
        self.image.update(enumerate(b'def',0x2000))
        self.payload = descriptor(0x1100,b'abc')+descriptor(0x2000,b'def')
        self.envelope(self.payload)

    def envelope(self,payload):
        self.image = {a:v for a,v in self.image.items() if not 0x1000<=a<0x1100}
        header = bytes(8)+len(payload).to_bytes(4,'little')+hashlib.sha256(payload).digest()
        self.image.update(enumerate(header+payload,0x1000))

    def test_valid_dynamic_ranges(self):
        r=verify_apdb(self.image,self.regions,'TTC2390')
        self.assertEqual(len(r['code_crc']),2)
        self.assertEqual(r['signature'],'NOT_VERIFIED')

    def test_message_corruption(self):
        self.image[0x102c] ^= 1
        with self.assertRaisesRegex(ValueError,'SHA256'):
            verify_apdb(self.image,self.regions,'TTC2390')

    def test_code_corruption(self):
        self.image[0x1100] ^= 1
        with self.assertRaisesRegex(ValueError,'CRC mismatch'):
            verify_apdb(self.image,self.regions,'TTC2390')

    def test_missing_descriptor(self):
        self.envelope(descriptor(0x1100,b'abc'))
        with self.assertRaisesRegex(ValueError,'descriptor count'):
            verify_apdb(self.image,self.regions,'TTC2390')

    def test_uncovered_code(self):
        self.image[0x1103]=0
        with self.assertRaisesRegex(ValueError,'outside declared'):
            verify_apdb(self.image,self.regions,'TTC2390')

    def test_fds_data(self):
        self.image[0x1300]=0
        with self.assertRaisesRegex(ValueError,'outside declared'):
            verify_apdb(self.image,self.regions,'TTC2390')

    def test_unknown_layout(self):
        with self.assertRaisesRegex(ValueError,'not verified'):
            verify_apdb(self.image,self.regions,'TTC2380')
