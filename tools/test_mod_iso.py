#!/usr/bin/env python3
"""mod_iso.py puts an executable of any length into a copy of a disc and moves nothing but it."""
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_iso
from extract_iso import Iso, SECTOR, build_test_iso


class ModIso(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.disc = os.path.join(self.tmp.name, "disc.iso")
        self.files = {"SYSTEM.CNF": b"BOOT2 = cdrom0:\\GAME.ELF;1\n", "GAME.ELF": b"E" * 5000, "DATA.BIN": b"D" * 3000,
                      "OUTER.DAT": bytes(20 * SECTOR)}
        build_test_iso(self.disc, self.files)

    def put(self, data):
        with open(self.disc, "r+b") as disc:
            mod_iso.put_program(disc, "GAME.ELF", data)

    def read(self):
        disc = Iso(self.disc)
        try:
            return {name: (entry["lba"], disc.read(entry["lba"], -(-entry["size"] // SECTOR))[:entry["size"]])
                    for name, entry in disc.walk()}
        finally:
            disc.f.close()

    def test_an_executable_that_fits_stays_where_it_is(self):
        before = self.read()
        self.put(b"N" * (3 * SECTOR))
        after = self.read()
        self.assertEqual(after.pop("GAME.ELF"), (before.pop("GAME.ELF")[0], b"N" * (3 * SECTOR)))
        self.assertEqual(after, before)

    def test_a_longer_one_takes_the_end_of_the_filler(self):
        before, size = self.read(), os.path.getsize(self.disc)
        self.put(b"N" * (3 * SECTOR + 1))
        after = self.read()
        filler, _zeros = before["OUTER.DAT"]
        self.assertEqual(after["GAME.ELF"], (filler + 16, b"N" * (3 * SECTOR + 1)))
        self.assertEqual(after["OUTER.DAT"], (filler, bytes(16 * SECTOR)))
        self.assertEqual(after["DATA.BIN"], before["DATA.BIN"])
        self.assertEqual(os.path.getsize(self.disc), size)

    def test_one_that_is_longer_than_the_filler_is_refused(self):
        before = self.read()
        with self.assertRaises(SystemExit):
            self.put(bytes(20 * SECTOR))
        self.assertEqual(self.read(), before)


if __name__ == "__main__":
    unittest.main()
