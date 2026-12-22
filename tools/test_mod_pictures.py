#!/usr/bin/env python3
"""mod_pictures.py: PNG files as painting programs write them, and the 256 colours of a picture on the disc."""
import os
import struct
import sys
import tempfile
import unittest
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_pictures


def png(width, height, depth, colours, rows, *more):
    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    return b"\x89PNG\r\n\x1a\n" + b"".join(chunk(kind, body) for kind, body in (
        (b"IHDR", struct.pack(">2I5B", width, height, depth, colours, 0, 0, 0)), *more,
        (b"IDAT", zlib.compress(rows)), (b"IEND", b"")))


class Reading(unittest.TestCase):
    def read(self, data):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "a.png")
            with open(path, "wb") as fh:
                fh.write(data)
            return mod_pictures.read_png(path)

    def test_each_row_filter_gives_the_same_grey_picture(self):
        # two pixels a row; the second row, 30 50, written once with each of the five filters
        for kind, row in ((0, (30, 50)), (1, (30, 20)), (2, (20, 30)), (3, (25, 25)), (4, (20, 20))):
            _w, _h, rgba = self.read(png(2, 2, 8, 0, bytes((0, 10, 20, kind) + row)))
            self.assertEqual(rgba, b"".join(bytes((v, v, v, 255)) for v in (10, 20, 30, 50)), "filter %d" % kind)

    def test_a_palette_with_four_bits_and_transparency(self):
        found = self.read(png(3, 1, 4, 3, bytes((0, 0x01, 0x20)), (b"PLTE", bytes(range(9))), (b"tRNS", b"\x07")))
        self.assertEqual(found, (3, 1, bytes((0, 1, 2, 7, 3, 4, 5, 255, 6, 7, 8, 255))))

    def test_sixteen_bits_are_refused(self):
        with self.assertRaisesRegex(ValueError, "8 bits"):
            self.read(png(1, 1, 16, 0, bytes(3)))


class Painting(unittest.TestCase):
    def test_all_256_colours_find_a_place_and_known_ones_keep_theirs(self):
        old = b"".join(bytes((i, 0, 0, 255)) for i in range(256))
        rgba = old[40:80] + b"".join(bytes((0, i, 9, 128)) for i in range(246))
        pixels, palette = mod_pictures.painted(old, rgba)
        self.assertEqual(pixels[:10], bytes(range(10, 20)))
        self.assertEqual(len(palette), 1024)
        self.assertEqual(b"".join(palette[4 * i:4 * i + 4] for i in pixels), rgba)


if __name__ == "__main__":
    unittest.main()
