"""tools/datamap.py: a datum the source writes shorter than it is does not pass --check-tails, and the bytes between two
owned data count as alignment only when the retail linker's placement rule gives exactly them."""
import unittest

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

    def test_the_zero_initialised_tail_is_not_read(self):
        self.assertEqual(datamap.nonzero_tails([(0x2000, 0x2004)], [0x2000, 0x2010], [], end=0x2000), [])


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
