#!/usr/bin/env python3
"""Tests for equiv.py's comparison, on small pieces of asm. Needs no game data and no build.

    python3 tools/portability/test_equiv.py
"""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import equiv  # noqa: E402

ORIG = 0x80100000
CALLEE, OTHER = 0x80200000, 0x80200100
NAMES = {CALLEE: "callee", OTHER: "other"}
PROTOS = {"callee": (2, True), "other": (2, True)}
SYMBOLS = ".set callee, 0x%X\n.set other, 0x%X\n.set global, 0x80300000\n" % (CALLEE, OTHER)
PROLOGUE = "addiu $sp, $sp, -32\nsw $ra, 16($sp)\nsw $s5, 20($sp)\n"
EPILOGUE = "lw $s5, 20($sp)\nlw $ra, 16($sp)\naddiu $sp, $sp, 32\njr $ra\nnop\n"


def assemble(asm, base):
    """The code as (address, bytes), padded so that the last word can be fetched."""
    with tempfile.TemporaryDirectory() as tmp:
        src, obj, elf, out = (os.path.join(tmp, "x." + e) for e in ("s", "o", "elf", "bin"))
        with open(src, "w") as f:
            f.write(".set noreorder\n.set noat\n" + SYMBOLS + ".text\n" + asm)
        equiv.run(["mipsel-linux-gnu-as", "-march=r3000", "-mabi=32", "-EL", "-o", obj, src])
        equiv.run(["mipsel-linux-gnu-ld", "-Ttext=0x%X" % base, "-e", "0", "-o", elf, obj])
        equiv.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, out])
        with open(out, "rb") as f:
            return base, f.read() + bytes(4)


def body(code):
    return PROLOGUE + code + EPILOGUE


class EquivTest(unittest.TestCase):
    def compare(self, orig, c, undefined_arg=None):
        """The differences equiv.py finds between two functions, over a few trials."""
        images = {"orig": assemble(orig, ORIG), "c": assemble(c, equiv.DRAFT_BASE)}
        found = []
        for seed in range(8):
            runs = []
            for which in ("orig", "c"):
                start, code = images[which]
                mem = equiv.Mem(seed, [(start, code)])
                cpu = equiv.Cpu(mem, start, start + len(code), PROTOS, NAMES, seed,
                                [0xA0000000 + i for i in range(4)])
                if which == "orig":
                    cpu.undefined_arg = undefined_arg
                else:
                    cpu.acknowledged_args = runs[0][0].acknowledge()
                cpu.run(start)
                runs.append((cpu, {k: v for k, v in mem.w.items() if not equiv.in_stack(k)}))
            (co, wo), (cd, wd) = runs
            found += equiv.differences(co, wo, cd, wd, True)[0]
        return found


class UndefinedArg(EquivTest):
    # Passes $s5, which nothing set, and then stores what the callee returned.
    ORIG = body("move $a0, $s5\njal callee\nli $a1, 7\nlui $v1, %hi(global)\nsw $v0, %lo(global)($v1)\n")
    C = body("li $a0, -1\njal callee\nli $a1, 7\nlui $v1, %hi(global)\nsw $v0, %lo(global)($v1)\n")

    def test_differs_without_the_option(self):
        found = self.compare(self.ORIG, self.C)
        self.assertTrue(any("argument 0 of call #0: the original passes the caller's $s5" in d for d in found))

    def test_agrees_with_the_option(self):
        self.assertEqual(self.compare(self.ORIG, self.C, "s5"), [])

    def test_another_register_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C, "s4"))

    def test_another_argument_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("li $a1, 7", "li $a1, 8"), "s5"))

    def test_another_callee_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("jal callee", "jal other"), "s5"))

    def test_a_missing_call_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("jal callee", "nop"), "s5"))

    def test_another_store_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("sw $v0", "sw $a1"), "s5"))

    def test_a_register_the_original_set_still_differs(self):
        self.assertTrue(self.compare(self.ORIG.replace("move $a0", "li $s5, 3\nmove $a0"), self.C, "s5"))

    def test_only_the_call_that_passes_it_is_left_out(self):
        second = "li $a0, %d\njal callee\nli $a1, 7\n"
        orig, c = (code.replace("lui $v1", second % 1 + "lui $v1") for code in (self.ORIG, self.C))
        self.assertEqual(self.compare(orig, c, "s5"), [])
        self.assertTrue(self.compare(orig, c.replace("li $a0, 1\n", "li $a0, 2\n"), "s5"))

    def test_storing_the_register_still_differs(self):
        store = "lui $v1, %hi(global)\nsw {}, %lo(global + 4)($v1)\nmove $a0"
        orig = self.ORIG.replace("move $a0", store.format("$s5"))
        c = self.C.replace("li $a0", store.format("$zero").replace("move $a0", "li $a0"))
        self.assertTrue(self.compare(orig, c, "s5"))

    def test_the_c_passing_an_unset_register_still_differs(self):
        self.assertTrue(self.compare(self.C, self.ORIG, "s5"))


class Options(unittest.TestCase):
    def test_takes_a_saved_register(self):
        self.assertEqual(equiv.parse_baseline_key("world f src/f.c undefined-arg=s5"),
                         ("world f src/f.c", {"undefined-arg": "s5"}))
        for value in ("a0", "5", ""):
            with self.assertRaises(SystemExit):
                equiv.parse_baseline_key("world f src/f.c undefined-arg=" + value)


if __name__ == "__main__":
    unittest.main()
