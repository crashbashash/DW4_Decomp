#!/usr/bin/env python3
"""mod_sounds.py: a piece that went through the encoder sounds as before, and its loop is where the game looks for it."""
import math
import os
import shutil
import struct
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_sounds


@unittest.skipUnless(shutil.which("cc"), "needs a C compiler for this computer")
class Coding(unittest.TestCase):
    def setUp(self):
        self.count = 48000
        self.sound = [int(12000 * math.sin(i * f) + 9000 * math.sin(i * f * 3.7)) for i in range(self.count) for f in (.06, .09)]
        self.pcm = struct.pack("<%dh" % len(self.sound), *self.sound)

    def test_both_channels_come_back_nearly_as_they_were(self):
        head, pcm = mod_sounds.decoded(mod_sounds.encoded(self.pcm, 2, 48000, 500, None))
        self.assertEqual((head.channels, head.rate, head.samples, head.loop), (2, 48000, self.count, None))
        back = struct.unpack("<%dh" % len(self.sound), pcm)
        for channel in (0, 1):
            miss = sum((a - b) ** 2 for a, b in zip(self.sound[channel::2], back[channel::2]))
            self.assertLess(miss, sum(a * a for a in self.sound[channel::2]) / 1000)      # 30 dB

    def test_a_loop_starts_on_a_sector_and_the_file_ends_on_one(self):
        data = mod_sounds.encoded(self.pcm, 2, 48000, 500, (1000, 40001))
        self.assertEqual(mod_sounds.header(data).loop, (992, 40001))
        first, start, last, end = struct.unpack_from(">4I", data, 40)
        self.assertEqual((start % 2048, len(data) % 2048), (0, 0))
        self.assertEqual(start - mod_sounds.header(data).size, first // 32 * 36)
        self.assertEqual(struct.unpack_from(">2H", data, end), (0x8001, len(data) - end - 4))


class Loops(unittest.TestCase):
    def test_what_the_list_may_say(self):
        def wanted(first, last):
            return mod_sounds.wanted_loop({"from": first, "to": last}, 500)
        self.assertIsNone(wanted("", ""))
        self.assertEqual(wanted("32", "end"), (32, 500))
        self.assertEqual(wanted("0", "400"), (0, 400))
        for wrong in (("", "end"), ("0", "501"), ("400", "300"), ("x", "end")):
            with self.assertRaises(ValueError):
                wanted(*wrong)


if __name__ == "__main__":
    unittest.main()
