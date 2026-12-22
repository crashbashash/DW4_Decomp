"""A file with one function builds without -ffunction-sections: its data still gets a name the link can rename."""
import contextlib
import io
import json
import shutil
import struct
import unittest
from unittest import mock

import eegcc_compile
import linkgen
import unitobjects
import verify
from test_data_only_units import COMPILER, Fixture, image_with

SOURCE = "static const int fixture_words[2] = {7, 11};\nint fixture_code(int i) { return fixture_words[i]; }\n"
FLAGS = ["-O2", "-G0"]


class SingleFunction(Fixture):
    def setUp(self):
        super().setUp()
        self.source, self.obj = self.root / "src" / "lib" / "fixture_code.c", self.root / "unit.o"
        self.source.write_text(SOURCE)
        self.assertEqual(eegcc_compile.main([COMPILER, *FLAGS, str(self.source), str(self.obj)]), 0)
        syms, _ = verify.object_syms(str(self.obj))
        section, _value, size = syms["fixture_code"]
        code = bytearray(verify.object_section(str(self.obj), ".text", section)[:size])
        for _section, offset, kind, _name, addend in verify.object_relocs(str(self.obj), target_section=section):
            word, = struct.unpack_from("<I", code, offset)
            address = self.DATA + addend
            half = (address + 0x8000) >> 16 if kind == 5 else address & 0xffff
            struct.pack_into("<I", code, offset, word & 0xffff0000 | half)
        self.image = self.root / "retail.elf"
        self.image.write_bytes(image_with({self.CODE: bytes(code), self.DATA: struct.pack("<2i", 7, 11)}, self.DATA + 0x100))
        self.symbols.write_text(f"{self.CODE:08x} {size:06x} fixture_code\n")
        self.registry.write_text(json.dumps({hex(self.CODE): {
            "whole_file": True, "symbol": "fixture_code", "emitted": {}, "data": {"@rodata": hex(self.DATA)}}}))
        unitobjects.load.cache_clear()
        self.unit = unitobjects.group_for(self.CODE, self.registry)

    def test_a_kept_body_reaches_its_constants_by_address(self):
        ok, report, records = self.verify(self.obj, self.unit)
        self.assertTrue(ok, report)
        body, data = self.root / "body.o", self.root / "data.o"
        shutil.copyfile(self.obj, body)
        verify.isolate_emitted_body(str(body), self.CODE, records, self.unit, str(self.symbols), source=str(self.obj))
        self.assertEqual({row[3] for row in verify.object_relocs(str(body))}, {"DAT_%08x" % self.DATA})
        verify.isolate_unit_data(str(self.obj), str(data), records, self.unit, str(self.symbols),
                                 {section: address for section, (address, *_rest) in records.data_placements.items()})
        self.assertEqual(verify.object_section(str(data), ".dw4_data_%08x" % self.DATA), struct.pack("<2i", 7, 11))

    def test_a_failed_unit_fails_a_range_run_and_says_why(self):
        layout, units = self.root / "layout.txt", self.root / "units.tsv"
        size = int(self.symbols.read_text().split()[1], 16)
        layout.write_text("%08x %06x code fixture_code\n" % (self.CODE, size))
        compilers = [line for line in open(verify.ROOT + "/config/SLUS-20836/units.tsv")
                     if line.startswith("@compiler\tee-gcc-2.9\t")]
        units.write_text("".join(compilers) + "0x%08x\t0x%08x\tlib_fixture\tee-gcc-2.9\t%s\toff\t-\twhole file\n"
                         % (self.CODE, self.CODE + size, " ".join(FLAGS)))
        arguments = ["--all", "--no-cache", "--layout", str(layout), "--elf", str(self.image), "--symbols", str(self.symbols),
                     "--unit-objects", str(self.registry), "--units", str(units), "--src", str(self.root / "src"),
                     "--out", str(self.root / "objects"), "--ld", str(self.root / "link.ld"), "--jobs", "1",
                     "--unit-range", "%x:%x" % (self.CODE, self.CODE + size)]

        def run():
            out = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                rc = linkgen.main(arguments)
            return rc, out.getvalue()
        rc, out = run()
        self.assertEqual(rc, 0, out)
        failure = verify.subprocess.CalledProcessError(1, ["objcopy"], stderr=b"symbol required but not present")
        with mock.patch.object(verify, "isolate_emitted_body", side_effect=failure):
            rc, out = run()
        self.assertEqual(rc, 2, out)
        self.assertIn("symbol required but not present", out)


if __name__ == "__main__":
    unittest.main()
