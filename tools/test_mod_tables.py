#!/usr/bin/env python3
"""mod_tables.py: a cell comes back as it was, and a file with mistakes is refused with their lines."""
import os
import sys
import tempfile
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_tables
from mod_archive import ModError

KINDS = {"NAME": "string", "PRICE": "short", "REACH": "float", "SOLD": "bool"}
ORIGINAL = {"0": {"NAME": "Axe \\ \u03b1\r\nheavy", "PRICE": 196, "REACH": 0.1, "SOLD": True},
            "1": {"NAME": 'the "Sword"\t', "PRICE": -1, "REACH": 2.0, "SOLD": False}}
ORIGINAL["0"]["REACH"] = mod_tables.parsed("0.1", "float", ())      # as a 32-bit number, like the disc's
SIGNS = set(map(chr, range(32, 127))) | set("\u03b1\r\n\t")


class Cells(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = os.path.join(folder.name, "weapon.tsv")
        mod_tables.write_file(self.path, ["line"] + list(KINDS), [
            [line] + [mod_tables.written(cells[c], kind) for c, kind in KINDS.items()] for line, cells in ORIGINAL.items()])

    def changed(self, old="", new=""):
        with open(self.path, encoding="utf-8", newline="") as fh:
            text = fh.read()
        self.assertIn(old, text)
        with open(self.path, "w", encoding="utf-8", newline="") as fh:
            fh.write(text.replace(old, new, 1))
        return mod_tables.changed_cells(self.path, "line", KINDS, ORIGINAL, SIGNS)

    def test_a_file_as_written_changes_nothing(self):
        self.assertEqual(self.changed(), {})

    def test_an_edited_value_and_text_are_found(self):
        self.assertEqual(self.changed("196", "250"), {("0", "PRICE"): 250})
        self.assertEqual(self.changed("heavy", "light\\nand"), {("0", "PRICE"): 250,
                                                               ("0", "NAME"): "Axe \\ \u03b1\r\nlight\nand"})

    def test_lines_in_another_order_or_missing_change_nothing(self):
        with open(self.path, encoding="utf-8", newline="") as fh:
            header, _first, second = fh.read().splitlines()
        with open(self.path, "w", encoding="utf-8", newline="") as fh:
            fh.write("%s\n%s\n" % (header, second))
        self.assertEqual(self.changed(), {})

    def test_what_does_not_fit_is_refused_with_its_line(self):
        for old, new, told in (("196", "40000", "line 2: PRICE: 40000 does not fit"),
                               ("40000", "cheap", "line 2: PRICE: `cheap` is not a whole number"),
                               ("heavy", "\u65e5", "line 2: NAME: the sign"),
                               ("\n1\t", "\n7\t", "line 3: line `7` is not on the disc"),
                               ("PRICE", "PRIZE", "line 1: the columns are")):
            with self.assertRaises(ModError) as caught:
                self.changed(old, new)
            self.assertIn(told, str(caught.exception))


class Languages(unittest.TestCase):
    def test_columns_that_differ_are_split_and_the_others_are_not(self):
        disc = mod_tables.Tables.__new__(mod_tables.Tables)
        disc.languages, disc.columns = ("eng", "ger"), {}
        columns = [("PRICE", "short"), ("NAME", "string")]
        found = disc.side_by_side("weapon", [(columns, [[5, "Axe"]]), (columns, [[5, "Axt"]])])
        self.assertEqual(found, ([("PRICE", "short"), ("NAME_eng", "string"), ("NAME_ger", "string")], [[5, "Axe", "Axt"]]))
        self.assertEqual(disc.columns, {("weapon", "NAME_eng"): ("NAME", "eng"), ("weapon", "NAME_ger"): ("NAME", "ger")})

    def test_accented_letters_have_the_codes_the_european_font_draws(self):
        database = mod_tables.igb_database
        self.addCleanup(database.LETTERS.clear)
        database.accents()
        self.assertEqual(database.as_bytes("Halc\u00f3n \u03b1"), b"Halc\x88\xc5n \x83\xbf")
        self.assertEqual(database.text(mock.Mock(**{"name.encode.return_value": b"Halc\x88\xc5n"})), "Halc\u00f3n")


if __name__ == "__main__":
    unittest.main()
