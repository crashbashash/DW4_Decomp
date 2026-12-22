#!/usr/bin/env python3
"""scripts/build_lua_tree.py: the names and the notes of data/script-notes.tsv above the scripts."""
import os
import re
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import build_lua_tree
import lua_tree


class Notes(unittest.TestCase):
    def read(self, *rows, head="entry\tchunk\tnote"):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "notes.tsv")
            with open(path, "w", encoding="utf-8") as fh:
                fh.write("".join(row + "\n" for row in (head, *rows)))
            return build_lua_tree.read_notes(path, {179: 2, 1000: 1})

    def test_a_note_belongs_to_its_entry_and_chunk(self):
        self.assertEqual(self.read("179\t1\tOpens a door.", "1000\t0\tA chest."),
                         {(179, 1): "Opens a door.", (1000, 0): "A chest."})

    def test_a_row_that_fits_no_script_or_says_nothing_is_refused(self):
        for rows in (["180\t0\tNo such entry."], ["179\t2\tNo such chunk."], ["179\t0\t"], ["179\t0\t "], ["179\t0"],
                     ["179\t0\tA column\ttoo many."], ["179\t0\tNot \u2014 ASCII."], [""],
                     ["179\t1\tOnce.", "179\t1\tTwice."], ["1000\t0\tFirst.", "179\t0\tOut of order."]):
            with self.subTest(rows=rows), self.assertRaises(SystemExit):
                self.read(*rows)
        with self.assertRaises(SystemExit):
            self.read(head="179\t0\tNo line with the names of the columns.")

    def test_every_line_of_a_note_is_a_comment_of_118_columns_at_most(self):
        note = "word " * 60 + "x" * 130
        lines = build_lua_tree.comment(note).splitlines()
        self.assertGreater(len(lines), 2)
        self.assertEqual(" ".join(line[3:] for line in lines), note)
        for line in lines:
            self.assertTrue(line.startswith("-- "))
            self.assertTrue(len(line) <= 118 or " " not in line[3:])
        self.assertEqual(build_lua_tree.comment(""), "")

    def test_the_tree_has_names_and_the_notes_of_the_table(self):
        chunks = {entry: lua_tree.chunks(entry) for entry in lua_tree.stage_dirs()}
        notes = build_lua_tree.read_notes(os.path.join(ROOT, build_lua_tree.NOTES), {e: len(c) for e, c in chunks.items()})
        for entry, held in chunks.items():
            for chunk, path in held:
                with open(path, encoding="utf-8") as fh:
                    text = fh.read()
                above = "".join(line + "\n" for line in text.splitlines() if line.startswith("--"))
                names = re.match(r"(?:--(?: \w+\.lua,?)+\n)+", above)
                self.assertTrue(names, path)
                self.assertEqual(above[names.end():], build_lua_tree.comment(notes.get((entry, chunk), "")), path)


if __name__ == "__main__":
    unittest.main()
