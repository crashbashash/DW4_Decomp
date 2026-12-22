#!/usr/bin/env python3
"""The debt ratchet tracks readability without refusing a byte-matching change."""
import contextlib
import io
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress
import reflectedclasses  # noqa: E402


def state(**rises):
    counters = {k: 10 for k, _ in progress.DEBT_COUNTERS}
    counters.update(rises)
    return {"debt": {"counters": counters,
                     "baseline": {k: {"value": 10, "reason": None} for k, _ in progress.DEBT_COUNTERS}},
            "categories": {"recorded": True, "warning": None}}


def quiet(fn, *args):
    with contextlib.redirect_stdout(io.StringIO()):
        return fn(*args)


class ReadableAssembly(unittest.TestCase):
    def measure(self, name, category):
        progress._READABLE.clear()
        self.addCleanup(progress._READABLE.clear)
        return progress.readable([(0x100000, 16, name)], {name: "src/newlib/memchr.S"},
                                 {0x100000: (category,)})

    def test_a_named_approved_source_is_readable(self):
        result = self.measure("memchr", "assembly")
        self.assertEqual((result["names"], result["bytes"], result["matched_functions"]), ({"memchr"}, 16, 1))

    def test_an_unnamed_approved_source_is_not(self):
        result = self.measure("FUN_00100000", "assembly")
        self.assertEqual((result["names"], result["failing"]["name"]["functions"]), (set(), 1))

    def test_an_asm_body_is_not_counted(self):
        result = self.measure("memchr", "asm-body")
        self.assertEqual((result["names"], result["matched_functions"]), (set(), 0))


class Ratchet(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        patch = mock.patch.object(progress, "DEBT_BASELINE", os.path.join(folder.name, "baseline.json"))
        patch.start()
        self.addCleanup(patch.stop)

    def test_readability_counters_may_rise(self):
        d = state(**{k: 99 for k in progress.READABILITY_COUNTERS})
        self.assertEqual(quiet(progress.debt_check, d), 0)

    def test_a_correctness_counter_still_refuses(self):
        d = state(**{"mismatch.functions": 11})
        self.assertEqual(quiet(progress.debt_check, d), 1)

    def test_recording_a_readability_rise_needs_no_reason(self):
        d = state(**{k: 99 for k in progress.READABILITY_COUNTERS})
        self.assertNotEqual(quiet(progress.debt_record, d, None), 1)

    def test_recording_a_correctness_rise_needs_a_reason(self):
        d = state(**{"mismatch.functions": 11})
        self.assertEqual(quiet(progress.debt_record, d, None), 1)

    def test_a_new_reason_keeps_the_earlier_one_and_skips_readability(self):
        import json
        d = state(**{"mismatch.functions": 11, "fun_dat_refs": 12})
        d["debt"]["baseline"]["mismatch.functions"]["reason"] = "first"
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            progress.debt_record(d, "second")
        saved = json.load(open(progress.DEBT_BASELINE))["counters"]
        self.assertEqual(saved["mismatch.functions"], {"value": 11, "reason": "first second"})
        self.assertEqual(saved["fun_dat_refs"], 12)
        said = {line.split()[1]: line for line in output.getvalue().splitlines() if "(+" in line}
        self.assertIn("reason recorded", said["mismatch.functions"])
        self.assertNotIn("reason recorded", said["fun_dat_refs"])

    def test_a_stale_category_table_asks_for_a_check_run(self):
        # NearMiss4's tree: data/check-categories.tsv had 20463 rows for 20464 decompiled units (a function added
        # since the last check), and --debt-check listed every counter the table gives as rising or unavailable
        table = os.path.join(os.path.dirname(progress.DEBT_BASELINE), "check-categories.tsv")
        with open(table, "w") as fh:
            fh.write("# va\tname\tcategory\tdiagnostic\n00100000\tone\tmatch\t-\n")
        with mock.patch.object(progress, "CATEGORIES_TSV", table):
            categories = progress.categorise([(0x100000, 8, "one"), (0x100008, 8, "two")])
        d = state(**dict({k: None for k in progress.CATEGORY_COUNTERS}, **{"unmatched.functions": 11}))
        d["categories"] = categories
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(progress.debt_check(d), 1)
        text = out.getvalue()
        self.assertIn("data/check-categories.tsv", text)
        self.assertIn("check.py", text)
        for k in progress.CATEGORY_COUNTERS:
            self.assertNotIn(k, text)
        self.assertIn("unmatched.functions", text)      # a counter the table does not give is still checked


class Publishing(unittest.TestCase):
    """progress.py with no flag prints and writes nothing (ImageConvert's bare run rewrote PROGRESS.md and
    docs/progress.json, which it then reverted); --write (`make progress`) writes them."""

    def test_only_write_writes(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        paths = {name: os.path.join(folder.name, name) for name in ("PROGRESS.md", "progress.json", "README.md")}
        with open(paths["README.md"], "w") as fh:
            fh.write("<!-- progress:start -->old<!-- progress:end -->\n")
        bytes_ = dict(fully_matched=1, total=4, matched=2, assembly=0, functions_assembly=0, functions_asm_body=0,
                      asm_body=0)
        d = {"functions": dict(fully_matched=1, total=2, matched=1), "code_bytes": bytes_,
             "link": {"linked_pct": 55.0}, "data_bytes": {"matched_pct": 40.0, "alignment_pct": 10.0}, "categories": {"recorded": True}}
        with mock.patch.multiple(progress, collect=lambda: d, render_md=lambda d: "page\n",
                                 readme_block=lambda d: "<!-- progress:start -->new<!-- progress:end -->",
                                 PROGRESS_MD=paths["PROGRESS.md"], PROGRESS_JSON=paths["progress.json"],
                                 README=paths["README.md"]):
            self.assertEqual(quiet(progress.main, []), 0)
            self.assertFalse(os.path.exists(paths["PROGRESS.md"]) or os.path.exists(paths["progress.json"]))
            self.assertIn("old", open(paths["README.md"]).read())
            self.assertEqual(quiet(progress.main, ["--write"]), 0)
            self.assertEqual(open(paths["PROGRESS.md"]).read(), "page\n")
            self.assertTrue(os.path.exists(paths["progress.json"]))
            self.assertIn("new", open(paths["README.md"]).read())


class FreeMethods(unittest.TestCase):
    def test_class_named_functions_of_cpp_units_count(self):
        syms = [(0x100, 16, "igTransformSource_Update"), (0x110, 8, "igTransformSource_GetMeta"), (0x120, 4, "p2SetViewport"),
                (0x130, 4, "Gap__Sg__igTransformSource__vfunc_21"), (0x140, 4, "igTransformSource_Helper"),
                (0x150, 4, "FUN_00100150"), (0x160, 4, "__dt__17igTransformSourceFv")]
        paths = {"igTransformSource_Update": "src/engine/sg/Sg.cpp", "igTransformSource_GetMeta": "src/engine/sg/Sg.cpp",
                 "p2SetViewport": "src/cri/sfdply.c", "Gap__Sg__igTransformSource__vfunc_21": "src/engine/sg/Sg.cpp",
                 "igTransformSource_Helper": "src/cri/sfdply.c", "FUN_00100150": "src/engine/sg/Sg.cpp",
                 "__dt__17igTransformSourceFv": "src/engine/sg/Sg.cpp"}
        # free functions only in C++ units, named for a known class; slot-named virtuals apart
        self.assertEqual(progress.method_shaped(syms, paths, {"igTransformSource"}), (2, 24, 1))

    def test_source_accuracy_counts_the_stand_ins(self):
        root = self.enterContext(tempfile.TemporaryDirectory())
        os.makedirs(os.path.join(root, "src", "engine"))
        os.makedirs(os.path.join(root, "src", "third_party"))
        os.makedirs(os.path.join(root, "include", "dw4", "support"))
        open(os.path.join(root, "src", "engine", "igNode_tail2.inc"), "w").write(
            "/* matching construct: sweep — order */\n"
            "struct igNodeDispatchView { virtual void d0(); virtual void d1(); virtual int vX(int); };\n"
            "struct ListView { int f12; char pad[4]; };\n"
            "extern \"C\" const char text_hello[];\n"
            "int igNode_GetMetaObject(void) { return 0; }\n"
            "int igNode_Update(void) { return 0; }\n")
        open(os.path.join(root, "src", "third_party", "x.c"), "w").write("struct AView { int f4; };\n")
        open(os.path.join(root, "include", "dw4", "support", "igNode.h"), "w").write(
            "/* 16 bytes */\n"
            "class igNode : public igObject {\npublic:\n"
            "    int _parent;                                   /* +8 */\n"
            "    int _count;                                    /* +12 */\n};\n")
        os.makedirs(os.path.join(root, "data"))
        open(os.path.join(root, "data", "class-fields.tsv"), "w").write(
            "igNode\t_parent\t8\tigObjectRefMetaField\tint\nigNode\t_count\t12\tigIntMetaField\tint\n")
        with mock.patch.object(progress, "ROOT", root), mock.patch.object(progress, "SRC", os.path.join(root, "src")):
            c = progress.source_accuracy()
        self.assertEqual(c, {"virtual_views.types": 1, "virtual_views.slots": 3, "boilerplate.functions": 1,
                             "layout.tail_fragments": 1, "matching_constructs": 1, "views.local": 1,
                             "members.offset_named": 1, "strings.externs": 1, "reflected.untyped_refs": 1})

    def test_a_typed_field_is_not_an_untyped_reference(self):
        root = self.enterContext(tempfile.TemporaryDirectory())
        os.makedirs(os.path.join(root, "data"))
        open(os.path.join(root, "data", "class-fields.tsv"), "w").write(
            "igRenderer\t_visualContext\t8\tigObjectRefMetaField\nigOther\t_visualContext\t8\tigObjectRefMetaField\n")
        path = os.path.join(root, "igRenderer.h")
        open(path, "w").write(
            "/* 12 bytes */\n"
            "class igRenderer : public igObject {\npublic:\n"
            "    igSmartPointer<igVisualContext> _visualContext; /* +8 */\n};\n"
            "/* 12 bytes */\n"
            "class igOther : public igObject {\npublic:\n"
            "    int _visualContext;                            /* +8 */\n};\n")
        self.assertEqual(progress.untyped_refs(reflectedclasses.load(path, root)), 1)


class Covered(unittest.TestCase):
    def test_a_byte_two_spans_hold_counts_once(self):
        # the alignment between two jump tables of one function lay in the function's span and among the gaps:
        # the link's retail data came out as -236 bytes
        self.assertEqual(progress.covered([(0x10, 0x40), (0x20, 0x24)]), 0x30)
        self.assertEqual(progress.covered([(0x20, 0x30), (0x10, 0x28), (0x40, 0x44)], start=0x18), 0x1C)


class Versions(unittest.TestCase):
    def test_a_versions_check_reaches_its_row_of_the_table(self):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "versions.tsv")
            with open(path, "w") as fh:
                fh.write("# id\nSLUS-20836\tUSA\tFebruary 2005\t-\t\t\nSLES-53405\tEurope\tJuly 2005\ta library\t\t\n")
            d = {"functions": {"fully_matched": 3, "total": 4}, "categories": {"recorded": True}}
            with mock.patch.object(progress, "VERSIONS_TSV", path), mock.patch("builtins.print"):
                self.assertEqual([row[2] for row in progress.version_rows(d)],
                                 ["3 of 4 functions match", "not checked yet"])
                self.assertEqual(progress.record_version("SLES-53405", None), 1)
                rows = {16: ("match", "-"), 32: ("assembly", "-"), 48: ("mismatch", "x")}
                progress.record_version("SLES-53405", rows, [(16, 4, "a"), (32, 4, "b"), (48, 4, "c")])
                self.assertEqual(progress.version_rows(d)[1][2], "2 of 3 functions match")
                rows[48] = ("match", "-")
                progress.record_version("SLES-53405", rows, [(16, 4, "a"), (32, 4, "b"), (48, 4, "c")])
                self.assertEqual(progress.version_rows(d)[1][2], "complete: all 3 functions match")
                self.assertEqual(progress.version_rows(d)[0][2], "3 of 4 functions match")


if __name__ == "__main__":
    unittest.main()
