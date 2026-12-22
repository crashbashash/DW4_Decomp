"""scripts/seed_names_getvtable_slots.py: a table is read whole, however long, and no further than its end.

Run: python3 -m unittest discover -s tools -p 'test_getvtable_slots.py'
"""
import json
import os
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from seed_names_getvtable_slots import table_words  # noqa: E402

START = 0x520000
CODE = [0x200000 + 0x10 * i for i in range(300)]


def read(words, starts=()):
    image = {START + 4 * i: w for i, w in enumerate(words)}
    return table_words(image.get, START, {START, *starts}, set(CODE))


class TableWords(unittest.TestCase):
    def test_a_long_table_is_whole(self):
        table = [0, 0] + CODE[:272]
        self.assertEqual(read(table + [0, 0]), table)

    def test_it_ends_at_the_next_table(self):
        table = [0, 0] + CODE[:5]
        for header in ([0, 0], [0x510000, 0]):          # without and with a type-information pointer
            follow = START + 4 * (len(table) + 1)
            self.assertEqual(read(table + [0] + header + CODE[5:9], [follow]), table)

    def test_an_address_inside_the_table_does_not_end_it(self):
        table = [0, 0] + CODE[:12]
        self.assertEqual(read(table, [START + 4 * 6]), table)

    def test_it_ends_at_a_word_that_is_no_function(self):
        table = [0, 0] + CODE[:5]
        self.assertEqual(read(table + [0, 0x00B00108] + CODE[5:9]), table)

    def test_pure_virtual_slots_stay_and_padding_goes(self):
        table = [0, 0, CODE[0], 0, 0, 0, 0, 0, CODE[1]]
        self.assertEqual(read(table + [0, 0, 0]), table)


class CommittedTables(unittest.TestCase):
    def test_each_table_fills_its_place_in_the_section(self):
        with open(os.path.join(ROOT, "data", "data-layout.tsv")) as fh:
            rows = [ln.split() for ln in fh if not ln.startswith("#")]
        size = {int(r[0], 16): int(r[1]) for r in rows if r[2] == "vtable"}
        with open(os.path.join(ROOT, "data", "vtables-getvtable.json")) as fh:
            tables = json.load(fh)
        self.assertEqual({va: 4 * len(t["vfuncs"]) for va, t in tables.items()},
                         {va: size[int(va, 16)] for va in tables})


if __name__ == "__main__":
    unittest.main()
