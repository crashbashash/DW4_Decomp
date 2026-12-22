"""Unity-built units: tools read a unit's `#include "src/..."` fragments as the compiler does."""
import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import srctext  # noqa: E402
import unitobjects  # noqa: E402
import units  # noqa: E402


def write(root, rel, text):
    path = os.path.join(root, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as fh:
        fh.write(text)
    return path


class Expansion(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = self.tmp.name
        write(self.root, "src/engine/lib/Lib.h", 'int shared(void);\n#include "dw4/support/reflected.h"\n')
        write(self.root, "src/engine/lib/First.inc", "int first(void) { return 1; }\n")
        write(self.root, "src/engine/lib/Second.inc",
              '#include "src/engine/lib/Nested.inc"\nint second(void) { return 2; }\n')
        write(self.root, "src/engine/lib/Nested.inc", "static int nested(void) { return 3; }\n")
        self.unit = write(self.root, "src/engine/lib/Lib.cpp",
                          '#include "src/engine/lib/Lib.h"\n#include "src/engine/lib/First.inc"\n'
                          '#include "src/engine/lib/Second.inc"\n')

    def tearDown(self):
        self.tmp.cleanup()

    def test_expands_repository_includes_in_order(self):
        text = srctext.read(self.unit, root=self.root)
        self.assertLess(text.index("first"), text.index("nested"))
        self.assertLess(text.index("nested"), text.index("second"))
        self.assertNotIn('#include "src/', text)

    def test_keeps_other_includes(self):
        self.assertIn('#include "dw4/support/reflected.h"', srctext.read(self.unit, root=self.root))

    def test_definitions_seen_through_fragments(self):
        names = [n for n, _s, _e in units.definitions(srctext.read(self.unit, root=self.root))]
        self.assertEqual(names, ["first", "nested", "second"])

    def test_included_lists_every_fragment(self):
        self.assertEqual(srctext.included(self.unit, root=self.root),
                         ["src/engine/lib/Lib.h", "src/engine/lib/First.inc",
                          "src/engine/lib/Second.inc", "src/engine/lib/Nested.inc"])

    def test_included_sees_an_edited_fragment(self):
        self.assertIn("src/engine/lib/Nested.inc", srctext.included(self.unit, root=self.root))
        second = os.path.join(self.root, "src/engine/lib/Second.inc")
        write(self.root, "src/engine/lib/Second.inc", "int second(void) { return 2; }\n")
        os.utime(second, ns=(1, 1))     # a new stamp whatever the clock's resolution
        self.assertEqual(srctext.included(self.unit, root=self.root),
                         ["src/engine/lib/Lib.h", "src/engine/lib/First.inc", "src/engine/lib/Second.inc"])

    def test_plain_file_unchanged(self):
        path = write(self.root, "src/engine/Plain.c", "int plain(void) { return 0; }\n")
        self.assertEqual(srctext.read(path, root=self.root), "int plain(void) { return 0; }\n")

    def test_self_include_refused(self):
        loop = write(self.root, "src/engine/lib/Loop.inc", '#include "src/engine/lib/Loop.inc"\n')
        with self.assertRaises(ValueError):
            srctext.read(loop, root=self.root)


class ScanThroughUnits(unittest.TestCase):
    def test_scan_maps_fragment_functions_to_the_unit(self):
        with tempfile.TemporaryDirectory() as root:
            write(root, "src/engine/lib/A.inc", "int fragment_a(void) { return 1; }\n")
            unit = write(root, "src/engine/lib/Lib.cpp", '#include "src/engine/lib/A.inc"\n')
            empty = write(root, "unit-objects.json", "{}")
            old = srctext.ROOT
            srctext.ROOT = root
            try:
                table = units.scan(os.path.join(root, "src"), symbols=os.devnull, unit_objects=empty)
            finally:
                srctext.ROOT = old
            self.assertEqual(table.get("fragment_a"), unit)

    def test_a_c_function_keeps_its_name_over_a_member_of_that_name(self):
        with tempfile.TemporaryDirectory() as root:
            member = write(root, "src/engine/core/Core.cpp",
                           "namespace Gap {\nnamespace Core {\n"
                           "void *igObject::malloc(int size) const {\n    return 0;\n}\n}\n}\n")
            stock = write(root, "src/newlib/malloc.c", "void *malloc(int size) {\n    return 0;\n}\n")
            empty = write(root, "unit-objects.json", "{}")
            old = srctext.ROOT
            srctext.ROOT = root
            try:
                table = units.scan(os.path.join(root, "src"), symbols=os.devnull, unit_objects=empty)
            finally:
                srctext.ROOT = old
            self.assertEqual(table.get("malloc"), stock)
            self.assertNotEqual(member, stock)

    def test_a_c_function_keeps_its_name_over_members_of_two_files(self):
        with tempfile.TemporaryDirectory() as root:
            for library, cls in (("base", "igInterfaced"), ("core", "igLog")):
                write(root, "src/engine/%s/Lib.cpp" % library,
                      "namespace Gap {\nint %s::fflush(void *stream) {\n    return 0;\n}\n}\n" % cls)
            stock = write(root, "src/newlib/fflush.c", "int fflush(void *stream) {\n    return 0;\n}\n")
            empty = write(root, "unit-objects.json", "{}")
            old = srctext.ROOT
            srctext.ROOT = root
            try:
                table = units.scan(os.path.join(root, "src"), symbols=os.devnull, unit_objects=empty)
            finally:
                srctext.ROOT = old
            self.assertEqual(table.get("fflush"), stock)

    def scan_unit(self, text, functions, owner):
        """The index of a tree of one whole-file unit: `functions` are its retail names, `owner` the first one's
        compiler name."""
        with tempfile.TemporaryDirectory() as root:
            unit = write(root, "src/engine/lib/Lib.cpp", text)
            symbols = write(root, "symbols.txt", "".join("%08x 000010 %s\n" % (0x100000 + 16 * i, name)
                                                         for i, name in enumerate(functions)))
            rows = write(root, "unit-objects.json", json.dumps({"0x00100000": {
                "whole_file": True, "symbol": owner,
                "emitted": {"f%d__Fv" % i: hex(0x100000 + 16 * i) for i in range(1, len(functions))}}}))
            old = srctext.ROOT
            srctext.ROOT = root
            unitobjects.load.cache_clear()
            try:
                table = units.scan(os.path.join(root, "src"), symbols=symbols, unit_objects=rows)
            finally:
                srctext.ROOT = old
                unitobjects.load.cache_clear()
        return {name for name, path in table.items() if path == unit}

    def test_a_unit_whose_first_function_is_a_namespaces_own(self):
        found = self.scan_unit("namespace Gap {\nnamespace Lua {\nstatic void setGlobal(int tag) {\n}\n}\n}\n",
                               ["Lua_SetGlobal", "Lua_GetGlobal"], "setGlobal__Q23Gap3LuaFi")
        self.assertLessEqual({"Lua_SetGlobal", "Lua_GetGlobal"}, found)

    def test_a_unit_whose_first_function_is_a_nested_classs_member(self):
        for definition, owner in (("void igLuaGlue::Type::init() {\n}\n", "init__Q43Gap3Lua9igLuaGlue4TypeFv"),
                                  ("igLuaGlue::Type::Type(int type) : _type(type) {\n}\n",
                                   "__ct__Q43Gap3Lua9igLuaGlue4TypeFi")):
            found = self.scan_unit("namespace Gap {\nnamespace Lua {\n%s}\n}\n" % definition,
                                   ["Type_First", "Type_IsNumber"], owner)
            self.assertLessEqual({"Type_First", "Type_IsNumber"}, found)

    def test_a_unit_whose_first_function_is_a_class_templates_member(self):
        for definition, owner in (("void Hashed<T, pow>::checkSize() {\n}\n", "checkSize__23Hashed<Q23Gap5Entry,10>Fv"),
                                  ("Hashed<T, pow>::Hashed(int hash) : _hash(hash) {\n}\n",
                                   "__ct__23Hashed<Q23Gap5Entry,10>Fi")):
            found = self.scan_unit("template <class T, unsigned int pow>\n" + definition,
                                   ["Hashed_First", "Hashed_AddToTable"], owner)
            self.assertLessEqual({"Hashed_First", "Hashed_AddToTable"}, found)


if __name__ == "__main__":
    unittest.main()
