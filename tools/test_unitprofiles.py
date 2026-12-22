"""One translation unit, one profile: the units table and its resolution.

The table tests need no compiler. The last one compiles the 16-byte function at 0x2fe460 (the body
tools/test_oracle_holes.py uses) under a fixture units table and skips without the private compiler and
retail image.
"""
import hashlib
import os
import tempfile
import unittest
from pathlib import Path

import unitprofiles
import verify
from test_oracle_holes import SOURCE, VA, retail_available

ROOT = Path(unitprofiles.ROOT)


def write_table(path, flags):
    """A units table for a fixture: {address: flag string}, each a unit of its own under the default MWCC."""
    compiler = Path(verify.MWCC_DEFAULT)
    rows = ["@compiler\tdefault\t%s\t%s\n" % (os.path.relpath(compiler, ROOT),
                                             hashlib.sha256(compiler.read_bytes()).hexdigest())]
    for va, text in sorted(flags.items()):
        plain, mode = unitprofiles.split_exceptions(text)
        rows.append("0x%08x\t0x%08x\tfixture_%x\tdefault\t%s\t%s\t\n" % (va, va + 4, va, plain, mode or "on"))
    Path(path).write_text("".join(rows))
    unitprofiles.load.cache_clear()


class Fixture(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.compiler = self.root / "mwcc.exe"
        self.compiler.write_bytes(b"compiler fixture")
        self.digest = hashlib.sha256(self.compiler.read_bytes()).hexdigest()
        self.units = self.root / "units.tsv"
        self.addCleanup(unitprofiles.load.cache_clear)

    def write_units(self, rows, compilers=None):
        head = "".join("@compiler\t%s\t%s\t%s\n" % c for c in (compilers or [("default", "mwcc.exe", self.digest)]))
        self.units.write_text(head + "".join(rows))
        unitprofiles.load.cache_clear()

    def resolve(self, va, default_flags="-O3 -Iinclude"):
        return unitprofiles.resolve(va, default_flags, "global.exe", units=str(self.units),
                                    root=self.root)


class TableTests(Fixture):
    def test_rows_resolve_by_address_with_an_exclusive_end(self):
        self.write_units(["0x00100000\t0x00100100\tfirst\tdefault\t-O3 -Iinclude\toff\tevidence\n",
                          "0x00100100\t0x00100200\tsecond\tdefault\t-O3,p -Iinclude\ton\t\n"])
        table = unitprofiles.load(str(self.units))
        self.assertEqual([u.name for u in table.units], ["first", "second"])
        self.assertEqual(unitprofiles.unit_for(0x1000f0, table).name, "first")
        self.assertEqual(unitprofiles.unit_for(0x100100, table).name, "second")
        self.assertIsNone(unitprofiles.unit_for(0x100200, table))
        self.assertIsNone(unitprofiles.unit_for(0xfffff, table))
        res = self.resolve(0x100010)
        self.assertEqual(res.profile, unitprofiles.Profile(str(self.compiler), "-O3 -Iinclude", "off"))
        self.assertEqual(unitprofiles.command_flags(res.profile), "-O3 -Iinclude -Cpp_exceptions off")
        on = self.resolve(0x100180).profile
        self.assertEqual(unitprofiles.command_flags(on), "-O3,p -Iinclude")

    def test_malformed_tables_are_rejected(self):
        bad = [
            ("0x00100000\t0x00100100\tu\tnope\t-O3\toff\t\n", "unknown compiler id"),
            ("0x00100000\t0x00100100\tu\tdefault\t-O3\tmaybe\t\n", "exceptions must be"),
            ("0x00100000\t0x00100100\tu\tdefault\t-O3\toff\t-\tevidence\n", "expected lo, hi"),
            ("0x00100100\t0x00100000\tu\tdefault\t-O3\toff\t\n", "inverted"),
            ("0x00100000\t0x00100100\ta\tdefault\t-O3\toff\t\n0x000000f0\t0x00100010\tb\tdefault\t-O3\toff\t\n", "overlap"),
        ]
        for row, message in bad:
            with self.subTest(row=row):
                with self.assertRaisesRegex(ValueError, message):
                    unitprofiles.parse("@compiler\tdefault\tmwcc.exe\t%s\n%s" % (self.digest, row))
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            unitprofiles.parse("@compiler\tdefault\tmwcc.exe\tnot-a-digest\n")
        with self.assertRaisesRegex(ValueError, "repository-relative"):
            unitprofiles.parse("@compiler\tdefault\t/abs/mwcc.exe\t%s\n" % self.digest)

    def test_missing_or_changed_compiler_never_falls_back(self):
        self.write_units(["0x00100000\t0x00100100\tu\tdefault\t-O3 -Iinclude\toff\t\n"])
        self.resolve(0x100010)
        self.compiler.write_bytes(b"another build")
        with self.assertRaisesRegex(ValueError, "SHA-256 mismatch"):
            self.resolve(0x100010)
        self.compiler.unlink()
        with self.assertRaisesRegex(ValueError, "required compiler missing"):
            self.resolve(0x100010)

    def test_units_path_follows_the_symbol_map(self):
        self.assertEqual(unitprofiles.units_path(None), str(ROOT / "config" / "SLUS-20836" / "units.tsv"))
        self.assertEqual(unitprofiles.units_path(str(ROOT / "config" / "SLUS-20836" / "symbols.txt")),
                         str(ROOT / "config" / "SLUS-20836" / "units.tsv"))
        symbols = self.root / "symbols.txt"
        symbols.write_text("")
        self.assertIsNone(unitprofiles.units_path(str(symbols)))
        self.units.write_text("")
        self.assertEqual(unitprofiles.units_path(str(symbols)), str(self.units))
        self.assertEqual(unitprofiles.units_path(str(symbols), explicit="x/units.tsv"), str(ROOT / "x" / "units.tsv"))


class ResolutionTests(Fixture):
    def test_outside_every_unit_the_callers_defaults_apply(self):
        self.write_units([])
        res = self.resolve(0x100010, "-O3 -Cpp_exceptions off -Iinclude")
        self.assertIsNone(res.unit)
        self.assertEqual(res.profile, unitprofiles.Profile(str(self.root / "global.exe"), "-O3 -Iinclude", "off"))

    def test_profile_key_changes_with_the_unit(self):
        self.write_units(["0x00100000\t0x00100100\tu\tdefault\t-O3 -Iinclude\toff\t\n"])
        args = dict(units=str(self.units), root=self.root)
        before = unitprofiles.profile_key(0x100010, "-O3 -Iinclude", "global.exe", **args)
        self.assertEqual(before, unitprofiles.profile_key(0x100010, "-O3 -Iinclude", "global.exe", **args))
        self.write_units(["0x00100000\t0x00100100\tu\tdefault\t-O3,p -Iinclude\toff\t\n"])
        self.assertNotEqual(before, unitprofiles.profile_key(0x100010, "-O3 -Iinclude", "global.exe", **args))


@unittest.skipUnless(retail_available(), "needs the private compiler and retail image")
class UnitProfileDecides(Fixture):
    """A function matches under its unit's profile or not at all."""

    def check(self, flags):
        source = self.root / "cand.c"
        source.write_text(SOURCE)
        ungrouped = self.root / "unit-objects.json"
        ungrouped.write_text("{}")
        write_table(self.units, {VA: flags})
        return verify.verify_one(VA, str(source), symbols=str(ROOT / "config" / "SLUS-20836" / "symbols.txt"),
                                 units=str(self.units), unit_objects=str(ungrouped))

    def test_the_right_flags_match_and_others_do_not(self):
        ok, report = self.check("-O3 -Iinclude -Cpp_exceptions off")
        self.assertTrue(ok, report)
        ok, report = self.check("-O0 -Iinclude -Cpp_exceptions off")
        self.assertFalse(ok)
        self.assertIn("cat=mismatch", report.partition("\n")[0])

    def test_a_changed_compiler_fails_before_compiling(self):
        self.write_units(["0x%08x\t0x%08x\tu\tdefault\t-O3\toff\t\n" % (VA, VA + 16)],
                         [("default", os.path.relpath(verify.MWCC_DEFAULT, ROOT), "0" * 64)])
        ok, report = verify.verify_one(VA, "absent-source.c", units=str(self.units),
                                       symbols=os.path.join(verify.ROOT, verify.SYMBOLS),
                                       unit_objects=str(self.root / "none.json"))
        self.assertFalse(ok)
        self.assertIn("compile failed: required compiler SHA-256 mismatch", report)


if __name__ == "__main__":
    unittest.main()
