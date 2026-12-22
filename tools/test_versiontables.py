"""tools/versiontables.py: another version's tables follow from the USA's, the address map and the version's own rows."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project  # noqa: E402
import versiontables as vt  # noqa: E402


class AddressMap(unittest.TestCase):
    MAP = vt.Map([(0x100000, 0x100000), (0x100100, 0x100180), (0x500000, 0x500700)], 0x100000, 0x58d280)

    def test_a_row_holds_up_to_the_next(self):
        self.assertEqual([self.MAP.at(a) for a in (0x1000fc, 0x100100, 0x4ffffc, 0x500000, 0x58d280)],
                         [0x1000fc, 0x100180, 0x50007c, 0x500700, 0x58d980])

    def test_what_is_no_address_of_the_image_stays(self):
        self.assertEqual([self.MAP.at(a) for a in (0x50d, 0xfffff, 0x58d281, 0x70000000)], [0x50d, 0xfffff, 0x58d281, 0x70000000])

    def test_text_keeps_the_form_of_its_addresses(self):
        self.assertEqual(self.MAP.text("0x00100100 0x100100 DAT_00500010 0x12000000"),
                         "0x00100180 0x100180 DAT_00500710 0x12000000")

    def test_a_map_out_of_order_or_not_from_the_start_is_refused(self):
        for rows in ([], [(0x100100, 0x100100)], [(0x100000, 0x100000), (0x100200, 0x100200), (0x100100, 0x100180)]):
            with self.assertRaises(ValueError):
                vt.Map(rows, 0x100000, 0x58d280)


class Rows(unittest.TestCase):
    MAP = AddressMap.MAP

    def test_a_function_s_own_row_gives_its_size_and_a_new_function_is_added(self):
        usa = [["00100000", "000040", "a"], ["00100100", "000020", "b", "N::b"]]
        own = [["00100180", "000030", "b", "N::b"], ["00100200", "000008", "c"]]
        self.assertEqual(vt.symbol_rows(usa, own, self.MAP),
                         [["00100000", "000040", "a"], ["00100180", "000030", "b", "N::b"], ["00100200", "000008", "c"]])

    def test_a_range_ends_at_the_next_one_or_with_its_last_function(self):
        usa = [["0x00100000", "0x00100100", "a"], ["0x00100100", "0x00100120", "b"], ["0x00500000", "0x00500008", "c"]]
        self.assertEqual(vt.range_rows(usa, self.MAP, {0x100120: 0x1001b0}),
                         [["0x00100000", "0x00100180", "a"], ["0x00100180", "0x001001b0", "b"], ["0x00500700", "0x00500708", "c"]])

    def test_a_unit_row_takes_a_named_value_from_the_version_and_an_own_row_whole(self):
        usa = {"0x00100100": {"whole_file": True, "data": {"__code_size__": "0x00381c00", "x": "0x00500000"},
                              "anon": ["0x00500010", "0x00100100"]}, "0x00100000": {"data": {"y": "0x00100000"}}}
        own = {"0x00100000": {"data": {"y": "0x00500800"}}}
        self.assertEqual(vt.unit_rows(usa, own, self.MAP, {"__code_size__": "0x00382900"}),
                         {"0x00100000": {"data": {"y": "0x00500800"}},
                          "0x00100180": {"whole_file": True, "data": {"__code_size__": "0x00382900", "x": "0x00500700"},
                                         "anon": ["0x00100180", "0x00500710"]}})

    def test_two_compilers_are_two_rows(self):
        usa = [["@compiler", "a", "1"], ["@compiler", "b", "2"], ["0x00100000", "x"]]
        self.assertEqual(vt.overlaid(usa, [["@compiler", "b", "3"], ["0x00100200", "y"]], vt.place),
                         [["@compiler", "a", "1"], ["@compiler", "b", "3"], ["0x00100000", "x"], ["0x00100200", "y"]])

    def test_only_a_unit_built_with_mwcc_names_the_version(self):
        self.assertEqual([vt.flagged(["", "", "u", compiler, "-O2", "off"], " -DV")[4] for compiler in ("b52", "ee-gcc-2.9", "vuasm")],
                         ["-O2 -DV", "-O2", "-O2"])


class Kept(unittest.TestCase):
    def test_the_map_of_each_version_meets_its_section_starts(self):
        usa = project.numbers(project.read_config(vt.USA)["sections"])
        for version in project.VERSIONS[1:]:
            here, address = project.numbers(project.read_config(version)["sections"]), vt.read_map(version)
            for name in ("microcode", "data", "rodata", "init", "ctor", "vtables", "exception", "exceptix", "literal", "bss", "end"):
                self.assertEqual("%s %s %#x" % (version, name, address.at(usa[name])), "%s %s %#x" % (version, name, here[name]))


if __name__ == "__main__":
    unittest.main()
