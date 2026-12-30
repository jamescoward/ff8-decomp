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
A branch whose registers hold known numbers goes only one way: in the first pass of
`for (i = 0; ...) if (i == 0) coef = 1; else coef = coef * ...;` coef is written, not read. A callee
is known by its address, since an overlay can have two functions of one name when a library's is
static. Then:
  DECL  a function's C definition, or the prototype a binary sees for an asm function, has
        fewer parameters than it reads;
  CALL  a C call passes fewer arguments than its callee reads.
Calls are found by a regex over src/ (calls inside macros too), so check each report. Psy-Q SDK
functions and variadic functions take exactly what C passes them. Only the effect overlays that
were built are scanned.

Adapted from ff9-decomp's tools/arg_check.py (CC0).
"""
import argparse
import functools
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


@functools.lru_cache(maxsize=None)
def decode(mn, ops):
    """(registers read, registers written, offset of a store to the stack, offset of a load from it,
    the operands). The offsets are None for any other instruction."""
    text = ops.replace(" ", "")
    m = re.match(r"^\w+,(-?\d+)\(sp\)$", text)
    at = int(m.group(1)) if m else None
    rd, wr = reads_writes(mn, ops)
    return rd, wr, at if mn in ("sw", "sh", "sb") else None, at if mn.startswith("l") else None, text.split(",")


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
            cur = int(m.group(1), 16)
            funcs[cur] = (m.group(2), [])
            continue
        m = INS.match(line)
        if m and cur is not None:
            funcs[cur][1].append((int(m.group(1), 16), m.group(2), m.group(3)))
    return {a: f for a, f in funcs.items() if f[1] and not f[0].endswith(".NON_MATCHING")}


def callee_of(ops):
    """The address a jal goes to, None when it isn't the start of a function."""
    m = re.match(r"(?:0x)?([0-9a-f]+)\s+<[\w.]+>", ops)
    return int(m.group(1), 16) if m else None


def known(consts, reg):
    return 0 if reg == "zero" else consts.get(reg)


def number(consts, mn, o):
    """What the instruction leaves in its first operand, None when that isn't a known number."""
    if mn == "li":
        return int(o[1], 0)
    if mn == "move":
        return known(consts, o[1])
    if mn == "addiu":
        a = known(consts, o[1])
        return None if a is None else (a + int(o[2], 0) + 0x80000000) % (1 << 32) - 0x80000000
    return None


def goes(consts, mn, o):
    """Whether a branch is taken: True, False, or None when that isn't known."""
    a, b = known(consts, o[0]), known(consts, o[1]) if len(o) == 3 else 0
    if a is None or b is None:
        return None
    return {"beq": a == b, "beqz": a == b, "bne": a != b, "bnez": a != b, "blez": a <= 0, "bgtz": a > 0,
            "bltz": a < 0, "bgez": a >= 0}.get(mn)


def analyse(ins, reads_of, why=None, word=None):
    """Set of argument indices (0-3 registers, 4+ stack slots) read before written. reads_of:
    a callee's address -> its set."""
    n = len(ins)
    index = {a: i for i, (a, _, _) in enumerate(ins)}
    frame = 0
    for a, mn, ops in ins[:8]:
        m = re.match(r"sp,sp,(-\d+)$", ops.replace(" ", ""))
        if mn == "addiu" and m:
            frame = -int(m.group(1))
            break
    full = frozenset(range(4))
    # Before instruction i: the arg registers not written yet, one entry for each set of them that some
    # path leaves, with the registers whose number is the same on all of those paths. Keeping the sets
    # apart keeps a loop's first pass apart from the later ones, by what it has written.
    state = [{} for _ in range(n)]
    state[0][full] = {}
    work = [(0, full)]
    reads = set()

    def push(j, s, consts):
        if 0 <= j < n:
            old = state[j].get(s)
            if not s:
                consts = {}  # no register is left to ask about
            new = consts if old is None else {r: v for r, v in old.items() if consts.get(r) == v}
            if new != old:
                state[j][s] = new
                work.append((j, s))

    def step(i, s, consts):
        a, mn, ops = ins[i]
        rd, wr, stored, loaded, o = decode(mn, ops)
        if stored is not None and frame <= stored < frame + 16:
            rd = []  # spilling an argument register to its home slot (varargs, &param) isn't a use
        for r in rd:
            if r in ARGS and ARGS.index(r) in s:
                reads.add(ARGS.index(r))
                if why is not None:
                    why.add(f"{a:08X} {mn} {ops}")
        if loaded is not None and frame and loaded >= frame + 16:
            reads.add((loaded - frame) // 4)
        if wr:
            value = number(consts, mn, o)
            consts = {r: v for r, v in consts.items() if r not in wr}
            if value is not None:
                consts[wr[0]] = value
        return s - {ARGS.index(r) for r in wr if r in ARGS}, consts

    while work:
        i, s = work.pop()
        consts = state[i][s]
        a, mn, ops = ins[i]
        if mn in BRANCH or mn in ("j", "b", "jal", "jr", "jalr", "bal"):
            s1, known1 = step(i, s, consts)
            if i + 1 < n:
                s2, known2 = step(i + 1, s1, known1)
            else:
                s2, known2 = s1, known1
            if mn == "jal":
                c = callee_of(ops)
                for k in reads_of.get(c, ()):
                    if k < 4 and k in s2:
                        reads.add(k)
                        if why is not None:
                            why.add(f"{a:08X} jal {ops} (reads a{k})")
                push(i + 2, frozenset(), {})
            elif mn == "jalr":
                push(i + 2, frozenset(), {})
            elif mn == "jr":
                if not ops.strip().startswith("ra"):
                    tgts = jump_table(ins, i, word) if word else None
                    for j in ([index[t] for t in tgts if t in index] if tgts else range(n)):
                        push(j, s2, known2)
            else:
                t = re.match(r"^(?:.*,)?\s*([0-9a-f]+)\s*<", ops)
                tgt = int(t.group(1), 16) if t else None
                taken = goes(consts, mn, decode(mn, ops)[4]) if mn in BRANCH else None
                if tgt in index and taken is not False:
                    push(index[tgt], s2, known2)
                elif mn in ("j", "b") and tgt is not None:
                    pass  # tail call out of the function
                if mn not in ("j", "b") and taken is not True:
                    push(i + 2, s2, known2)
        else:
            push(i + 1, *step(i, s, consts))
    return reads


def c_params(defs, decls, binary):
    """name -> (parameter count, or None for variadic, where, returns a struct) as  sees it:
    its definition if there is one, else the declarations its files see."""
    out = {}
    for (loc, name), d in decls.items():
        if binary in d[0] and d[3] is not None and name not in out:
            out[name] = param_count(d, loc)
    seen = {binary, *common.binaries()[binary]["under"]}
    for name in defs:
        got = [(l, d) for l, d in decl_check.resolve(defs, name, binary, set()) if d[0] & seen]
        if got:
            loc, d = got[0]
            if d[3] is not None:
                out[name] = param_count(d, loc)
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
    """address -> reads of every function b can call: its own, over those of the binaries under it."""
    v = {}
    for u in common.binaries()[b]["under"]:
        v.update(SHARED["reads"].get(u, {}))
    v.update(SHARED["reads"].get(b, {}))
    return v


def by_name(b, names):
    """name -> [(address, C file)] of b's functions, from address -> name."""
    out = {}
    for a, name in names.items():
        out.setdefault(name, []).append((a, common.source_at(b, a)))
    return out


def param_count(d, loc):
    """What c_params has for a function, from its definition's or declaration's return type and parameters."""
    ret, params, variadic = d[2:5]
    struct = decl_check.kind(ret) == "struct"
    return None if variadic else len(params) + struct, loc, struct


def statics(defs):
    """(name, C file) -> (location, definition) of every static function."""
    return {(name, src): (loc, d) for name, ds in defs.items() for loc, d in ds.items() if d[5] for src, _ in d[1]}


def callee_at(name, path, named):
    """The address of the function a call in the C file means: the file's own, then its overlay's, then
    one of the binaries' under it. named: by_name() of each, the overlay's first."""
    for functions in named:
        at = functions.get(name, [])
        for a, src in at:
            if src == path:
                return a
        for a, src in at:
            if (name, src) not in SHARED["statics"]:
                return a
    return None


def binary_params(b):
    return c_params(SHARED["defs"], SHARED["decls"], b)


def binary_reads(b):
    """address -> reads of b's functions, iterated until nothing changes. The binaries under b come
    first."""
    funcs = load_funcs(common.binaries()[b]["elf"])
    word = load_image(common.binaries()[b]["elf"])
    # What analyse() depends on besides the code: its callees' reads. While those stay the same, so
    # does its answer, and the function isn't gone through again.
    callees = {at: {callee_of(ops) for _, mn, ops in ins if mn == "jal"} - {None} for at, (_, ins) in funcs.items()}
    given = {}
    visible = visible_reads(b)
    reads = {}
    for _ in range(30):
        changed = False
        for at, (name, ins) in funcs.items():
            now = {c: visible.get(c) for c in callees[at]}
            if given.get(at) == now:
                continue
            given[at] = now
            r = set() if name in SHARED["opaque"] else analyse(ins, visible, None, word)
            if r != reads.get(at):
                reads[at] = r
                visible[at] = r
                changed = True
        if not changed:
            break
    return reads, {at: name for at, (name, _) in funcs.items()}


def binary_findings(b):
    params, lib = SHARED["params"][b], SHARED["lib"]
    findings = []
    g = common.group(b)
    names = SHARED["names"][b]
    for at, r in sorted(SHARED["reads"][b].items(), key=lambda x: (names[x[0]], x[0])):
        name = names[at]
        p = params.get(name)
        own = SHARED["statics"].get((name, common.source_at(b, at)))
        if p and own and own[1][3] is not None:
            p = param_count(own[1], own[0])
        if not r or p is None or p[0] is None or name in lib:
            continue
        need = max(r) + 1
        if need > p[0]:
            where = "a%d" % (need - 1) if need <= 4 else "stack"
            findings.append((f"DECL {g} {name} {p[1].split(':')[0]}",
                             f"DECL {common.short(b):12} {name:28} reads arg {need - 1} ({where}) "
                             f"but {p[1]} declares {p[0]}"))
    visible = visible_reads(b)
    named = [SHARED["by_name"][x] for x in [b] + common.binaries()[b]["under"][::-1] if x in SHARED["by_name"]]
    for callee, n, where in c_calls(b):
        p = params.get(callee)
        if p and p[0] is not None and p[2]:
            n += 1
        r = visible.get(callee_at(callee, where.split(":")[0], named))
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
    SHARED.update(defs=defs, decls=decls, lib=lib, reads={}, names={}, statics=statics(defs))
    SHARED["params"] = dict(zip(built, common.each(binary_params, built, a.j)))
    # SDK and variadic callees take exactly what C passes them; their asm spills every register.
    SHARED["opaque"] = lib | {n for d in SHARED["params"].values() for n, (k, _, _) in d.items() if k is None}
    for layer in layers(built):
        for b, (reads, names) in zip(layer, common.each(binary_reads, layer, a.j)):
            SHARED["reads"][b], SHARED["names"][b] = reads, names
    if a.why:
        b = a.bin or common.MAIN
        # the function may belong to a binary loaded under this one
        for x in [b] + binaries[b]["under"][::-1]:
            at = [at for at, name in SHARED["names"].get(x, {}).items() if name == a.why]
            if at:
                break
        else:
            sys.exit("arg_check: no function %s in %s or the binaries under it" % (a.why, common.short(b)))
        for start in at:
            w = set()
            r = analyse(load_funcs(binaries[x]["elf"])[start][1], visible_reads(x), w, load_image(binaries[x]["elf"]))
            print(f"{a.why} (0x{start:08X}) reads {sorted(r)}:")
            print("\n".join(sorted(w)))
        return 0
    SHARED["by_name"] = {b: by_name(b, names) for b, names in SHARED["names"].items()}
    scanned = [b for b in built if not a.bin or b == a.bin]
    findings = [f for fs in common.each(binary_findings, scanned, a.j) for f in fs]
    return common.report("arg_check", findings, ["--baseline"] if a.baseline else [], in_scope)


if __name__ == "__main__":
    sys.exit(main())
