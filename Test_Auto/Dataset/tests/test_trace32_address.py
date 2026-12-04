"""Offline regression for raw and typed PYRCL address results."""
import unittest
from types import SimpleNamespace
from ResolveSymbols import address_value

class Trace32AddressTest(unittest.TestCase):
    def test_address_forms(self):
        for raw in (0x70001234, SimpleNamespace(value=0x70001234),
                    "D:0x70001234", "D:70001234", "70001234h",
                    "1879052852."):
            with self.subTest(raw=raw):
                self.assertEqual(address_value(raw),0x70001234)

    def test_invalid_address(self):
        for raw in ("", "unknown", None):
            with self.assertRaises(ValueError):
                address_value(raw)
