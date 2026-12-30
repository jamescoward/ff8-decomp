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
    def compare(self, orig, c, undefined_arg=None, kept={}, tables={}, skipped=None):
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
                    cpu.kept = kept
                else:
                    cpu.acknowledged_args = runs[0][0].acknowledge()
                cpu.tables = tables
                try:
                    cpu.run(start)
                except equiv.AddressError:
                    cpu.events.append("address error")
                runs.append((cpu, {k: v for k, v in mem.w.items() if not equiv.in_stack(k)}))
            (co, wo), (cd, wd) = runs
            if "address error" in co.events:
                if skipped is not None:
                    skipped.append(seed)
                continue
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


class SavedElsewhere(EquivTest):
    # Keeps $s0 in memory while it uses the register, and loads it back.
    ORIG = ("lui $t7, %hi(global)\nsw $s0, %lo(global)($t7)\nli $s0, 5\nsw $s0, %lo(global + 4)($t7)\n"
            "lw $s0, %lo(global)($t7)\njr $ra\nnop\n")
    C = "lui $v1, %hi(global)\nli $v0, 5\nsw $v0, %lo(global + 4)($v1)\njr $ra\nnop\n"

    def test_the_kept_register_is_left_out(self):
        self.assertEqual(self.compare(self.ORIG, self.C), [])

    def test_the_other_stores_still_count(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("li $v0, 5", "li $v0, 6")))

    def test_a_register_that_is_not_loaded_back_still_differs(self):
        self.assertTrue(self.compare(self.ORIG.replace("lw $s0", "lw $t0"), self.C))

    def test_a_register_only_stored_still_differs(self):
        orig = "lui $t7, %hi(global)\nsw $s0, %lo(global)($t7)\nli $v0, 5\nsw $v0, %lo(global + 4)($t7)\njr $ra\nnop\n"
        self.assertTrue(self.compare(orig, self.C))

    def test_a_store_of_the_c_there_still_differs(self):
        self.assertTrue(self.compare(self.ORIG, self.C.replace("jr $ra", "sw $v0, %lo(global)($v1)\njr $ra")))

    def test_a_word_written_again_still_differs(self):
        orig = self.ORIG.replace("jr $ra", "sw $zero, %lo(global)($t7)\njr $ra")
        self.assertTrue(self.compare(orig, self.C))


class KeptRegister(EquivTest):
    # Multiplies what the callee returns by an argument left in $a3 over the call.
    ORIG = body("move $a3, $a0\njal callee\nnop\nmult $v0, $a3\nmflo $v0\nlui $v1, %hi(global)\nsw $v0, %lo(global)($v1)\n")
    C = body("move $s5, $a0\njal callee\nnop\nmult $v0, $s5\nmflo $v0\nlui $v1, %hi(global)\nsw $v0, %lo(global)($v1)\n")

    def test_differs_when_the_callee_may_change_it(self):
        self.assertTrue(self.compare(self.ORIG, self.C))

    def test_agrees_when_the_callee_leaves_it(self):
        self.assertEqual(self.compare(self.ORIG, self.C, kept={CALLEE: {7}}), [])


# Where the word after the 13 instructions of PointerTables' functions is.
ORIG_TABLE, DRAFT_TABLE = ORIG + 13 * 4, equiv.DRAFT_BASE + 13 * 4


class PointerTables(EquivTest):
    # Calls through the word at the start of the table that follows the code.
    ORIG = body("lui $t0, %hi(table)\nlw $v0, %lo(table)($t0)\nli $a1, 1\njalr $v0\nnop\n") + "table: .word callee, other\n"
    C = ORIG.replace("li $a1, 1", "li $a1, 2")
    TABLE = {ORIG_TABLE: (4, 0), DRAFT_TABLE: (4, 0)}

    def test_differs_when_nothing_says_what_the_call_takes(self):
        self.assertTrue(self.compare(self.ORIG, self.C))

    def test_a_table_without_parameters_leaves_the_registers_out(self):
        self.assertEqual(self.compare(self.ORIG, self.C, tables=self.TABLE), [])

    def test_a_parameter_the_table_has_still_counts(self):
        two = {a: (4, 2) for a in self.TABLE}
        self.assertTrue(self.compare(self.ORIG, self.C, tables=two))

    def test_another_entry_still_differs(self):
        c = self.C.replace(".word callee, other", ".word other, callee")
        self.assertTrue(self.compare(self.ORIG, c, tables=self.TABLE))

    def test_past_the_end_of_the_table_goes_by_its_type(self):
        past, c = (asm.replace("%lo(table)($t0)", "%lo(table + 4)($t0)") for asm in (self.ORIG, self.C))
        self.assertEqual(self.compare(past, c, tables=self.TABLE), [])
        two = {a: (4, 2) for a in self.TABLE}
        self.assertTrue(self.compare(past, c, tables=two))

    def test_past_the_end_of_one_of_two_types_is_skipped(self):
        past = self.ORIG.replace("%lo(table)($t0)", "%lo(table + 4)($t0)")
        skipped = []
        tables = dict(self.TABLE)
        tables[0] = (4, 2)
        self.assertEqual(self.compare(past, self.C, tables=tables, skipped=skipped), [])
        self.assertEqual(len(skipped), 8)

    def test_calls_only_tables(self):
        code = "lui $t0, %hi(table)\naddiu $t0, %lo(table)\nlw $v0, 0($t0)\nnop\njalr $v0\nnop\n"
        other = "lw $v0, 0($a0)\nnop\njalr $v0\nnop\n"
        for asm, found in ((code, True), (code + "nop\n" * 16 + other, False), ("nop\n", False)):
            start, data = assemble(asm + "table: .word 0\n", ORIG)
            table = start + 4 * asm.count("\n")
            self.assertEqual(equiv.calls_only_tables([(start, data)], start, table, {table: (4, 0)}), found)

    def test_a_jump_past_a_jump_table_is_skipped(self):
        jump = "lui $t0, %hi(table)\nlw $v0, %lo(table)($t0)\nnop\njr $v0\nnop\ntable: .word callee\n"
        skipped = []
        self.compare(jump, self.C, skipped=skipped)
        self.assertEqual(len(skipped), 8)

    def test_reads_the_declarations(self):
        text = "extern void (*D_1[60])(void); extern s32 (*D_2[4])(s32, u8 *); void (*D_3[2])(); extern void (*D_4)(void);"
        self.assertEqual(equiv.function_tables(text, {"D_1": 1, "D_2": 2, "D_3": 3, "D_4": 4}), {1: (240, 0), 2: (16, 2)})


class Options(unittest.TestCase):
    def test_takes_a_saved_register(self):
        self.assertEqual(equiv.parse_baseline_key("world f src/f.c undefined-arg=s5"),
                         ("world f src/f.c", {"undefined-arg": "s5"}))
        for value in ("a0", "5", ""):
            with self.assertRaises(SystemExit):
                equiv.parse_baseline_key("world f src/f.c undefined-arg=" + value)


class Parts(unittest.TestCase):
    """--part K/N: twelve functions, of which 5 and 9 are copies of 2, and 7 of 0."""
    SIZES = [90, 5, 40, 0, 70, 40, 12, 90, 33, 40, 5, 0]
    COPIES = {5: 2, 9: 2, 7: 0}

    def test_together_they_are_the_whole_list_once(self):
        for parts in range(1, 15):
            jobs = [i for k in range(parts) for i in equiv.part_of(self.SIZES, self.COPIES, k + 1, parts)[0]]
            self.assertEqual(sorted(jobs), list(range(len(self.SIZES))), parts)

    def test_a_copy_goes_with_its_check(self):
        for parts in range(1, 15):
            found = {}
            for k in range(parts):
                mine, copy_of = equiv.part_of(self.SIZES, self.COPIES, k + 1, parts)
                found.update({mine[i]: mine[j] for i, j in copy_of.items()})
            self.assertEqual(found, self.COPIES, parts)

    def test_the_work_is_shared(self):
        work = [sum(self.SIZES[i] for i in mine if i not in self.COPIES)
                for mine in (equiv.part_of(self.SIZES, self.COPIES, k, 3)[0] for k in (1, 2, 3))]
        self.assertEqual(work, [90, 82, 83])

    def test_arguments(self):
        self.assertEqual(equiv.part_argument("2/4"), (2, 4))
        for wrong in ("0/4", "5/4", "1/0", "2", "a/b", "-1/4"):
            self.assertRaises(equiv.argparse.ArgumentTypeError, equiv.part_argument, wrong)


if __name__ == "__main__":
    unittest.main()
