"""tools/linkgen.py leave_alignment: which raw retail bytes the link's own fill replaces."""
import unittest

import linkgen


class LeaveAlignment(unittest.TestCase):
    A = 0x4D2000                    # in retail's .rodata: a datum starts at a multiple of 8 at least

    def test_only_the_alignment_between_placed_neighbours_goes(self):
        a = self.A
        # placed: 5 bytes, 16-aligned 20 bytes, then a hole of 40 bytes nobody defines, then 8 bytes
        placed = [(a, a + 5, 8), (a + 16, a + 36, 16), (a + 80, a + 88, 8)]
        pieces = {a: [(a + 5, 11), (a + 36, 44)]}
        left, made = linkgen.leave_alignment([(a, 88)], pieces, placed, lambda lo, hi: True, (), a + 88)
        self.assertEqual((left, made), ([(a + 36, 44)], 11))
        self.assertEqual(pieces, {a: [(a + 36, 44)]})

    def test_a_whole_raw_unit_between_two_functions(self):
        pieces = {}
        left, made = linkgen.leave_alignment([(0x100014, 12), (0x100030, 16)], pieces,
                                             [(0x100000, 0x100014, 16), (0x100020, 0x100030, 16)],
                                             lambda lo, hi: True, (), 0x100040)
        self.assertEqual((left, made, pieces), ([(0x100030, 16)], 12, {0x100014: []}))

    def test_zeros_that_hold_a_datum_stay_retail(self):
        a = self.A
        placed = [(a, a + 4, 4), (a + 16, a + 48, 16)]
        raw = [(a + 4, 12)]
        self.assertEqual(linkgen.leave_alignment(raw, {}, placed, lambda lo, hi: True, [a + 8], a + 48), (raw, 0))


if __name__ == "__main__":
    unittest.main()
