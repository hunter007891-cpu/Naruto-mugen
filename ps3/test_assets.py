import unittest
from assets import rle8


class SpriteTests(unittest.TestCase):
    def test_mixed_run(self):
        self.assertEqual(rle8(bytes([0, 0x43, 89, 0x80]), 5), b'\x00YYY\x80')

    def test_invalid_size(self):
        for size in (2,4):
            with self.assertRaises(ValueError):
                rle8(bytes([0x43, 1]), size)


class LzTests(unittest.TestCase):
    def test_literals_and_overlapping_copy(self):
        from theme import lz5
        self.assertEqual(lz5(bytes([2,0x21,3,0]),5),bytes([1]*5))

    def test_long_run(self):
        from theme import lz5
        self.assertEqual(lz5(bytes([0,1,2]),10),bytes([1]*10))
