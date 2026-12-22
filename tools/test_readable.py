#!/usr/bin/env python3
"""Tests of the readability gate (tools/readable.py) and of what its `fields` test finds: source that makes the right bytes and
reaches a field by its number."""
import contextlib
import io
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress  # noqa: E402
import readable  # noqa: E402


class Fields(unittest.TestCase):
    """`_lastSelected = selected;` of a radio group, and the ways to write it that make the same bytes."""

    def failures(self, statement, before="", signature="int *words, void *data"):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "a.cpp")
            with open(path, "w") as handle:
                handle.write("%s\nvoid Group_Set(Group *self, int selected, %s) {\n    %s\n}\n" % (before, signature, statement))
            with mock.patch.object(progress.declarations, "index", return_value=mock.Mock(bad_names=lambda _path: {})), \
                    mock.patch.object(progress.declarations, "used_bad", return_value=False):
                return progress.readable_failures("Group_Set", path, {})

    def test_a_named_member_is_fine(self):
        self.assertEqual(self.failures("self->_lastSelected = selected;"), [])

    def test_a_pointer_plus_a_number(self):
        self.assertEqual(self.failures("*(int *)((char *)self + 24) = selected;"), ["fields"])

    def test_a_number_behind_a_cast(self):
        for statement in ("((int *)self)[6] = selected;", "((unsigned int *)self)[0x6] = selected;", "( (int *) self->_model.p )[ 2 ] = 1;",
                          "((int *)data)[6] = selected;", "((void **)self)[6] = 0;"):
            with self.subTest(statement):
                self.assertEqual(self.failures(statement), ["fields"])

    def test_an_index_that_is_no_number_is_no_field(self):
        self.assertEqual(self.failures("((int *)self->_data)[selected] = 1;"), [])

    def test_numbers_read_as_another_kind_of_number(self):
        for before, statement in (("", "((float *)words)[5] = 1.0f;"),
                                  ("", "unsigned int *p, *q; q = 0; ((float *)q)[5] = 1.0f;"),
                                  ("", "unsigned short width = 0; ((unsigned char *)&width)[1] = 2;"),
                                  ("typedef unsigned short Half;", "Half swapped; ((unsigned char *)&swapped)[1] = 2;"),
                                  ("float g_scale[4];", "((int *)g_scale)[3] = 0;")):
            with self.subTest(statement):
                self.assertEqual(self.failures(statement, before), [])

    def test_the_nearest_declaration_decides(self):
        self.assertEqual(self.failures("Tag *tag = 0; ((int *)tag)[1] = 0;", "int tag;"), ["fields"])

    def test_a_struct_made_of_padding(self):
        view = "struct Selected { char pad[24]; int last; };"
        use = "((struct Selected *)self)->last = selected;"
        self.assertEqual(self.failures(view + " " + use), ["fields"])
        self.assertEqual(self.failures(use, view), ["fields"])
        self.assertEqual(self.failures("((Selected *)self)->last = selected;",
                                       "typedef struct { char p0[24]; int last; } Selected;"), ["fields"])

    def test_a_struct_with_some_padding_is_a_type(self):
        header = "struct Header { char pad0[7]; unsigned char units; unsigned char codec; char pad9[2]; int size; };"
        self.assertEqual(self.failures("Header *header = 0; header->size = selected;", header), [])

    def test_a_padding_struct_spoils_only_the_functions_that_name_it(self):
        self.assertEqual(self.failures("self->_lastSelected = selected;", "struct Selected { char pad[24]; int last; };"), [])


class Nested(unittest.TestCase):
    def test_a_nested_class_is_found_by_its_last_name(self):
        text = "class Database::Token {\npublic:\n    int _kind;\n};\nclass Database {\n    class Token;\n    int _count;\n};\n"
        bodies = progress._class_bodies(text)
        self.assertIn("_kind", bodies["Token"][0])
        self.assertNotIn("_kind", bodies["Database"][0])


class Gate(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = os.path.join(folder.name, "readable-baseline.tsv")

    @staticmethod
    def failed(**tests):
        return {name: (os.path.join(progress.ROOT, "src", "a.cpp"), found) for name, found in tests.items()}

    def record(self, failed, recorded=None, reason=None):
        with contextlib.redirect_stdout(io.StringIO()):
            return readable.record(failed, recorded, reason, self.path)

    def test_the_line_and_the_verdict(self):
        old = self.failed(One=["fields"], Two=["name", "types"])
        self.assertEqual(self.record(old), 0)
        recorded = readable.load(self.path)
        self.assertEqual(readable.compare(old, 50, recorded),
                         (0, ["readable: 2 of 50 matched functions fail the readability test, baseline 2  OK"]))
        code, lines = readable.compare(dict(old, **self.failed(Three=["fields"])), 50, recorded)
        self.assertEqual((code, lines), (1, ["readable: new: Three (src/a.cpp): fields",
                                             "readable: 3 of 50 matched functions fail the readability test, baseline 2  REFUSED"]))

    def test_a_fall_passes_and_asks_to_be_recorded(self):
        self.record(self.failed(One=["fields"], Two=["name"]))
        code, lines = readable.compare(self.failed(One=["fields"]), 50, readable.load(self.path))
        self.assertEqual(code, 0)
        self.assertTrue(lines[-1].endswith("baseline 2  OK, record it with make readable-baseline"), lines)

    def test_a_mended_function_does_not_hide_a_spoiled_one(self):
        self.record(self.failed(One=["fields"]))
        code, lines = readable.compare(self.failed(Two=["fields"]), 50, readable.load(self.path))
        self.assertEqual((code, lines[0]), (0, "readable: new: Two (src/a.cpp): fields"))

    def test_a_rise_is_recorded_only_with_a_reason_that_stays(self):
        one, two = self.failed(One=["fields"]), self.failed(One=["fields"], Two=["name"])
        self.record(one)
        self.assertEqual(self.record(two, readable.load(self.path)), 1)
        self.assertEqual(len(readable.load(self.path)[0]), 1)
        self.assertEqual(self.record(two, readable.load(self.path), "a new test"), 0)
        self.assertEqual(self.record(one, readable.load(self.path)), 0)
        self.assertEqual(readable.load(self.path), ({"One": "fields"}, ["1 to 2: a new test"]))

    def test_an_empty_baseline_refuses_the_first_failure(self):
        self.record({})
        self.assertEqual(readable.compare({}, 50, readable.load(self.path))[0], 0)
        self.assertEqual(readable.compare(self.failed(One=["fields"]), 50, readable.load(self.path))[0], 1)

    def test_nothing_measured_is_no_pass(self):
        self.assertEqual(readable.compare({}, 0, ({}, []))[0], 1)
        self.assertEqual(readable.compare({}, 50, None)[0], 1)


if __name__ == "__main__":
    unittest.main()
