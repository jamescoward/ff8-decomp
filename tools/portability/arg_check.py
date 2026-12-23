#!/usr/bin/env python3
"""Find argument passing that only works on MIPS: functions whose code reads more arguments than
their C declares, and C calls that pass fewer arguments than the callee reads.

    python3 tools/portability/arg_check.py [--baseline] [--bin NAME] [--why FUNC]

Needs a built tree (`make build`). Example from FF9: `s32 f(void)` calls `g()`, and g reads
$a0. The C matches because $a0 still holds f's caller's argument; compiled for another CPU, the
value is lost.

From the built ELFs it works out, for every function, which of $a0-$a3 and which stack argument
slots it reads before writing them on some path. A jal counts as reading whatever its callee
reads that is still unwritten, so passing through propagates (iterated to a fixpoint). Calls
through pointers (jalr) read nothing, and a jr through a jump table goes to the table's targets.
Then:
  DECL  a function's C definition, or the prototype a binary sees for an asm function, has
        fewer parameters than it reads;
  CALL  a C call passes fewer arguments than its callee reads.
Calls are found by a regex over src/ (calls inside macros too), so check each report. Psy-Q SDK
functions and variadic functions take exactly what C passes them. Only the effect overlays that
were built are scanned.

Adapted from ff9-decomp's tools/arg_check.py (CC0).
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402
import decl_check  # noqa: E402

INS = re.compile(r"^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$")
ARGS = ("a0", "a1", "a2", "a3")
BRANCH = {"beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "beql", "bnel"}
REG = re.compile(r"\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra)\b")
SRC_ONLY = ("s", "beq", "bne", "bl", "bg", "mt", "j", "mult", "div")
NOT_SRC_ONLY = ("sll", "srl", "sra", "slt", "sub", "seb", "seh")


def reads_writes(mn, ops):
    r = REG.findall(ops)
    if not r:
        return [], []
    if mn.startswith(SRC_ONLY) and not mn.startswith(NOT_SRC_ONLY):
        return r, []
    if mn in ("mfc2", "cfc2", "mflo", "mfhi"):
        return [], r[:1]
    return r[1:], r[:1]


def load_image(elf):
    d = open(os.path.join(common.ROOT, elf), "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    segs = []
    for i in range(phnum):
        typ, off, vaddr, _, filesz, _ = struct.unpack_from("<6I", d, phoff + i * phentsize)
        if typ == 1:
            segs.append((vaddr, d[off:off + filesz]))

    def word(a):
        for v, data in segs:
            if v <= a < v + len(data) - 3:
                return struct.unpack_from("<I", data, a - v)[0]
        return None
    return word


def jump_table(ins, i, word):
    """Targets of the jr at ins[i] (None if the table isn't found). The table address is built as
    `lui X,hi` + `lw R,lo(X)`, or `lui X,hi` + `addiu X,X,lo` + `lw R,0(...)`; `sltiu _,_,N` bounds it."""
    window = ins[max(0, i - 16):i]
    hi = lo = count = None
    for _, mn, ops in window:
        o = ops.replace(" ", "")
        m = re.match(r"^(\w+),0x([0-9a-f]+)$", o)
        if mn == "lui" and m:
            hi, hreg, lo = int(m.group(2), 16), m.group(1), None
            continue
        if hi is not None:
            m = re.match(r"^(\w+),(\w+),(-?\d+)$", o)
            if mn == "addiu" and m and m.group(1) == hreg and m.group(2) == hreg:
                lo = int(m.group(3))
            m = re.match(r"^\w+,(-?\d+)\((\w+)\)$", o)
            if mn == "lw" and m and m.group(2) == hreg and lo is None:
                lo = int(m.group(1))
        m = re.match(r"^\w+,\w+,(\d+)$", o)
        if mn == "sltiu" and m:
            count = int(m.group(1))
    if hi is None or lo is None:
        return None
    addr = ((hi << 16) + lo) & 0xFFFFFFFF
    lo_f, hi_f = ins[0][0], ins[-1][0]
    out = []
    while count is None or len(out) < count:
        w = word(addr)
        if w is None or not (lo_f <= w <= hi_f) or len(out) > 512:
            break
        out.append(w)
        addr += 4
    return out or None


def load_funcs(elf):
    dis = subprocess.run(["mipsel-linux-gnu-objdump", "-d", "--no-show-raw-insn", os.path.join(common.ROOT, elf)],
                         capture_output=True, text=True).stdout
    funcs, cur = {}, None
    for line in dis.splitlines():
        m = re.match(r"^([0-9a-f]+) <([\w.]+)>:", line)
        if m:
            cur = m.group(2)
            funcs[cur] = []
            continue
        m = INS.match(line)
        if m and cur:
            funcs[cur].append((int(m.group(1), 16), m.group(2), m.group(3)))
    return {k: v for k, v in funcs.items() if v and not k.endswith(".NON_MATCHING")}


def callee_of(ops):
    m = re.search(r"<([\w.]+)>", ops)
    return m.group(1) if m and "+" not in m.group(1) else None


def analyse(ins, reads_of, why=None, word=None):
    """Set of argument indices (0-3 registers, 4+ stack slots) read before written."""
    n = len(ins)
    index = {a: i for i, (a, _, _) in enumerate(ins)}
    frame = 0
    for a, mn, ops in ins[:8]:
        m = re.match(r"sp,sp,(-\d+)$", ops.replace(" ", ""))
        if mn == "addiu" and m:
            frame = -int(m.group(1))
            break
    full = frozenset(range(4))
    state = [None] * n  # maybe-unwritten arg registers before instruction i
    state[0] = full
    work = [0]
    reads = set()

    def push(j, s):
        if 0 <= j < n:
            old = state[j]
            new = s if old is None else old | s
            if new != old:
                state[j] = new
                work.append(j)

    def step(i, s):
        a, mn, ops = ins[i]
        rd, wr = reads_writes(mn, ops)
        h = re.match(r"^(\w+),(-?\d+)\(sp\)$", ops.replace(" ", ""))
        if h and mn in ("sw", "sh", "sb") and frame <= int(h.group(2)) < frame + 16:
            rd = []  # spilling an argument register to its home slot (varargs, &param) isn't a use
        for r in rd:
            if r in ARGS and ARGS.index(r) in s:
                reads.add(ARGS.index(r))
                if why is not None:
                    why.add(f"{a:08X} {mn} {ops}")
        m = re.match(r"^\w+,(-?\d+)\(sp\)$", ops.replace(" ", ""))
        if m and mn.startswith("l") and frame and int(m.group(1)) >= frame + 16:
            reads.add((int(m.group(1)) - frame) // 4)
        return s - {ARGS.index(r) for r in wr if r in ARGS}

    while work:
        i = work.pop()
        s = state[i]
        a, mn, ops = ins[i]
        if mn in BRANCH or mn in ("j", "b", "jal", "jr", "jalr", "bal"):
            s1 = step(i, s)
            if i + 1 < n:
                s2 = step(i + 1, s1)
            else:
                s2 = s1
            if mn == "jal":
                c = callee_of(ops)
                for k in reads_of.get(c, ()):
                    if k < 4 and k in s2:
                        reads.add(k)
                        if why is not None:
                            why.add(f"{a:08X} jal {c} (reads a{k})")
                push(i + 2, frozenset())
            elif mn == "jalr":
                push(i + 2, frozenset())
            elif mn == "jr":
                if not ops.strip().startswith("ra"):
                    tgts = jump_table(ins, i, word) if word else None
                    for j in ([index[t] for t in tgts if t in index] if tgts else range(n)):
                        push(j, s2)
            else:
                t = re.match(r"^(?:.*,)?\s*([0-9a-f]+)\s*<", ops)
                tgt = int(t.group(1), 16) if t else None
                if tgt in index:
                    push(index[tgt], s2)
                elif mn in ("j", "b") and tgt is not None:
                    pass  # tail call out of the function
                if mn not in ("j", "b"):
                    push(i + 2, s2)
        else:
            push(i + 1, step(i, s))
    return reads


def c_params(defs, decls, binary):
    """name -> (parameter count, or None for variadic, where, returns a struct) as  sees it:
    its definition if there is one, else the declarations its files see."""
    out = {}
    for (loc, name), (bins, _tus, ret, params, variadic) in decls.items():
        if binary in bins and params is not None and name not in out:
            out[name] = (None if variadic else len(params) + (decl_check.kind(ret) == "struct"), loc,
                         decl_check.kind(ret) == "struct")
    seen = {binary, *common.binaries()[binary]["under"]}
    for name in defs:
        got = [(l, d) for l, d in decl_check.resolve(defs, name, binary, set()) if d[0] & seen]
        if got:
            loc, d = got[0]
            if d[3] is not None:
                out[name] = (None if d[4] else len(d[3]) + (decl_check.kind(d[2]) == "struct"), loc,
                             decl_check.kind(d[2]) == "struct")
    return out


def depth_commas(s):
    depth, n = 0, 0
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            n += 1
    return n


def c_calls(binary):
    files = [f for f in common.binaries()[binary]["sources"] if not common.is_sdk(f)]
    for f in files:
        blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
        text = re.sub(r"/\*.*?\*/|//[^\n]*", blank, open(os.path.join(common.ROOT, f)).read(), flags=re.S)
        text = re.sub(r'"(?:[^"\\\n]|\\.)*"', lambda m: '"' + " " * (len(m.group(0)) - 2) + '"', text)
        text = re.sub(r"^#.*$", blank, text, flags=re.M)
        for m in re.finditer(r"\b(\w+)\s*\(", text):
            ls = text.rfind("\n", 0, m.start()) + 1
            if text[ls] not in " \t" or m.group(1) in ("if", "while", "for", "switch", "return", "sizeof"):
                continue  # a definition or declaration at column 0, or a keyword
            i = m.end()
            depth, j = 1, i
            while j < len(text) and depth:
                depth += {"(": 1, ")": -1}.get(text[j], 0)
                j += 1
            args = text[i:j - 1].strip()
            n = 0 if args == "" else depth_commas(args) + 1
            yield m.group(1), n, f"{f}:{text.count(chr(10), 0, m.start()) + 1}"


def sdk_functions():
    """Psy-Q SDK functions: declared in include/psxsdk/ or defined under src/psxsdk/."""
    names = set()
    for path in glob.glob(os.path.join(common.ROOT, "include", "psxsdk", "**", "*.h"), recursive=True) + \
            glob.glob(os.path.join(common.ROOT, "src", "psxsdk", "**", "*.c"), recursive=True):
        text = open(path, errors="replace").read()
        names |= set(re.findall(r"\b(\w+)\s*\([^;{)]*\)\s*;", text))
        names |= set(re.findall(r"INCLUDE_ASM\([^,]+,\s*(\w+)\)", text))
    return names


# What the processes that go through the binaries share: set before they are forked, never sent.
SHARED = {}


def visible_reads(b):
    """name -> reads of every function b can call: its own, over those of the binaries under it."""
    v = {}
    for u in common.binaries()[b]["under"]:
        v.update(SHARED["reads"].get(u, {}))
    v.update(SHARED["reads"].get(b, {}))
    return v


def binary_params(b):
    return c_params(SHARED["defs"], SHARED["decls"], b)


def binary_reads(b):
    """name -> reads of b's functions, iterated until nothing changes. The binaries under b come
    first."""
    funcs = load_funcs(common.binaries()[b]["elf"])
    word = load_image(common.binaries()[b]["elf"])
    # What analyse() depends on besides the code: its callees' reads. While those stay the same, so
    # does its answer, and the function isn't gone through again.
    callees = {name: {callee_of(ops) for _, mn, ops in ins if mn == "jal"} - {None} for name, ins in funcs.items()}
    given = {}
    visible = visible_reads(b)
    reads = {}
    for _ in range(30):
        changed = False
        for name, ins in funcs.items():
            now = {c: visible.get(c) for c in callees[name]}
            if given.get(name) == now:
                continue
            given[name] = now
            r = set() if name in SHARED["opaque"] else analyse(ins, visible, None, word)
            if r != reads.get(name):
                reads[name] = r
                visible[name] = r
                changed = True
        if not changed:
            break
    return reads


def binary_findings(b):
    params, lib = SHARED["params"][b], SHARED["lib"]
    findings = []
    g = common.group(b)
    for name, r in sorted(SHARED["reads"][b].items()):
        p = params.get(name)
        if not r or p is None or p[0] is None or name in lib:
            continue
        need = max(r) + 1
        if need > p[0]:
            where = "a%d" % (need - 1) if need <= 4 else "stack"
            findings.append((f"DECL {g} {name} {p[1].split(':')[0]}",
                             f"DECL {common.short(b):12} {name:28} reads arg {need - 1} ({where}) "
                             f"but {p[1]} declares {p[0]}"))
    visible = visible_reads(b)
    for callee, n, where in c_calls(b):
        p = params.get(callee)
        if p and p[0] is not None and p[2]:
            n += 1
        r = visible.get(callee)
        if r and max(r) + 1 > n and callee not in lib:
            findings.append((f"CALL {g} {callee} {where.split(':')[0]}",
                             f"CALL {common.short(b):12} {where}: {callee}() gets {n} args, reads {max(r) + 1}"))
    return findings


def layers(built):
    """The binaries in groups, each after the groups that hold the binaries loaded under it."""
    left, out = list(built), []
    while left:
        ready = [b for b in left if not set(common.binaries()[b]["under"]) & set(left)]
        if not ready:
            sys.exit("arg_check: these binaries are loaded under each other: " + " ".join(left))
        out.append(ready)
        left = [b for b in left if b not in ready]
    return out


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", action="store_true", help="fail only on findings not in the baseline")
    ap.add_argument("--bin", help="only scan this binary and the ones it loads")
    ap.add_argument("--why", help="explain one function's reads (needs --bin)")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    a = ap.parse_args(argv)
    built = common.built_binaries()
    if not built:
        sys.exit("arg_check: no built ELFs, run make build first")
    binaries = common.binaries()
    in_scope = None
    if a.bin:
        a.bin = common.full(a.bin)
        if a.bin not in built:
            sys.exit("arg_check: %s isn't built" % a.bin)
        built = [b for b in built if b == a.bin or b in binaries[a.bin]["under"]]
        in_scope = lambda key: key.split()[1] == common.group(a.bin)  # noqa: E731
    defs, decls, _implicit, _errors = decl_check.collect(a.j)
    lib = sdk_functions()
    SHARED.update(defs=defs, decls=decls, lib=lib, reads={})
    SHARED["params"] = dict(zip(built, common.each(binary_params, built, a.j)))
    # SDK and variadic callees take exactly what C passes them; their asm spills every register.
    SHARED["opaque"] = lib | {n for d in SHARED["params"].values() for n, (k, _, _) in d.items() if k is None}
    for layer in layers(built):
        SHARED["reads"].update(zip(layer, common.each(binary_reads, layer, a.j)))
    if a.why:
        b = a.bin or common.MAIN
        reads = SHARED["reads"]
        if a.why not in reads[b]:
            # the function may belong to a binary loaded under this one
            owners = [u for u in binaries[b]["under"] if a.why in reads.get(u, {})]
            if not owners:
                sys.exit("arg_check: no function %s in %s or the binaries under it" % (a.why, common.short(b)))
            b = owners[-1]
        w = set()
        r = analyse(load_funcs(binaries[b]["elf"])[a.why], visible_reads(b), w, load_image(binaries[b]["elf"]))
        print(f"{a.why} reads {sorted(r)}:")
        print("\n".join(sorted(w)))
        return 0
    scanned = [b for b in built if not a.bin or b == a.bin]
    findings = [f for fs in common.each(binary_findings, scanned, a.j) for f in fs]
    return common.report("arg_check", findings, ["--baseline"] if a.baseline else [], in_scope)


if __name__ == "__main__":
    sys.exit(main())
