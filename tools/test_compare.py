"""compare.py: which instructions it calls different, and that a wrong call target is one."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import compare  # noqa: E402
import listing  # noqa: E402


def insns(*rows):
    return [listing.Insn(4 * i, *(row + (None,) * (4 - len(row)))) for i, row in enumerate(rows)]


class Rows(unittest.TestCase):
    def different(self, retail, ours, relocated=()):
        return [o.offset if o else None for same, _r, o in compare.rows(retail, ours, dict.fromkeys(relocated, "x")) if not same]

    def test_a_number_the_linker_does_not_fill_in_counts(self):
        retail, ours = insns(("addiu", "a0,a0,-48"), ("jr", "ra")), insns(("addiu", "a0,a0,-49"), ("jr", "ra"))
        self.assertEqual(self.different(retail, ours), [0])
        self.assertEqual(self.different(retail, ours, relocated=[0]), [])

    def test_registers_count(self):
        self.assertEqual(self.different(insns(("xor", "v0,s0,v0")), insns(("xor", "v0,v0,s0"))), [0])

    def test_another_callee_counts(self):
        self.assertEqual(self.different(insns(("jal", "0x1", "a")), insns(("jal", "0x2", "a"))), [])
        self.assertEqual(self.different(insns(("jal", "0x1", "a")), insns(("jal", "0x2", "b"))), [0])

    def test_an_added_instruction_does_not_mark_the_branches_over_it(self):
        retail = insns(("beqz", "v0,0x8", None, 8), ("nop", ""), ("jr", "ra"))
        ours = insns(("beqz", "v0,0xc", None, 12), ("nop", ""), ("sync", ""), ("jr", "ra"))
        self.assertEqual(self.different(retail, ours), [8])
        self.assertEqual(self.different(insns(("beqz", "v0,0x8", None, 8)), insns(("beqz", "v0,0x4", None, 4))), [0])


class Hint(unittest.TestCase):
    def of(self, retail, ours):
        return compare.hint(compare.rows(insns(*retail), insns(*ours), {})) or ""

    def test_a_moved_field(self):
        self.assertIn("offset 62, yours 64", self.of([("lhu", "v0,62(a0)")], [("lhu", "v0,64(a0)")]))

    def test_a_frame_slot_is_no_field(self):
        self.assertNotIn("field", self.of([("lw", "v0,16(sp)")], [("lw", "v0,20(sp)")]))

    def test_the_order_of_operands(self):
        self.assertIn("other way round", self.of([("xor", "v0,s0,v0")], [("xor", "v0,v0,s0")]))

    def test_registers(self):
        self.assertIn("only registers", self.of([("move", "s0,a0"), ("move", "s1,a1")], [("move", "s1,a0"), ("move", "s0,a1")]))

    def test_another_number_says_nothing(self):
        self.assertEqual(self.of([("addiu", "a0,a0,-48")], [("addiu", "a0,a0,-49")]), "")


if __name__ == "__main__":
    unittest.main()
