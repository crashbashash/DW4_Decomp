#!/usr/bin/env python3
"""mod_archive.py: an archive whose files follow each other without a gap."""
import io
import os
import struct
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_archive
from extract_iso import SECTOR


class ArchivePlaces(unittest.TestCase):
    def setUp(self):
        self.contents = [b"A" * 100, b"B" * (SECTOR + 1), b"C" * SECTOR, b"names"]
        at, places, body = SECTOR, [], b""
        for content in self.contents:
            places.append((at + len(body), len(content)))
            body += content + bytes(-len(content) % SECTOR)
        head = b"AFS\0" + struct.pack("<I", 3) + b"".join(struct.pack("<II", *place) for place in places)
        self.before = bytes(SECTOR) + head.ljust(SECTOR, b"\0") + body      # the archive starts at the second sector

    def rewritten(self, new, start=None):
        source, target = io.BytesIO(self.before), io.BytesIO(self.before)
        archive = mod_archive.Archive(source, 1)
        moved = mod_archive.put(archive, target, {1: new}, start)
        after = mod_archive.Archive(target, 1 if start is None else start // SECTOR)
        for (at, size), (following, _size) in zip(after.files, after.files[1:]):
            self.assertEqual(following, -(-(at + size) // SECTOR) * SECTOR)
        self.assertEqual([after.read(i) for i in range(4)], [self.contents[0], new] + self.contents[2:])
        return moved

    def test_a_file_that_keeps_its_sectors_moves_nothing(self):
        self.assertEqual(self.rewritten(b"N" * (2 * SECTOR)), 0)

    def test_a_longer_file_moves_all_behind_it(self):
        self.assertEqual(self.rewritten(b"N" * (4 * SECTOR + 7)), 3 * SECTOR)

    def test_a_shorter_file_leaves_no_gap(self):
        self.assertEqual(self.rewritten(b"N" * 5), -SECTOR)

    def test_an_archive_that_begins_later_keeps_its_files(self):
        self.assertEqual(self.rewritten(b"N" * (4 * SECTOR + 7), 6 * SECTOR), 3 * SECTOR)


if __name__ == "__main__":
    unittest.main()
