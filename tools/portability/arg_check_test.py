#!/usr/bin/env python3
"""Checks which arguments arg_check.py says a function reads, and which function it takes a call for.

    python3 tools/portability/arg_check_test.py

Needs no disc and no build: the asm here is made up.
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arg_check  # noqa: E402

START = 0x80100000

# for (i = 0; i <= a0; i++) { if (i == FIRST) coef = 1; else coef = coef * 2; v1 += coef; }
LOOP = """
    move t0,zero
  top:
    bne t0,%s,later
    nop
    j sum
    li a3,1
  later:
    addu a3,a3,a3
  sum:
    addu v1,v1,a3
    addiu t0,t0,1
    slt v0,a0,t0
    beqz v0,top
    nop
    jr ra
    nop
"""


def reads(text, reads_of=None):
    """What analyse() makes of the asm, with its labels turned into addresses as objdump shows them."""
    lines, labels = [], {}
    for line in filter(None, map(str.strip, text.splitlines())):
        if line.endswith(":"):
            labels[line[:-1]] = START + 4 * len(lines)
        else:
            lines.append(line)
    ins = []
    for i, line in enumerate(lines):
        mn, _, ops = line.partition(" ")
        head, comma, last = ops.rpartition(",")
        if last in labels:
            ops = "%s%s%x <f+0x%x>" % (head, comma, labels[last], labels[last] - START)
        ins.append((START + 4 * i, mn, ops))
    return arg_check.analyse(ins, reads_of or {})


class Reads(unittest.TestCase):
    def test_a_loop_that_sets_the_register_in_its_first_pass(self):
        self.assertEqual(reads(LOOP % "zero"), {0})

    def test_a_loop_that_sets_it_in_a_later_pass(self):
        self.assertEqual(reads("li t1,1\n" + LOOP % "t1"), {0, 3})

    def test_a_loop_that_starts_at_an_unknown_number(self):
        self.assertEqual(reads(LOOP.replace("move t0,zero", "move t0,a1") % "zero"), {0, 1, 3})

    def test_a_number_that_only_one_path_leaves(self):
        text = """
            beqz a0,other
            li t0,0
            lw t0,0(a0)
          other:
            bnez t0,use
            nop
            jr ra
            nop
          use:
            jr ra
            move v0,a2
        """
        self.assertEqual(reads(text), {0, 2})

    def test_a_number_that_changes_after_the_branch(self):
        text = """
            li t0,0
          top:
            bnez t0,use
            nop
            lw t0,0(a0)
            j top
            nop
          use:
            jr ra
            move v0,a1
        """
        self.assertEqual(reads(text), {0, 1})

    def test_a_delay_slot_runs_after_the_branch_has_read_its_registers(self):
        text = """
            li t0,1
            beqz t0,use
            move t0,zero
            jr ra
            nop
          use:
            jr ra
            move v0,a1
        """
        self.assertEqual(reads(text), set())

    def test_a_call_leaves_no_number_known(self):
        text = """
            li v0,0
            jal 80200000 <g>
            nop
            bnez v0,use
            nop
            jr ra
            nop
          use:
            lw t0,20(sp)
            jr ra
            nop
        """
        self.assertEqual(reads("addiu sp,sp,-4\n" + text, {0x80200000: {1}}), {1, 4})

    def test_a_callee_is_known_by_its_address(self):
        text = """
            jal 80200000 <same_name>
            nop
            jr ra
            nop
        """
        self.assertEqual(reads(text, {0x80200000: {0}, 0x80300000: {0, 1, 2, 3}}), {0})


class Callees(unittest.TestCase):
    """An overlay with two functions f, a library's static one and its own, over a binary with one more."""

    def setUp(self):
        unit = lambda path: {(path, ())}
        arg_check.SHARED["statics"] = arg_check.statics({"f": {
            "lib.c:1": [{"top"}, unit("lib.c"), "s32", ["s32", "s32"], False, True],
            "own.c:1": [{"top"}, unit("own.c"), "void", [], False, False]}})
        self.named = [{"f": [(0x100, "lib.c"), (0x200, "own.c")]}, {"f": [(0x300, "under.c")], "g": [(0x400, "under.c")]}]

    def test_the_file_with_the_static_one_means_its_own(self):
        self.assertEqual(arg_check.callee_at("f", "lib.c", self.named), 0x100)

    def test_every_other_file_means_the_public_one(self):
        self.assertEqual(arg_check.callee_at("f", "own.c", self.named), 0x200)
        self.assertEqual(arg_check.callee_at("f", "third.c", self.named), 0x200)

    def test_a_name_only_the_binary_under_it_has(self):
        self.assertEqual(arg_check.callee_at("g", "own.c", self.named), 0x400)
        self.assertIsNone(arg_check.callee_at("h", "own.c", self.named))

    def test_a_static_one_never_hides_the_one_under_it(self):
        del self.named[0]["f"][1]
        self.assertEqual(arg_check.callee_at("f", "own.c", self.named), 0x300)


if __name__ == "__main__":
    unittest.main()
