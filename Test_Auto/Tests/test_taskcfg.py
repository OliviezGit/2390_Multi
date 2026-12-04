"""Offline regression of the MATCH tasklist CRC verification."""
import unittest
import zlib
from MATCH.TaskCfg import verify_taskcfg


class TaskCfgTests(unittest.TestCase):
    def setUp(self):
        self.start = 0x1000
        self.body = bytes(range(32))
        self.raw = zlib.crc32(self.body).to_bytes(4, 'little') + self.body
        self.image = dict(enumerate(self.raw, self.start))
        self.regions = {'pflash_taskcfg0': {'start':self.start, 'end':self.start+len(self.raw)}}

    def test_valid(self):
        results, explained = verify_taskcfg(self.image, self.regions)
        self.assertEqual(results['pflash_taskcfg0']['status'], 'PASS')
        self.assertEqual(explained, set(range(self.start,self.start+4)))

    def test_corrupt_crc(self):
        self.image[self.start] ^= 1
        results, explained = verify_taskcfg(self.image, self.regions)
        self.assertEqual(results['pflash_taskcfg0']['status'], 'REVIEW')
        self.assertFalse(explained)

    def test_corrupt_body(self):
        self.image[self.start+4] ^= 1
        results, explained = verify_taskcfg(self.image, self.regions)
        self.assertEqual(results['pflash_taskcfg0']['status'], 'REVIEW')
        self.assertFalse(explained)

    def test_hole(self):
        del self.image[self.start+4]
        results, explained = verify_taskcfg(self.image, self.regions)
        self.assertEqual(results['pflash_taskcfg0']['missing'], 1)
        self.assertFalse(explained)

    def test_no_taskcfg(self):
        self.assertEqual(verify_taskcfg(self.image, {}), ({}, set()))


if __name__ == '__main__':
    unittest.main()
