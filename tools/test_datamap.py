"""tools/datamap.py --check-tails: a datum the source writes shorter than it is does not pass."""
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


if __name__ == "__main__":
    unittest.main()
