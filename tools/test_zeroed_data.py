"""The zeroed data behind the file image: linkgen allocates each unit's at its retail address, and linkcheck bounds it."""
import contextlib
import io
from pathlib import Path
import struct
import subprocess
import unittest

import linkcheck
import linkgen
import verify
from test_data_only_units import FLAGS, Fixture, image_with

SOURCE = "int fixture_table[3] = {1, 2, 3};\nstatic int fixture_state = -1;\nstatic int fixture_zeroed[6];\n"


class ZeroedData(Fixture):
    END = Fixture.DATA + 0x100          # the end of the file image; retail's memory runs on to TAIL
    ZEROED, TAIL = END + 8, END + 0x40

    def setUp(self):
        super().setUp()
        image = bytearray(image_with({self.CODE: bytes(64), self.DATA: struct.pack("<4i", 1, 2, 3, -1)}, self.END))
        size = self.END - verify.VADDR_BASE
        struct.pack_into("<I", image, 0x1c, 0x34)
        struct.pack_into("<HH", image, 0x2a, 32, 1)
        struct.pack_into("<8I", image, 0x34, 1, verify.FILE_BASE, verify.VADDR_BASE, verify.VADDR_BASE, size,
                         size + self.TAIL - self.END, 7, 16)
        self.image = self.root / "retail.elf"
        self.image.write_bytes(image)
        (self.root / "src" / "lib" / "fixture.c").write_text(SOURCE)
        self.group(data={"@data": hex(self.DATA), "@bss": hex(self.ZEROED)}, stripped=())
        compilers = [line for line in open(Path(verify.ROOT, "config", "SLUS-20836", "units.tsv"))
                     if line.startswith("@compiler\tee-gcc-2.9\t")]
        (self.root / "units.tsv").write_text(
            "".join(compilers) + "0x%08x\t0x%08x\tlib_fixture\tee-gcc-2.9\t%s\toff\t-\twhole file\n"
            % (self.DATA, self.DATA + 16, " ".join(FLAGS)))
        (self.root / "layout.txt").write_text(
            "%08x %06x data before\n%08x 000040 code fixture_code\n%08x %06x data after\n" % (
                verify.VADDR_BASE, self.CODE - verify.VADDR_BASE, self.CODE, self.CODE + 64, self.END - self.CODE - 64))

    def arguments(self):
        return ["--all", "--no-cache", "--layout", str(self.root / "layout.txt"), "--elf", str(self.image),
                "--symbols", str(self.symbols), "--unit-objects", str(self.registry),
                "--units", str(self.root / "units.tsv"), "--src", str(self.root / "src"),
                "--out", str(self.root / "objects"), "--ld", str(self.root / "link.ld"), "--jobs", "1"]

    def link(self, change=lambda script: script):
        script, linked, out = self.root / "link.ld", self.root / "linked.elf", io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            rc = linkgen.main(self.arguments())
        self.assertEqual(rc, 0, out.getvalue())
        script.write_text(change(script.read_text()))
        subprocess.run(["mipsel-linux-gnu-ld", "--no-warn-mismatch", "-G0", "-T", str(script), "-o", str(linked)],
                       check=True, capture_output=True)
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            rc = linkcheck.main([str(linked), "--retail", str(self.image), "--section-size",
                                 hex(self.END - verify.VADDR_BASE)])
        return rc, out.getvalue(), linked

    def test_it_is_allocated_at_its_address_and_holds_no_byte(self):
        rc, out, linked = self.link()
        self.assertEqual(rc, 0, out)
        self.assertIn("1 sections       24 bytes of the 0x%x..0x%x .bss" % (self.END, self.TAIL), out)
        self.assertIn("zeroed data: .bss 0x%x..0x%x as retail" % (self.END, self.TAIL), out)
        symbols, _ = verify.object_syms(str(self.root / "objects" / ("u_%08x_data.o" % self.DATA)))
        self.assertIn("fixture_zeroed", symbols)

    def test_a_run_that_may_take_no_retail_data_names_what_it_would(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            rc = linkgen.main(self.arguments() + ["--no-retail-data"])
        self.assertEqual(rc, 2)
        self.assertIn("data bytes at 0x%x" % (self.DATA + 16), out.getvalue())
        self.assertNotIn("data bytes at 0x%x\n" % self.DATA, out.getvalue())

    def test_a_link_without_it_or_of_another_size_is_refused(self):
        def without(script):
            lo = script.index("  .bss 0x")
            return script[:lo] + script[script.index("  }", lo) + 4:]
        rc, out, _linked = self.link(without)
        self.assertEqual(rc, 1)
        self.assertIn("REFUSED", out)
        rc, out, _linked = self.link(lambda script: script.replace(". = 0x%x;\n  }" % (self.TAIL - self.END),
                                                                   ". = 0x%x;\n  }" % (self.TAIL - self.END + 16)))
        self.assertEqual(rc, 1)
        self.assertIn("REFUSED", out)


if __name__ == "__main__":
    unittest.main()
