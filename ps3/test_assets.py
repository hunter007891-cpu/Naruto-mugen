import unittest
from assets import rle8


class SpriteTests(unittest.TestCase):
    def test_mixed_run(self):
        self.assertEqual(rle8(bytes([0, 0x43, 89, 0x80]), 5), b'\x00YYY\x80')

    def test_invalid_size(self):
        for size in (2,4):
            with self.assertRaises(ValueError):
                rle8(bytes([0x43, 1]), size)
