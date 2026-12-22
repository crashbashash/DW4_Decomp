"""Tests for tools/asmsources.py: an assembly source in src/ needs the owner's approval row."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asmsources  # noqa: E402
import units  # noqa: E402

TWO = """\t.set\tnoreorder
/* first */
\t.globl\tone
one:
\tjr\t$31
\tnop
/* second, with a .globl in a comment: .globl one */
\t.globl\ttwo
two:
\tjr\t$31
\tnop
"""


class AssemblySources(unittest.TestCase):
    def setUp(self):
        self.dir = self.enterContext(tempfile.TemporaryDirectory())
        self.src = os.path.join(self.dir, "src")
        os.makedirs(self.src)
        self.path = os.path.join(self.src, "pair.S")
        open(self.path, "w").write(TWO)

    def test_definitions(self):
        self.assertEqual(asmsources.definitions(TWO), ["one", "two"])

    def test_unapproved_file_is_refused(self):
        with self.assertRaisesRegex(ValueError, "does not approve"):
            asmsources.approved_definitions(self.path, root=self.dir, table={})

    def test_row_for_another_file_is_refused(self):
        table = {"one": ("src/other.S", "#x"), "two": ("src/pair.S", "#x")}
        with self.assertRaisesRegex(ValueError, "approved .* for src/other.S"):
            asmsources.approved_definitions(self.path, root=self.dir, table=table)

    def test_approved_file(self):
        table = {"one": ("src/pair.S", "#x"), "two": ("src/pair.S", "#x")}
        self.assertEqual(asmsources.approved_definitions(self.path, root=self.dir, table=table), ["one", "two"])

    def test_extract_keeps_one_function_and_the_lines(self):
        out = asmsources.extract(TWO, "two")
        self.assertEqual(out.count("\n"), TWO.count("\n"))
        self.assertEqual(asmsources.definitions(out), ["two"])
        self.assertIn(".set\tnoreorder", out)

    def test_macros(self):
        text = ("#define CLEAR \\\n\tli\t$2, 0; \\\n\tli\t$3, 0\n"
                "#define SYSCALL(name, number) \\\n\t.globl name; \\\n\tname: li $3, number; \\\n\tsyscall\n"
                "\tnop\nSYSCALL(three, 3)\nSYSCALL(_four, -4)\n" + TWO)
        self.assertEqual(asmsources.definitions(text), ["three", "_four", "one", "two"])
        out = asmsources.extract(text, "_four")
        self.assertEqual(asmsources.definitions(out), ["_four"])
        self.assertEqual(out.count("\n"), text.count("\n"))
        self.assertIn("\tli\t$3, 0\n", out)         # a macro's instructions stay, the loose one goes
        self.assertNotIn("nop", out)

    def test_table_rows(self):
        table = os.path.join(self.dir, "t.tsv")
        open(table, "w").write("# comment\none\tsrc/pair.S\t#evidence\n")
        self.assertEqual(asmsources.load(table), {"one": ("src/pair.S", "#evidence")})
        open(table, "a").write("one\tsrc/pair.S\t#again\n")
        with self.assertRaisesRegex(ValueError, "listed twice"):
            asmsources.load(table)

    def test_scan_refuses_unapproved(self):
        with self.assertRaisesRegex(ValueError, "does not approve"):
            units.scan(self.src)


class VuSources(unittest.TestCase):
    """The owner's exception: VU assembly in one folder, every file of it in the image, the image of the approved size."""
    # the names apart from their components, or this file would be refused itself
    PAIR = "    %s.xyzw ACC, row0, position        %s.xyzw row1, 1(matrix)\n" % ("MULAx", "LQ")

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = folder.name

    def write(self, path, text):
        full = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "w") as handle:
            handle.write(text)
        return full

    def problems(self, *files):
        return asmsources.vu_problems(files, self.root)

    def folder(self, pairs):
        self.write(asmsources.VU_PROGRAMS, "one.vsm\t-\tONE\n")
        self.write(asmsources.VU_FOLDER + "one.vsm", '#include "mem.inc"\n' + " NOP NOP\n" * pairs)
        self.write(asmsources.VU_FOLDER + "mem.inc", "#define A 1\n")
        return [asmsources.VU_FOLDER + name for name in ("programs.tsv", "one.vsm", "mem.inc")]

    def test_vu_code_under_any_name_is_refused(self):
        for path in ("src/engine/a.vsm", "src/engine/a.inc", "src/a.c", "include/a.h", "docs/a.md", "data/a.txt", "tools/a.py"):
            self.write(path, "first line\n" + self.PAIR)
            with self.subTest(path):
                self.assertEqual(self.problems(path), ["%s:2: VU assembly outside src/engine/gfx/vu1/" % path])
        self.write("a.txt", "  %s.xyzw vf01, 0(vi02)\n" % "lq")
        self.assertEqual(len(self.problems("a.txt")), 1)

    def test_an_empty_vsm_is_refused_by_its_name(self):
        self.write("src/a.vsm", "")
        self.assertEqual(len(self.problems("src/a.vsm")), 1)
        with self.assertRaisesRegex(ValueError, "outside"):
            asmsources.check_vu_source(os.path.join(self.root, "src/a.vsm"), self.root)

    def test_other_text_passes(self):
        self.write("src/a.c", 'v.xyz = w.x, u; __asm__("vmulax.xyzw $ACC, $vf4, $vf8x\\n lqc2 $vf4, 0(%0)");\n')
        self.write("docs/a.md", "`p.xyz * M`, and ADD.x is a mnemonic\n")
        self.assertEqual(self.problems("src/a.c", "docs/a.md", "gone.txt"), [])

    def test_the_folder_holds_the_approved_image_and_nothing_else(self):
        files = self.folder(asmsources.VU_BYTES // 8)
        self.assertEqual(self.problems(*files), [])
        self.assertRegex(self.problems(*files[:2])[0], "mem.inc: used by a VU1 program, but not in the repository")
        self.write(asmsources.VU_FOLDER + "notes.txt", "x")
        self.assertRegex(self.problems(*files, asmsources.VU_FOLDER + "notes.txt")[0], "notes.txt: no VU1 program")

    def test_a_larger_image_is_refused(self):
        files = self.folder(asmsources.VU_BYTES // 8 + 2)
        self.assertRegex(self.problems(*files)[0], "gives 109200 bytes; the owner approved 109184")

    def test_only_the_approved_list_is_built(self):
        row = {asmsources.VU_SYMBOL: (asmsources.VU_PROGRAMS, "#a")}
        asmsources.check_vu_programs(os.path.join(self.root, asmsources.VU_PROGRAMS), self.root, row)
        for path, table in ((asmsources.VU_PROGRAMS, {}), ("src/other/programs.tsv", row),
                            ("src/other/programs.tsv", {asmsources.VU_SYMBOL: ("src/other/programs.tsv", "#a")})):
            with self.subTest(path), self.assertRaisesRegex(ValueError, "approves"):
                asmsources.check_vu_programs(os.path.join(self.root, path), self.root, table)


if __name__ == "__main__":
    unittest.main()
