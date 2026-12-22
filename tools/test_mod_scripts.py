#!/usr/bin/env python3
"""mod_scripts.py: a script in the game's form."""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mod_scripts


def function(**fields):
    return dict({"source": "=(none)", "numparams": 0, "is_vararg": 0, "maxstack": 2, "locals": [], "kstr": [], "knum": [],
                 "kproto": [], "code": [0]}, **fields)


class ScriptForm(unittest.TestCase):
    def test_the_reader_of_the_games_scripts_gets_back_what_was_written(self):
        written = function(kstr=["be", "", "\x83\x66"], knum=[0.5, -3.0], code=[1, 0xFFFFFFFF],
                           kproto=[function(numparams=1, is_vararg=1, source=None)])
        data = mod_scripts.for_the_game(written)
        read, size = mod_scripts.parse_chunk(data, 0)
        self.assertEqual(size, len(data))
        self.assertEqual(mod_scripts.lua_roundtrip.compare(read, written), 0)


if __name__ == "__main__":
    unittest.main()
