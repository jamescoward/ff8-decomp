#!/usr/bin/env python3
"""List functions declared `void` whose callers use $v0 after the call.

    python3 tools/portability/void_returns.py [--baseline] [--bin NAME] [-j N]

Needs a built tree (`make build`). On the PS1 such code works, and matches, because $v0 still
holds whatever the function's last callee returned. A port compiled for another CPU loses that
value. The fix is the real return type, and `return f(...)` where the function ends in a call.

For every `jal` in the built ELFs, the instructions after the delay slot are scanned in order
until $v0 is written, read, or control flow leaves the straight line (a branch that tests $v0
counts as a read). A callee is reported when a caller reads its $v0 and the callee's C
definition, or a declaration of it that the caller's binary can see, is void. Calls through
pointers (jalr) aren't checked. Only the effect overlays that were built are scanned.

Adapted from ff9-decomp's tools/void_returns.py (CC0).
"""
import argparse
import os
import re
import subprocess
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402
import decl_check  # noqa: E402

INS = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{8}\s+)?(\S+)\s*(.*)$")
JAL = re.compile(r"<([\w.]+)>")
CTRL = {"j", "jr", "jal", "jalr", "b", "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez",
        "bal", "bltzal", "bgezal", "syscall", "break"}
REG = re.compile(r"\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra)\b")


def reads_writes(mn, ops):
    r = REG.findall(ops)
    if not r:
        return [], []
    if mn.startswith(("s", "beq", "bne", "bl", "bg", "mt", "j", "mult", "div")) and \
            not mn.startswith(("sll", "srl", "sra", "slt", "sub")):
        return r, []  # stores, branches, mthi/mtlo/mtc2, mult/div: every register is a source
    return r[1:], r[:1]


def disassemble(elf):
    """[(function, address, mnemonic, operands)] and the set of function addresses."""
    dis = subprocess.run(["mipsel-linux-gnu-objdump", "-d", "--no-show-raw-insn", os.path.join(common.ROOT, elf)],
                         capture_output=True, text=True).stdout
    func = label = None
    lines, labels = [], set()
    for line in dis.splitlines():
        m = re.match(r"^([0-9a-f]+) <([\w.]+)>:", line)
        if m:
            func, label = m.group(2), int(m.group(1), 16)
            continue
        m = INS.match(line)
        if m:
            lines.append((func, int(m.group(1), 16), m.group(2), m.group(3)))
            if lines[-1][1] == label:
                labels.add(label)
    return lines, labels


def v0_readers(lines):
    """(callee, target) -> {caller@address} for calls whose $v0 is read afterwards."""
    used = defaultdict(set)
    for i, (fn, addr, mn, ops) in enumerate(lines):
        if mn != "jal":
            continue
        t = JAL.search(ops)
        if not t or "+" in t.group(1):
            continue
        callee = t.group(1)
        target = int(ops.split()[0], 16)
        seq = lines[i + 2:i + 40]  # the delay slot runs before the callee
        for k, (fn2, a2, mn2, ops2) in enumerate(seq):
            if fn2 != fn:
                break
            rd, wr = reads_writes(mn2, ops2)
            if "v0" in rd:
                used[(callee, target)].add("%s@%08X" % (fn, a2))
                break
            if "v0" in wr:
                break
            if mn2 in CTRL:
                # its delay slot still runs on the straight line
                if k + 1 < len(seq) and "v0" in reads_writes(seq[k + 1][2], seq[k + 1][3])[0]:
                    used[(callee, target)].add("%s@%08X" % (fn, seq[k + 1][1]))
                break
    return used


# What the processes that go through the binaries share: set before they are forked, never sent.
SHARED = {}


def binary_findings(b):
    defs, void_decls = SHARED["defs"], SHARED["void_decls"]
    findings = []
    binaries = common.binaries()
    lines, _labels = disassemble(binaries[b]["elf"])
    loaded = {b, *binaries[b]["under"]}
    for (callee, _target), sites in sorted(v0_readers(lines).items()):
        why = []
        for dloc, d in decl_check.resolve(defs, callee, b, set()):
            if decl_check.kind(d[2]) == "void" and d[0] & loaded:
                why.append("defined void at %s" % dloc)
        why += ["declared void at %s" % loc for n, loc in sorted(void_decls[b]) if n == callee]
        if why:
            shown = " ".join(sorted(sites)[:4])
            where = why[0].split(" at ")[1].split(":")[0]
            findings.append(("%s %s %s" % (common.group(b), callee, where),
                             "%-12s %-28s %3d caller(s): %s; %s" % (
                                 common.short(b), callee, len(sites), shown, "; ".join(why[:2]))))
    return findings


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", action="store_true", help="fail only on findings not in the baseline")
    ap.add_argument("--bin", help="only scan this binary")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    args = ap.parse_args(argv)

    built = common.built_binaries()
    if not built:
        sys.exit("void_returns: no built ELFs, run make build first")
    in_scope = None
    if args.bin:
        b = common.full(args.bin)
        if b not in built:
            sys.exit("void_returns: %s isn't built" % args.bin)
        built = [b]
        in_scope = lambda key: key.split()[0] == common.group(b)  # noqa: E731
    defs, decls, _implicit, _errors = decl_check.collect(args.j)
    void_decls = defaultdict(set)  # binary -> names a file of that binary declares void
    for (loc, name), (bins, _tus, ret, _p, _v) in decls.items():
        if decl_check.kind(ret) == "void":
            for b in bins:
                void_decls[b].add((name, loc))

    SHARED.update(defs=defs, void_decls=void_decls)
    findings = [f for fs in common.each(binary_findings, built, args.j) for f in fs]
    return common.report("void_returns", findings, ["--baseline"] if args.baseline else [], in_scope)


if __name__ == "__main__":
    sys.exit(main())
