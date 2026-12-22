#!/usr/bin/env python3
"""Planted mistakes are found, what the EE's compilers accept is not taken for one, and a reason silences only its place."""
import os
import shutil
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lint
import project


@unittest.skipUnless(shutil.which("clang"), "clang is not installed")
class Lint(unittest.TestCase):
    def lint(self, text, name="src/game/a.cpp", reasons=(), version=project.DEFAULT_VERSION):
        with tempfile.TemporaryDirectory() as root:
            for folder in (os.path.dirname(name), "include", "config/" + project.DEFAULT_VERSION):
                os.makedirs(os.path.join(root, folder))
            with open(os.path.join(root, name), "w") as fh:
                fh.write(text)
            return lint.check(root, [name], version, list(reasons))[0]

    def assertFound(self, line, words, text, **how):
        found = self.lint(text, **how)
        self.assertEqual(len(found), 1, found)
        self.assertRegex(found[0], r":%d: .*%s" % (line, words))

    def test_missing_return(self):
        self.assertFound(3, "return-type", "int f(int a)\n{\n}\n")

    def test_value_read_before_it_is_set(self):
        self.assertFound(4, "'b'", "int f(int a)\n{\n    int b;\n    if (a) b = 1;\n    return b;\n}\n")

    def test_array_too_short(self):
        self.assertFound(4, "array-bounds", "void f()\n{\n    int a[4];\n    a[4] = 1;\n}\n")

    def test_format_knows_the_size_of_long(self):
        text = "extern \"C\" int printf(const char *, ...);\nvoid f(long a)\n{\n    printf(\"%s\", a);\n}\n"
        self.assertFound(4, "format", text)
        self.assertEqual(self.lint(text.replace("%s", "%ld")), [])

    def test_jump_over_a_declaration_cannot_be_compiled(self):
        self.assertFound(8, "cannot be compiled", "int f(int a)\n{\n    switch (a) {\n    case 0:\n        int b = a;\n        return b;\n"
                         "        break;\n    case 1:\n        return 1;\n    }\n    return 0;\n}\n")

    def test_what_assembly_sets_is_set(self):
        text = "int f(int a)\n{\n    int b;\n    int c;\n    asm(\"move %0, %1\"\n        : \"=r\"(b) : \"r\"(a));\n    return b;\n}\n"
        self.assertEqual(self.lint(text), [])
        self.assertFound(7, "'c'", text.replace("return b", "return c"))

    def test_an_mwcc_block_and_an_asm_function(self):
        self.assertEqual(self.lint("asm int g(int a)\n{\n    move v0, a0\n    jr ra\n}\nint f(int a)\n{\n    int b;\n    asm {\n"
                                   "        lw b, 0(a)\n    }\n    return b + g(a);\n}\n"), [])

    def test_a_reason_silences_its_place_only(self):
        text = "int f(int a)\n{\n}\n"
        self.assertEqual(self.lint(text, reasons=[("return-type", "src/game/a.cpp", "}", "why")]), [])
        self.assertFound(3, "return-type", text, reasons=[("return-type", "src/game/b.cpp", "}", "why")])

    def test_each_version_is_read_as_its_own(self):
        text = "#define VERSION_EUR 2\nint f()\n{\n#if VERSION == VERSION_EUR\n    return 1;\n#endif\n}\n"
        self.assertEqual(self.lint(text, version="SLES-53405"), [])
        self.assertFound(7, "return-type", text)


if __name__ == "__main__":
    unittest.main()
