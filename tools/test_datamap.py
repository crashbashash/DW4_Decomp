"""tools/datamap.py: a datum the source writes shorter than it is does not pass --check-tails, and the bytes between two
owned data count as alignment only when the retail linker's placement rule gives exactly them."""
import os
import tempfile
import unittest
from unittest import mock

import datamap


class NonzeroTails(unittest.TestCase):
    def test_a_table_cut_short_is_found(self):
        # ten words at 0x1000 of which the source has nine; the next datum is at 0x1030
        self.assertEqual(datamap.nonzero_tails([(0x1000, 0x1024)], [0x1000, 0x1030], [(0x1028, 0x1030)]),
                         [(0x1000, 0x1024, 0x1030)])

    def test_nonzero_bytes_behind_zeros_are_found(self):
        self.assertEqual(datamap.nonzero_tails([(0x1000, 0x1010)], [0x1000, 0x1020], [(0x1010, 0x1014)]),
                         [(0x1000, 0x1010, 0x1020)])

    def test_padding_and_adjoining_data_pass(self):
        spans = [(0x1000, 0x1024), (0x1030, 0x1034), (0x1034, 0x1038)]
        starts = [0x1000, 0x1030, 0x1034, 0x1040]
        self.assertEqual(datamap.nonzero_tails(spans, starts, [(0x1024, 0x1030), (0x1036, 0x1040)]), [])

    def test_a_datum_that_runs_into_the_next_is_named(self):
        self.assertEqual(datamap.overlaps([(0x2000, 0x2040), (0x2030, 0x2050), (0x2050, 0x2060)]), [(0x2000, 0x2040, 0x2030)])

    def test_the_zero_initialised_tail_is_not_read(self):
        self.assertEqual(datamap.nonzero_tails([(0x2000, 0x2004)], [0x2000, 0x2010], [], end=0x2000), [])


class OwnedFunctions(unittest.TestCase):
    def test_every_ee_gcc_release_aligns_its_functions_to_8(self):
        with tempfile.TemporaryDirectory() as tmp:
            units, layout = os.path.join(tmp, "units.tsv"), os.path.join(tmp, "layout.txt")
            digest = "0" * 64
            with open(units, "w") as fh:
                fh.write("@compiler\tb52\tlocal/b52/mwccps2.exe\t%s\n@compiler\tee-gcc-2.9-as210\t"
                         "local/ee-gcc2.9/bin/ee-gcc\t%s\n" % (digest, digest))
                fh.write("0x00100000\t0x00100010\tlib\tee-gcc-2.9-as210\t-O2\toff\t-\twhole file\n"
                         "0x00100010\t0x00100020\tgame\tb52\t-O4\toff\t-\twhole file\n")
            with open(layout, "w") as fh:
                fh.write("00100000 000010 code f\n00100010 000010 code g\n")
            with mock.patch.object(datamap, "UNITS", units), mock.patch.object(datamap, "LAYOUT", layout):
                self.assertEqual(datamap.owned_functions({"f": "match", "g": "match"}),
                                 [(0x100000, 0x100010, 8), (0x100010, 0x100020, 16)])


class AlignmentSpans(unittest.TestCase):
    RODATA, SDATA = 0x4D2000, 0x554980

    def spans(self, data, zero=True, starts=()):
        return datamap.alignment_spans(data, lambda lo, hi: zero, starts)

    def test_the_gap_the_second_datum_asks_for(self):
        a = self.RODATA
        self.assertEqual(self.spans([(a, a + 5, 8), (a + 16, a + 40, 16)]), [(a + 5, a + 16)])
        # a word is raised to 8 there, and to 4 only in the regions of single words
        self.assertEqual(self.spans([(a, a + 4, 4), (a + 8, a + 12, 4)]), [(a + 4, a + 8)])
        b = self.SDATA
        self.assertEqual(self.spans([(b, b + 1, 1), (b + 4, b + 5, 1)]), [(b + 1, b + 4)])

    def test_an_output_section_starts_on_its_own_alignment(self):
        starts = datamap.SECTION_STARTS[1:2]
        start = starts[0][0]
        # up to the section's start, and again from there: its first datum may be nobody's yet
        self.assertEqual(self.spans([(start - 40, start - 30, 8)] + starts), [(start - 30, start)])
        self.assertEqual(self.spans([(start - 40, start - 30, 8), (start + 8, start + 12, 4)] + starts), [(start - 30, start)])
        self.assertEqual(self.spans([(start - 200, start - 140, 8)] + starts), [])

    def test_only_an_address_a_datum_could_have_counts_as_a_start(self):
        a = self.RODATA
        neighbours = [(a, a + 5, 8), (a + 16, a + 40, 16)]
        self.assertEqual(self.spans(neighbours, starts=[a + 8]), [])
        self.assertEqual(self.spans(neighbours, starts=[a + 12, a + 7]), [(a + 5, a + 16)])

    def test_a_longer_gap_holds_data_nobody_owns(self):
        a = self.RODATA
        self.assertEqual(self.spans([(a, a + 5, 8), (a + 16, a + 20, 4)]), [])

    def test_a_gap_with_a_datum_of_its_own_or_with_bytes_in_it(self):
        a = self.RODATA
        data = [(a, a + 4, 4), (a + 16, a + 48, 16)]
        self.assertEqual(self.spans(data, starts=[a + 8]), [])
        self.assertEqual(self.spans(data, zero=False), [])
        self.assertEqual(self.spans(data, starts=[a, a + 16]), [(a + 4, a + 16)])


if __name__ == "__main__":
    unittest.main()
