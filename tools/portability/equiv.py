#!/usr/bin/env python3
"""Check that NON_MATCHING C behaves like the asm it stands for (differential testing).

    python3 tools/portability/equiv.py [--trials N] [-v] [SRC --func NAME]

Needs a built tree (`make build`) and asm/ (`make split`). With no SRC, checks every function
defined inside an `#ifdef NON_MATCHING` block under src/.

Compiles the file with -DNON_MATCHING the way the Makefile compiles it, links it at 0x80600000
against the built ELFs' symbols, then runs the original and the C in a small MIPS-I interpreter
from the same random states and compares what each one does that a caller can see:
  - the calls it makes (the target, and the arguments the callee's prototype says it takes;
    all four argument registers for a named callee with no prototype, $a0 alone for a call
    through a pointer to an address with no name),
  - every byte it leaves in memory outside its own stack frame,
  - $v0 (unless the function is void), and whether it stops on a `break` (divide guard).
Memory nobody wrote reads as values derived from the address and the trial's seed (mostly small
numbers, some pointer-like, some random), except the code and rodata of the binary and of the
binaries loaded under it, which read as the real image. External calls return values derived from
the call number, target and arguments, and clobber the caller-saved registers. GTE commands set
their output registers to a hash of the whole GTE register file, so the same inputs give the same
outputs in both versions; the GTE's maths isn't modelled.

In battle and the effect overlays, $gp starts at 0x1F800390, the scratchpad address battle
threads point it at, so `$gp`-relative asm and `getScratchAddr(0xE4)` C reach the same memory.

Register allocation, scheduling and stack layout don't show; a real difference (a wrong operator,
a missing store, swapped arguments) usually does within a few trials. A clean result is evidence,
not proof: paths the random states never reach aren't tested, so the tool prints how much of the
original ran. tools/emu/nonmatching.py, which runs the game, finds other things.

Stack memory below the caller's frame reads as 0 until written: the two versions lay out their
frames differently, so a local read before anything writes it (one an external call would fill,
say) can't compare otherwise. Known false positive: an index that random memory makes far out
of range into a local array reads different locals in each version. Check a reported
difference's addresses before calling the C wrong.

Adapted from ff9-decomp's tools/equiv.py (CC0).
"""
import argparse
import hashlib
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import cc_check  # noqa: E402
import common  # noqa: E402

ROOT = common.ROOT
DRAFT_BASE = 0x80600000  # outside RAM, but in the same 256 MB jal region
STACK_TOP = 0x801FFF00
RA_SENTINEL = 0x80FFFFF0
BATTLE_GP = 0x1F800390
MAX_STEPS = 400000
MASK = 0xFFFFFFFF


def run(cmd, **kw):
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, **kw)
    if p.returncode:
        raise RuntimeError("%s failed:\n%s" % (cmd[0], (p.stderr or p.stdout).strip()[:2000]))
    return p.stdout


def elf_loads(path):
    """PT_LOAD segments of a 32-bit LE ELF as (vaddr, bytes, memsz)."""
    d = open(path, "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    out = []
    for i in range(phnum):
        typ, off, vaddr, _, filesz, memsz = struct.unpack_from("<6I", d, phoff + i * phentsize)
        if typ == 1 and memsz:
            out.append((vaddr, d[off:off + filesz], memsz))
    return out


def nm(path):
    syms = {}
    for line in run(["mipsel-linux-gnu-nm", path]).splitlines():
        p = line.split()
        if len(p) == 3 and "." not in p[2]:
            syms.setdefault(p[2], int(p[0], 16))
    return syms


def prototypes(ipath):
    """name -> number of argument words (None = varargs or unknown), void-ness, from the preprocessed draft."""
    text = open(ipath).read()
    text = re.sub(r"\{[^{}]*\}", ";", text)  # crude: drop struct bodies so their members don't look like decls
    out = {}
    for m in re.finditer(r"(\b[\w\s\*]+?)\b(\w+)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*[;{]", text):
        ret, name, args = m.group(1).split(), m.group(2), m.group(3).strip()
        if name in ("if", "while", "for", "switch", "return", "sizeof"):
            continue
        if args in ("", "void"):
            n = 0
        elif "..." in args:
            n = None
        else:
            n = args.count(",") + 1
        out[name] = (n, ret[-1:] == ["void"] and "*" not in m.group(1))
    return out


class Mem:
    def __init__(self, seed, images, sparse=False):
        self.seed = seed
        self.sparse = sparse
        self.images = images  # list of (start, bytes)
        self.w = {}
        self.cache = {}

    def base_word(self, a):
        for start, data in self.images:
            if start <= a < start + len(data) - 3:
                return struct.unpack_from("<I", data, a - start)[0]
        if STACK_TOP - 0x10000 <= a < STACK_TOP:
            # The function's own frame and its callees': the two versions lay their frames
            # out differently, so what a local holds before anything writes it can't compare.
            return 0
        v = self.cache.get(a)
        if v is None:
            h = int.from_bytes(hashlib.blake2b(struct.pack("<II", self.seed, a), digest_size=8).digest(), "little")
            k = h % 100
            if self.sparse and k < 55:
                k = 55  # no zero or tiny words, so loaded pointers (almost) never overlap
            if k < 30:
                v = 0
            elif k < 55:
                v = (h >> 8) % 16
            elif k < 67:
                v = 0x80000000 | ((h >> 8) & 0x1FFFFC)
            elif k < 80:
                v = (h >> 16) & MASK
            else:  # byte fields: each lane 0, small or random on its own
                v = 0
                for lane in range(4):
                    b = (h >> (8 + 10 * lane)) & 0x3FF
                    v |= (0 if b % 3 == 0 else (b >> 2) % 8 if b % 3 == 1 else b >> 2) << (8 * lane)
            self.cache[a] = v
        return v

    def fetch(self, a):
        """Instructions come from the image even if the function stored over them."""
        return self.base_word(a)

    def rb(self, a):
        a &= MASK
        v = self.w.get(a)
        if v is not None:
            return v
        return (self.base_word(a & ~3) >> (8 * (a & 3))) & 0xFF

    def read(self, a, n):
        v = 0
        for i in range(n):
            v |= self.rb(a + i) << (8 * i)
        return v

    def write(self, a, v, n):
        for i in range(n):
            self.w[(a + i) & MASK] = (v >> (8 * i)) & 0xFF


class AddressError(RuntimeError):
    pass


def sx16(v):
    return (v & 0xFFFF) - 0x10000 if v & 0x8000 else v & 0xFFFF


def s32(v):
    return v - 0x100000000 if v & 0x80000000 else v


GTE_OUT = set(range(7, 28)) - {6}


class Cpu:
    def __init__(self, mem, lo, hi, protos, addr_names, seed, args, stops=(), gp=None):
        self.m = mem
        self.lo, self.hi = lo, hi  # code range executed in place (everything else is an external call)
        self.stops = stops  # entry points inside that range that still count as external calls
        self.protos, self.names = protos, addr_names
        self.r = [0] * 32
        for i in range(1, 32):
            self.r[i] = 0xD0000000 + i * 0x100
        self.r[4:8] = args
        if gp is not None:
            self.r[28] = gp
        self.r[29] = STACK_TOP
        self.r[31] = RA_SENTINEL
        self.r[30] = 0x5E5E0030
        self.rhi = self.rlo = 0
        self.g = [0] * 64
        for i in range(64):
            self.g[i] = int.from_bytes(hashlib.blake2b(struct.pack("<II", seed, 0x6E000 + i), digest_size=4).digest(), "little")
        self.calls = []
        self.alias = {}
        self.gtelog = []
        self.events = []
        self.path = []
        self.seen = set()

    def gte_cmd(self, word):
        self.gtelog.append((word, tuple(self.g)))
        h = hashlib.shake_256(struct.pack("<I64I", word, *self.g)).digest(128)
        for i, reg in enumerate(sorted(GTE_OUT)):
            self.g[reg] = struct.unpack_from("<I", h, i * 4)[0]
        self.g[63] = struct.unpack_from("<I", h, 124)[0]
        # The hardware's register widths, so that depths land in an ordering table and code that tests them
        # takes both ways: OTZ and SZ0-SZ3 are u16, IR0-IR3 s16, LZCR 0-32; MAC0 is 0 one time in eight.
        for reg in (7, 16, 17, 18, 19):
            self.g[reg] &= 0xFFFF
        for reg in (8, 9, 10, 11):
            self.g[reg] = sx16(self.g[reg]) & MASK
        self.g[31] %= 33
        if self.g[63] % 8 == 0:
            self.g[24] = 0

    def external(self, target):
        name = self.names.get(target, f"0x{target:08X}")
        n, _ = self.protos.get(name, (None, False))
        words = [self.r[4], self.r[5], self.r[6], self.r[7]]
        sp = self.r[29]
        # A call through a pointer to an address with no name has no prototype to go by: only
        # $a0 is compared, since the other argument registers may hold leftovers.
        nargs = (1 if name.startswith("0x") else 4) if n is None else n
        args = [words[i] if i < 4 else self.m.read(sp + 4 * i, 4) for i in range(min(nargs, 8))]
        # The C's own copies of the file's functions and data stand for the originals, and the
        # two versions' stack frames differ, so a pointer into either compares by what it is.
        shown = [self.alias.get(a, "stack" if STACK_TOP - 0x10000 <= a < STACK_TOP + 16 else a) for a in args]
        self.calls.append((name, tuple(shown)))
        h = hashlib.blake2b(repr((len(self.calls), name, args)).encode(), digest_size=8).digest()
        v = int.from_bytes(h[:4], "little")
        self.r[2] = (0, v % 16, v)[h[4] % 3]
        self.r[3] = int.from_bytes(h[4:], "little")
        for i in [1] + list(range(4, 16)) + [24, 25]:
            self.r[i] = 0xC0000000 + len(self.calls) * 0x100 + i

    def run(self, pc):
        r, m = self.r, self.m
        steps = 0
        delay = None
        while True:
            steps += 1
            if steps > MAX_STEPS * (1 if self.lo < 0x80600000 else 4):
                self.events.append("step limit")
                return
            if pc == RA_SENTINEL:
                return
            if not (self.lo <= pc < self.hi) or pc in self.stops:
                self.external(pc)
                pc = r[31]
                continue
            ins = m.fetch(pc)
            self.seen.add(pc)
            npc = delay if delay is not None else pc + 4
            delay = None
            op = ins >> 26
            rs, rt, rd = (ins >> 21) & 31, (ins >> 16) & 31, (ins >> 11) & 31
            imm = ins & 0xFFFF
            simm = sx16(imm)
            target = None
            if op == 0:
                fn, sa = ins & 63, (ins >> 6) & 31
                a, b = r[rs], r[rt]
                v = None
                if fn == 0x00: v = (b << sa) & MASK
                elif fn == 0x02: v = b >> sa
                elif fn == 0x03: v = (s32(b) >> sa) & MASK
                elif fn == 0x04: v = (b << (a & 31)) & MASK
                elif fn == 0x06: v = b >> (a & 31)
                elif fn == 0x07: v = (s32(b) >> (a & 31)) & MASK
                elif fn == 0x08: target = a
                elif fn == 0x09:
                    target = a
                    r[rd] = (pc + 8) & MASK
                elif fn == 0x0D:
                    self.events.append(f"break {(ins >> 6) & 0xFFFFF}")
                    return
                elif fn == 0x0C:
                    self.events.append("syscall")
                    return
                elif fn == 0x10: v = self.rhi
                elif fn == 0x11: self.rhi = a
                elif fn == 0x12: v = self.rlo
                elif fn == 0x13: self.rlo = a
                elif fn == 0x18:
                    p = s32(a) * s32(b)
                    self.rlo, self.rhi = p & MASK, (p >> 32) & MASK
                elif fn == 0x19:
                    p = a * b
                    self.rlo, self.rhi = p & MASK, (p >> 32) & MASK
                elif fn == 0x1A:
                    if b == 0:
                        self.rlo, self.rhi = (1 if s32(a) < 0 else MASK), a
                    else:
                        q = abs(s32(a)) // abs(s32(b))
                        if (s32(a) < 0) != (s32(b) < 0):
                            q = -q
                        self.rlo, self.rhi = q & MASK, (s32(a) - q * s32(b)) & MASK
                elif fn == 0x1B:
                    if b == 0:
                        self.rlo, self.rhi = MASK, a
                    else:
                        self.rlo, self.rhi = a // b, a % b
                elif fn in (0x20, 0x21): v = (a + b) & MASK
                elif fn in (0x22, 0x23): v = (a - b) & MASK
                elif fn == 0x24: v = a & b
                elif fn == 0x25: v = a | b
                elif fn == 0x26: v = a ^ b
                elif fn == 0x27: v = ~(a | b) & MASK
                elif fn == 0x2A: v = int(s32(a) < s32(b))
                elif fn == 0x2B: v = int(a < b)
                else:
                    raise RuntimeError(f"special {fn:#x} at {pc:08X}")
                if v is not None and rd:
                    r[rd] = v
            elif op == 1:
                a = s32(r[rs])
                if rt in (0x10, 0x11):
                    r[31] = (pc + 8) & MASK
                cond = a < 0 if rt in (0, 0x10) else a >= 0
                self.path.append(cond)
                if cond:
                    target = (pc + 4 + (simm << 2)) & MASK
            elif op in (2, 3):
                if op == 3:
                    r[31] = (pc + 8) & MASK
                target = ((pc + 4) & 0xF0000000) | ((ins & 0x3FFFFFF) << 2)
            elif op in (4, 5, 6, 7):
                a, b = r[rs], r[rt]
                cond = {4: a == b, 5: a != b, 6: s32(a) <= 0, 7: s32(a) > 0}[op]
                self.path.append(cond)
                if cond:
                    target = (pc + 4 + (simm << 2)) & MASK
            elif op in (8, 9):
                if rt: r[rt] = (r[rs] + simm) & MASK
            elif op == 0x0A:
                if rt: r[rt] = int(s32(r[rs]) < simm)
            elif op == 0x0B:
                if rt: r[rt] = int(r[rs] < (simm & MASK))
            elif op == 0x0C:
                if rt: r[rt] = r[rs] & imm
            elif op == 0x0D:
                if rt: r[rt] = r[rs] | imm
            elif op == 0x0E:
                if rt: r[rt] = r[rs] ^ imm
            elif op == 0x0F:
                if rt: r[rt] = imm << 16
            elif op == 0x12:
                sub = rs
                if ins & (1 << 25):
                    self.gte_cmd(ins)
                elif sub == 0:
                    if rt: r[rt] = self.g[rd]
                elif sub == 2:
                    if rt: r[rt] = self.g[32 + rd]
                elif sub == 4:
                    self.g[rd] = r[rt]
                elif sub == 6:
                    # RT33, L33 and LB3 keep 16 bits (a matrix's padding halfword goes into the upper half)
                    self.g[32 + rd] = sx16(r[rt]) & MASK if rd in (4, 12, 20) else r[rt]
                else:
                    raise RuntimeError(f"cop2 {ins:08X} at {pc:08X}")
            elif op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x22, 0x26):
                addr = (r[rs] + simm) & MASK
                if op == 0x20: v = m.read(addr, 1); v = v - 0x100 if v & 0x80 else v
                elif op == 0x24: v = m.read(addr, 1)
                elif op in (0x21, 0x25, 0x23) and addr & (1 if op != 0x23 else 3):
                    raise AddressError(f"unaligned load at {pc:08X}")
                elif op == 0x21: v = sx16(m.read(addr, 2))
                elif op == 0x25: v = m.read(addr, 2)
                elif op == 0x23: v = m.read(addr, 4)
                elif op == 0x22:  # lwl
                    al = addr & ~3; sh = addr & 3; w = m.read(al, 4)
                    v = ((w << (8 * (3 - sh))) | (r[rt] & ((1 << (8 * (3 - sh))) - 1))) & MASK
                else:  # lwr
                    al = addr & ~3; sh = addr & 3; w = m.read(al, 4)
                    v = (w >> (8 * sh)) | (r[rt] & ~(MASK >> (8 * sh)) & MASK)
                if rt: r[rt] = v & MASK
            elif op in (0x28, 0x29, 0x2B, 0x2A, 0x2E):
                addr = (r[rs] + simm) & MASK
                v = r[rt]
                if op in (0x29, 0x2B) and addr & (1 if op == 0x29 else 3):
                    raise AddressError(f"unaligned store at {pc:08X}")
                if op == 0x28: m.write(addr, v, 1)
                elif op == 0x29: m.write(addr & ~1, v, 2)
                elif op == 0x2B: m.write(addr & ~3, v, 4)
                elif op == 0x2A:  # swl
                    sh = addr & 3
                    for i in range(sh + 1):
                        m.write((addr & ~3) + i, v >> (8 * (3 - sh + i)), 1)
                else:  # swr
                    sh = addr & 3
                    for i in range(4 - sh):
                        m.write(addr + i, v >> (8 * i), 1)
            elif op in (0x32, 0x3A):  # lwc2, swc2
                addr = (r[rs] + simm) & MASK
                if addr & 3:
                    raise AddressError(f"unaligned cop2 access at {pc:08X}")
                if op == 0x32:
                    self.g[rt] = m.read(addr, 4)
                else:
                    m.write(addr, self.g[rt], 4)
            else:
                raise RuntimeError(f"op {op:#x} ({ins:08X}) at {pc:08X}")
            r[0] = 0
            if target is not None:
                delay = target & MASK
            pc = npc


def nonmatching_functions():
    """[(source, function)] for every function defined in an #ifdef NON_MATCHING block."""
    out = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in sorted(files):
            if not fn.endswith(".c"):
                continue
            path = os.path.relpath(os.path.join(dirpath, fn), ROOT)
            lines = open(os.path.join(ROOT, path), errors="replace").read().splitlines()
            stack = []  # one entry per open #if: whether it is the NON_MATCHING branch
            for line in lines:
                if re.match(r"\s*#\s*if", line):
                    stack.append(bool(re.match(r"\s*#\s*ifdef\s+NON_MATCHING\b", line)))
                elif re.match(r"\s*#\s*else", line) and stack:
                    stack[-1] = False
                elif re.match(r"\s*#\s*endif", line) and stack:
                    stack.pop()
                elif any(stack):
                    m = re.match(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*\)\s*\{", line)
                    if m:
                        out.append((path, m.group(1)))
    return sorted(out)


def compile_c(src, binary, tmp):
    """Compile src with -DNON_MATCHING as the Makefile would for binary. Returns (object, .i)."""
    lists = cc_check.makefile_lists()
    make = open(os.path.join(ROOT, "Makefile")).read().replace("\\\n", " ")
    no_expand = set(re.search(r"^NO_EXPAND_DIV\s*:?=(.*)$", make, re.M).group(1).split())
    expand_srcs = set(re.search(r"^EXPAND_DIV_SRCS\s*:?=(.*)$", make, re.M).group(1).split())
    inc = common.binaries()[binary]["includes"]
    ipath, spath, opath = (os.path.join(tmp, "x" + e) for e in (".i", ".s", ".o"))
    run(["cpp", "-E", "-lang-c", "-nostdinc", "-Iinclude", "-DNON_MATCHING"] + ["-I" + d for d in inc]
        + [src, "-o", ipath])
    psyq43 = src in lists["PSYQ43_SRCS"]
    cc1 = cc_check.CC1["psyq43" if psyq43 else "psyq41"]
    if binary != common.MAIN:
        flags = ["-O2", "-G0"]
    else:
        flags = cc_check.jobs_for(src, lists, [])[0][1]
    run([cc1, "-quiet"] + flags + [ipath, "-o", spath])
    version = "2.77" if psyq43 else "2.56" if binary == common.MAIN and src in lists["O0_SRCS"] else "2.67"
    expand = src in expand_srcs or (binary.startswith("effect_") and binary not in no_expand)
    with open(spath) as f:
        p = subprocess.run(["python3", "tools/maspsx/maspsx.py", "--aspsx-version=" + version]
                           + (["--expand-div"] if expand else [])
                           + ["--run-assembler", "-march=r3000", "-mabi=32", "-EL", "-no-pad-sections",
                              "-O0", "-Iinclude", "-o", opath], stdin=f, capture_output=True, text=True, cwd=ROOT)
    if p.returncode:
        raise RuntimeError("maspsx failed:\n" + p.stderr[:2000])
    return opath, ipath


def code_images(elf):
    """The rodata and text of each segment in elf, as (start, bytes)."""
    syms = nm(os.path.join(ROOT, elf))
    loads = elf_loads(os.path.join(ROOT, elf))
    out = []
    for name, end in syms.items():
        if not name.endswith("_DATA_START"):
            continue
        seg = name[:-len("_DATA_START")]
        starts = [syms[seg + k] for k in ("_RODATA_START", "_TEXT_START") if seg + k in syms]
        if not starts:
            continue
        start = min(starts)
        for vaddr, data, _ in loads:
            if vaddr <= start and end <= vaddr + len(data):
                out.append((start, data[start - vaddr:end - vaddr]))
    return out


def check(src, func, binary, trials, verbose):
    """Returns (agree, total, message)."""
    binaries = common.binaries()
    loaded = binaries[binary]["under"] + [binary]
    syms, index, images = {}, {}, []
    for b in loaded:
        elf = binaries[b]["elf"]
        syms.update(nm(os.path.join(ROOT, elf)))
        images = code_images(elf) + images
        if b == binary:
            for line in run(["mipsel-linux-gnu-nm", "-S", elf]).splitlines():
                p = line.split()
                if len(p) == 4 and p[2] in "tT":
                    index[p[3]] = (int(p[0], 16), int(p[1], 16))
    if func not in index:
        return 0, 0, "%s is not in %s's ELF" % (func, binary)
    oaddr, osize = index[func]
    # nm sizes can stop short of a function's switch cases; run up to the next function instead
    osize = max(osize, min((v for v, _ in index.values() if v > oaddr), default=oaddr + osize) - oaddr)

    with tempfile.TemporaryDirectory() as tmp:
        obj, ipath = compile_c(src, binary, tmp)
        undef = [l.split()[-1] for l in run(["mipsel-linux-gnu-nm", "-u", obj]).splitlines()]
        # maspsx marks each INCLUDE_ASM with an unused reference of its own.
        undef = [u for u in undef if not u.startswith("__maspsx_include_asm_hack_")]
        missing = [u for u in undef if u not in syms]
        if missing:
            return 0, 0, "unresolved: " + " ".join(missing[:8])
        ld = os.path.join(tmp, "x.ld")
        with open(ld, "w") as f:
            for u in undef:
                f.write("%s = 0x%08X;\n" % (u, syms[u]))
            f.write("SECTIONS { . = 0x%08X; .text : { *(.text) } .rodata : { *(.rodata*) } "
                    ".data : { *(.data*) } .bss : { *(.bss*) *(COMMON) } /DISCARD/ : { *(*) } }\n" % DRAFT_BASE)
        elf = os.path.join(tmp, "x.elf")
        run(["mipsel-linux-gnu-ld", "-T", ld, "-o", elf, obj])
        dsyms = nm(elf)
        dglobal_lines = [l for l in run(["mipsel-linux-gnu-nm", elf]).splitlines() if len(l.split()) == 3]
        protos = prototypes(ipath)
        dimg = [(v, d + bytes(ms - len(d))) for v, d, ms in elf_loads(elf)]
    if func not in dsyms:
        return 0, 0, "%s is not defined with -DNON_MATCHING" % func
    dlo = min(v for v, _ in dimg)
    dhi = max(v + len(d) for v, d in dimg)
    names = {v: k for k, v in syms.items()}
    # The file's other functions stand for the originals of the same name: calls to them are
    # compared as calls, not run (the original calls its own copy).
    dglobal = {l.split()[2]: int(l.split()[0], 16) for l in dglobal_lines
               if l.split()[1] in "Tt" and "." not in l.split()[2]}
    alias = {int(l.split()[0], 16): syms[l.split()[2]] for l in dglobal_lines if l.split()[2] in syms}
    stops = {v for k, v in dglobal.items() if k != func}
    for k, v in dglobal.items():
        if k != func:
            names[v] = k
    n_args, is_void = protos.get(func, (4, False))
    n_args = 4 if n_args is None else n_args
    gp = BATTLE_GP if "battle" in loaded else None

    paths, bad, covered, skipped, first = set(), 0, set(), 0, []
    for t in range(trials):
        res = []
        for which in ("orig", "draft"):
            mem = Mem(t, (dimg if which == "draft" else []) + images)
            args = [mem.base_word(0x7FF00000 + 4 * i) for i in range(4)]
            for i in range(n_args, 4):
                args[i] = 0xA0000000 + i
            lo, hi = (oaddr, oaddr + osize) if which == "orig" else (dlo, dhi)
            cpu = Cpu(mem, lo, hi, protos, names, t, args, stops if which == "draft" else (), gp)
            if which == "draft":
                cpu.alias = alias
            try:
                cpu.run(oaddr if which == "orig" else dsyms[func])
            except AddressError:
                cpu.events.append("address error")
            except RuntimeError as e:
                cpu.events.append(str(e))
            written = {k: v for k, v in mem.w.items() if not (STACK_TOP - 0x10000 <= k < STACK_TOP + 16)}
            res.append((cpu, written))
        (co, wo), (cd, wd) = res
        if "address error" in co.events or "step limit" in co.events:
            skipped += 1  # the original faults on a random pointer or doesn't finish: not a real state
            continue
        paths.add(tuple(co.path[:4000]))
        covered |= co.seen
        diffs = []
        if co.calls != cd.calls:
            i = next((k for k in range(min(len(co.calls), len(cd.calls))) if co.calls[k] != cd.calls[k]),
                     min(len(co.calls), len(cd.calls)))
            diffs.append("call #%d: orig %s, C %s" % (i, co.calls[i] if i < len(co.calls) else None,
                                                       cd.calls[i] if i < len(cd.calls) else None))
        if wo != wd:
            ks = sorted(k for k in set(wo) | set(wd) if wo.get(k) != wd.get(k))
            diffs.append("%d memory bytes differ, first at %08X: orig %s, C %s" % (
                len(ks), ks[0], wo.get(ks[0]), wd.get(ks[0])))
        if not is_void and co.r[2] != cd.r[2]:
            diffs.append("v0: orig %08X, C %08X" % (co.r[2], cd.r[2]))
        if co.events != cd.events:
            diffs.append("events: orig %s, C %s" % (co.events, cd.events))
        if diffs:
            bad += 1
            if len(first) < (5 if verbose else 1):
                first.append("trial %d: args %s: %s" % (t, [hex(x) for x in args], "; ".join(diffs)))
    ran = trials - skipped
    msg = "%d/%d trials agree%s, %d paths, %d%% of the original's instructions ran" % (
        ran - bad, ran, " (%d skipped: the original faulted or hit the step limit)" % skipped if skipped else "",
        len(paths), 100 * len(covered) // max(1, osize // 4))
    return ran - bad, ran, "\n    ".join([msg] + first)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("src", nargs="?", help="default: every NON_MATCHING function under src/")
    ap.add_argument("--func", help="the function to check in SRC")
    ap.add_argument("--bin", help="the binary SRC belongs to (default: the first built one that has it)")
    ap.add_argument("--trials", type=int, default=200)
    ap.add_argument("-v", action="store_true", help="show up to five differing trials")
    a = ap.parse_args(argv)
    if a.src:
        if not a.func:
            sys.exit("give --func")
        todo = [(a.src, a.func)]
    else:
        todo = nonmatching_functions()
    built = common.built_binaries()
    failed = 0
    for src, func in todo:
        binary = a.bin or next((b for b in built if src in common.binaries()[b]["sources"]), None)
        if binary is None:
            print("%s %s: no built binary has this file" % (src, func))
            failed += 1
            continue
        try:
            agree, total, msg = check(src, func, binary, a.trials, a.v)
        except RuntimeError as e:
            agree, total, msg = 0, 0, str(e)
        ok = total and agree == total
        failed += not ok
        print("%-4s %s %s: %s" % ("ok" if ok else "DIFF" if total else "ERR", src, func, msg), flush=True)
    print("equiv: %d functions, %d differ or failed" % (len(todo), failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
