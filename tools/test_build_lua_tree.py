#!/usr/bin/env python3
"""scripts/build_lua_tree.py: the names and the notes above the scripts, and the notes inside them."""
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

    def read_inner(self, *rows, head="entry\tchunk\tline\ttext\tnote"):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "notes.tsv")
            with open(path, "w", encoding="utf-8") as fh:
                fh.write("".join(row + "\n" for row in (head, *rows)))
            return build_lua_tree.read_inner_notes(path, {179: ["", "if a then\n    b()\n\nend\n"], 1000: ["c()\n"]})

    def test_a_note_inside_belongs_to_a_line_that_still_reads_so(self):
        self.assertEqual(self.read_inner("179\t1\t1\tif a then\tAsks.", "179\t1\t2\tb()\tDoes it.", "1000\t0\t1\tc()\tGoes."),
                         {(179, 1): {1: "Asks.", 2: "Does it."}, (1000, 0): {1: "Goes."}})
        for rows in (["180\t0\t1\tc()\tNo such entry."], ["179\t2\t1\tc()\tNo such chunk."],
                     ["179\t1\t5\tend\tNo such line."], ["179\t1\t0\tend\tNo such line."],
                     ["179\t1\t1\tb()\tAnother line's text."], ["179\t1\t3\t\tAn empty line."],
                     ["179\t1\t2\tb()\t"], ["179\t1\t2\tb()\tNot \u2014 ASCII."], ["179\t1\t2\tb()"],
                     ["179\t1\t2\tb()\tOnce.", "179\t1\t2\tb()\tTwice."],
                     ["179\t1\t2\tb()\tFirst.", "179\t1\t1\tif a then\tOut of order."]):
            with self.subTest(rows=rows), self.assertRaises(SystemExit):
                self.read_inner(*rows)
        with self.assertRaises(SystemExit):
            self.read_inner(head="entry\tchunk\tline\tnote")

    def test_a_note_inside_stands_above_its_line_with_its_indentation(self):
        text = "if a then\n    b()\nend\n"
        self.assertEqual(build_lua_tree.with_inner_notes(text, {2: "Does it."}),
                         "if a then\n    -- Does it.\n    b()\nend\n")
        self.assertEqual(build_lua_tree.with_inner_notes(text, {1: "Asks."}), "\n-- Asks.\n" + text)
        self.assertEqual(build_lua_tree.with_inner_notes(text, None), text)
        long = build_lua_tree.with_inner_notes(text, {2: "word " * 60}).splitlines()
        self.assertTrue(all(len(line) <= 118 for line in long))
        self.assertTrue(all(line.startswith("    -- word") for line in long[1:-2]))

    def test_the_tree_has_names_and_the_notes_of_both_tables(self):
        chunks = {entry: lua_tree.chunks(entry) for entry in lua_tree.stage_dirs()}
        notes = build_lua_tree.read_notes(os.path.join(ROOT, build_lua_tree.NOTES), {e: len(c) for e, c in chunks.items()})
        bare = {}
        for entry, held in chunks.items():
            for chunk, path in held:
                with open(path, encoding="utf-8") as fh:
                    lines = fh.read().split("\n")[:-1]
                size = next((n for n, line in enumerate(lines) if not line.startswith("--")), len(lines))
                above = "".join(line + "\n" for line in lines[:size])
                names = re.match(r"(?:--(?: \w+\.lua,?)+\n)+", above)
                self.assertTrue(names, path)
                self.assertEqual(above[names.end():], build_lua_tree.comment(notes.get((entry, chunk), "")), path)
                inside = "".join(line + "\n" for line in lines[size:])
                code = [line for line in lines[size:] if not re.match(" *--", line)]
                if len(code) > 1 and not code[0]:  # only a note on the first line has an empty one before it
                    del code[0]
                bare.setdefault(entry, []).append("".join(line + "\n" for line in code))
                held[chunk] = (path, inside)
        inner_notes = build_lua_tree.read_inner_notes(os.path.join(ROOT, build_lua_tree.INNER_NOTES), bare)
        for entry, held in chunks.items():
            for chunk, (path, inside) in enumerate(held):
                self.assertEqual(
                    inside, build_lua_tree.with_inner_notes(bare[entry][chunk], inner_notes.get((entry, chunk))), path)


if __name__ == "__main__":
    unittest.main()
