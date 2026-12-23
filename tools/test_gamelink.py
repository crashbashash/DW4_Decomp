#!/usr/bin/env python3
"""gamelink.py: the rules of the original's linker that `make mod-check` cannot tell apart from a lucky order."""
import os
import struct
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gamelink


def program(values, exceptions=()):
    """A program whose code uses the float constants `values`, in this order."""
    pool, code = gamelink.Section(), gamelink.Section()
    pool.kind, pool.data = ".lit4", b"".join(values)
    code.data = b"".join(struct.pack("<I", 4 * i) for i in range(len(values)))
    held = gamelink.Program([], exceptions)
    symbol = gamelink.Symbol()
    symbol.home, symbol.value = pool, 0
    held.literal_uses = [(code, 4 * i, symbol) for i in range(len(values))]
    data, places = held.literals()
    return data, [places[code, 4 * i] for i in range(len(values))]


class Constants(unittest.TestCase):
    A, B, C = b"\1\0\0\0", b"\2\0\0\0", b"\0\2\0\0"         # B and C have the same sum of bytes

    def test_an_equal_constant_is_shared(self):
        self.assertEqual(program([self.A, self.B, self.B]), (self.A + self.B, [0, 4, 4]))

    def test_the_first_constant_is_never_found_again(self):
        self.assertEqual(program([self.A, self.A, self.A]), (self.A + self.A, [0, 4, 4]))

    def test_a_constant_pushes_out_one_with_the_same_sum(self):
        self.assertEqual(program([self.A, self.B, self.C, self.B]), (self.A + self.B + self.C + self.B, [0, 4, 8, 12]))

    def test_an_exception_changes_the_order_and_the_uses_follow(self):
        self.assertEqual(program([self.A, self.B, self.C], [["literal", self.C.hex(), self.B.hex()]]),
                         (self.A + self.C + self.B, [0, 8, 4]))


class Order(unittest.TestCase):
    def test_moves_follow_each_other(self):
        self.assertEqual(gamelink.moved(list("abcde"), [("d", "a"), ("b", "d"), ("e", None)]), list("eadbc"))

    def test_the_last_one_can_move_and_be_moved_behind(self):
        self.assertEqual(gamelink.moved(list("abc"), [("c", None), ("a", "b")]), list("cba"))

    def test_what_stands_elsewhere_has_the_originals_neighbours(self):
        at = {"a": 8, "b": 16, "c": 24, "d": 32, "e": 0}
        self.assertEqual(list(gamelink.misplaced(list("cabxde"), at)), [("e", None, "a"), ("c", "b", "d")])


class Exceptions(unittest.TestCase):
    SHARED = [["name", "a", "b"], ["move", ".text", "x", "y"], ["move", ".text", "z", "x"]]

    def test_a_version_holds_only_what_differs(self):
        w, v = ["move", ".text", "w", "y"], ["move", ".text", "v", "w"]
        name, x, z = self.SHARED
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "link-exceptions.tsv")
            for rows in ([name, w, v, z], [name, x, z], [name, z], [name, x, w, z], [name, x, z, w], [w, name, x, z], [w]):
                gamelink.write_exceptions(path, rows, self.SHARED)
                self.assertEqual(gamelink.read_exceptions(path, self.SHARED), rows)
            gamelink.write_exceptions(path, [name, w, v, z], self.SHARED)
            self.assertEqual(gamelink.read_exceptions(path), [["not"] + x, w, v])
            with self.assertRaisesRegex(gamelink.LinkError, "does not have"):
                gamelink.read_exceptions(path, self.SHARED[:1])


if __name__ == "__main__":
    unittest.main()
