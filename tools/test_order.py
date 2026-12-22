#!/usr/bin/env python3
"""order.py: how a piece without a name is told."""
import os
import sys
import unittest
from types import SimpleNamespace

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import order


def piece(label, data=b"", unit=SimpleNamespace(name="game/a.cpp")):
    return SimpleNamespace(label=label, data=data, unit=unit)


class Shown(unittest.TestCase):
    def test_a_text_says_its_words_and_its_user(self):
        self.assertEqual(order.shown(piece("save~2", b"No card\0\0")), '"No card", used by save (game/a.cpp)')

    def test_a_table_is_not_taken_for_a_text(self):
        self.assertEqual(order.shown(piece("save~0", b"\x10\x41\0\0")), "a table or value, used by save (game/a.cpp)")

    def test_the_file_is_said_only_of_another_files_piece(self):
        beside, other = piece("load"), piece("draw", unit=SimpleNamespace(name="game/b.cpp"))
        self.assertEqual([order.shown(p, beside) for p in (piece("save"), other)], ["save", "draw (game/b.cpp)"])


if __name__ == "__main__":
    unittest.main()
