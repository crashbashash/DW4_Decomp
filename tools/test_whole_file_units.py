"""Whole-file units: a stock source compiled whole, its data compared with retail."""
import collections
import contextlib
import dataclasses
import io
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest import mock

import cc
import compiler_names
import eegcc_compile
import exceptions
import unitobjects
import unitprofiles
import units
import verify
import whole_file_rows

SOURCE = '''
char *fixture_keep(v)
    int v;
{
    return v ? "kept string" : 0;
}

char *fixture_drop(v)
    int v;
{
    return v ? "dropped string" : 0;
}

char *fixture_second(a)
    int a;
{
    return a ? 0 : "kept string";
}
'''


class Overlay(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.registry = self.root / "objects.json"
        self.symbols = self.root / "symbols.txt"
        self.symbols.write_text("00180000 000010 one\n00180100 000010 two\n")

    def load(self, row):
        self.registry.write_text(json.dumps({"0x00180000": row}))
        unitobjects.load.cache_clear()
        return unitobjects.load(self.registry)

    def test_a_lone_function_needs_no_other_row(self):
        group, = self.load({"whole_file": True})
        self.assertTrue(group.whole_file)

    def test_stripped_names_need_not_be_destructors(self):
        group, = self.load({"whole_file": True, "stripped": ["zError"]})
        self.assertEqual(group.stripped, ("zError",))
        with self.assertRaisesRegex(ValueError, "destructor"):
            self.load({"emitted": {"two": "0x00180100"}, "stripped": ["zError"]})

    def test_data_belongs_to_a_whole_file_unit(self):
        group, = self.load({"whole_file": True, "data": {"inflate_mask": "0x00190000"}, "anon": ["0x00190010"]})
        self.assertEqual((group.data, group.anon), ((("inflate_mask", 0x190000),), (0x190010,)))
        for field, value in (("data", {"inflate_mask": "0x00190000"}), ("anon", ["0x00190010"])):
            with self.assertRaises(ValueError):
                self.load({"emitted": {"two": "0x00180100"}, field: value})

    def test_a_datum_can_start_on_any_byte(self):
        group, = self.load({"whole_file": True, "data": {"inflate_mask": "0x00190001"}, "anon": ["0x00190003"]})
        self.assertEqual((group.data, group.anon), ((("inflate_mask", 0x190001),), (0x190003,)))

    def test_a_numbered_label_is_listed_by_address_only(self):
        for label in ("@45", "watchNames$14", "@GUARD@translation$16608"):
            with self.assertRaisesRegex(ValueError, f"data row {re.escape(label)} is a numbered compiler label"):
                self.load({"whole_file": True, "data": {label: "0x00190000"}})
        self.assertEqual(self.load({"whole_file": True, "data": {"@rodata": "0x00190000"}})[0].anon, ())
        for anon in (["0x00190010", "0x00190000"], ["0x00190000", "0x00190000"], [0x190000]):
            with self.assertRaises(ValueError):
                self.load({"whole_file": True, "anon": anon})

    def test_ifdef_alternatives_are_one_definition(self):
        (self.root / "lib.c").write_text("#ifdef A\nint one(void) { return 1; }\n#else\n"
                                         "int one(void) { return 2; }\n#endif\n")
        scan = dict(symbols=str(self.symbols), unit_objects=str(self.registry))
        self.assertEqual(units.scan(str(self.root), **scan), {"one": str(self.root / "lib.c")})
        (self.root / "other.c").write_text("int one(void) { return 3; }\n")
        with self.assertRaisesRegex(ValueError, "already defined"):
            units.scan(str(self.root), **scan)

    def test_a_whole_file_is_never_split(self):
        source = self.root / "lib.c"
        source.write_text("int one(a)\nint a;\n{ return a; }\nint two(void) { return 2; }\n")
        self.load({"whole_file": True, "emitted": {"two": "0x00180100"}})
        path, temporary = units.standalone(str(source), "two", symbols=str(self.symbols),
                                           unit_objects=str(self.registry))
        self.assertEqual((path, temporary), (str(source), None))

    def test_members_may_share_the_owners_file_only(self):
        self.load({"whole_file": True, "emitted": {"two": "0x00180100"}})
        arguments = dict(symbols=str(self.symbols), path=str(self.registry))
        self.assertEqual(unitobjects.augment_sources({"one": "a.c", "two": "a.c"}, **arguments),
                         {"one": "a.c", "two": "a.c"})
        with self.assertRaisesRegex(ValueError, "explicit and emitted"):
            unitobjects.augment_sources({"one": "a.c", "two": "b.c"}, **arguments)
        # a name only `static` overloads define elsewhere (a C++ forwarder) goes to the emitting unit
        self.assertEqual(unitobjects.augment_sources({"one": "a.c", "two": "b.c"}, overridable={"two"},
                                                     **arguments), {"one": "a.c", "two": "a.c"})

    def test_a_row_places_one_static_initializer(self):
        with self.assertRaisesRegex(ValueError, "one static initializer"):
            self.load({"whole_file": True,
                       "emitted": {"__sinit_gfx.cpp": "0x00180100", "__sinit_gfx2.cpp": "0x00180200"}})

    # IGBFile's core row (0x2b5d50) once igInfoList became a member class: the C igInfoList_GetElementType was left
    # beside the member, compiled at its retail start, while the member's body, the same bytes, became a duplicate
    ELEMENT_META = "getElementType__Q33Gap4Core33igTObjectList<Q33Gap4Core6igInfo>CFv"

    def test_a_function_given_two_bodies_names_them(self):
        with self.assertRaises(ValueError) as caught:
            self.load({"whole_file": True, "emitted": {"igInfoList_GetElementType": "0x00331be0"},
                       "duplicates": {self.ELEMENT_META: "0x00331be0"}})
        for named in ("0x00331be0", "igInfoList_GetElementType", self.ELEMENT_META):
            self.assertIn(named, str(caught.exception))

    def test_a_function_two_rows_place_names_both_rows(self):
        self.registry.write_text(json.dumps({"0x00180000": {"emitted": {"two": "0x00180100"}},
                                             "0x00180100": {"emitted": {"three": "0x00180200"}}}))
        unitobjects.load.cache_clear()
        self.addCleanup(unitobjects.load.cache_clear)
        with self.assertRaises(ValueError) as caught:
            unitobjects.load(self.registry)
        for named in ("0x00180100", "two", "row 0x00180000", "row 0x00180100"):
            self.assertIn(named, str(caught.exception))


class Objects(unittest.TestCase):
    OWNER, MEMBER, DATA, DROPPED, DROPPED_DATA = 0x180000, 0x180100, 0x180200, 0x180300, 0x180400

    def setUp(self):
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, verify.MWCC_DEFAULT)):
            self.skipTest("private compiler unavailable")
        if not shutil.which("mipsel-linux-gnu-ld"):
            self.skipTest("GNU MIPS tools unavailable")
        self.temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.obj = self.compile(SOURCE, "fixture")
        syms, _ = verify.object_syms(str(self.obj))
        headers = verify.elf_section_headers(str(self.obj))
        kept = syms["fixture_keep"][0]
        self.datum = next(r[3] for r in verify.object_relocs(str(self.obj), target_section=kept)
                          if r[3].startswith("@"))
        dropped = next(r[3] for r in verify.object_relocs(str(self.obj), target_section=syms["fixture_drop"][0])
                       if r[3].startswith("@"))
        self.text = verify.object_section(str(self.obj), ".data", syms[self.datum][0])
        # Link the object with GNU ld, without the verifier, for the bytes retail would hold.
        placed = {"fixture_keep": self.OWNER, "fixture_second": self.MEMBER, self.datum: self.DATA,
                  "fixture_drop": self.DROPPED, dropped: self.DROPPED_DATA}
        linked = self.root / "linked.o"
        shutil.copyfile(self.obj, linked)
        names = {syms[name][0]: f".place{syms[name][0]}" for name in placed}
        verify.rename_object_sections(str(linked), names)
        script = self.root / "fixture.ld"
        rows = [f".out{syms[name][0]} 0x{address:x} : {{ *({names[syms[name][0]]}) }}"
                for name, address in placed.items()]
        script.write_text("SECTIONS {\n" + "\n".join(rows) + "\n/DISCARD/ : { *(.mwcats) *(.comment) *(.reginfo) } }\n")
        out = self.root / "fixture.out"
        subprocess.run(["mipsel-linux-gnu-ld", "--no-warn-mismatch", "-T", str(script), str(linked),
                        "-o", str(out)], check=True, capture_output=True)
        image = bytearray([0xa5]) * (0x180500 - verify.VADDR_BASE + verify.FILE_BASE)
        for name in ("fixture_keep", "fixture_second", self.datum):
            section = syms[name][0]
            body = verify.object_section(str(out), f".out{section}")
            start = placed[name] - verify.VADDR_BASE + verify.FILE_BASE
            image[start:start + len(body)] = body
        image[:6] = b"\x7fELF\x01\x01"
        reginfo = len(image)
        image.extend(struct.pack("<6I", 0, 0, 0, 0, 0, 0x210000))
        strings = b"\0.shstrtab\0.reginfo\0"
        strings_at = len(image)
        image.extend(strings)
        image.extend(b"\0" * (-len(image) % 4))
        shoff = len(image)
        image.extend(bytes(40))
        image.extend(struct.pack("<10I", 1, 3, 0, 0, strings_at, len(strings), 0, 0, 1, 0))
        image.extend(struct.pack("<10I", 11, 0x70000006, 0, 0, reginfo, 24, 0, 0, 4, 0))
        struct.pack_into("<I", image, 0x20, shoff)
        struct.pack_into("<HHH", image, 0x2e, 40, 3, 1)
        self.image = self.root / "fixture.elf"
        self.image.write_bytes(image)
        self.image_bytes = bytes(image)
        self.symbols = self.root / "symbols.txt"
        self.symbols.write_text(f"{self.OWNER:08x} {syms['fixture_keep'][2]:06x} fixture_keep\n"
                                f"{self.MEMBER:08x} {syms['fixture_second'][2]:06x} fixture_second\n")
        self.registry = self.root / "objects.json"
        self.headers = headers

    def compile(self, source, name):
        path, obj = self.root / f"{name}.c", self.root / f"{name}.o"
        path.write_text(source)
        subprocess.run([verify.WIBO_DEFAULT, verify.MWCC_DEFAULT, "-c", "-O4,p", "-sdatathreshold", "1",
                        "-lang", "c", "-Cpp_exceptions", "off", str(path), "-o", str(obj)],
                       check=True, capture_output=True, env=dict(os.environ, MWCIncludes=str(self.root)))
        return obj

    def group(self, anon=None):
        self.registry.write_text(json.dumps({hex(self.OWNER): {
            "whole_file": True, "emitted": {"fixture_second": hex(self.MEMBER)},
            "stripped": ["fixture_drop"], "data": {},
            "anon": [hex(self.DATA)] if anon is None else [hex(a) for a in anon]}}))
        unitobjects.load.cache_clear()
        return unitobjects.group_for(self.OWNER, self.registry)

    def verify(self, obj, group, image=None):
        return verify.verify_emitted_object(str(obj), group, str(image or self.image), str(self.symbols),
                                            jumptables={})

    def test_declared_data_matches_and_dead_data_needs_no_row(self):
        ok, report, records = self.verify(self.obj, self.group())
        self.assertTrue(ok, report)
        self.assertIn(f"MATCH data .data 0x{self.DATA:x}", report)
        self.assertEqual(records.data, {self.datum: self.DATA})

    def test_a_changed_datum_differs(self):
        obj = self.compile(SOURCE.replace("kept string", "kept strinG"), "changed")
        ok, report, _records = self.verify(obj, self.group())
        self.assertFalse(ok)
        self.assertIn(f"DIFFER data .data 0x{self.DATA:x}", report)

    def test_renumbered_labels_bind_to_the_same_address(self):
        # one more declaration ahead of the file (a header's enum) moves every numbered label
        obj = self.compile("enum { fixture_extra };\n" + SOURCE, "renumbered")
        syms, _ = verify.object_syms(str(obj))
        self.assertNotIn(self.datum, syms)
        ok, report, records = self.verify(obj, self.group())
        self.assertTrue(ok, report)
        self.assertEqual(list(records.data.values()), [self.DATA])

    def test_an_address_the_row_does_not_list_differs(self):
        ok, report, _records = self.verify(self.obj, self.group([self.DATA + 16]))
        self.assertFalse(ok, report)
        self.assertIn(f"DIFFER anonymous datum {self.datum} (.data 12B): read as 0x{self.DATA:x} by "
                      "fixture_keep+0x", report)
        self.assertIn("an address the row's anon does not list", report)

    def test_a_reached_datum_must_be_listed(self):
        ok, report, _records = self.verify(self.obj, self.group([]))
        self.assertFalse(ok)
        self.assertIn("an address the row's anon does not list", report)

    def test_references_that_disagree_differ(self):
        # retail's fixture_second reads the string 16 bytes on: no one address for the datum
        syms, _ = verify.object_syms(str(self.obj))
        low = next(r[1] for r in verify.object_relocs(str(self.obj), target_section=syms["fixture_second"][0])
                   if r[3] == self.datum and r[2] == verify.R_LO16)
        image = bytearray(self.image_bytes)
        at = self.MEMBER + low - verify.VADDR_BASE + verify.FILE_BASE
        struct.pack_into("<I", image, at, struct.unpack_from("<I", image, at)[0] + 16)
        conflicting = self.root / "conflicting.elf"
        conflicting.write_bytes(image)
        ok, report, records = self.verify(self.obj, self.group([self.DATA, self.DATA + 16]), conflicting)
        self.assertFalse(ok)
        self.assertIsNone(records)
        self.assertRegex(report, rf"DIFFER anonymous datum {re.escape(self.datum)} \(\.data 12B\): read as "
                                 rf"0x{self.DATA:x} by fixture_keep\+0x[0-9a-f]+ and 0x{self.DATA + 16:x} by "
                                 r"fixture_second\+0x[0-9a-f]+")
        self.assertIn("unresolved relocation", report)

    def test_isolated_body_references_retail_data(self):
        group = self.group()
        _ok, _report, records = self.verify(self.obj, group)
        isolated = self.root / "isolated.o"
        shutil.copyfile(self.obj, isolated)
        verify.isolate_emitted_body(str(isolated), self.OWNER, records, group, str(self.symbols))
        syms, _ = verify.object_syms(str(isolated))
        self.assertEqual(syms[f"DAT_{self.DATA:08x}"][0], "UND")
        allocated = [name for name, h in verify.elf_section_headers(str(isolated)) if h[2] & 2 and h[5]]
        self.assertEqual(allocated, [".text"])

    def test_isolated_body_leaves_a_twin_vtable_to_the_twin(self):
        # a `data` row deferred to another profile's twin (verify.vtable_twins, the Bec unit's igNamedObject
        # vtable copy) is neither compared nor placed: extraction drops it, as it drops a dead datum
        obj = self.compile(SOURCE + "int fixture_table[3] = { 1, 2, 3 };\n", "twin")
        self.registry.write_text(json.dumps({hex(self.OWNER): {
            "whole_file": True, "emitted": {"fixture_second": hex(self.MEMBER)},
            "stripped": ["fixture_drop"], "data": {"fixture_table": hex(self.DROPPED_DATA)},
            "anon": [hex(self.DATA)]}}))
        unitobjects.load.cache_clear()
        group = unitobjects.group_for(self.OWNER, self.registry)
        ok, report, records = verify.verify_emitted_object(str(obj), group, str(self.image), str(self.symbols),
                                                           jumptables={}, deferred_data={"fixture_table"})
        self.assertTrue(ok, report)
        self.assertNotIn(self.DROPPED_DATA, [address for address, *_rest in records.data_placements.values()])
        isolated = self.root / "isolated.o"
        shutil.copyfile(obj, isolated)
        verify.isolate_emitted_body(str(isolated), self.OWNER, records, group, str(self.symbols))
        allocated = [name for name, h in verify.elf_section_headers(str(isolated)) if h[2] & 2 and h[5]]
        self.assertEqual(allocated, [".text"])

    def deferred_copy(self, retail_size):
        """Verifies a copy of another profile that retail has `retail_size` bytes long, 8 ahead of fixture_second."""
        obj = self.compile(SOURCE + "int fixture_twin(a, b)\n    int a, b;\n{\n    return a * b + a / b;\n}\n", "deferred")
        self.assertGreater(verify.object_syms(str(obj))[0]["fixture_twin"][2], 8)
        address = self.MEMBER - 8
        with self.symbols.open("a") as symbols:
            symbols.write(f"{address:08x} {retail_size:06x} fixture_twin\n")
        self.registry.write_text(json.dumps({hex(self.OWNER): {
            "whole_file": True, "emitted": {"fixture_second": hex(self.MEMBER)}, "stripped": ["fixture_drop"],
            "duplicates": {"fixture_twin": hex(address)}, "data": {}, "anon": [hex(self.DATA)]}}))
        unitobjects.load.cache_clear()
        group = unitobjects.group_for(self.OWNER, self.registry)
        return verify.verify_emitted_object(str(obj), group, str(self.image), str(self.symbols), jumptables={},
                                            deferred={"fixture_twin"})

    def test_a_deferred_copy_is_as_long_as_retails(self):
        # igTransform::setMatrix: 28 bytes under BecLibrary's flags, 8 in retail, with setTarget 16 behind its start
        ok, report, _records = self.deferred_copy(8)
        self.assertTrue(ok, report)

    def test_a_deferred_copy_that_overlaps_in_retail_is_refused(self):
        ok, report, records = self.deferred_copy(12)
        self.assertFalse(ok)
        self.assertIsNone(records)
        self.assertIn("function extents overlap", report)


class Rows(unittest.TestCase):
    """tools/whole_file_rows.py: placing compiled functions in retail."""

    class Function:
        def __init__(self, word):
            self.word = word

        def fits(self, retail, va):
            return retail[va] == self.word

    def test_a_partial_file_lets_its_missing_functions_link_from_retail(self):
        self.assertEqual(whole_file_rows.unrecovered([("cvFsInit", 196), ("cvFsMakeDir", 188)],
                                                     {"cvFsError", "splitPath"}),
                         ["cvFsInit", "cvFsMakeDir"])

    def test_a_partial_file_may_not_define_a_function_it_fails_to_reproduce(self):
        self.assertIsNone(whole_file_rows.unrecovered([("cvFsMakeDir", 188)], {"cvFsMakeDir"}))

    def test_unique_and_ambiguous_starts(self):
        retail = {0x100: 1, 0x110: 2, 0x120: 2}
        functions = {"a": self.Function(1), "b": self.Function(2), "gone": self.Function(9)}
        with self.assertRaisesRegex(SystemExit, "ambiguous: b"):
            whole_file_rows.locate(functions, retail, sorted(retail), {})
        placed = whole_file_rows.locate(functions, retail, sorted(retail), {"b": 0x120})
        self.assertEqual(placed, {"a": 0x100, "b": 0x120})

    def test_a_named_function_must_fit_its_start(self):
        with self.assertRaisesRegex(SystemExit, "does not reproduce its retail copy at 0x100"):
            whole_file_rows.locate({"a": self.Function(2)}, {0x100: 1}, [0x100], {"a": 0x100})

    def test_byte_identical_twin_is_stripped(self):
        retail = {0x100: 1}
        functions = {"kept": self.Function(1), "twin": self.Function(1)}
        placed = whole_file_rows.locate(functions, retail, [0x100], {"kept": 0x100}, ("twin",))
        self.assertEqual(placed, {"kept": 0x100})

    def test_two_functions_on_one_start_stop_the_run(self):
        functions = {"a": self.Function(1), "b": self.Function(1)}
        with self.assertRaisesRegex(SystemExit, "one retail start fits two"):
            whole_file_rows.locate(functions, {0x100: 1}, [0x100], {})

    def test_a_placed_start_is_its_names_alone(self):
        # the present row places one of several byte-identical inline destructors at the start; the others
        # are no members (each is a duplicate where a member reaches it)
        retail = {0x100: 1, 0x110: 2}
        functions = {"kept": self.Function(2), "twin": self.Function(2), "other": self.Function(1)}
        placed = whole_file_rows.locate(functions, retail, sorted(retail), {"kept": 0x110})
        self.assertEqual(placed, {"kept": 0x110, "other": 0x100})

    def test_a_retyped_parameter_takes_the_address_of_the_name_it_replaced(self):
        # the gfx unit 0x1493e0 once igFile became Gap::Core::igFile: igImage's platformLoad(igFile *) and
        # platformSave(igFile *) are empty bodies, and each fits both of their starts
        load, save = "platformLoad__Q33Gap3Gfx7igImageFP6igFile", "platformSave__Q33Gap3Gfx7igImageFP6igFile"
        by_name = "platformLoad__Q33Gap3Gfx7igImageFPCc"
        new_load, new_save = (n.replace("FP6igFile", "FPQ33Gap4Core6igFile") for n in (load, save))
        previous = {load: 0x158f40, by_name: 0x1592a0, save: 0x1592b0}
        retail = {0x158f40: 0, 0x1592a0: 1, 0x1592b0: 0}
        functions = {new_load: self.Function(0), by_name: self.Function(1), new_save: self.Function(0)}
        with self.assertRaisesRegex(SystemExit, "ambiguous"):
            whole_file_rows.locate(functions, retail, sorted(retail), previous)
        hints = whole_file_rows.retyped(functions, previous, previous, 0x1493e0, 0x16f560)
        self.assertEqual(hints, {new_load: 0x158f40, new_save: 0x1592b0})
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), previous, (), hints),
                         {new_load: 0x158f40, by_name: 0x1592a0, new_save: 0x1592b0})
        # two former names of one shape, or two new ones, are a guess: --at settles them
        clut = "platformLoad__Q33Gap3Gfx7igImageFP6igClut"
        self.assertEqual(whole_file_rows.retyped({new_load: 0}, {load: 0x158f40, clut: 0x1592b0}, {}, 0, 0x200000),
                         {})
        self.assertEqual(whole_file_rows.retyped({new_load: 0, clut.replace("6igClut", "Q33Gap3Gfx6igClut"): 0},
                                                 {load: 0x158f40}, {}, 0, 0x200000), {})

    def test_a_retyped_template_argument_takes_its_start(self):
        # the gfx unit 0x1493e0 once igVertexStream became Gap::Gfx::igVertexStream: four smart-pointer destructors
        # of one shape were each left with 0x14aaf0, and all four were written there (the rows then failed to load:
        # "function belongs to multiple compiler bodies"); the present row placed the stream's under its old name
        old = "__dt__32igSmartPointer<14igVertexStream>Fv"
        stream = "__dt__42igSmartPointer<Q33Gap3Gfx14igVertexStream>Fv"
        others = ["__dt__30igSmartPointer<12igVertexData>Fv", "__dt__36igSmartPointer<Q33Gap4Core8igObject>Fv",
                  "__dt__42igSmartPointer<Q33Gap4Core13igPointerList>Fv"]
        kept = "__dt__41igSmartPointer<Q33Gap3Gfx13igVertexArray>Fv"
        retail = {0x14a000: 7, 0x14aaf0: 7}
        functions = {name: self.Function(7) for name in [stream, kept] + others}
        placed = {kept: 0x14a000}
        with self.assertRaisesRegex(SystemExit, "ambiguous"):
            whole_file_rows.locate(functions, retail, sorted(retail), placed)
        hints = whole_file_rows.retyped(functions, {old: 0x14aaf0, kept: 0x14a000}, placed, 0x1493e0, 0x16f560)
        self.assertEqual(hints, {stream: 0x14aaf0})
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), placed, (), hints),
                         {kept: 0x14a000, stream: 0x14aaf0})

    def test_a_body_the_present_row_strips_takes_the_free_start_it_alone_fits(self):
        # IGBFile2: the core unit 0x2b5d50's row stripped igDirectory's destructor while igIGBFile's C code called
        # the C copy igDirectory_Destroy; once igIGBFile converted, the object emits the destructor again for
        # retail's 0x2c3b00, and the run stopped with "no compiled function reproduces 0x2c3b00 igDirectory_Destroy"
        # until `--at` placed it
        dtor, inline = "__dt__Q33Gap4Core11igDirectoryFv", "__dt__30igSmartPointer<12igDirectory>Fv"
        ctor = "__ct__Q33Gap4Core11igDirectoryFv"
        retail = {0x2c3b00: 2, 0x2c3d60: 1}
        functions = {ctor: self.Function(1), dtor: self.Function(2), inline: self.Function(3)}
        placed = {ctor: 0x2c3d60, "igDirectory_Destroy": 0x2c3b00}
        stripped = (dtor, inline)
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), placed, stripped),
                         {ctor: 0x2c3d60})
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), placed, stripped,
                                                stripped=stripped), {ctor: 0x2c3d60, dtor: 0x2c3b00})
        # two stripped bodies fitting the free start, or one fitting two, are a guess: --at settles them
        twin = "__dt__Q33Gap4Core14igDirEntryListFv"
        functions[twin] = self.Function(2)
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), placed, stripped + (twin,),
                                                stripped=stripped + (twin,)), {ctor: 0x2c3d60})
        del functions[twin]
        retail[0x2c3c00] = 2
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), placed, stripped,
                                                stripped=stripped), {ctor: 0x2c3d60})

    def test_identical_functions_are_settled_by_their_retail_references(self):
        # the gfx unit 0x1493e0 once igVertexStream was converted: its two empty slots (0x180bc0, 0x180eb0) and two
        # empty inline resets of other classes all fit both starts; the vtables a member reaches name each
        commit = "commitComponentEdits__Q33Gap3Gfx14igVertexStreamFRC20igComponentEditInfo2"
        edit = "getEditableComponent__Q33Gap3Gfx14igVertexStreamFR20igComponentEditInfo2"
        resets = ["reset__Q33Gap3Gfx12igIndexArrayFv", "reset__Q33Gap3Gfx14igVertexArray2Fv"]
        retail = {0x180bc0: 0, 0x180ea0: 1, 0x180eb0: 0}
        functions = {name: self.Function(0) for name in [commit, edit] + resets}
        functions["getMeta__Q33Gap3Gfx14igVertexStreamCFv"] = self.Function(1)
        reached = {commit: 0x180bc0, edit: 0x180eb0, resets[0]: 0x13d020, resets[1]: 0x13e660}
        asked = []

        def referenced(found):
            asked.append(dict(found))
            return {name: va for name, va in reached.items() if name not in found}
        self.assertEqual(whole_file_rows.locate(functions, retail, sorted(retail), {}, referenced=referenced),
                         {"getMeta__Q33Gap3Gfx14igVertexStreamCFv": 0x180ea0, commit: 0x180bc0, edit: 0x180eb0})
        self.assertEqual(asked, [{"getMeta__Q33Gap3Gfx14igVertexStreamCFv": 0x180ea0}])
        # retail naming neither slot leaves a guess: the run stops naming the candidates
        with self.assertRaisesRegex(SystemExit, "ambiguous: .*%s.*%s" % (commit, edit)):
            whole_file_rows.locate(functions, retail, sorted(retail), {}, referenced=lambda found: {})

    def test_rows_that_do_not_load_are_not_written(self):
        # igFolder's getFiles placed by a row of its own outside the range the regenerated row now places it in
        with tempfile.TemporaryDirectory() as tmp:
            path, symbols = Path(tmp) / "unit-objects.json", Path(tmp) / "symbols.txt"
            symbols.write_text("002b5d50 000010 igFolder_Construct\n00304ae0 000008 FUN_00304ae0\n")
            text = json.dumps({"0x00300000": {"emitted": {"getFiles__Q33Gap4Core8igFolderCFv": "0x00304ae0"}}},
                              indent=2) + "\n"
            path.write_text(text)
            rows = {"0x002b5d50": {"whole_file": True, "emitted": {"getFiles__Q33Gap4Core8igFolderCFv": "0x00304ae0"},
                                   "data": {}}}
            overlay = whole_file_rows.merge_rows(json.loads(text), 0x2b5d50, 0x2c0000, rows)
            with self.assertRaisesRegex(SystemExit, "0x00304ae0 is placed by the rows 0x00300000, 0x002b5d50"):
                whole_file_rows.write_overlay(str(path), overlay, str(symbols))
            self.assertEqual(path.read_text(), text)
            self.assertEqual(sorted(os.listdir(tmp)), ["symbols.txt", "unit-objects.json"])
            overlay = whole_file_rows.merge_rows(json.loads(text), 0x2b5d50, 0x300010, rows)
            whole_file_rows.write_overlay(str(path), overlay, str(symbols))
            self.assertEqual(json.loads(path.read_text()), rows)

    def test_units_rows_cut_the_row_around_the_range(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "units.tsv"
            path.write_text("# head\n0x100\t0x400\tblock\tb\tf\toff\tx\n0x400\t0x500\tnext\tb\tf\toff\tx\n")
            whole_file_rows.units_rows(path, 0x200, 0x300, ["0x200\t0x300\tnew\tb\tg\toff\tx\n"])
            lines = path.read_text().splitlines()
        self.assertEqual([line.split("\t")[:3] for line in lines[1:]],
                         [["0x100", "0x00000200", "block"], ["0x200", "0x300", "new"],
                          ["0x00000300", "0x400", "block"], ["0x400", "0x500", "next"]])

    def test_a_c_definition_left_beside_its_member_is_named(self):
        # IGBFile's core row: the leftover C igInfoList_GetElementType and the member's duplicate at one start
        element = Overlay.ELEMENT_META
        self.assertEqual(whole_file_rows.leftover(["igInfoList_GetElementType", element]),
                         ["igInfoList_GetElementType"])
        self.assertEqual(whole_file_rows.leftover(["__dt__30igSmartPointer<12igMetaObject>Fv", element]), [])
        with tempfile.TemporaryDirectory() as tmp:
            path, symbols = Path(tmp) / "unit-objects.json", Path(tmp) / "symbols.txt"
            symbols.write_text("002b5d50 000010 _libIGCore_Init\n"
                               "00331be0 00000c igInfoList_GetElementType\n")
            path.write_text("{}\n")
            rows = {"0x002b5d50": {"whole_file": True, "emitted": {"igInfoList_GetElementType": "0x00331be0"},
                                   "duplicates": {element: "0x00331be0"}, "data": {}}}
            with self.assertRaises(SystemExit) as caught:
                whole_file_rows.write_overlay(str(path), rows, str(symbols))
            self.assertEqual(path.read_text(), "{}\n")
        report = str(caught.exception.code).partition("would not load: ")[2]
        for named in ("0x00331be0", "igInfoList_GetElementType", element):
            self.assertIn(named, report)
        self.assertEqual([va for va, _bodies in whole_file_rows.shared_bodies(rows, {})], [0x331be0])


class Regenerate(unittest.TestCase):
    """tools/whole_file_rows.py run again over a unit: the present row settles what it settled before."""

    OLD = {"whole_file": True,
           "emitted": {"b": "0x00100010", "__sinit_x.cpp": "0x00500000"},
           "data": {"g_kept": "0x00300000", "g_vtable": "0x00300010", "g_stale": "0x00300020"},
           "anon": ["0x00300040", "0x00300030"],
           "stripped": ["zeta", "alpha"],
           "symbol": "owner"}

    def test_the_previous_rows_place_their_functions_and_static_initializer(self):
        places = whole_file_rows.previous_places({"0x00100000": self.OLD})
        self.assertEqual(places, {"owner": 0x100000, "b": 0x100010, "__sinit_x.cpp": 0x500000})

    def test_a_partial_file_stays_partial_for_the_functions_it_left_to_retail(self):
        previous = {"0x00100000": self.OLD}
        self.assertTrue(whole_file_rows.settled_partial([0x100020], previous))
        # a function the previous row placed and the compile no longer reproduces is a wrong compile
        self.assertFalse(whole_file_rows.settled_partial([0x100010, 0x100020], previous))
        self.assertFalse(whole_file_rows.settled_partial([0x100020], {}))
        self.assertFalse(whole_file_rows.settled_partial([], previous))

    def test_a_regenerated_row_keeps_the_names_that_still_bind(self):
        new = {"whole_file": True, "emitted": {"b": "0x00100010", "__sinit_x.cpp": "0x00500000"},
               "data": {"g_kept": "0x00300000", "g_bound_elsewhere": "0x00300050", "g_defined": "0x00300060",
                        "g_new": "0x00300070"},
               "anon": ["0x00300030", "0x00300040"], "stripped": ["alpha", "zeta"]}
        syms = {"g_kept": (5, 0, 4), "g_vtable": ("UND", 0, 0), "g_bound_elsewhere": ("UND", 0, 0),
                "g_defined": (6, 0, 4), "g_new": ("UND", 0, 0)}
        resolves = {"g_bound_elsewhere": 0x300050, "g_defined": 0x300060, "g_vtable": 0x300010}.get
        row = whole_file_rows.stable_row(new, self.OLD, "owner", syms, resolves)
        # g_vtable: the object still references it, the old row listed it; g_stale is gone from the object;
        # g_bound_elsewhere binds without a row and the old row did not list it; g_defined is placed here
        self.assertEqual(row["data"], {"g_defined": "0x00300060", "g_kept": "0x00300000", "g_new": "0x00300070",
                                       "g_vtable": "0x00300010"})
        self.assertEqual(row["symbol"], "owner")
        self.assertEqual(row["anon"], self.OLD["anon"])
        self.assertEqual(row["stripped"], self.OLD["stripped"])
        self.assertEqual(list(row), list(self.OLD))

    def test_an_unchanged_row_round_trips(self):
        new = dict(self.OLD, data={"g_kept": "0x00300000", "g_vtable": "0x00300010", "g_stale": "0x00300020"},
                   anon=sorted(self.OLD["anon"]), stripped=sorted(self.OLD["stripped"]))
        del new["symbol"]
        syms = {"g_kept": (5, 0, 4), "g_vtable": ("UND", 0, 0), "g_stale": ("UND", 0, 0)}
        row = whole_file_rows.stable_row(new, self.OLD, "owner", syms, {}.get)
        self.assertEqual(json.dumps(row), json.dumps(self.OLD))

    def test_a_new_unit_is_written_as_measured(self):
        new = {"whole_file": True, "data": {"g": "0x00300000"}}
        self.assertIs(whole_file_rows.stable_row(new, None, "owner", {}, {}.get), new)

    def test_an_external_the_file_came_to_define_is_dropped(self):
        # a call target that linked from retail and is now defined in the file: the object has the name, but the
        # row emits it, so the old externals entry would declare the compiler symbol twice
        old = {"whole_file": True, "emitted": {"b": "0x00100010"},
               "externals": {"helper": "0x00100020", "far": "0x00400000"}}
        new = {"whole_file": True, "emitted": {"b": "0x00100010", "helper": "0x00100020"}}
        syms = {"helper": (1, 0, 8), "far": ("UND", 0, 0)}
        row = whole_file_rows.stable_row(new, old, "owner", syms, {}.get)
        self.assertEqual(row["externals"], {"far": "0x00400000"})

    def test_a_datum_the_file_came_to_define_is_dropped(self):
        # a function a vtable of the file names, linked from retail as data and now defined in the file
        old = {"whole_file": True, "emitted": {"b": "0x00100010"},
               "data": {"g_kept": "0x00300000", "slot": "0x00100020"}}
        new = {"whole_file": True, "emitted": {"b": "0x00100010", "slot": "0x00100020"},
               "data": {"g_kept": "0x00300000"}}
        syms = {"g_kept": ("UND", 0, 0), "slot": (1, 0, 8)}
        row = whole_file_rows.stable_row(new, old, "owner", syms, {}.get)
        self.assertEqual(row["data"], {"g_kept": "0x00300000"})

    def test_a_caller_row_keeps_its_order_and_the_names_that_bind_without_it(self):
        # a unit whose code changed only at call sites: the old row's aliases and stale names that still bind stay
        # where they were, and the names the compile reads that bind without a row stay out
        old = {"whole_file": True, "emitted": {"b": "0x00100010"},
               "data": {"g_z": "0x00300000", "DAT_00300010": "0x00300010", "g_result": "0x00300010",
                        "g_other_unit": "0x00300020", "g_gone": "0x00300030", "a_new_spot": "0x00300040"},
               "externals": {}, "anon": ["0x00300090", "0x00300080"]}
        new = {"whole_file": True, "emitted": {"b": "0x00100010"},
               "data": {"a_new_spot": "0x00300044", "g_result": "0x00300010", "g_z": "0x00300000",
                        "DAT_00300050": "0x00300050", "g_added": "0x00300060"},
               "anon": ["0x00300080"]}
        syms = {name: ("UND", 0, 0) for name in new["data"]}
        resolves = {"DAT_00300010": 0x300010, "DAT_00300050": 0x300050}.get
        row = whole_file_rows.stable_row(new, old, "owner", syms, resolves, {"g_other_unit": 0x300020})
        self.assertEqual(json.dumps(row["data"]), json.dumps({
            "g_z": "0x00300000", "DAT_00300010": "0x00300010", "g_result": "0x00300010",
            "g_other_unit": "0x00300020", "a_new_spot": "0x00300044", "g_added": "0x00300060"}))
        self.assertEqual(row["externals"], {})
        self.assertEqual(row["anon"], old["anon"])
        self.assertEqual(list(row), list(old))
        # regenerating the same compile again changes nothing
        self.assertEqual(json.dumps(whole_file_rows.stable_row(new, row, "owner", syms, resolves,
                                                               {"g_other_unit": 0x300020})), json.dumps(row))


class CxxRows(unittest.TestCase):
    def test_literal_relocation_reads_as_gprel(self):
        self.assertEqual(verify.TYPES["R_MIPS_LITERAL"], verify.R_GPREL16)

    def test_owner_symbol_is_kept(self):
        with tempfile.TemporaryDirectory() as tmp:
            overlay = Path(tmp) / "objects.json"
            overlay.write_text(json.dumps({"0x00100000": {"whole_file": True, "symbol": "first__FPv"}}))
            unitobjects.load.cache_clear()
            self.addCleanup(unitobjects.load.cache_clear)
            group, = unitobjects.load(str(overlay))
        self.assertEqual(group.symbol, "first__FPv")


class KeyFunction(unittest.TestCase):
    """ImageConvert's igTgaLoader in the gfx unit (0x1493e0): with the declared-only `load` its first virtual, MWCC
    left the class's vtable and getMeta out of the file; igImageLoader's getMeta, of the same shape, then fit the
    retail copy, and the run stopped on `_Meta__Q33Gap3Gfx13igImageLoader reads as 0x55ff10 and 0x55fd58`."""
    SOURCE = '''struct igMetaObject;
namespace Gap {
namespace Gfx {
class igImageLoader {
public:
    static igMetaObject *_Meta;
    virtual igMetaObject *getMeta() const { return _Meta; }
    virtual bool load(const char *fileName) = 0;
};
class igTgaLoader : public igImageLoader {
public:
    static igMetaObject *_Meta;
    virtual igMetaObject *getMeta() const { return _Meta; }
%s
    static void *retrieveVTablePointer();
};
igMetaObject *igTgaLoader::_Meta;
void igTgaLoader::releaseDefaults() {}
void *igTgaLoader::retrieveVTablePointer() { igTgaLoader loader; return *(void **)&loader; }
}
}
'''
    LOAD, RELEASE = "virtual bool load(const char *fileName);", "virtual void releaseDefaults();"

    def setUp(self):
        if not Path(verify.WIBO_DEFAULT).exists():
            self.skipTest("private compiler unavailable")
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-key-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.profile = unitprofiles.resolve(0x1493e0, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile

    def compile(self, first, second):
        """(syms, functions, folder of its header) of the class declaring `first` then `second`."""
        source, obj, members = self.root / "tga.cpp", self.root / "tga.o", self.root / "headers"
        source.write_text(self.SOURCE % ("    %s\n    %s" % (first, second)))
        members.mkdir(exist_ok=True)
        (members / "igTgaLoader.h").write_text(
            "/* 8 bytes */\nclass igTgaLoader : public igImageLoader {\npublic:\n    %s\n    %s\n};\n" % (first, second))
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, self.profile.compiler,
                                       unitprofiles.command_flags(self.profile), str(source), str(obj)),
                       cwd=verify.ROOT, check=True, capture_output=True)
        syms, _headers, functions = whole_file_rows.text_functions(str(obj))
        return syms, functions, str(members)

    def test_a_declared_only_key_function_is_named(self):
        syms, functions, members = self.compile(self.LOAD, self.RELEASE)
        self.assertNotIn("getMeta__Q33Gap3Gfx11igTgaLoaderCFv", functions)
        self.assertEqual(whole_file_rows.moved_vtables(syms, functions, members),
                         [("Gap::Gfx::igTgaLoader", "Gap::Gfx::igTgaLoader::load")])
        with mock.patch.object(whole_file_rows, "CLASS_HEADERS", members), \
                self.assertRaises(SystemExit) as caught:
            whole_file_rows.reads_twice("GfxLibrary.o", syms, functions, "_Meta__Q33Gap3Gfx13igImageLoader",
                                        0x55ff10, 0x55fd58)
        self.assertIn("Gap::Gfx::igTgaLoader::load", str(caught.exception.code))

    def test_a_defined_key_function_keeps_the_vtable(self):
        # releaseDefaults declared first, as ImageConvert left it: the vtable and getMeta are the file's
        syms, functions, members = self.compile(self.RELEASE, self.LOAD)
        self.assertIn("getMeta__Q33Gap3Gfx11igTgaLoaderCFv", functions)
        self.assertEqual(whole_file_rows.moved_vtables(syms, functions, members), [])


class ExceptionsOn(unittest.TestCase):
    """A recovered MWCC C++ file with exceptions on, checked against retail: each member's record
    and table are kept, and a destructor the retail linker kept from another file is a duplicate."""
    OWNER = 0x39b880
    SOURCE = Path(verify.ROOT) / "src/game/beParticleCtrl2.cpp"

    def setUp(self):
        self.elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, self.elf, self.SOURCE)):
            self.skipTest("private compiler or retail image unavailable")
        unitobjects.load.cache_clear()
        self.group = unitobjects.group_for(self.OWNER)
        self.profile = unitprofiles.resolve(self.OWNER, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-exc-")
        self.addCleanup(temp.cleanup)
        self.obj = Path(temp.name) / "unit.o"
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, self.profile.compiler,
                                       unitprofiles.command_flags(self.profile), str(self.SOURCE),
                                       str(self.obj)), cwd=verify.ROOT, check=True, capture_output=True)

    def test_members_keep_their_exception_records(self):
        self.assertEqual(self.profile.exceptions, "on")
        ok, report, records = verify.verify_emitted_object(
            str(self.obj), self.group, str(self.elf), os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt"))
        self.assertTrue(ok, report)
        self.assertIn("exc=ok cat=match", report.splitlines()[0])
        self.assertTrue(records.exception_placements)

    def test_a_reached_copy_elsewhere_is_a_duplicate(self):
        syms, headers, functions = whole_file_rows.text_functions(str(self.obj))
        placed = {name: address for name, address in ((self.group.symbol, self.OWNER),) + self.group.emitted}
        by_name, by_va = verify.load_symbols(os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt"))
        last = max(placed.values())
        _data, found, _externals = whole_file_rows.reach(
            placed, whole_file_rows.Retail(str(self.elf)), syms, headers, str(self.obj), functions,
            exceptions.load(), {name: va for name, (va, _size) in by_name.items()}, last + by_va[last][1])
        self.assertEqual(found, dict(self.group.duplicates))


class StaticInitializer(unittest.TestCase):
    """A file's global objects are built by its `__sinit_<file>` in `.init`, which the table at
    STATIC_INITIALIZERS names: the initializer is a member of the file's row, compared with retail with
    its table entry and exception record, and linked from the file."""
    OWNER, INITIALIZER, ENTRY, RECORD = 0x370780, 0x5216e0, 0x522468, 0x554840
    SOURCE = Path(verify.ROOT) / "src/game/be.cpp"
    HOOKS = ("static igLuaGlue::Registrar beLuaRegistrar(beLuaWrapper_Create);\n"
             "static igLuaGlue::Registrar BecLuaRegistrar(BecLuaWrapper_Create);\n")

    def setUp(self):
        self.elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, self.elf, self.SOURCE)):
            self.skipTest("private compiler or retail image unavailable")
        unitobjects.load.cache_clear()
        self.addCleanup(unitobjects.load.cache_clear)
        self.group = unitobjects.group_for(self.OWNER)
        self.profile = unitprofiles.resolve(self.OWNER, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile
        self.deferred = {name for names in verify.duplicate_profiles(self.group, self.profile).values()
                         for name in names}
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-sinit-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.symbols = os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt")

    def compile(self, text, name):
        folder = self.root / name
        folder.mkdir()
        # the initializer is named after the file: `__sinit_be.cpp`
        source, obj = folder / "be.cpp", folder / "be.o"
        source.write_text(text)
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, self.profile.compiler,
                                       unitprofiles.command_flags(self.profile), str(source), str(obj)),
                       cwd=verify.ROOT, check=True, capture_output=True)
        return obj

    def verify(self, obj, group=None):
        return verify.verify_emitted_object(str(obj), group or self.group, str(self.elf), self.symbols,
                                            deferred=self.deferred)

    def test_the_initializer_is_linked_with_its_table_entry_and_record(self):
        obj = self.compile(self.SOURCE.read_text(), "kept")
        ok, report, records = self.verify(obj)
        self.assertTrue(ok, report)
        self.assertIn(f"MATCH emitted 0x{self.INITIALIZER:x} __sinit_be.cpp 68B", report)
        self.assertIn(f"MATCH static-initializer table entry 0x{self.ENTRY:x} 4B", report)
        self.assertIn(f"MATCH exception index (__sinit_be.cpp) 0x{self.RECORD:x} 12B", report)
        isolated = self.root / "initializer.o"
        shutil.copyfile(obj, isolated)
        verify.isolate_emitted_body(str(isolated), self.INITIALIZER, records, self.group, self.symbols)
        allocated = [name for name, h in verify.elf_section_headers(str(isolated)) if h[2] & 2 and h[5]]
        self.assertEqual(sorted(allocated), [".ctor", f".exceptix.dw4_{self.RECORD:08x}", ".text"])
        owner = self.root / "owner.o"
        shutil.copyfile(obj, owner)
        verify.isolate_emitted_body(str(owner), self.OWNER, records, self.group, self.symbols)
        self.assertNotIn(".ctor", [name for name, _h in verify.elf_section_headers(str(owner))])

    def test_the_rows_find_the_initializer_in_the_table(self):
        obj = self.compile(self.SOURCE.read_text(), "rows")
        verify.trim_padded_names(str(obj))
        syms, headers, functions = whole_file_rows.text_functions(str(obj))
        self.assertNotIn("__sinit_be.cpp", functions)
        name, _function, address = whole_file_rows.static_initializer(
            str(obj), syms, headers, whole_file_rows.Retail(str(self.elf)), {})
        self.assertEqual((name, address), ("__sinit_be.cpp", self.INITIALIZER))

    def test_an_initializer_that_differs_is_a_mismatch_of_its_file(self):
        text = self.SOURCE.read_text()
        self.assertIn(self.HOOKS, text)
        swapped = "".join(reversed(self.HOOKS.splitlines(keepends=True)))
        ok, report, records = self.verify(self.compile(text.replace(self.HOOKS, swapped), "swapped"))
        self.assertFalse(ok)
        self.assertIsNone(records)
        self.assertRegex(report.splitlines()[0], r"^DIFFER emitted object: .* cat=mismatch$")
        self.assertIn(f"DIFFER emitted 0x{self.INITIALIZER:x} __sinit_be.cpp 68B", report)

    def test_an_initializer_the_row_does_not_name_rejects_the_file(self):
        emitted = tuple((name, va) for name, va in self.group.emitted if va != self.INITIALIZER)
        group = dataclasses.replace(self.group, emitted=emitted)
        ok, report, records = self.verify(self.compile(self.SOURCE.read_text(), "unnamed"), group)
        self.assertFalse(ok)
        self.assertIsNone(records)
        self.assertIn("the static initializer __sinit_be.cpp is not a member", report)


class LiteralAtTwoEntries(unittest.TestCase):
    """The retail linker gives each literal *reference* a pool entry as it walks the program, and a
    newer entry of another value in the same hash slot makes a later reference to an equal value
    get a new entry: two members of one file read one compiled literal at two pool addresses. The
    rows and verify resolve each reference from its retail instruction (verify.fold_literals)."""
    SOURCE = "float lit_first(float x) { return x * 0.3f; }\nfloat lit_second(float x) { return x + 0.3f; }\n"
    FIRST, SECOND = 0x180000, 0x180100
    GP, ENTRY_A, OTHER, ENTRY_B = 0x55c870, 0x554900, 0x554904, 0x554908

    def setUp(self):
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, verify.MWCC_DEFAULT)):
            self.skipTest("private compiler unavailable")
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-literal-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        source, self.obj = self.root / "lits.c", self.root / "lits.o"
        source.write_text(self.SOURCE)
        subprocess.run([verify.WIBO_DEFAULT, verify.MWCC_DEFAULT, "-c", "-O4,s", "-sdatathreshold", "2",
                        "-lang", "c", "-Cpp_exceptions", "off", str(source), "-o", str(self.obj)],
                       check=True, capture_output=True, env=dict(os.environ, MWCIncludes=str(self.root)))
        self.syms, self.headers, self.functions = whole_file_rows.text_functions(str(self.obj))
        literal = {self.syms[r[3]][0] for f in self.functions.values() for r in f.relocs}
        self.assertEqual([self.headers[i][0] for i in literal], [".lit4"])
        self.value = verify.object_section(str(self.obj), ".lit4", literal.pop())
        self.placed = {"lit_first": self.FIRST, "lit_second": self.SECOND}
        self.symbols = self.root / "symbols.txt"
        self.symbols.write_text("".join(f"{va:08x} {len(self.functions[n].raw):06x} {n}\n"
                                        for n, va in self.placed.items()))

    def retail(self, second_value=None):
        """A retail image: lit_first reads the literal at ENTRY_A, lit_second at ENTRY_B, with
        another value between them, as retail's 5e-7 sits at 0x5548ec and 0x55495c."""
        image = bytearray(0x554a00 - verify.VADDR_BASE + verify.FILE_BASE)
        at = lambda va: va - verify.VADDR_BASE + verify.FILE_BASE
        for name, entry in (("lit_first", self.ENTRY_A), ("lit_second", self.ENTRY_B)):
            function = self.functions[name]
            words = list(function.words)
            for _section, offset, kind, _symbol, _addend in function.relocs:
                self.assertEqual(kind, verify.R_GPREL16)       # R_MIPS_LITERAL reads as GPREL16
                words[offset // 4] = (words[offset // 4] & ~0xffff) | ((entry - self.GP) & 0xffff)
            image[at(self.placed[name]):at(self.placed[name]) + 4 * len(words)] = struct.pack(
                "<%dI" % len(words), *words)
        image[at(self.ENTRY_A):at(self.ENTRY_A) + 4] = self.value
        image[at(self.OTHER):at(self.OTHER) + 4] = struct.pack("<f", -1e-6)
        image[at(self.ENTRY_B):at(self.ENTRY_B) + 4] = second_value or self.value
        image[:6] = b"\x7fELF\x01\x01"
        reginfo = len(image)
        image.extend(struct.pack("<6I", 0, 0, 0, 0, 0, self.GP))
        strings = b"\0.shstrtab\0.reginfo\0"
        strings_at = len(image)
        image.extend(strings)
        image.extend(b"\0" * (-len(image) % 4))
        shoff = len(image)
        image.extend(bytes(40))
        image.extend(struct.pack("<10I", 1, 3, 0, 0, strings_at, len(strings), 0, 0, 1, 0))
        image.extend(struct.pack("<10I", 11, 0x70000006, 0, 0, reginfo, 24, 0, 0, 4, 0))
        struct.pack_into("<I", image, 0x20, shoff)
        struct.pack_into("<HHH", image, 0x2e, 40, 3, 1)
        path = self.root / ("retail%d.elf" % len(list(self.root.glob("retail*.elf"))))
        path.write_bytes(image)
        return path

    def rows(self, elf):
        retail = whole_file_rows.Retail(str(elf))
        data, _duplicates, externals = whole_file_rows.reach(self.placed, retail, self.syms, self.headers,
                                                             str(self.obj), self.functions, {}, {},
                                                             self.SECOND + 0x100)
        whole_file_rows.literals(self.placed, {}, retail, self.syms, self.headers, str(self.obj),
                                 self.functions, data)
        return data, externals

    def verify(self, elf, data=None):
        registry = self.root / "objects.json"
        registry.write_text(json.dumps({hex(self.FIRST): {
            "whole_file": True, "emitted": {"lit_second": hex(self.SECOND)}, "data": data or {}}}))
        unitobjects.load.cache_clear()
        self.addCleanup(unitobjects.load.cache_clear)
        group = unitobjects.group_for(self.FIRST, registry)
        obj = self.root / "verified.o"
        shutil.copyfile(self.obj, obj)
        ok, report, records = verify.verify_emitted_object(str(obj), group, str(elf), str(self.symbols),
                                                           jumptables={})
        return ok, report, records, group, obj

    def test_one_literal_read_at_two_entries_is_one_unit(self):
        elf = self.retail()
        self.assertEqual(self.rows(elf), ({}, {}))
        ok, report, records, group, obj = self.verify(elf)
        self.assertTrue(ok, report)
        # each linked member reads its own entry: the folded immediates are retail's words
        for name, va in self.placed.items():
            isolated = self.root / f"{name}.o"
            shutil.copyfile(obj, isolated)
            verify.isolate_emitted_body(str(isolated), va, records, group, str(self.symbols))
            text = verify.object_section(str(isolated), ".text")
            self.assertEqual(text, verify.va_bytes(verify.read_elf(str(elf)), va, len(text)))
            self.assertEqual(verify.object_relocs(str(isolated)), [])

    def test_an_entry_without_the_literals_bytes_stops_both(self):
        elf = self.retail(second_value=struct.pack("<f", 0.25))
        with self.assertRaisesRegex(SystemExit, "is not the retail pool entry at 0x554908"):
            self.rows(elf)
        ok, report, _records, _group, _obj = self.verify(elf)
        self.assertFalse(ok)
        self.assertIn("is not the retail pool entry at 0x554908", report)

    def test_a_literal_has_no_data_row(self):
        name = next(r[3] for r in self.functions["lit_first"].relocs)
        with self.assertRaisesRegex(ValueError, "is a numbered compiler label"):
            self.verify(self.retail(), {name: hex(self.ENTRY_A)})


class ProfileTwin(unittest.TestCase):
    """A duplicate the retail linker kept from a unit of another profile: in the messenger file (-O3,p,
    exceptions on), beMessenger::registerReceiver reaches the igStringRef destructor at 0x130720, an -O4,s
    copy from the Attrs library. As tools/verify.py checks it, the same source compiled under that unit's
    profile must reproduce it there; the file's own copy cannot. Placed alone, the member also reaches
    the group holder's destructor, a copy the file places at 0x38d7a0 under its own profile."""
    OWNER, COPY, DESTRUCTOR = 0x38d560, 0x130720, "__dt__11igStringRefFv"
    HOLDER = 0x38d7a0           # ~igSmartPointer<beMessengerGroup>
    LIST_APPEND = 0x1ca620      # igStringRefList::append, inline in the class, called by the member
    SOURCE = Path(verify.ROOT) / "src/game/beMessenger.cpp"
    CONFIG = Path(verify.ROOT) / "config/SLUS-20836"

    def setUp(self):
        self.elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, self.elf, self.SOURCE)):
            self.skipTest("private compiler or retail image unavailable")
        self.profile = unitprofiles.resolve(self.OWNER, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile
        symbol = verify.load_symbols(str(self.CONFIG / "symbols.txt"))[1][self.OWNER][0]
        self.NAME = unitobjects.source_name(symbol)     # beMessenger::registerReceiver under its compiler name
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-twin-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.obj = self.root / "unit.o"
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, self.profile.compiler,
                                       unitprofiles.command_flags(self.profile), str(self.SOURCE),
                                       str(self.obj)), cwd=verify.ROOT, check=True, capture_output=True)

    def duplicates(self, config=CONFIG):
        syms, headers, functions = whole_file_rows.text_functions(str(self.obj))
        twins = whole_file_rows.Twins(self.profile, str(self.SOURCE), str(self.root), str(config),
                                      verify.WIBO_DEFAULT)
        return whole_file_rows.reach(
            {self.NAME: self.OWNER}, whole_file_rows.Retail(str(self.elf)), syms, headers, str(self.obj),
            functions, exceptions.load(), self.names(), self.OWNER + 4, twins)[1]

    def names(self):
        return {name: address for name, (address, _size) in verify.load_symbols(
            str(self.CONFIG / "symbols.txt"))[0].items()}

    def config(self, flags, mode):
        """The profile tables, with the unit holding the copy built under `flags` and `mode`."""
        config = self.root / "config"
        config.mkdir()
        shutil.copyfile(self.CONFIG / "symbols.txt", config / "symbols.txt")
        lines = []
        for line in (self.CONFIG / "units.tsv").read_text().splitlines(keepends=True):
            fields = line.split("\t")
            if fields[0].startswith("0x") and int(fields[0], 16) <= self.COPY < int(fields[1], 16):
                fields[4:6] = [flags, mode]
            lines.append("\t".join(fields))
        (config / "units.tsv").write_text("".join(lines))
        return config

    def test_a_twin_is_compiled_under_its_own_units_profile(self):
        found = self.duplicates()
        self.assertEqual(found[self.DESTRUCTOR], self.COPY)
        self.assertEqual(sorted(found.values()), sorted((self.COPY, self.HOLDER, self.LIST_APPEND)))

    def test_a_copy_under_the_files_profile_is_not_recompiled(self):
        with self.assertRaisesRegex(SystemExit, "0x130720, which holds other code"):
            self.duplicates(self.config(self.profile.flags, self.profile.exceptions))

    def test_a_twin_that_differs_stops_the_run(self):
        with self.assertRaisesRegex(SystemExit, r"is \d+ bytes and retail's copy at 0x130720 is 116"):
            self.duplicates(self.config("-O1 -sdatathreshold 2 -Iinclude -I. -I- -Isrc/third_party/libc", "off"))

    def test_a_call_only_the_duplicates_make_is_an_external(self):
        syms, headers, functions = whole_file_rows.text_functions(str(self.obj))
        self.assertNotIn("__dl__FPv", {r[3] for r in functions[self.NAME].relocs})
        twins = whole_file_rows.Twins(self.profile, str(self.SOURCE), str(self.root), str(self.CONFIG),
                                      verify.WIBO_DEFAULT)
        _data, _duplicates, externals = whole_file_rows.reach(
            {self.NAME: self.OWNER}, whole_file_rows.Retail(str(self.elf)), syms, headers, str(self.obj),
            functions, exceptions.load(), self.names(), self.OWNER + 4, twins)
        # a member's compiler name the compiler-name map binds needs no row
        bound = compiler_names.load(str(self.CONFIG / "symbols.txt"))
        self.assertEqual({k: v for k, v in externals.items() if k not in bound},
                         dict(unitobjects.group_for(self.OWNER).externals))


class TwinKeepsNoDatum(unittest.TestCase):
    """A member calls a duplicate deferred to another profile (a base class's inline destructor), which
    stores the base vtable, which names an inline virtual the row strips: the twin's data are the twin
    compile's, so the owner object keeps neither, as whole_file_rows.reach leaves them."""
    RELOCS = {1: [(1, 0, 4, "twin", 0)], 2: [(2, 0, 5, "vtable", 0)], 3: [(3, 0, 2, "getMeta", 0)], 4: []}
    SYMS = {"member": (1, 0, 8), "twin": (2, 0, 8), "vtable": (3, 0, 8), "getMeta": (4, 0, 8)}
    HEADERS = [("", (0, 0, 0, 0, 0, 0))] + [(label, (1, 0, flags, 0, 0, 8)) for label, flags in
                                            ((".text", 6), (".text", 6), (".vtables", 2), (".text", 6))]

    def dead(self, opaque):
        with mock.patch.object(verify, "object_relocs", lambda _obj, target_section: self.RELOCS[target_section]):
            return verify.dead_data("unit.o", self.HEADERS, self.SYMS, {1, 2}, set(), opaque)

    def test_the_twin_keeps_the_vtable_only_when_it_is_the_units_own(self):
        self.assertEqual(self.dead(()), set())
        self.assertEqual(self.dead({2}), {3})


class UnreachedData(unittest.TestCase):
    """beWeapon.cpp emits beWeapon's vtable and never names it: the constructor is inlined in the library's
    registration only, whose row binds the name."""
    VT, VTABLE = "__vt__Q33Gap3Bec8beWeapon", verify.VADDR_BASE
    SYMS = {VT: (2, 0, 12), "__vt__Declared": ("UND", 0, 0), "_unbound": (3, 0, 4)}
    RAW, RELOCATED = struct.pack("<3I", 0, 7, 0), {0, 8}

    def fits(self, words):
        image = bytes(verify.FILE_BASE) + struct.pack("<%dI" % len(words), *words)
        retail = collections.namedtuple("Retail", "image")(image)
        return whole_file_rows.datum_fits(self.RAW, self.RELOCATED, retail, self.VTABLE)

    def found(self, data=(), placed=(), fits=True):
        bound = {self.VT: self.VTABLE, "__vt__Declared": 0x530000}
        return whole_file_rows.unreached_data(self.SYMS, dict(data), bound, set(placed).__contains__,
                                                 lambda _section, _address: fits)

    def test_an_emitted_vtable_another_row_names_is_the_files(self):
        self.assertEqual(self.found(), {self.VT: self.VTABLE})

    def test_a_reached_placed_or_unfit_vtable_is_not(self):
        self.assertEqual(self.found(data={self.VT: self.VTABLE}), {})
        self.assertEqual(self.found(placed=[self.VTABLE]), {})
        self.assertEqual(self.found(fits=False), {})

    def test_retails_words_decide_the_fit(self):
        self.assertTrue(self.fits((0x500000, 7, 0x3a1820)))
        self.assertFalse(self.fits((0x500000, 8, 0x3a1820)))
        # a unit built without RTTI gave the copy retail kept
        self.assertFalse(self.fits((0, 7, 0x3a1820)))
        self.assertFalse(self.fits((0x500000, 7)))


class VtableTwin(unittest.TestCase):
    """The Bec unit (RTTI on) converts igNamedObject subclasses, so it emits igNamedObject's vtable and getMeta,
    which have no key function. Retail kept attrs' copies (-RTTI off): getMeta at 0x142b60, a profile twin, and the
    vtable at 0x524950, whose RTTI word is 0 where the unit's copy names its RTTI record. The vtable is the twin's
    too: the rows walk it as the twin's datum, and verify compares it under the twin's profile."""
    VT, META, RTTI = "__vt__Q33Gap4Core13igNamedObject", "getMeta__Q33Gap4Core13igNamedObjectCFv", \
        "__RTTI__Q33Gap4Core13igNamedObject"
    OWN_VT, OWN_META = "__vt__Q33Gap3Bec8beSeData", "getMeta__Q33Gap3Bec8beSeDataCFv"
    BASE_INLINE = "preWrite__Q33Gap4Core12igObjectListFv"
    MEMBER, VTABLE, COPY = 0x346300, 0x524950, 0x142b60
    SYMS = {"member": (1, 0, 4), VT: (2, 0, 12), RTTI: (3, 0, 8), META: (4, 0, 8), OWN_VT: (5, 0, 12)}
    HEADERS = [("", (0, 0, 0, 0, 0, 0))] + [(label, (1, 0, flags, 0, 0, size)) for label, flags, size in
                                            ((".text", 6, 4), (".vtables", 2, 12), (".rodata", 2, 8),
                                             (".text", 6, 8), (".vtables", 2, 12))]
    RELOCS = {1: [(1, 0, 2, VT, 0)], 2: [(2, 0, 2, RTTI, 0), (2, 8, 2, META, 0)], 3: [], 4: [],
              5: [(5, 0, 2, "__RTTI__Q33Gap3Bec8beSeData", 0), (5, 4, 2, BASE_INLINE, 0), (5, 8, 2, OWN_META, 0)]}

    class Copy:
        def __init__(self, section, size, relocs=()):
            self.section, self.raw, self.relocs = section, bytes(size), list(relocs)

        def fits(self, _retail, _va):
            return True

    class Retail:
        gp = 0

        def __init__(self, words):
            self.words = words

        def word(self, va):
            return self.words[va]

    def reach(self, rtti_word, twin):
        functions = {"member": self.Copy(1, 4, self.RELOCS[1]), self.META: self.Copy(4, 8)}
        retail = self.Retail({self.MEMBER: self.VTABLE, self.VTABLE: rtti_word, self.VTABLE + 8: self.COPY,
                              rtti_word: 0, rtti_word + 4: 0})
        copy = self.Copy(4, 8)
        twins = lambda name, address: copy if twin and (name, address) == (self.META, self.COPY) else None
        with mock.patch.object(verify, "object_relocs", lambda _obj, target_section: self.RELOCS[target_section]), \
                mock.patch.object(verify, "object_section", lambda _obj, _label, index: bytes(self.HEADERS[index][1][5])), \
                mock.patch.object(whole_file_rows, "exception_tables", lambda *_args: {}):
            return whole_file_rows.reach({"member": self.MEMBER}, retail, self.SYMS, self.HEADERS, "unit.o",
                                         functions, {}, {}, 0x370780, twins)[:2]

    def test_the_rows_leave_the_twin_vtables_rtti_record_to_the_twin(self):
        self.assertEqual(self.reach(0, True), ({self.VT: self.VTABLE}, {self.META: self.COPY}))

    def test_a_vtable_of_the_files_own_profile_keeps_its_rtti_record(self):
        self.assertEqual(self.reach(0x534000, False),
                         ({self.VT: self.VTABLE, self.RTTI: 0x534000}, {self.META: self.COPY}))

    def test_verify_defers_only_a_vtable_whose_own_getmeta_is_a_twin(self):
        folder, sub = "__vt__Q33Gap4Core8igFolder", "getSubFolders__Q33Gap4Core8igFolderCFv"
        group = collections.namedtuple("Group", "data")(((self.VT, self.VTABLE), (self.OWN_VT, 0x534000),
                                                         (folder, 0x52fee0), ("member_datum", 0x540000)))
        syms, relocs = {**self.SYMS, folder: (6, 0, 12)}, {**self.RELOCS, 6: [(6, 8, 2, sub, 0)]}
        attrs = unitprofiles.Profile("mwcc", "-O4,s -RTTI off", "off")
        with mock.patch.object(verify, "object_relocs", lambda _obj, target_section: relocs[target_section]), \
                mock.patch.object(verify, "object_syms", lambda _obj: (syms, {})):
            twins = verify.vtable_twins("unit.o", group, {attrs: [self.META, self.BASE_INLINE, sub]})
        # beSeData's vtable names a base's twin (igObjectList::preWrite), but its own getMeta is the unit's;
        # core's igFolder vtable names another unit's copy of an out-of-line virtual, and stays core's own
        self.assertEqual(twins, {self.VT: attrs})


class TableExternals(unittest.TestCase):
    """beTransformSync_GetVTable: retail's exception table names the igNodeView destructor
    (0x195a90) as the cleanup of its base subobject, and no member calls it. The rows must still
    bind it, from the retail table word, or the table relocation is unresolved in verify."""
    OWNER, NAME, CLEANUP = 0x3410c0, "beTransformSync_GetVTable", "__dt__10igNodeViewFv"
    SOURCE = '''
extern "C" {
extern int DAT_005284f0[4];
extern int DAT_005397d0[4];
extern void *DAT_00586dc8[4];
int beTransformSync_GetVTable(void);
}
struct igObjectView { int *vtable; unsigned int refCount; igObjectView(); };
struct igMatrix44fView { float m[16]; igMatrix44fView(); };
struct SyncTransformListField { int *p; SyncTransformListField() { p = 0; } ~SyncTransformListField(); };
struct igTransformVtable { igTransformVtable(int **slot) { *slot = DAT_005284f0; } };
struct TransformSyncVtable { TransformSyncVtable(int **slot) { *slot = DAT_005397d0; } };
struct igNodeView : igObjectView {
    int name, bound, parentList, flags, handle, childList;
    igNodeView() { name = 0; bound = 0; parentList = 0; childList = 0; }
    ~igNodeView();
};
struct igTransformView : igNodeView, igTransformVtable {
    igMatrix44fView m;
    int target, mvm, transformInput;
    igTransformView() : igTransformVtable(&vtable) { mvm = 0; transformInput = 0; }
    ~igTransformView();
};
struct TransformSyncView : igTransformView, TransformSyncVtable {
    SyncTransformListField syncTransformList;
    TransformSyncView() : TransformSyncVtable(&vtable) { }
    ~TransformSyncView() { vtable = DAT_005397d0; }
};
int beTransformSync_GetVTable(void) {
    TransformSyncView transform;
    return *(int *)((char *)&transform + *(int *)((char *)DAT_00586dc8[0] + 916));
}
'''
    EXTERNALS = {"__ct__12igObjectViewFv": 0x2fef20, "__ct__15igMatrix44fViewFv": 0x190380,
                 "__dt__10igNodeViewFv": 0x195a90, "__dt__15igTransformViewFv": 0x1962d0,
                 "__dt__22SyncTransformListFieldFv": 0x341160}

    def setUp(self):
        self.elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, self.elf)):
            self.skipTest("private compiler or retail image unavailable")
        self.symbols = os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt")
        profile = unitprofiles.resolve(self.OWNER, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile
        self.assertEqual(profile.exceptions, "on")
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-table-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        source = self.root / "unit.cpp"
        source.write_text(self.SOURCE)
        self.obj = self.root / "unit.o"
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, profile.compiler,
                                       unitprofiles.command_flags(profile), str(source), str(self.obj)),
                       cwd=verify.ROOT, check=True, capture_output=True)

    def rows(self):
        """(data, externals, stripped) as whole_file_rows.main derives them for the one member."""
        syms, headers, functions = whole_file_rows.text_functions(str(self.obj))
        retail = whole_file_rows.Retail(str(self.elf))
        by_name, by_va = verify.load_symbols(self.symbols)
        names = {name: address for name, (address, _size) in by_name.items()}
        placed, records = {self.NAME: self.OWNER}, exceptions.load()
        data, duplicates, externals = whole_file_rows.reach(placed, retail, syms, headers, str(self.obj),
                                                            functions, records, names,
                                                            self.OWNER + by_va[self.OWNER][1])
        self.assertEqual(duplicates, {})
        externals = whole_file_rows.table_externals(placed, retail, syms, headers, str(self.obj), functions,
                                                    records, names, data, externals, by_va)
        return data, externals, sorted(n for n in functions if n not in placed)

    def test_a_cleanup_only_the_table_names_is_an_external(self):
        _data, externals, _stripped = self.rows()
        self.assertEqual(externals, self.EXTERNALS)

    def verify(self, drop=()):
        data, externals, stripped = self.rows()
        named, anon = whole_file_rows.data_rows(data)
        overlay = self.root / "objects.json"
        overlay.write_text(json.dumps({"0x%08x" % self.OWNER: {
            "whole_file": True, "symbol": self.NAME, "stripped": stripped, "data": named, "anon": anon,
            "externals": {k: "0x%08x" % v for k, v in externals.items() if k not in drop}}}))
        unitobjects.load.cache_clear()
        self.addCleanup(unitobjects.load.cache_clear)
        group, = unitobjects.load(str(overlay))
        ok, report, _records = verify.verify_emitted_object(str(self.obj), group, str(self.elf), self.symbols)
        return ok, report

    def test_the_derived_row_verifies_the_table_exactly(self):
        ok, report = self.verify()
        self.assertTrue(ok, report)
        self.assertIn("exc=ok cat=match", report.splitlines()[0])
        self.assertIn("MATCH exception table (beTransformSync_GetVTable) 0x54302c 15B", report)

    def test_without_the_cleanup_external_the_table_differs(self):
        with mock.patch.object(compiler_names, "load", return_value={}):
            ok, report = self.verify(drop=(self.CLEANUP,))
        self.assertFalse(ok)
        self.assertIn("unresolved relocation '__dt__10igNodeViewFv'", report)

    def test_the_compiler_name_map_binds_the_cleanup_without_a_row(self):
        mapped = {self.CLEANUP: (self.EXTERNALS[self.CLEANUP], "igNodeView_Destroy")}
        with mock.patch.object(compiler_names, "load", return_value=mapped):
            ok, report = self.verify(drop=(self.CLEANUP,))
        self.assertTrue(ok, report)
        self.assertIn("exc=ok cat=match", report.splitlines()[0])


class RuntimeRows(unittest.TestCase):
    """The MWCC runtime files, exceptions on. New.cpp's `throw(std::bad_alloc)` specification names a
    type string that only its exception table reaches. NMWException.cpp's `operator new` throws a
    `std::bad_alloc`, passing its destructor's address (a `lui`/`addiu` pair) and storing its vtable;
    the vtables name the other `std::exception` and `std::bad_alloc` virtual functions, which no member
    calls. The retail linker kept New.cpp's copies, so all four are duplicates, never `stripped`."""
    NEW, NMW = (0x100390, 0x1007e0, "New"), (0x1007e0, 0x100cb0, "NMWException")

    def setUp(self):
        self.elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (verify.WIBO_DEFAULT, self.elf)):
            self.skipTest("private compiler or retail image unavailable")
        self.symbols = os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt")
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-runtime-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        unitobjects.load.cache_clear()
        self.addCleanup(unitobjects.load.cache_clear)

    def compile(self, lo, source, stem):
        profile = unitprofiles.resolve(lo, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT).profile
        self.assertEqual(profile.exceptions, "on")
        obj = self.root / f"{stem}.o"
        subprocess.run(cc.compile_argv(verify.WIBO_DEFAULT, profile.compiler, unitprofiles.command_flags(profile),
                                       str(source), str(obj)),
                       cwd=verify.ROOT, check=True, capture_output=True)
        return obj

    def reach(self, unit):
        lo, hi, stem = unit
        obj = self.compile(lo, os.path.join(verify.ROOT, f"src/runtime/{stem}.cpp"), stem)
        group = unitobjects.group_for(lo)
        syms, headers, functions = whole_file_rows.text_functions(str(obj))
        names = {name: va for name, (va, _size) in verify.load_symbols(self.symbols)[0].items()}
        placed = {group.symbol: lo, **dict(group.emitted)}
        rows = whole_file_rows.reach(placed, whole_file_rows.Retail(str(self.elf)), syms, headers, str(obj),
                                     functions, exceptions.load(), names, hi)
        return rows, group, obj, syms, headers, functions

    def rows(self, group):
        """A row's `data` and `anon` as whole_file_rows writes them for what the file reaches; New.cpp defines the
        new handler and its flag for operator new's file (unreached_data)."""
        return ({name: "0x%08x" % va for name, va in group.data
                 if group.owner != 0x100390 or name not in ("__new_handler__3std", "__throws_bad_alloc__3std")},
                ["0x%08x" % va for va in group.anon])

    def named_by_text(self, obj, headers):
        return {r[3] for i, (name, _h) in enumerate(headers) if name == ".text"
                for r in verify.object_relocs(str(obj), target_section=i)}

    def test_a_datum_only_an_exception_table_names_has_a_row(self):
        (data, _duplicates, _externals), group, obj, syms, headers, functions = self.reach(self.NEW)
        table = whole_file_rows.exception_tables(syms, headers, str(obj), functions)["__default_new_handler__3stdFv"]
        label, = [r[3] for r in verify.object_relocs(str(obj), target_section=table) if r[3].startswith("@")]
        self.assertNotIn(label, self.named_by_text(obj, headers))
        self.assertEqual(data[label], 0x4d1c30)
        self.assertEqual(whole_file_rows.data_rows(data), self.rows(group))

    def test_functions_only_a_kept_vtable_names_are_duplicates(self):
        (data, duplicates, _externals), group, obj, _syms, headers, functions = self.reach(self.NMW)
        self.assertEqual(duplicates, {"__dt__Q23std9exceptionFv": 0x100670, "what__Q23std9exceptionCFv": 0x1006c0,
                                      "__dt__Q23std9bad_allocFv": 0x100770, "what__Q23std9bad_allocCFv": 0x1007d0})
        self.assertEqual(duplicates, dict(group.duplicates))
        self.assertEqual(whole_file_rows.data_rows(data), self.rows(group))
        members = {name for name, _va in group.emitted} | {group.symbol}
        named = {(r[3], r[2]) for name in members for r in functions[name].relocs if r[3] in duplicates}
        self.assertEqual(named, {("__dt__Q23std9bad_allocFv", whole_file_rows.R_HI16),
                                 ("__dt__Q23std9bad_allocFv", whole_file_rows.R_LO16)})

    def test_a_body_a_kept_vtable_names_cannot_be_stripped(self):
        _rows, group, obj, *_ = self.reach(self.NMW)
        overlay = self.root / "objects.json"
        named, anon = self.rows(group)
        overlay.write_text(json.dumps({"0x%08x" % group.owner: {
            "whole_file": True, "symbol": group.symbol,
            "emitted": {name: "0x%08x" % va for name, va in group.emitted},
            "stripped": sorted(name for name, _va in group.duplicates), "data": named, "anon": anon}}))
        unitobjects.load.cache_clear()
        stripped, = unitobjects.load(str(overlay))
        ok, report, _records = verify.verify_emitted_object(str(obj), stripped, str(self.elf), self.symbols)
        self.assertFalse(ok)
        self.assertIn("a referenced body cannot have been dead-stripped", report)
        ok, report, _records = verify.verify_emitted_object(str(obj), group, str(self.elf), self.symbols)
        self.assertTrue(ok, report)

    def test_a_header_that_declares_more_keeps_the_row(self):
        """One more anonymous enum ahead of the file's code, as when the exception header gained one,
        moves every numbered label after it (`@247` becomes `@248`). The row lists the anonymous data
        by address, so the file still verifies, each datum bound where retail reads it."""
        lo, _hi, stem = self.NMW
        wrapper = self.root / "renumbered.cpp"
        wrapper.write_text(f'enum {{ RenumberingProbe }};\n#include "src/runtime/{stem}.cpp"\n')
        group = unitobjects.group_for(lo)
        bound = []
        for obj in (self.compile(lo, os.path.join(verify.ROOT, f"src/runtime/{stem}.cpp"), "plain"),
                    self.compile(lo, wrapper, "renumbered")):
            ok, report, records = verify.verify_emitted_object(str(obj), group, str(self.elf), self.symbols)
            self.assertTrue(ok, report)
            bound.append({name: va for name, va in records.data.items() if unitobjects.is_anonymous(name)})
        plain, renumbered = bound
        self.assertNotEqual(set(plain), set(renumbered))
        self.assertEqual(sorted(plain.values()), sorted(renumbered.values()))
        self.assertEqual(sorted(plain.values()), list(group.anon))


class SharedStaticOwner(unittest.TestCase):
    """libkernl's libosd.c starts with `static setup`, a name exit.c and alarm.c define too, which
    symbols.txt calls `setup_libosd`: the row keeps the source's name as `symbol`."""
    COMPILER = os.path.join(verify.ROOT, "local", "ee-gcc2.9-991111-01", "bin", "ee-gcc")

    def test_the_owners_source_name_is_the_rows_symbol(self):
        elf = Path(verify.ROOT) / "orig/SLUS-20836/SLUS_208.36"
        if not all(Path(p).exists() for p in (self.COMPILER, elf)):
            self.skipTest("private compiler or retail image unavailable")
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            whole_file_rows.main(["--src", os.path.join(verify.ROOT, "src/sony/libkernl"), "--files", "libosd",
                                  "--range", "0x114220", "0x1143a0", "--compiler", "ee-gcc-2.9",
                                  "--flags", "-O2 -G0 -ffunction-sections -Iinclude", "--unit", "sony_libkernl"])
        row = json.loads(out.getvalue())["0x00114220"]
        self.assertEqual(row["symbol"], "setup")
        self.assertEqual(verify.load_symbols(os.path.join(verify.ROOT, "config/SLUS-20836/symbols.txt"))[1][0x114220][0],
                         "setup_libosd")
        self.assertEqual(row["emitted"]["Copy"], "0x00114230")


class MergeRows(unittest.TestCase):
    def test_a_held_out_functions_row_survives(self):
        overlay = {"0x00100000": {"whole_file": True, "emitted": {"b": "0x00100100"}},
                   "0x00100200": {"emitted": {"held_helper": "0x00100240"}},
                   "0x00100300": {"emitted": {"joined_helper": "0x00100340"}},
                   "0x00100800": {"emitted": {"other": "0x00100840"}}}
        rows = {"0x00100000": {"whole_file": True, "emitted": {"b": "0x00100100", "joined": "0x00100300"}}}
        merged = whole_file_rows.merge_rows(overlay, 0x100000, 0x100400, rows)
        self.assertEqual(sorted(merged), ["0x00100000", "0x00100200", "0x00100800"])
        self.assertEqual(merged["0x00100000"], rows["0x00100000"])

    def test_a_stale_whole_file_row_goes(self):
        overlay = {"0x00100100": {"whole_file": True, "emitted": {"c": "0x00100200"}}}
        rows = {"0x00100000": {"whole_file": True, "emitted": {"b": "0x00100100"}}}
        self.assertEqual(whole_file_rows.merge_rows(overlay, 0x100000, 0x100400, rows), rows)


class SharedStatics(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="dw4-statics-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        (self.root / "src").mkdir()
        (self.root / "src/a.c").write_text("int a_owner(void) { return 0; }\nstatic int shared(void) { return 1; }\n")
        (self.root / "src/b.c").write_text("static int shared(void) { return 2; }\n")
        self.symbols = self.root / "symbols.txt"

    def scan(self, rows, symbols):
        self.symbols.write_text(symbols)
        overlay = self.root / "objects.json"
        overlay.write_text(json.dumps(rows))
        unitobjects.load.cache_clear()
        unitobjects.names.cache_clear()
        return units.scan(str(self.root / "src"), str(self.symbols), str(overlay))

    def test_whole_file_row_places_the_retail_function(self):
        row = {"0x00100000": {"whole_file": True, "emitted": {"shared": "0x00100010"}}}
        index = self.scan(row, "00100000 000010 a_owner\n00100010 000010 shared\n")
        self.assertTrue(index["shared"].endswith("src/a.c"))

    def test_name_retail_lacks_belongs_to_neither(self):
        self.assertNotIn("shared", self.scan({}, "00100000 000010 a_owner\n"))

    def test_real_clash_still_refused(self):
        with self.assertRaisesRegex(ValueError, "already defined"):
            self.scan({}, "00100000 000010 a_owner\n00100010 000010 shared\n")


class BssData(unittest.TestCase):
    """A file's own `.bss` statics: one `@bss` data row, compared with the zeros retail's loader fills."""
    OWNER, MEMBER, DATA = 0x180000, 0x180100, 0x190000
    COMPILER = os.path.join(verify.ROOT, "local", "ee-gcc2.9-991111-01", "bin", "ee-gcc")
    SOURCE = ("static int state[4];\n"
              "static int other[2];\n"
              "int fixture_read(void) { return state[2] + other[1]; }\n"
              "int fixture_write(int v) { state[1] = v; return 0; }\n")

    def setUp(self):
        if not Path(self.COMPILER).exists():
            self.skipTest("private compiler unavailable")
        if not shutil.which("mipsel-linux-gnu-ld"):
            self.skipTest("GNU MIPS tools unavailable")
        temp = tempfile.TemporaryDirectory(prefix="dw4-whole-file-bss-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        source, self.obj = self.root / "fixture.c", self.root / "fixture.o"
        source.write_text(self.SOURCE)
        self.assertEqual(eegcc_compile.main([self.COMPILER, "-O2", "-G0", "-ffunction-sections",
                                             str(source), str(self.obj)]), 0)
        syms, _ = verify.object_syms(str(self.obj))
        self.assertEqual(syms["@bss"][1], 0)
        # Link the object with GNU ld, without the verifier, for the bytes retail would hold.
        placed = {"fixture_read": self.OWNER, "fixture_write": self.MEMBER, "@bss": self.DATA}
        linked = self.root / "linked.o"
        shutil.copyfile(self.obj, linked)
        names = {syms[name][0]: f".place{syms[name][0]}" for name in placed}
        verify.rename_object_sections(str(linked), names)
        script = self.root / "fixture.ld"
        rows = [f".out{syms[name][0]} 0x{address:x} : {{ *({names[syms[name][0]]}) }}"
                for name, address in placed.items()]
        script.write_text("SECTIONS {\n" + "\n".join(rows) + "\n/DISCARD/ : { *(.mdebug) *(.reginfo) } }\n")
        out = self.root / "fixture.out"
        subprocess.run(["mipsel-linux-gnu-ld", "--no-warn-mismatch", "-T", str(script), str(linked),
                        "-o", str(out)], check=True, capture_output=True)
        filesz = 0x180200 - verify.VADDR_BASE
        image = bytearray([0xa5]) * (filesz + verify.FILE_BASE)
        for name in ("fixture_read", "fixture_write"):
            body = verify.object_section(str(out), f".out{syms[name][0]}")
            start = placed[name] - verify.VADDR_BASE + verify.FILE_BASE
            image[start:start + len(body)] = body
        image[:6] = b"\x7fELF\x01\x01"
        # one loaded segment: the code from the file, then zeros up to its memory size (the `.bss`)
        struct.pack_into("<I", image, 0x1c, 0x34)
        struct.pack_into("<8I", image, 0x34, 1, verify.FILE_BASE, verify.VADDR_BASE, verify.VADDR_BASE,
                         filesz, self.DATA + 0x100 - verify.VADDR_BASE, 7, 0x80)
        struct.pack_into("<HH", image, 0x2a, 32, 1)
        reginfo = len(image)
        image.extend(struct.pack("<6I", 0, 0, 0, 0, 0, 0x210000))
        strings = b"\0.shstrtab\0.reginfo\0"
        strings_at = len(image)
        image.extend(strings)
        image.extend(b"\0" * (-len(image) % 4))
        shoff = len(image)
        image.extend(bytes(40))
        image.extend(struct.pack("<10I", 1, 3, 0, 0, strings_at, len(strings), 0, 0, 1, 0))
        image.extend(struct.pack("<10I", 11, 0x70000006, 0, 0, reginfo, 24, 0, 0, 4, 0))
        struct.pack_into("<I", image, 0x20, shoff)
        struct.pack_into("<HHH", image, 0x2e, 40, 3, 1)
        self.image = self.root / "fixture.elf"
        self.image.write_bytes(image)
        self.symbols = self.root / "symbols.txt"
        self.symbols.write_text(f"{self.OWNER:08x} {syms['fixture_read'][2]:06x} fixture_read\n"
                                f"{self.MEMBER:08x} {syms['fixture_write'][2]:06x} fixture_write\n")
        self.registry = self.root / "objects.json"

    def verify(self, data):
        self.registry.write_text(json.dumps({hex(self.OWNER): {
            "whole_file": True, "emitted": {"fixture_write": hex(self.MEMBER)}, "data": {"@bss": hex(data)}}}))
        group = unitobjects.group_for(self.OWNER, self.registry)
        return verify.verify_emitted_object(str(self.obj), group, str(self.image), str(self.symbols), jumptables={})

    def test_a_nobits_section_reads_as_zeros(self):
        syms, _ = verify.object_syms(str(self.obj))
        section = syms["@bss"][0]
        size = verify.elf_section_headers(str(self.obj))[section][1][5]
        self.assertEqual(verify.object_section(str(self.obj), ".bss", section), bytes(size))

    def test_loaded_bytes_fill_zeros_past_the_file(self):
        image = self.image.read_bytes()
        self.assertEqual(verify.loaded_bytes(image, 0x1801fe, 4), image[0x8027e:0x80280] + bytes(2))
        self.assertEqual(verify.loaded_bytes(image, self.DATA + 0xfc, 8), bytes(4))

    def test_statics_at_their_retail_address_match(self):
        ok, report, _records = self.verify(self.DATA)
        self.assertTrue(ok, report)
        self.assertIn(f"MATCH data .bss 0x{self.DATA:x}", report)

    def test_statics_over_file_bytes_differ(self):
        ok, report, _records = self.verify(self.OWNER + 0x80)
        self.assertFalse(ok)
        self.assertIn(f"DIFFER data .bss 0x{self.OWNER + 0x80:x}", report)

    def test_each_isolated_member_links(self):
        _ok, _report, records = self.verify(self.DATA)
        group = unitobjects.group_for(self.OWNER, self.registry)
        for address, other in ((self.OWNER, "fixture_write"), (self.MEMBER, "fixture_read")):
            member = self.root / f"member_{address:x}.o"
            shutil.copyfile(self.obj, member)
            verify.isolate_emitted_body(str(member), address, records, group, str(self.symbols),
                                        source=str(self.obj))
            script = self.root / f"member_{address:x}.ld"
            script.write_text(f"DAT_{self.DATA:08x} = 0x{self.DATA:x};\n{other} = 0x{self.OWNER + self.MEMBER - address:x};\n"
                              f"SECTIONS {{\n.text 0x{address:x} : {{ *(.text) }}\n/DISCARD/ : {{ *(.reginfo) }}\n}}\n")
            linked = subprocess.run(["mipsel-linux-gnu-ld", "-T", str(script), "-G0", "--no-warn-mismatch",
                                     "-o", str(self.root / f"member_{address:x}.elf"), str(member)],
                                    capture_output=True, text=True)
            self.assertEqual(linked.returncode, 0, linked.stderr)


if __name__ == "__main__":
    unittest.main()
