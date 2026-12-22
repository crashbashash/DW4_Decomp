#!/usr/bin/env python3
"""Tests of tools/vuasm.py: encodings another assembler (binutils' dvp-as) gave, branches, options and what it refuses,
and the renderer's programs against the label list in src/engine/p2vu1Symbols.cpp."""
import os
import re
import struct
import subprocess
import tempfile
import unittest

import buildcache
import vuasm

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROGRAMS = os.path.join(ROOT, "src", "engine", "gfx", "vu1", "programs.tsv")
SYMBOLS = os.path.join(ROOT, "src", "engine", "p2vu1Symbols.cpp")

# the pair, its upper word, its lower word
ENCODINGS = (
    ("ADD.xyzw VF01, VF02, VF03 NOP", 0x01e31068, 0x8000033c),
    ("MULAx.xyz ACC, VF05, VF10x LQ.xyzw VF06, 4(VI02)", 0x01ca29bc, 0x01e61004),
    ("MADDw.xw VF31, VF30, VF29w SQI.xy VF08, (VI09++)", 0x013df7cb, 0x8189437d),
    ("CLIPw.xyz VF05, VF05w DIV Q, VF00w, VF05w", 0x01c529ff, 0x81e503bc),
    ("FTOI4.xyz VF18, VF14 XGKICK VI15", 0x01d2717d, 0x80007efc),
    ("OPMULA.xyz ACC, VF09, VF19 FCAND VI01, 0x03ffff", 0x01d34afe, 0x2403ffff),
    ("NOP IADDIU VI04, VI00, 0x7fff", 0x000002ff, 0x11e407ff),
    ("NOP ISUBIU VI02, VI02, 4", 0x000002ff, 0x12021004),
    ("NOP IADDI VI13, VI07, -16", 0x000002ff, 0x800d3c32),
    ("NOP ISW.z VI12, 0x20(VI00)", 0x000002ff, 0x0a4c0020),
    ("NOP LQ.xyz VF23, -4(VI05)", 0x000002ff, 0x01d72ffc),
    ("NOP[E] NOP", 0x400002ff, 0x8000033c),
    ("MULq.xyz VF01, VF02, Q MTIR VI09, VF08x", 0x01c0105c, 0x800943fc),
    ("MAXi.w VF07, VF07, I LOI 255.0", 0x802039dd, 0x437f0000),
    ("NOP LOI 0x10000000", 0x800002ff, 0x10000000),
    ("NOP FSAND VI01, 0x802", 0x000002ff, 0x2c210002),
    ("NOP RSQRT Q, VF09x, VF14z", 0x000002ff, 0x810e4bbe),
    ("NOP JR VI04", 0x000002ff, 0x48002000),
    ("NOP MFP.xyzw VF12, P", 0x000002ff, 0x81ec067c),
    ("NOP ERLENG P, VF02", 0x000002ff, 0x81c0173f),
)

REFUSED = (
    ("FOO.xyzw VF01, VF02, VF03 NOP", "no upper instruction 'FOO'"),
    ("NOP ADD.xyzw VF01, VF02, VF03", "no lower instruction 'ADD'"),
    ("ADD.xyzw VF01, VF02 NOP", "expected ','"),
    ("ADD.xyzw VF32, VF02, VF03 NOP", "no register VF32"),
    ("ADD VF01, VF02, VF03 NOP", "needs its components"),
    ("ADD.zx VF01, VF02, VF03 NOP", "in this order"),
    ("ADD.xyz VF01, VF02, VF03", "the lower one is missing"),
    ("LQ.xyz VF01, 0(VI01) NOP", "it is a lower one"),
    ("NOP ADD.xyz VF01, VF02, VF03", "it is an upper one"),
    ("NOP FOO", "no lower instruction 'FOO'"),
    ("MUL.xyz VF01, VF02, VF03y NOP", "as in MULy"),
    ("ADD.x VF01, VF02, VF03 LQ.y VF01, 0(VI01)", "both instructions write VF01"),
    ("ADDx.xyzw VF01, VF02, VF03y NOP", "not the instruction's"),
    ("NOP IADDI VI01, VI01, 16", "16 is not between -16 and 15"),
    ("NOP IADDIU VI01, VI16, 1", "no register VI16"),
    ("NOP MTIR VI01, VF08", "one component"),
    ("NOP[Q] NOP", "no flag 'Q'"),
    ("NOP WAITQ NOP", "text left over"),
    ("NOP B nowhere", "no label nowhere"),
    ("NOP LQ.xyzw VF01, position(VI01)", "expected a number"),
)


class Pairs(unittest.TestCase):
    def test_encodings(self):
        for text, upper, lower in ENCODINGS:
            with self.subTest(text):
                self.assertEqual(vuasm.pair(text), (lower, upper))

    def test_component_of_a_named_register(self):
        self.assertEqual(vuasm.pair("NOP MTIR VI09, VF08[x]"), vuasm.pair("NOP MTIR VI09, VF08x"))
        self.assertEqual(vuasm.pair("MULAx.xyz ACC, VF05, VF10 NOP"), vuasm.pair("MULAx.xyz ACC, VF05, VF10x NOP"))

    def test_refused(self):
        for text, why in REFUSED:
            with self.subTest(text), self.assertRaisesRegex(vuasm.VuError, re.escape(why)):
                vuasm.pair(text)


class Sources(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = folder.name

    def write(self, name, text):
        path = os.path.join(self.folder, name)
        with open(path, "w") as handle:
            handle.write(text)
        return path

    def program(self, text, *options):
        return vuasm.Program(self.write("a.vsm", text), options)

    def words(self, text, *options):
        code = self.program(text, *options).code
        return list(struct.unpack("<%dI" % (len(code) // 4), code))

    def refused(self, text, why):
        with self.assertRaisesRegex(vuasm.VuError, why):
            self.program(text)

    def test_branches_count_from_the_delay_slot(self):
        words = self.words("top:\n NOP IBNE VI02, VI00, end\n NOP NOP\n NOP B top\n NOP NOP\nend:\n NOP BAL VI15, top\n")
        self.assertEqual([word & 0x7FF for word in words[0::2]], [3, 0x33C, 0x7FF & -3, 0x33C, 0x7FF & -5])
        self.assertEqual([word >> 25 for word in words[0::2]], [0x29, 0x40, 0x20, 0x40, 0x21])

    def test_a_branch_out_of_reach(self):
        self.refused("top:\n" + " NOP NOP\n" * 1024 + " NOP B top\n", "1025 pairs away|-1025")
        self.program("top:\n" + " NOP NOP\n" * 1023 + " NOP B top\n")

    def test_a_branch_behind_a_branch(self):
        self.refused("top:\n NOP B top\n NOP B top\n", r"a\.vsm:3: a branch behind a branch")
        self.program("top:\n NOP B top\n NOP NOP\n NOP B top\n NOP LOI 0x40000000\n")

    def test_options_choose_the_text(self):
        text = "#if A && !B\n NOP IADDIU VI01, VI00, 1\n#elif B || (A == 1)\n NOP IADDIU VI01, VI00, 2\n#else\n" \
               " NOP IADDIU VI01, VI00, 3\n#endif\n#ifdef C\n#define N 4\n NOP IADDIU VI01, VI00, N\n#endif\n"
        chosen = [[word & 0x7FF for word in self.words(text, *options)[0::2]] for options in ("A", "AB", "", "C")]
        self.assertEqual(chosen, [[1], [2], [3], [3, 4]])

    def test_names_and_comments(self):
        named = "#define pos VF05    /* a comment */\n#define ADD_IT ADDx.xyz VF01, pos, pos\n ADD_IT  NOP   ; pos\n"
        self.assertEqual(self.words(named), self.words(" ADDx.xyz VF01, VF05, VF05x NOP\n"))

    def test_align_fills_with_zero_words(self):
        self.assertEqual(self.words(" NOP NOP\n .align 4\n NOP NOP\n .align 4\n"),
                         [vuasm.LOWER_NOP, vuasm.UPPER_NOP, 0, 0] * 2)

    def test_errors_name_the_line(self):
        self.refused("\n NOP FOO\n", r"a\.vsm:2: no lower instruction 'FOO'")
        self.refused(" .word 0x1\n", "expected an instruction")
        self.refused(" .pair 0x1, 0x2\n", "expected an instruction")
        self.refused("a:\na:\n NOP NOP\n", "stands twice")
        self.refused("#define a 1\n#define a 2\n", "defined already")
        self.refused("#if A\n NOP NOP\n", "without its #endif")
        self.refused("#else\n", "#else without its #if")
        self.refused("#pragma once\n", "no directive #pragma")
        self.refused("#if A +\n#endif\n", "cannot read the condition")
        self.refused('#include "b.inc"\n', "no file")

    def test_an_image_joins_its_programs(self):
        self.write("one.vsm", "#if LONG\n NOP NOP\n NOP NOP\n#endif\n NOP[E] NOP\n#if !LONG\nvu1_entry_INSIDE:\n#endif\n NOP NOP\n NOP NOP\n")
        image = vuasm.Image(self.write("p.tsv", "# comment\none.vsm\t-\tA B\none.vsm\tLONG\tC\n"))
        self.assertEqual(len(image.code), 32 + 48)
        labels = image.labels
        self.assertEqual((labels["vu1_entry_A"], labels["vu1_end_B"], labels["vu1_entry_C"], labels["vu1_end_C"]), (0, 32, 32, 80))
        with self.assertRaisesRegex(vuasm.VuError, "vu1_entry_INSIDE stands twice"):
            vuasm.Image(self.write("p.tsv", "one.vsm\t-\tA\none.vsm\t-\tB\n"))
        with self.assertRaisesRegex(vuasm.VuError, "knows no option LARGE"):
            vuasm.Image(self.write("p.tsv", "one.vsm\tLARGE\tA\n"))

    def test_sources_stay_in_their_folder(self):
        for name in ("../one.vsm", "sub/one.vsm", "/one.vsm", "one.txt"):
            with self.subTest(name), self.assertRaisesRegex(vuasm.VuError, "same folder"):
                vuasm.Image(self.write("p.tsv", name + "\t-\tA\n"))
        for name in ('"../b.inc"', '"b.vsm"', "<b.inc>"):
            with self.subTest(name):
                self.refused("#include %s\n" % name, "same folder")

    def test_the_cache_key_follows_the_sources(self):
        source, listed = self.write("one.vsm", " NOP NOP\n"), self.write("programs.tsv", "one.vsm\t-\tA\n")
        keys = [buildcache.source_sha(listed)]
        self.write("one.vsm", " NOP NOP\n NOP NOP\n")
        keys.append(buildcache.source_sha(listed))
        os.remove(source)
        keys.append(buildcache.source_sha(listed))
        self.assertEqual(len(set(keys)), 3)

    def test_a_difference_names_program_and_line(self):
        self.write("one.vsm", " NOP NOP\n NOP NOP\n")
        self.write("two.vsm", "\n NOP NOP\n NOP IADDIU VI01, VI00, 1\n")
        image = vuasm.Image(self.write("p.tsv", "one.vsm\t-\tONE\ntwo.vsm\t-\tTWO\n"))
        self.assertIsNone(image.difference(image.code))
        other = bytearray(image.code)
        other[24] ^= 1
        self.assertRegex(image.difference(bytes(other)), r"^TWO \+ 0x8, .*two\.vsm:3 ")
        self.assertRegex(image.difference(image.code + b"\0" * 16), "32 bytes, where retail has 48")


class TheMicrocode(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = vuasm.Image(PROGRAMS)

    def test_labels_are_the_renderers(self):
        with open(SYMBOLS) as handle:
            table = handle.read()
        wanted = {}
        for kind, name, first, second in re.findall(
                r"^ +P2_VU1_(ENTRY|END|PROGRAM)\((\w+), (\d+)(?:, (\d+))?\)", table, re.M):
            if kind != "END":
                wanted["vu1_entry_" + name] = int(first)
            if kind != "ENTRY":
                wanted["vu1_end_" + name] = int(second or first)
        self.assertGreater(len(wanted), 400)
        # the list says nothing of where the marker ahead of the first program ends
        ours = {label: at for label, at in self.image.labels.items() if label != "vu1_end_UCODE_BEGIN"}
        self.assertEqual({label: (ours.get(label), wanted.get(label)) for label in ours.keys() | wanted.keys()
                          if ours.get(label) != wanted.get(label)}, {})

    def test_every_source_is_used(self):
        folder = os.path.dirname(PROGRAMS)
        self.assertEqual({os.path.basename(path) for path in self.image.files}, set(os.listdir(folder)))

    def test_every_condition_names_an_option(self):
        """A name that no program sets counts as 0, so a misspelt one would drop its lines without a word."""
        options = {option for _, given, _ in vuasm.program_rows(PROGRAMS) for option in given}
        for path in self.image.files:
            for line in vuasm.read(path).split("\n"):
                if re.match(r"\s*#(if|elif)\b", line):
                    with self.subTest(os.path.basename(path), line=line):
                        self.assertLessEqual(set(vuasm.WORD.findall(line)) - {"if", "elif"}, options)

    def test_the_object_defines_the_image(self):
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "a.o")
            with open(path, "wb") as handle:
                handle.write(vuasm.object_file(self.image.code))
            listed = subprocess.run(["readelf", "-WSs", path], capture_output=True, text=True, check=True)
        self.assertEqual(listed.stderr, "")
        self.assertRegex(listed.stdout, r"\.data +PROGBITS +0+ \w+ 01aa80 00 +WA +0 +0 128")
        self.assertRegex(listed.stdout, r"0+ +(?:109184|0x1aa80) OBJECT +GLOBAL DEFAULT +1 p2VuMicrocode")


if __name__ == "__main__":
    unittest.main()
