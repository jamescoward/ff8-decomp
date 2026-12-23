#!/usr/bin/env python3
"""Checks that equiv.py only lets one check stand for functions that are exact copies.

    python3 tools/portability/copies_test.py

Needs no disc and no build: the asm and the C here are made up.
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copies  # noqa: E402
import equiv  # noqa: E402

BATTLE = {"g_shared": 0x800D0000, "func_800B0000": 0x800B0000}
C = """
# 1 "effect.c"
typedef short s16;
typedef int s32;
typedef struct { s16 unk0; s16 unk2; } Point;
enum { FIRST = 3, SECOND = 4 };
extern Point %(one)s;
extern s32 %(two)s;
extern s32 g_shared;
extern s32 g_unrelated;
s32 func_800B0000(s32 arg0);
static inline s32 twice(s32 x) { return x * 2; }
s32 %(callee)s(Point *arg0);
s32 unrelated(void) { return g_unrelated; }
s32 %(func)s(Point *arg0) {
    s32 i;
    s32 j;

    i = func_800B0000(FIRST);
    j = twice(%(two)s);
    if (i) {
        g_shared = i++ + j;
    }
    return %(callee)s(&%(one)s);
}
"""


def lui(reg, value):
    return 0x3C000000 | reg << 16 | (value + 0x8000 >> 16) & 0xFFFF


def low(op, base, reg, value):
    return op << 26 | base << 21 | reg << 16 | value & 0xFFFF


def jal(target):
    return 3 << 26 | (target & 0xFFFFFFF) >> 2


class Copy:
    """A made-up overlay's copy of one function, with its own addresses."""

    def __init__(self, func, one, two, callee, change=None, swap_c=False, data_in_code=False):
        names = {k: "%s_%08X" % (p, a) for k, p, a in
                 (("func", "func", func), ("one", "D", one), ("two", "D", two), ("callee", "func", callee))}
        self.func = names["func"]
        symbols = dict(BATTLE)
        symbols.update({names["func"]: func, names["one"]: one, names["two"]: two, names["callee"]: callee})
        code = [(0x801A0000, 0x801B8000 if data_in_code else 0x801A8000)]
        self.symbols = copies.Symbols(self.func, symbols, (0x801A0000, 0x801C0000), code, {func, callee})
        loop = func + 0x14
        body = [
            ("lui $v0, %%hi(%s)" % names["two"], lui(2, two)),
            ("lw $s0, %%lo(%s)($v0)" % names["two"], low(0x23, 2, 16, two)),
            ("jal func_800B0000", jal(BATTLE["func_800B0000"])),
            (" addiu $a0, $zero, 0x3", low(9, 0, 4, 3)),
            ("beqz $v0, .L%08X" % loop, low(4, 2, 0, 0)),
            ("lui $a0, %%hi(%s)" % names["one"], lui(4, one)),
            ("jal %s" % names["callee"], jal(callee)),
            (" addiu $a0, $a0, %%lo(%s)" % names["one"], low(9, 4, 4, one)),
            ("j .L%08X" % loop, 2 << 26 | (loop & 0xFFFFFFF) >> 2),
            (" nop", 0),
        ]
        if change is not None:
            body[change[0]] = change[1]
        self.start, self.words = func, [w for _, w in body]
        self.asm = "glabel %s\n" % self.func + "".join(
            "    /* %X %08X %08X */  %s\n" % (4 * i, func + 4 * i, w, t) for i, (t, w) in enumerate(body))
        if swap_c:
            names["one"], names["two"] = names["two"], names["one"]
        self.c = C % names

    def key(self, old="", new=""):
        assert old in self.c
        asm, calls = copies.asm_key(self.asm, self.start, self.words, self.symbols)
        return asm, copies.c_key(self.c.replace(old, new) if old else self.c, self.func, calls, self.symbols)


ONE = (0x801A1000, 0x801B0000, 0x801B0010, 0x801A2000)
OTHER = (0x801A3450, 0x801B4568, 0x801B4578, 0x801A0100)


class Copies(unittest.TestCase):
    def setUp(self):
        self.key = Copy(*ONE).key()

    def test_a_copy_at_another_address(self):
        self.assertEqual(self.key, Copy(*OTHER).key())

    def test_c_the_function_does_not_use(self):
        self.assertEqual(self.key, Copy(*OTHER).key("return g_unrelated;", "return 5;"))

    def test_one_instruction(self):
        for change in ((9, (" addiu $v0, $v0, 0x1", low(9, 2, 2, 1))),
                       (3, (" addiu $a0, $zero, 0x4", low(9, 0, 4, 4))),
                       (4, ("beqz $v0, .L801A3464", low(4, 2, 0, 1))),
                       (2, ("jal func_801A0100", jal(OTHER[3])))):
            self.assertNotEqual(self.key[0], Copy(*OTHER, change=change).key()[0], change)

    def test_one_token(self):
        for old, new in (("if (i)", "if (j)"),  # in the function
                         ("i++ + j", "i + ++j"),
                         ("s32 j;", "s16 j;"),
                         ("s16 unk2;", "s32 unk2;"),  # in a type, a prototype, an inline function, a constant
                         ("func_800B0000(s32 arg0)", "func_800B0000(s16 arg0)"),
                         ("x * 2", "x * 3"),
                         ("FIRST = 3", "FIRST = 2"),
                         ("extern s32 g_shared", "extern s16 g_shared"),
                         ("typedef int s32", "typedef long s32")):
            asm, c = Copy(*OTHER).key(old, new)
            self.assertEqual(self.key[0], asm)
            self.assertNotEqual(self.key[1], c, old)

    def test_c_with_two_globals_swapped(self):
        self.assertNotEqual(self.key, Copy(*OTHER, swap_c=True).key())

    def test_globals_further_apart(self):
        self.assertNotEqual(self.key, Copy(OTHER[0], OTHER[1], OTHER[2] + 4, OTHER[3]).key())

    def test_the_overlays_own_rodata(self):
        with self.assertRaises(copies.Differs):
            Copy(*OTHER, data_in_code=True).key()

    def test_asm_that_is_not_the_build(self):
        copy = Copy(*OTHER)
        copy.words[1] += 4
        with self.assertRaises(copies.Differs):
            copy.key()

    def test_compiled_code(self):
        def key(text, offset):
            listing = "".join("%4x:\t%08x \tx\n%s" % (offset + 4 * i, w, "\t\t\t%x: %s\t%s\n" % (
                offset + 4 * i, *r) if r else "") for i, (w, r) in enumerate(text))
            return copies.object_key(listing, Copy(*OTHER).func, {"before": 0, Copy(*OTHER).func: offset},
                                     Copy(*OTHER).symbols)

        text = [(0x3C020000, ("R_MIPS_HI16", "D_801B4568")), (0x24420000, ("R_MIPS_LO16", "D_801B4568")), (0, None)]
        self.assertEqual(key(text, 8), key(text, 16))
        self.assertNotEqual(key(text, 8), key(text[:2] + [(1, None)], 8))
        with self.assertRaises(copies.Differs):
            key([(0x3C020000, ("R_MIPS_HI16", ".rodata"))], 8)

    def test_grouping(self):
        """A function with option words or no key gets its own check, and the first copy stands for the rest."""
        def imap(_, args):
            return [{"d": None}.get(func[0], func[0]) for _, func, _, _ in args]

        jobs = [("effect %s src/x.c" % f, o, ("src/x.c", f, "effect_001", 200, False, 0, o))
                for f, o in (("a1", {}), ("b1", {}), ("a2", {"undefined-return": "s3"}), ("a3", {}), ("d1", {}),
                             ("d2", {}), ("a4", {}))]
        self.assertEqual(equiv.same_as(jobs, imap), {3: 0, 6: 0})


if __name__ == "__main__":
    unittest.main()
