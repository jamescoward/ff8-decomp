#!/usr/bin/env python3
"""Check that NON_MATCHING C behaves like the asm it stands for (differential testing).

    python3 tools/portability/equiv.py [--trials N] [--seed N] [-v] [--part K/N | SRC --func NAME]

Needs a built tree (`make build`) and asm/ (`make split`). With no SRC, checks every function
defined inside an `#ifdef NON_MATCHING` block under src/. The original comes from the built
ELF, so the build has to be the normal one: after `make ... NON_MATCHING=1` the ELF holds the
C itself, and the tool refuses to run until `make verify-<binary>` has put the original back.

Compiles the file with -DNON_MATCHING the way the Makefile compiles it, links it at 0x80600000
against the built ELFs' symbols, then runs the original and the C in a small MIPS-I interpreter
from the same random states and compares what each one does that a caller or a callee can see:
  - the calls it makes: the target, and the arguments the callee's prototype says it takes.
    With no prototype (a call through a pointer, or a callee declared `f()`), the four argument
    registers, leaving out those the original never set,
  - at each call, the bytes it has stored outside its own stack frame by then and the GTE
    registers, so a store moved to the other side of a call shows,
  - every byte it leaves in memory outside its own stack frame, and the GTE registers,
  - $v0 (unless the function is void), and whether it stops on a `break` (divide guard).
Memory nobody wrote reads as values derived from the address and the trial's seed (mostly small
numbers, some pointer-like, some random), except the code and rodata of the binary and of the
binaries loaded under it, which read as the real image. External calls return values derived from
the trial's seed, the call number, target and arguments, and clobber the caller-saved registers.
GTE commands set their output registers to a hash of the whole GTE register file, so the same
inputs give the same outputs in both versions; the GTE's maths isn't modelled. A command changes
only the registers it writes on the hardware where GTE_WRITES lists it (NCCT), and every output
register otherwise.

In battle and the effect overlays, $gp starts at 0x1F800390, the scratchpad address battle
threads point it at, so `$gp`-relative asm and `getScratchAddr(0xE4)` C reach the same memory.

Globals compared with a constant. Before the trials, the original's code is scanned for globals it
loads and then compares with a constant: `beq`/`bne` against 0, an `li` value or a `lui`+`addiu`
value (a symbol's address, say), the bound of an `slti`, `sltiu`, `slt` or `sltu`, and the mask
of an `andi` (a test of one pad button, say). When there are any, half as many trials again (100
for the default 200) start with each such global set to one of the values compared against (for
a bound, one below it, the bound itself or one above), or for a quarter of them left random. The
random trials run as before, so these only add evidence; the floors below are the same. The scan
is a straight pass that doesn't follow branches, and only sees a global loaded through its own
address, not one reached through a pointer.

Register allocation, scheduling and stack layout don't show. Stack memory reads as 0 until
written, since the two versions lay out their frames differently. A local handed to an external
call is the exception: from then on its unwritten bytes read as values derived from the seed,
the call and the offset from the pointer, as if the callee had filled it.

Evidence. A clean result is evidence, not proof, and the tool says how much: the trials that
ran (a trial where the original faults on a random pointer or doesn't finish is skipped), the
paths taken, the share of the original's instructions that ran, and the share that ran in five
or more trials. A function is reported `weak`, and fails the run, when fewer than 50 trials
ran, when less than 80% of its instructions ran in five or more trials, or when every trial
took the same path through a function that branches. config/portability/equiv.txt lists the
weak functions accepted for now, each with its numbers: read their uncovered paths against the
asm, and remove a line once its function passes.

A function that never returns (a thread's loop: neither a `jr` nor a jump out of it can be reached from its entry) is compared
over its first ENDLESS_CALLS external calls: the calls, and the stores made by the last of them.
The share of its instructions counts the ones that can be reached.

When none of the trials runs, they all run once more. Every random word then has its low two bits
clear, so that a pointer read from memory is aligned, and an original that still doesn't finish is
compared over the external calls it made, up to ENDLESS_CALLS, as a function that never returns is.

A handwritten callee that can jump back into the middle of its caller through $at instead of
returning isn't a call a C compiler could make, so it isn't compared as one: both versions run
their own copy, the C's being a function of the same name that returns what to do. On its own such a
callee has nothing to agree on, so it is listed as `part` of the functions that call it, and checked
only by them. A callee like this that no checked function calls is still compared, and differs.

A handwritten callee in the same file can leave some caller-saved registers alone, and its handwritten
caller can count on that (a loop counter in $t9). The original keeps those registers over such a call;
the C, which a compiler wrote, never does.

A handwritten function can keep a saved register in memory that isn't its stack, such as a scratch block, and
load it back before it returns. The C has no register to keep there, so the word is left out when it still holds
the register's starting value, the register was loaded back from it, and the C wrote nothing there.

The BIOS's `rand` leaves $a3 alone, and some callers in the effect overlays count on that (BIOS_KEEPS).

A call through a table of function pointers that the file declares goes by the table's type: with
`void (*table[N])(void)`, what the argument registers hold isn't compared. A jump through the function's own
jump table to somewhere outside the function means an index past the table's end, so the trial is skipped. A call
through a pointer from the binary's own code or data outside every such table, or from anywhere when all of the
function's calls through pointers index such tables, goes by the tables' type too, or is
skipped when the function indexes tables of different types.

What it still can't see:
  - a path behind a specific value that isn't a global compared with a constant (see above): a
    switch case, a field reached through a pointer, a value a callee returns, a flag combination.
    Random states rarely get there, and an external call returns 0, a number below 16 or a random
    word, never a chosen constant,
  - what a callee would have written through a pointer into memory outside the stack, and data
    tables, which read as random values,
  - what a local holds when a callee gets its address (the pointer compares as "stack"),
  - a NULL or wild pointer: only an unaligned access faults, so both versions run on through
    it the same way where a native build would crash,
  - a wrong return type: `$v0` isn't compared for a function the C declares void.
tools/emu/nonmatching.py, which runs the game, finds other things.

Realistic start states, found automatically. Random memory can send both versions somewhere the
game never goes, so a trial starts closer to what the game has. None of this excuses a
difference; it only changes where trials start:
  - Constant tables. A table the original indexes (it takes the address with lui and addiu)
    that lies in a binary's initialised data, that it doesn't also compare with a constant, and
    that no store instruction in any split binary's asm writes (a `sb`/`sh`/`sw`/`swl`/`swr`/
    `swc2` to `%lo(that symbol)`), reads as the real image, like code and rodata. Its extent runs
    to the next symbol. A store through a pointer register isn't seen, so a table written only
    that way would still read as the image.
  - Aligned pointers. A global the draft declares as a pointer, or an array of pointers, holds
    a random word with its low two bits clear until something writes it, and so does a pointer
    argument, in every trial. Pointers to 8- or 16-bit types are left alone, since the game can
    point those anywhere.
  - Call-site arguments. The asm of every split binary is searched for `jal` to the function.
    Where a call site sets an argument register to a constant, or copies one argument register
    into another, about half the trials start with one call site's values; the rest keep random
    arguments, so paths no caller takes are still compared. A call through a pointer table
    (`.word`) has no constants to find.

Per-function options. config/portability/equiv.txt holds two kinds of line, one meaning each.
A plain line (binary, function and file, then `#` and the reason) accepts weak evidence that a
person has read; it says nothing else. A line whose key carries option words sets options and
accepts nothing: a function that needs both has two lines. Only a person adds an option word,
and its reason has to say how it was checked (agent/review.md). The options:
  - `argN=V[,V...]` or `argN=LO..HI` (N from 0 to 3): more values for argument N in the trials
    that start from a call site, for an argument no call site sets to a constant (an index, say).
  - `gte-ignore=N[,N...]`: GTE data registers the C can't handle the way the original does with
    the SDK's macros. They are left out of everything compared (at each call and at the end),
    and the model's GTE commands don't read them either, since in the model every output depends
    on every register. equiv.py refuses the option unless the original never writes register N
    and never runs a command that reads it as a value; it knows those commands for register 6
    (RGBC) only, so other registers are refused. Every other check still runs: the calls, the
    memory written, $v0, and every other GTE register.
  - `undefined-return=REG`: on some path the original returns one of $s0 to $s7 without ever
    setting it, so $v0 is whatever the caller left there. Each of those registers starts every
    trial holding a value of its own, and a trial where the original's $v0 is one of them,
    unchanged, is reported as a difference that names the register. With this option naming the
    same register, $v0 isn't compared in those trials only; everything else in them still is,
    and $v0 is compared in every other trial. The summary counts the trials it skipped.
  - `undefined-arg=REG`: the same for a call argument. On some path the original passes one of $s0
    to $s7 to a call without ever setting it, so the callee gets whatever the caller left there and
    no C can pass the same. Such an argument is reported as a difference that names the register.
    With this option naming the same register, that one argument of that one call isn't compared
    when it holds the register's starting value and the register still holds it too. The call's
    target and its other arguments still are, and so is everything else, the same argument in
    every other call included. The summary counts the trials.

Copies. Many effect overlays hold a copy of the same function. A run over every function checks one
of them for all when both the original and the C are the same in each: the original's instructions
apart from the overlay's own addresses and labels, and, in the preprocessed C, the function with every
type, global, prototype and called function it uses. The compiled C, the constant tables and the call
sites have to be the same too. Anything that differs, or can't be compared (a jump table, say), gets
its own check, and so does a function with option words. The result counts for each copy separately,
so weak evidence needs a baseline line for each. See copies.py.

Known false positive: an index that random memory makes far out of range into a local array
reads different locals in each version. Check a reported difference's addresses before calling
the C wrong.

Adapted from ff9-decomp's tools/equiv.py (CC0).
"""
import argparse
import bisect
import collections
import functools
import hashlib
import multiprocessing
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
import copies  # noqa: E402

ROOT = common.ROOT
DRAFT_BASE = 0x80600000  # outside RAM, but in the same 256 MB jal region
STACK_TOP = 0x801FFF00
RA_SENTINEL = 0x80FFFFF0
BATTLE_GP = 0x1F800390
MAX_STEPS = 400000
MASK = 0xFFFFFFFF
LEFTOVER = "leftover"
PART = -1  # check()'s trial counts for a function that is only checked as part of its callers
# What a clean result has to rest on (see "Evidence" in the docstring).
MIN_RAN = 50
ENDLESS_CALLS = 100
MIN_SOLID = 80
SOLID_TRIALS = 5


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
        while re.search(r"\([^()]*\)", args):  # a function pointer parameter's own list isn't more parameters
            args = re.sub(r"\([^()]*\)", "", args)
        if args == "":
            n = None  # `f()` says nothing about the parameters
        elif args == "void":
            n = 0
        elif "..." in args:
            n = None
        else:
            n = args.count(",") + 1
        out[name] = (n, ret[-1:] == ["void"] and "*" not in m.group(1))
    return out


def in_stack(a):
    """The function's frame, its callees' and the argument slots its caller left for it."""
    return STACK_TOP - 0x10000 <= a < STACK_TOP + 16


def function_tables(ipath_text, syms):
    """{address: (size in bytes, number of arguments)} of the arrays of function pointers the file declares
    with a size and a parameter list."""
    out = {}
    for name, count, args in re.findall(r"\(\s*\*\s*(\w+)\s*\[\s*(\d+)\s*\]\s*\)\s*\(([^()]*)\)\s*;", ipath_text):
        if name in syms and args.strip() and "..." not in args:
            out[syms[name]] = (4 * int(count), 0 if args.strip() == "void" else args.count(",") + 1)
    return out


def leftover(v, i):
    """Whether argument register i holds what nobody set: its value at entry when the prototype
    has fewer arguments, or what the last external call left in it."""
    return v == 0xA0000000 + i or (v >> 28 == 0xC and v & 0xFF == 4 + i)


class Mem:
    def __init__(self, seed, images, sparse=False, aligned=(), all_aligned=False, fixed=None):
        self.seed = seed
        # address -> the words that don't depend on the seed. Trials with the same images share it.
        self.fixed = {} if fixed is None else fixed
        self.sparse = sparse
        self.aligned = aligned  # globals whose random word has its low two bits clear
        self.all_aligned = all_aligned  # the same for every random word
        self.images = images  # list of (start, bytes)
        self.words = {}  # address -> value of each aligned word whose four bytes have been written
        self.partial = {}  # address -> the four bytes of the other words written, None where nothing was
        self.changed = set()  # the words outside the stack written since the last digest()
        self.counted = {}  # address -> what the word adds to total
        self.total = 0
        self.cache = {}
        self.given = []  # (pointer, call number) for each local handed to an external call

    def base_word(self, a):
        v = self.fixed.get(a)
        if v is None:
            v = self.cache.get(a)
        if v is None:
            for start, data in self.images:
                if start <= a < start + len(data) - 3:
                    v = self.fixed[a] = struct.unpack_from("<I", data, a - start)[0]
                    return v
            if STACK_TOP - 0x10000 <= a < STACK_TOP:
                # The function's own frame and its callees': the two versions lay their frames
                # out differently, so what a local holds before anything writes it can't compare.
                self.fixed[a] = 0
                return 0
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
            if self.all_aligned or a in self.aligned:
                v &= ~3 & MASK
            self.cache[a] = v
        return v

    def seed_global(self, a, size, value):
        """Make a global that nobody has written yet start out holding value."""
        a &= MASK
        word = self.base_word(a & ~3)
        if any(start <= a < start + len(data) for start, data in self.images):
            return  # code and rodata read as the real image
        for i in range(size):
            lane = 8 * ((a + i) & 3)
            if (a + i) & ~3 != a & ~3:
                break
            word = (word & ~(0xFF << lane)) | (((value >> (8 * i)) & 0xFF) << lane)
        self.cache[a & ~3] = word

    def rb(self, a):
        a &= MASK
        v = self.words.get(a & ~3)
        if v is not None:
            return (v >> (8 * (a & 3))) & 0xFF
        written = self.partial.get(a & ~3)
        if written and written[a & 3] is not None:
            return written[a & 3]
        if self.given and STACK_TOP - 0x10000 <= a < STACK_TOP:
            # A local an external call was handed and may have filled: what it reads as goes by
            # which call got which pointer, not by where the frame put it.
            best = None
            for p, n in self.given:
                if p <= a < p + 256 and (best is None or p >= best[0]):
                    best = (p, n)
            if best:
                return hashlib.blake2b(struct.pack("<III", self.seed, best[1], a - best[0]), digest_size=1).digest()[0]
        return (self.base_word(a & ~3) >> (8 * (a & 3))) & 0xFF

    def read(self, a, n):
        a &= MASK
        start = a & ~3
        if a - start + n <= 4:
            v = self.words.get(start)
            if v is None and start not in self.partial and not (
                    self.given and STACK_TOP - 0x10000 <= a < STACK_TOP):
                v = self.base_word(start)
            if v is not None:
                return v if n == 4 else (v >> (8 * (a & 3))) & ((1 << (8 * n)) - 1)
        v = 0
        for i in range(n):
            v |= self.rb(a + i) << (8 * i)
        return v

    def write(self, a, v, n):
        """Write the low n bytes of v at a, within one word."""
        start = a & ~3
        if n == 4:
            self.words[start] = v & MASK
            self.partial.pop(start, None)
        else:
            shift, mask = 8 * (a & 3), (1 << (8 * n)) - 1
            word = self.words.get(start)
            if word is not None:
                self.words[start] = word & ~(mask << shift) | (v & mask) << shift
            else:
                written = self.partial.setdefault(start, [None] * 4)
                for i in range(n):
                    written[(a & 3) + i] = (v >> (8 * i)) & 0xFF
                if None not in written:
                    self.words[start] = int.from_bytes(bytes(written), "little")
                    del self.partial[start]
        if not STACK_TOP - 0x10000 <= start < STACK_TOP + 16:
            self.changed.add(start)

    def digest(self):
        """A digest of every byte written outside the stack, whatever the order."""
        for a in self.changed:
            v = self.words.get(a)
            new = hash((a, tuple(self.partial[a]) if v is None else v))
            self.total ^= self.counted.get(a, 0) ^ new
            self.counted[a] = new
        self.changed.clear()
        return self.total

    @property
    def w(self):
        """address -> value of every byte written."""
        out = {a + i: (v >> (8 * i)) & 0xFF for a, v in self.words.items() for i in range(4)}
        out.update((a + i, b) for a, written in self.partial.items() for i, b in enumerate(written) if b is not None)
        return out


class AddressError(RuntimeError):
    pass


def sx16(v):
    return (v & 0xFFFF) - 0x10000 if v & 0x8000 else v & 0xFFFF


REG_NAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6",
             "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp",
             "fp", "ra"]
# The saved registers: each starts a trial holding a value of its own, so a return of one of
# them, unchanged, is a return of what the caller left there.
LEFTOVER_REGS = list(range(16, 24))
# What the BIOS's functions leave alone although a C function wouldn't have to. Some callers in the effect
# overlays multiply rand's result by an argument they left in $a3 over the call.
BIOS_KEEPS = {"rand": {7}}
CALLER_SAVED = [1] + list(range(4, 16)) + [24, 25]
# GTE commands, by funct, that read each data register as a value (see gte-ignore): RGBC is read
# by NCCS, NCCT, NCDS, NCDT, CC, CDP, DPCS and DCPL.
GTE_READERS = {6: {0x1B, 0x3F, 0x13, 0x16, 0x1C, 0x14, 0x10, 0x29}}
STORE_RE = re.compile(r"^\s*/\*[^*]*\*/\s*(?:sb|sh|sw|swl|swr|swc2)\s+[^,]+,\s*%lo\((\w+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)",
                      re.M)
INS_RE = re.compile(r"^\s*/\*[^*]*\*/\s*(\w+)\s*(.*?)\s*(?:/\*.*)?$")
_STORED = None


def s32(v):
    return v - 0x100000000 if v & 0x80000000 else v


GTE_OUT = set(range(7, 28)) - {6}
# Commands whose outputs are modelled one by one, by funct: the rest set every register in GTE_OUT.
# NCCT runs NCCS on V0-V2: IR1-IR3, the colour FIFO RGB0-RGB2 and MAC1-MAC3 change, and SXY, SZ,
# OTZ, IR0 and MAC0 keep what they held.
GTE_WRITES = {
    0x3F: {9, 10, 11, 20, 21, 22, 25, 26, 27},
}


@functools.lru_cache(maxsize=1)
def gte_start(seed):
    """What the GTE registers hold when a trial starts: the same for the original and the C."""
    return [int.from_bytes(hashlib.blake2b(struct.pack("<II", seed, 0x6E000 + i), digest_size=4).digest(), "little")
            for i in range(64)]


LOADS = (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26)
STORES = (0x28, 0x29, 0x2A, 0x2B, 0x2E)
MEMORY = LOADS + STORES + (0x32, 0x3A)


class Cpu:
    def __init__(self, mem, lo, hi, protos, addr_names, seed, args, stops=(), gp=None, gte_ignore=()):
        self.m = mem
        self.gte_ignore = gte_ignore  # GTE registers left out (see "Documented exceptions")
        self.lo, self.hi = lo, hi  # code range executed in place (everything else is an external call)
        self.inline = ()  # address ranges outside [lo, hi) that run as part of the function
        self.stops = stops  # entry points inside that range that still count as external calls
        self.protos, self.names = protos, addr_names
        self.seed = seed
        self.r = [0] * 32
        for i in range(1, 32):
            self.r[i] = 0xD0000000 + i * 0x100
        self.r[4:8] = args
        if gp is not None:
            self.r[28] = gp
        self.r[29] = STACK_TOP
        self.r[31] = RA_SENTINEL
        self.r[30] = 0x5E5E0030
        self.entry = {self.r[i]: REG_NAMES[i] for i in LEFTOVER_REGS}
        self.unset_args = {}  # {(call number, argument): the saved register it is, never set}
        self.rhi = self.rlo = 0
        self.g = list(gte_start(seed))
        self.calls = []
        self.at_call = []  # per call: digests of the memory written and of the GTE registers by then
        self.alias = {}
        self.gtelog = []
        self.events = []
        self.path = []
        self.seen = set()
        self.code = {}  # address -> decode()'s answer. Trials that run the same code share it.
        self.by_pointer = False  # whether the last jump was through a register
        self.loaded_from = None  # where the last word loaded came from
        self.restored = {}  # {a saved register whose starting value was loaded back: from where}

    def gte_cmd(self, word):
        self.gtelog.append((word, tuple(self.g)))
        h = hashlib.shake_256(struct.pack("<I64I", word, *self.gte_seen())).digest(128)
        out = GTE_WRITES.get(word & 0x3F, GTE_OUT)
        for i, reg in enumerate(sorted(GTE_OUT)):
            if reg in out:
                self.g[reg] = struct.unpack_from("<I", h, i * 4)[0]
        self.g[63] = struct.unpack_from("<I", h, 124)[0]
        # The hardware's register widths, so that depths land in an ordering table and code that tests them
        # takes both ways: OTZ and SZ0-SZ3 are u16, IR0-IR3 s16, LZCR 0-32; MAC0 is 0 one time in eight.
        for reg in (7, 16, 17, 18, 19):
            if reg in out:
                self.g[reg] &= 0xFFFF
        for reg in (8, 9, 10, 11):
            if reg in out:
                self.g[reg] = sx16(self.g[reg]) & MASK
        self.g[31] %= 33
        if 24 in out and self.g[63] % 8 == 0:
            self.g[24] = 0

    def gte_load(self, reg, v):
        """Write a GTE data register: OTZ and SZ0-SZ3 hold 16 bits, whatever the code loads."""
        self.g[reg] = v & 0xFFFF if reg in (7, 16, 17, 18, 19) else v

    def gte_seen(self):
        """The GTE registers as compared: the ignored ones read as 0."""
        return [0 if i in self.gte_ignore else v for i, v in enumerate(self.g)]

    def acknowledge(self):
        """The unset arguments the `undefined-arg` option covers, for the C's run to leave out too."""
        return {(n, i, self.calls[n][0]): reg for (n, i), reg in self.unset_args.items()
                if reg == self.undefined_arg}

    kept = {}  # {a handwritten callee's address: the caller-saved registers it leaves alone}
    tables = {}  # {a function pointer table's address: (its size in bytes, the arguments its type takes)}
    only_tables = False  # whether every call through a pointer takes it from one of those tables
    max_steps = MAX_STEPS
    undefined_arg = None  # the register an `undefined-arg` option names
    acknowledged_args = {}  # for the C: the original's unset_args that the option covers, by (call, argument, target)
    call_limit = None  # set for a function that never returns: stop at this many external calls

    def outside_table(self, target):
        """Whether a jump goes to a word that was read from the function's own code or jump tables and that
        isn't in the function: an index past the end of a jump table, which has no state to compare."""
        a = self.loaded_from
        return (a is not None and self.lo <= a < self.hi and self.m.base_word(a) == target and
                not self.lo <= target < self.hi)

    def table_args(self, target):
        """How many arguments a call through a pointer takes, when the pointer came from a table that the
        file declares and the function indexes: the table's type says so. None otherwise."""
        a = self.loaded_from
        if a is None or not self.tables or self.m.read(a, 4) != target:
            return None
        for start, (size, n) in self.tables.items():
            if start <= a < start + size:
                return n
        # An index past the table's end still calls with the table's type.
        if self.only_tables or any(start <= a < start + len(data) for start, data in self.m.images):
            counts = {n for _, n in self.tables.values()}
            if len(counts) == 1:
                return counts.pop()
            raise AddressError("past the end of one of several tables of functions")
        return None

    def spilled(self):
        """The words outside the stack that the function only used to keep a saved register in: they hold the
        register's starting value, and the register was loaded back from there."""
        return {a for reg, a in self.restored.items()
                if not in_stack(a) and self.entry.get(self.m.read(a, 4)) == reg and
                self.r[REG_NAMES.index(reg)] == self.m.read(a, 4)}

    def decode(self, pc):
        """The instruction at pc as (op, rs, rt, rd, x), or None outside the code that runs in place.
        An op 0 instruction counts as op 0x40 + funct. x is what else it needs: where a branch or a
        jump goes, the shift amount, the immediate as the instruction extends it, or for the others
        the whole word."""
        if not (self.lo <= pc < self.hi or any(a <= pc < b for a, b in self.inline)) or pc in self.stops:
            return None
        ins = self.m.base_word(pc)  # from the image even if the function stored over it
        op, imm = ins >> 26, ins & 0xFFFF
        if op == 0:
            op = 0x40 + (ins & 63)
            x = ins >> 6 & 31 if op in (0x40, 0x42, 0x43) else ins
        elif op in (1, 4, 5, 6, 7):
            x = (pc + 4 + (sx16(imm) << 2)) & MASK
        elif op in (2, 3):
            x = (pc + 4) & 0xF0000000 | (ins & 0x3FFFFFF) << 2
        elif op in (0x0C, 0x0D, 0x0E):
            x = imm
        elif op == 0x0F:
            x = imm << 16
        elif op == 0x0B:
            x = sx16(imm) & MASK
        elif op in (0x08, 0x09, 0x0A) or op in MEMORY:
            x = sx16(imm)
        else:
            x = ins
        return op, ins >> 21 & 31, ins >> 16 & 31, ins >> 11 & 31, x

    def external(self, target):
        name = self.names.get(target, f"0x{target:08X}")
        # A call through a pointer goes by the pointer's type, not by whichever function the
        # pointer happens to hold: a random one can name a function with other parameters.
        n, _ = (self.table_args(target), False) if self.by_pointer else self.protos.get(name, (None, False))
        words = [self.r[4], self.r[5], self.r[6], self.r[7]]
        sp = self.r[29]
        # With no prototype to go by (a call through a pointer, mostly), all four argument
        # registers are recorded, and one nobody set since entry or the last call is marked:
        # check() leaves out the ones the original didn't set.
        nargs = 4 if n is None else n
        args = [words[i] if i < 4 else self.m.read(sp + 4 * i, 4) for i in range(nargs)]
        # The C's own copies of the file's functions and data stand for the originals, and the
        # two versions' stack frames differ, so a pointer into either compares by what it is.
        shown = [self.alias.get(a, "stack" if in_stack(a) else a) for a in args]
        if n is None:
            shown = [LEFTOVER if i and leftover(a, i) else s for i, (a, s) in enumerate(zip(args, shown))]
        for i, a in enumerate(args):
            reg = self.entry.get(a)
            if reg is not None and self.r[REG_NAMES.index(reg)] == a:
                self.unset_args[len(self.calls), i] = reg
                if reg == self.undefined_arg:
                    shown[i] = "unset $" + reg
            if (len(self.calls), i, name) in self.acknowledged_args:
                shown[i] = "unset $" + self.acknowledged_args[len(self.calls), i, name]
        self.calls.append((name, tuple(shown)))
        self.at_call.append((self.m.digest(), hash(tuple(self.gte_seen()))))
        self.m.given += [(a, len(self.calls)) for a in args if sp <= a < STACK_TOP]
        # From what is compared, so that a pointer into the frame gives both versions the same
        # result, and from the trial, so that a path behind a callee's result is taken in some.
        seen = shown[:1] if n is None else shown  # a register the callee may not read mustn't steer it
        h = hashlib.blake2b(repr((self.seed, len(self.calls), name, seen)).encode(), digest_size=8).digest()
        v = int.from_bytes(h[:4], "little")
        self.r[2] = (0, v % 16, v)[h[4] % 3]
        self.r[3] = int.from_bytes(h[4:], "little")
        for i in CALLER_SAVED:
            if i in self.kept.get(target, ()):
                continue
            self.r[i] = 0xC0000000 + len(self.calls) * 0x100 + i

    def run(self, pc):
        r, m, code, seen = self.r, self.m, self.code, self.seen
        read, write = m.read, m.write
        steps = 0
        limit = self.max_steps * (1 if self.lo < 0x80600000 else 4)
        delay = None
        while True:
            steps += 1
            if steps > limit:
                self.events.append("step limit")
                return
            ins = code.get(pc)
            if ins is None:
                if pc == RA_SENTINEL:
                    return
                ins = self.decode(pc)
                if ins is None:
                    self.external(pc)
                    if len(self.calls) == self.call_limit:
                        self.events.append("call limit")
                        return
                    pc = r[31]
                    continue
                if pc in m.fixed:
                    code[pc] = ins
            seen.add(pc)
            op, rs, rt, rd, x = ins
            if delay is None:
                npc = pc + 4
            else:
                npc, delay = delay, None
            if op >= 0x40:
                a, b = r[rs], r[rt]
                if op == 0x61 or op == 0x60: v = (a + b) & MASK
                elif op == 0x40: v = (b << x) & MASK
                elif op == 0x43: v = (s32(b) >> x) & MASK
                elif op == 0x42: v = b >> x
                elif op == 0x63 or op == 0x62: v = (a - b) & MASK
                elif op == 0x65: v = a | b
                elif op == 0x64: v = a & b
                elif op == 0x6A: v = int(s32(a) < s32(b))
                elif op == 0x6B: v = int(a < b)
                elif op == 0x48:
                    if rs != 31 and self.outside_table(a):
                        raise AddressError(f"past the end of a jump table at {pc:08X}")
                    delay = a
                    self.by_pointer = True
                    v = None
                elif op == 0x49:
                    delay = a
                    self.by_pointer = True
                    v = (pc + 8) & MASK
                elif op == 0x52: v = self.rlo
                elif op == 0x50: v = self.rhi
                elif op == 0x44: v = (b << (a & 31)) & MASK
                elif op == 0x46: v = b >> (a & 31)
                elif op == 0x47: v = (s32(b) >> (a & 31)) & MASK
                elif op == 0x66: v = a ^ b
                elif op == 0x67: v = ~(a | b) & MASK
                else:
                    v = None
                    if op == 0x4D:
                        self.events.append(f"break {(x >> 6) & 0xFFFFF}")
                        return
                    elif op == 0x4C:
                        self.events.append("syscall")
                        return
                    elif op == 0x51: self.rhi = a
                    elif op == 0x53: self.rlo = a
                    elif op == 0x58:
                        p = s32(a) * s32(b)
                        self.rlo, self.rhi = p & MASK, (p >> 32) & MASK
                    elif op == 0x59:
                        p = a * b
                        self.rlo, self.rhi = p & MASK, (p >> 32) & MASK
                    elif op == 0x5A:
                        if b == 0:
                            self.rlo, self.rhi = (1 if s32(a) < 0 else MASK), a
                        else:
                            q = abs(s32(a)) // abs(s32(b))
                            if (s32(a) < 0) != (s32(b) < 0):
                                q = -q
                            self.rlo, self.rhi = q & MASK, (s32(a) - q * s32(b)) & MASK
                    elif op == 0x5B:
                        if b == 0:
                            self.rlo, self.rhi = MASK, a
                        else:
                            self.rlo, self.rhi = a // b, a % b
                    else:
                        raise RuntimeError(f"special {op - 0x40:#x} at {pc:08X}")
                if v is not None and rd:
                    r[rd] = v
            elif op == 0x23:
                addr = (r[rs] + x) & MASK
                if addr & 3:
                    raise AddressError(f"unaligned load at {pc:08X}")
                v = read(addr, 4)
                self.loaded_from = addr
                if v in self.entry: self.restored[REG_NAMES[rt]] = addr
                if rt: r[rt] = v
            elif op == 0x09 or op == 0x08:
                if rt: r[rt] = (r[rs] + x) & MASK
            elif op == 0x2B:
                addr = (r[rs] + x) & MASK
                if addr & 3:
                    raise AddressError(f"unaligned store at {pc:08X}")
                write(addr, r[rt], 4)
            elif op in (4, 5, 6, 7):
                a, b = r[rs], r[rt]
                if op == 5: cond = a != b
                elif op == 4: cond = a == b
                elif op == 6: cond = s32(a) <= 0
                else: cond = s32(a) > 0
                self.path.append(cond)
                if cond:
                    delay = x
            elif op == 0x0F:
                if rt: r[rt] = x
            elif op == 0x0C:
                if rt: r[rt] = r[rs] & x
            elif op == 0x0D:
                if rt: r[rt] = r[rs] | x
            elif op == 0x0E:
                if rt: r[rt] = r[rs] ^ x
            elif op == 0x0A:
                if rt: r[rt] = int(s32(r[rs]) < x)
            elif op == 0x0B:
                if rt: r[rt] = int(r[rs] < x)
            elif op == 3:
                r[31] = (pc + 8) & MASK
                delay = x
                self.by_pointer = False
            elif op == 2:
                delay = x
                self.by_pointer = False
            elif op == 1:
                a = s32(r[rs])
                if rt in (0x10, 0x11):
                    r[31] = (pc + 8) & MASK
                cond = a < 0 if rt in (0, 0x10) else a >= 0
                self.path.append(cond)
                if cond:
                    delay = x
            elif op == 0x12:
                if x & (1 << 25):
                    self.gte_cmd(x)
                elif rs == 0:
                    if rt: r[rt] = self.g[rd]
                elif rs == 2:
                    if rt: r[rt] = self.g[32 + rd]
                elif rs == 4:
                    self.gte_load(rd, r[rt])
                elif rs == 6:
                    # RT33, L33 and LB3 keep 16 bits (a matrix's padding halfword goes into the upper half)
                    self.g[32 + rd] = sx16(r[rt]) & MASK if rd in (4, 12, 20) else r[rt]
                else:
                    raise RuntimeError(f"cop2 {x:08X} at {pc:08X}")
            elif op in LOADS:
                addr = (r[rs] + x) & MASK
                if op == 0x20:
                    v = read(addr, 1)
                    v = v - 0x100 if v & 0x80 else v
                elif op == 0x24: v = read(addr, 1)
                elif op in (0x21, 0x25):
                    if addr & 1:
                        raise AddressError(f"unaligned load at {pc:08X}")
                    v = read(addr, 2)
                    if op == 0x21: v = sx16(v)
                elif op == 0x22:  # lwl
                    sh, w = addr & 3, read(addr & ~3, 4)
                    v = ((w << (8 * (3 - sh))) | (r[rt] & ((1 << (8 * (3 - sh))) - 1))) & MASK
                else:  # lwr
                    sh, w = addr & 3, read(addr & ~3, 4)
                    v = (w >> (8 * sh)) | (r[rt] & ~(MASK >> (8 * sh)) & MASK)
                if rt: r[rt] = v & MASK
            elif op in STORES:
                addr = (r[rs] + x) & MASK
                v = r[rt]
                if op == 0x28: write(addr, v, 1)
                elif op == 0x29:
                    if addr & 1:
                        raise AddressError(f"unaligned store at {pc:08X}")
                    write(addr, v, 2)
                elif op == 0x2A:  # swl
                    sh = addr & 3
                    for i in range(sh + 1):
                        write((addr & ~3) + i, v >> (8 * (3 - sh + i)), 1)
                else:  # swr
                    sh = addr & 3
                    for i in range(4 - sh):
                        write(addr + i, v >> (8 * i), 1)
            elif op in (0x32, 0x3A):  # lwc2, swc2
                addr = (r[rs] + x) & MASK
                if addr & 3:
                    raise AddressError(f"unaligned cop2 access at {pc:08X}")
                if op == 0x32:
                    self.gte_load(rt, read(addr, 4))
                else:
                    write(addr, self.g[rt], 4)
            else:
                raise RuntimeError(f"op {op:#x} ({x:08X}) at {pc:08X}")
            pc = npc


def definitions(text):
    """The names of the functions a piece of C defines at its top level, but for `static inline` ones:
    the original has no such function, and its caller's check runs the code."""
    out, depth, head = [], 0, ""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    for ch in re.sub(r"^\s*#.*$", "", text, flags=re.M):
        if ch == "{":
            if depth == 0:
                m = re.search(r"\b(\w+)\s*\(([^()]|\([^()]*\))*\)\s*$", head)
                if m and "=" not in head and m.group(1) not in ("if", "while", "for", "switch") \
                        and not re.search(r"\bstatic\s+inline\b", head):
                    out.append(m.group(1))
            depth += 1
        elif ch == "}":
            depth -= 1
            head = ""
        elif depth == 0:
            head = "" if ch == ";" else head + ch
    return out


@functools.lru_cache(maxsize=None)
def nonmatching_functions():
    """[(source, function)] for every function defined in a NON_MATCHING block: `#ifdef
    NON_MATCHING` or `#if defined(NON_MATCHING)` up to its #else, or the #else of an #ifndef."""
    out = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in sorted(files):
            if not fn.endswith(".c"):
                continue
            path = os.path.relpath(os.path.join(dirpath, fn), ROOT)
            stack = []  # one entry per open #if: [in the NON_MATCHING branch, in an #ifndef NON_MATCHING]
            kept = []
            for line in open(os.path.join(ROOT, path), errors="replace").read().splitlines():
                if re.match(r"\s*#\s*if", line):
                    stack.append([bool(re.match(r"\s*#\s*(ifdef\s+|if\s+defined\s*\(?\s*)NON_MATCHING\b", line)),
                                  bool(re.match(r"\s*#\s*(ifndef\s+|if\s+!\s*defined\s*\(?\s*)NON_MATCHING\b", line))])
                elif re.match(r"\s*#\s*else", line) and stack:
                    stack[-1] = [stack[-1][1], False]
                elif re.match(r"\s*#\s*endif", line) and stack:
                    stack.pop()
                elif any(e[0] for e in stack):
                    kept.append(line)
            out += [(path, name) for name in definitions("\n".join(kept))]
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


def gte_ignore_problem(images, oaddr, osize, reg):
    """Why the original's own code rules out leaving GTE data register reg out, or None."""
    if reg not in GTE_READERS:
        return "equiv.py only knows which commands read GTE data register %s" % (
            " and ".join(str(r) for r in sorted(GTE_READERS)))
    for a in range(oaddr, oaddr + osize, 4):
        ins = next((struct.unpack_from("<I", d, a - v)[0] for v, d in images if v <= a < v + len(d) - 3), None)
        if ins is None:
            break
        op, rs, rt, rd = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31, (ins >> 11) & 31
        if op == 0x12 and rs == 4 and rd == reg:
            return "the original writes it with mtc2 at %08X" % a
        if op == 0x32 and rt == reg:
            return "the original loads it with lwc2 at %08X" % a
        if op == 0x12 and ins & (1 << 25) and ins & 0x3F in GTE_READERS[reg]:
            return "the original runs a command that reads it at %08X" % a
    return None


def symbol_addresses():
    """name -> address for every name in config/symbols.*.txt, and D_/func_ names by their address."""
    out = {}
    for fn in sorted(os.listdir(os.path.join(ROOT, "config"))):
        if fn.startswith("symbols.") and fn.endswith(".txt"):
            for line in open(os.path.join(ROOT, "config", fn)):
                m = re.match(r"\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m:
                    out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def stored_addresses():
    """Every address a store in the split asm reaches through %lo(symbol [+ offset]), with the
    store's width, as a sorted list of (start, end)."""
    global _STORED
    if _STORED is None:
        names = symbol_addresses()
        out = set()
        p = subprocess.run(["grep", "-rhE", r"^\s*/\*[^*]*\*/\s*(sb|sh|sw|swl|swr|swc2)\s.*%lo\(", "asm"],
                           capture_output=True, text=True, cwd=ROOT)
        width = {"sb": 1, "sh": 2, "sw": 4, "swl": 4, "swr": 4, "swc2": 4}
        for m in STORE_RE.finditer(p.stdout):
            name, off = m.group(1), m.group(2)
            addr = names.get(name)
            if addr is None:
                h = re.match(r"(?:D|func|jtbl)_([0-9A-Fa-f]{8})$", name)
                if not h:
                    continue
                addr = int(h.group(1), 16)
            addr += int(off, 0) if off else 0
            mnem = m.group(0).split("*/")[1].split()[0]
            out.add((addr, addr + width[mnem]))
        _STORED = sorted(out)
    return _STORED


def written(start, end):
    for a, b in stored_addresses():
        if a < end and start < b:
            return True
    return False


def table_addresses(images, lo, hi):
    """The absolute addresses the code in [lo, hi) takes with lui and addiu/ori, the way it
    reaches a table it indexes, in a straight scan like compared_globals. A global it only loads
    directly is left out: that is usually state, which can change through a pointer."""
    hi16, out = {}, set()
    for a in range(lo, hi, 4):
        ins = next((struct.unpack_from("<I", d, a - v)[0] for v, d in images if v <= a < v + len(d) - 3), None)
        if ins is None:
            break
        op, rs, rt = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31
        simm = sx16(ins & 0xFFFF)
        if op == 0x0F:
            hi16[rt] = (ins & 0xFFFF) << 16
            continue
        if rs in hi16 and op in (0x09, 0x0D):
            out.add((hi16[rs] + (simm if op != 0x0D else ins & 0xFFFF)) & MASK)
        if op in (0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x22, 0x26, 0x0F) and rt in hi16:
            del hi16[rt]
    return out


def calls_only_tables(images, lo, hi, tables):
    """Whether each call through a pointer in [lo, hi) comes within 16 instructions of taking the address of one of
    the tables. An index far past such a table's end reaches memory of any kind."""
    calls = [a for a in range(lo, hi, 4) for v, d in images if v <= a < v + len(d) - 3
             if struct.unpack_from("<I", d, a - v)[0] & 0xFC00003F == 0x09]
    return bool(calls) and all(table_addresses(images, max(lo, a - 64), a) & set(tables) for a in calls)


def constant_tables(binary, loaded, images, oaddr, osize, syms):
    """Image segments for the initialised tables the original indexes and no store writes. A
    global it also compares with a constant is state, not a table, and stays random."""
    compared = {a for a, _ in compared_globals(images, oaddr, oaddr + osize)}
    starts = sorted(set(v for v in syms.values() if v >= 0x80000000))
    loads = []
    for b in loaded:
        loads += [(v, d) for v, d, _ in elf_loads(os.path.join(ROOT, common.binaries()[b]["elf"]))]
    out = []
    for a in sorted(table_addresses(images, oaddr, oaddr + osize)):
        if any(v <= a < v + len(d) for v, d in images):
            continue  # code or rodata: the image already
        k = bisect.bisect_right(starts, a) - 1
        if k < 0 or k + 1 >= len(starts):
            continue
        start, end = starts[k], min(starts[k + 1], starts[k] + 0x1000)
        seg = next(((v, d) for v, d in loads if v <= start and end <= v + len(d)), None)
        if seg is None or written(start, end) or any(start <= c < end for c in compared):
            continue  # bss, or a table something writes
        v, d = seg
        out.append((start, d[start - v:end - v] + bytes(3)))
    return out


SMALL_TYPES = {"u8", "s8", "char", "u16", "s16", "short", "U8", "U16", "signed", "unsigned"}


def pointer_globals(text, syms, func):
    """The addresses of the words that hold the pointers the draft declares as globals, and the
    indices of func's pointer parameters. Pointers to 8- and 16-bit types are left out."""
    flat = re.sub(r"\{[^{}]*\}", ";", text)
    words = set()
    for m in re.finditer(r"\bextern\s+((?:\w+\s+)*?)(\w+)\s*\*+\s*(\w+)\s*(?:\[\s*(\d+)\s*\])?\s*;", flat):
        pointee, name, count = m.group(2), m.group(3), m.group(4)
        if pointee in SMALL_TYPES or name not in syms:
            continue
        words.update(syms[name] + 4 * i for i in range(int(count) if count else 1))
    args = set()
    m = re.search(r"\b%s\s*\(([^()]*)\)\s*\{" % re.escape(func), text)
    if m and m.group(1).strip() not in ("", "void"):
        for i, p in enumerate(m.group(1).split(",")[:4]):
            pm = re.match(r"\s*(?:const\s+)?(?:\w+\s+)*?(\w+)\s*\*", p)
            if pm and pm.group(1) not in SMALL_TYPES:
                args.add(i)
    return words, args


_SITES = {}


@functools.lru_cache(maxsize=None)
def callers():
    """function -> the files of the split asm with a `jal` to it, in the order of their
    names: the trials pick from them and copies are grouped by them, so every machine needs the same."""
    out = {}
    p = subprocess.run(["grep", "-roE", r"\bjal\s+\w+", "asm"], capture_output=True, text=True, cwd=ROOT)
    for line in sorted(p.stdout.splitlines()):
        path, _, jal = line.partition(":")
        out.setdefault(jal.split()[1], {})[path] = None
    return out


def call_sites(func, binary):
    """[({arg: constant}, [(arg, copied from arg)])] for each `jal func` in the split asm."""
    if func in _SITES:
        return _SITES[func]
    sites = []
    for path in callers().get(func, ()):
        ins = []
        for line in open(os.path.join(ROOT, path)):
            if re.match(r"\s*\.L|glabel|\s*\w+:", line):
                ins.append(("label", []))
                continue
            m = INS_RE.match(line)
            if m:
                ins.append((m.group(1), [o.strip() for o in m.group(2).split(",")] if m.group(2) else []))
        for k, (mnem, ops) in enumerate(ins):
            if mnem != "jal" or ops != [func]:
                continue
            block = ins[:k + 2]  # the delay slot runs before the call
            del block[k]
            first = 0
            for n in range(k - 1, -1, -1):
                m2 = block[n][0]
                if m2 == "label" or m2 in ("j", "jal", "jr", "jalr") or m2.startswith("b"):
                    first = n + 2 if m2 != "label" else n + 1
                    break
            last = {}
            for n in range(first, len(block)):
                m2, ops2 = block[n]
                if ops2 and re.fullmatch(r"\$a[0-3]", ops2[0]) and not m2.startswith(("s", "b")):
                    last[int(ops2[0][2])] = (n, m2, ops2)
            consts, copies = {}, []
            for reg, (n, m2, ops2) in last.items():
                if m2 in ("addiu", "ori") and len(ops2) == 3 and ops2[1] == "$zero":
                    consts[reg] = int(ops2[2], 0)
                elif m2 in ("addu", "or") and len(ops2) == 3 and "$zero" in ops2[1:]:
                    other = ops2[2] if ops2[1] == "$zero" else ops2[1]
                    if other == "$zero":
                        consts[reg] = 0
                    elif re.fullmatch(r"\$a[0-3]", other) and last.get(int(other[2]), (-1,))[0] < n:
                        copies.append((reg, int(other[2])))
            if consts or copies:
                sites.append((consts, copies))
    _SITES[func] = sites
    return sites


def built_nonmatching(loaded):
    """The objects of these binaries that the last build compiled with NON_MATCHING=1."""
    out = []
    for b in loaded:
        top = os.path.dirname(os.path.join(ROOT, common.binaries()[b]["elf"]))
        for dirpath, _, files in os.walk(os.path.join(top, "src") if b == common.MAIN else top):
            for fn in files:
                if fn.endswith(".o.flags") and "NON_MATCHING" in open(os.path.join(dirpath, fn)).read():
                    out.append(os.path.relpath(os.path.join(dirpath, fn)[:-len(".flags")], ROOT))
    return sorted(out)


def at_callees(images, lo, hi, starts):
    """[(start, end)] of the functions the code calls that hold a `jr $at`. starts: every known
    function's address, sorted."""
    def words(a, b):
        for start, data in images:
            if start <= a and b <= start + len(data):
                return struct.unpack_from("<%dI" % ((b - a) // 4), data, a - start)
        return ()

    out = set()
    for w in words(lo, hi):
        if w >> 26 == 3:
            target = 0x80000000 | (w & 0x3FFFFFF) << 2
            i = bisect.bisect_right(starts, target)
            if starts[i - 1:i] == [target] and i < len(starts) and not lo <= target < hi:
                if any(x >> 26 == 0 and x & 63 == 8 and x >> 21 & 31 == 1 for x in words(target, starts[i])):
                    out.add((target, starts[i]))
    return sorted(out)


def kept_registers(images, starts, target, visiting=()):
    """The caller-saved registers that neither the function at target nor anything it calls writes, or
    none when that can't be told (a jump through a register that isn't $ra, or code outside images)."""
    i = bisect.bisect_right(starts, target)
    if starts[i - 1:i] != [target] or i == len(starts):
        return set()
    kept = set(CALLER_SAVED)
    for a in range(target, starts[i], 4):
        data = next((d[a - start:a - start + 4] for start, d in images if start <= a < start + len(d) - 3), None)
        if data is None:
            return set()
        w = struct.unpack("<I", data)[0]
        op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
        if op == 0:
            if w & 63 == 9 or (w & 63 == 8 and rs != 31):
                return set()
            kept.discard(rd)
        elif op in (2, 3):
            callee = 0x80000000 | (w & 0x3FFFFFF) << 2
            if not target <= callee < starts[i] and callee not in visiting:
                kept &= kept_registers(images, starts, callee, visiting + (target,))
        elif 8 <= op <= 15 or 32 <= op <= 38 or (op == 18 and rs in (0, 2)):  # immediates, loads, mfc2 and cfc2
            kept.discard(rt)
    return kept


def handwritten(src):
    """The functions of the file that the split marks as handwritten assembly."""
    out = []
    for folder, name in re.findall(r'INCLUDE_ASM\("([^"]+)",\s*(\w+)\)', open(os.path.join(ROOT, src)).read()):
        path = os.path.join(ROOT, folder, name + ".s")
        if os.path.exists(path) and "/* Handwritten function */" in open(path).read():
            out.append(name)
    return out


def inline_callers(src, func, oaddr, images, index, starts):
    """The NON_MATCHING functions of the same file whose check runs func as part of them."""
    out = []
    for path, name in nonmatching_functions():
        if path == src and name != func and name in index:
            lo = index[name][0]
            hi = next((s for s in starts if s > lo), lo + index[name][1])
            if any(start == oaddr for start, _ in at_callees(images, lo, hi, starts)):
                out.append(name)
    return out


def reachable(images, lo, hi):
    """The addresses of the function's instructions that can run, and whether it can return: whether
    a jump through a register (`jr`) or out of the function is one of them."""
    def word(a):
        for start, data in images:
            if start <= a < start + len(data) - 3:
                return struct.unpack_from("<I", data, a - start)[0]
        return 0

    seen, todo, returns = set(), [lo], False
    while todo:
        pc = todo.pop()
        while lo <= pc < hi and pc not in seen:
            seen.add(pc)
            w = word(pc)
            op, rs, rt = w >> 26, w >> 21 & 31, w >> 16 & 31
            if op == 0 and w & 63 == 8:
                returns = True
                seen.add(pc + 4)
                break
            if op == 2:
                seen.add(pc + 4)
                pc = (pc + 4) & 0xF0000000 | (w & 0x3FFFFFF) << 2
                returns |= not lo <= pc < hi  # a tail call: the other function returns
                continue
            if op in (1, 4, 5, 6, 7):
                todo.append(pc + 4 + (sx16(w & 0xFFFF) << 2))
                if op == 4 and rs == rt:  # b
                    seen.add(pc + 4)
                    break
            pc += 4
    return seen, returns


def conditional_branches(images, lo, hi):
    n = 0
    for start, data in images:
        for a in range(max(lo, start), min(hi, start + len(data) - 3), 4):
            ins = struct.unpack_from("<I", data, a - start)[0]
            op, rs, rt = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31
            n += op in (5, 6, 7) or (op == 4 and rs != rt) or (op == 1 and rt in (0, 1, 0x10, 0x11))
    return n


def compared_globals(images, lo, hi):
    """{(address, size): values} for the globals the code in [lo, hi) loads and then compares with
    a constant: `beq`/`bne` against 0, an `li` or a `lui`+`addiu` value (which can be a symbol's
    address), the bound of an `slti`/`sltiu`/`slt`/`sltu` with one either side of it, and the
    mask of an `andi`.
    A straight scan that ignores where branches go: a value it gets wrong only costs a trial."""
    def word(a):
        for start, data in images:
            if start <= a < start + len(data) - 3:
                return struct.unpack_from("<I", data, a - start)[0]
        return None

    const = {0: 0}  # register -> the constant it holds
    loaded = {}  # register -> (address, size) of the global it was loaded from
    out = {}

    def add(g, values):
        size = g[1]
        out.setdefault(g, set()).update(v & ((1 << (8 * size)) - 1) for v in values)

    for a in range(lo, hi, 4):
        ins = word(a)
        if ins is None:
            break
        op, rs, rt, rd = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31, (ins >> 11) & 31
        imm, simm = ins & 0xFFFF, sx16(ins & 0xFFFF)
        dest, c, g = None, None, None
        if op == 0:
            fn = ins & 63
            if fn == 0x09:  # jalr
                for i in [1, 2, 3] + list(range(4, 16)) + [24, 25, 31]:
                    const.pop(i, None)
                    loaded.pop(i, None)
                dest = rd
            elif fn in (0x08, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):
                pass
            else:
                dest = rd
                if fn in (0x21, 0x25) and 0 in (rs, rt):  # move
                    src = rt if rs == 0 else rs
                    c, g = const.get(src), loaded.get(src)
                elif fn in (0x2A, 0x2B):
                    for x, y in ((rs, rt), (rt, rs)):
                        if x in loaded and y in const:
                            add(loaded[x], [const[y] - 1, const[y], const[y] + 1])
        elif op in (4, 5):
            for x, y in ((rs, rt), (rt, rs)):
                if x in loaded and y in const:
                    add(loaded[x], [const[y]])
        elif op == 3:
            for i in [1, 2, 3] + list(range(4, 16)) + [24, 25, 31]:
                const.pop(i, None)
                loaded.pop(i, None)
        elif op in (8, 9):
            dest = rt
            if rs in const:
                c = (const[rs] + simm) & MASK
        elif op in (0x0A, 0x0B):
            dest = rt
            if rs in loaded:
                add(loaded[rs], [simm - 1, simm, simm + 1])
        elif op == 0x0C:
            dest, g = rt, loaded.get(rs)  # masking a loaded byte keeps the value a compare sees
            if g is not None:
                add(g, [imm])  # a bit test: try the global with just those bits set
        elif op == 0x0D:
            dest = rt
            if rs in const:
                c = const[rs] | imm
        elif op == 0x0E:
            dest = rt
        elif op == 0x0F:
            dest, c = rt, imm << 16
        elif op in (0x20, 0x21, 0x23, 0x24, 0x25):
            dest = rt
            if rs in const and rs != 0:
                addr = (const[rs] + simm) & MASK
                if 0x80000000 <= addr < 0x80200000:
                    g = (addr, {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4}[op])
        elif op in (0x22, 0x26, 0x12):
            dest = rt if op != 0x12 or rs in (0, 2) else None
        if dest:
            const.pop(dest, None)
            loaded.pop(dest, None)
            if c is not None:
                const[dest] = c
            if g is not None:
                loaded[dest] = g
    return {g: sorted(v) for g, v in out.items()}


@functools.lru_cache(maxsize=8)
def original(binary):
    """The binary's symbols, those of the binaries under it included, its own functions as
    {name: (address, size)}, and the rodata and text of all of them (see code_images)."""
    syms, index, images = {}, {}, []
    for b in common.binaries()[binary]["under"] + [binary]:
        elf = common.binaries()[b]["elf"]
        syms.update(nm(os.path.join(ROOT, elf)))
        images = code_images(elf) + images
        if b == binary:
            for line in run(["mipsel-linux-gnu-nm", "-S", elf]).splitlines():
                p = line.split()
                if len(p) == 4 and p[2] in "tT":
                    index[p[3]] = (int(p[0], 16), int(p[1], 16))
    return syms, index, images


def extent(index, func):
    """The function's address and size. nm sizes can stop short of a function's switch cases, so
    this runs up to the next function instead."""
    addr, size = index[func]
    return addr, max(size, min((v for v, _ in index.values() if v > addr), default=addr + size) - addr)


def split_asm(src, func):
    """The split asm the file includes for the function."""
    for folder, name in re.findall(r'INCLUDE_ASM\("([^"]+)",\s*(\w+)\)', open(os.path.join(ROOT, src)).read()):
        if name == func:
            return open(os.path.join(ROOT, folder, name + ".s")).read()
    raise copies.Differs("the file has no INCLUDE_ASM for %s" % func)


def asm_size(src, func):
    try:
        return len(split_asm(src, func))
    except (copies.Differs, OSError):
        return 0


def copy_key(args):
    """What has to be the same in two functions for one check to stand for both (see copies.py), or
    None when the function needs its own. The compile only happens with with_c, since most functions'
    asm is already unlike any other's."""
    src, func, binary, with_c = args
    try:
        under = common.binaries()[binary]["under"]
        if built_nonmatching(under + [binary]):
            return None  # the check says what is wrong
        syms, index, images = original(binary)
        oaddr, osize = extent(index, func)
        own = [(v, v + size) for v, _, size in elf_loads(os.path.join(ROOT, common.binaries()[binary]["elf"]))]
        names = copies.Symbols(func, syms, (min(v for v, _ in own), max(v for _, v in own)),
                               [(v, v + len(d)) for v, d in code_images(common.binaries()[binary]["elf"])],
                               {v for v, _ in index.values()})
        data, start = next((d, v) for v, d in images if v <= oaddr and oaddr + osize <= v + len(d))
        words = struct.unpack_from("<%dI" % (osize // 4), data, oaddr - start)
        asm, calls = copies.asm_key(split_asm(src, func), oaddr, words, names)
        # How these callees return and which registers they keep comes from their own code.
        starts = sorted(set(syms.values()))
        if at_callees(images, oaddr, oaddr + osize, starts) or set(calls) & set(handwritten(src)) \
                or any(w >> 26 == 0 and w & 63 == 8 and w >> 21 & 31 == 1 for w in words):
            return None
        key = [tuple(under), asm]
        if not with_c:
            return tuple(key)
        # What the trials start from.
        key.append([(names.name(next(k for k, v in syms.items() if v == a)), d)
                    for a, d in constant_tables(binary, under + [binary], images, oaddr, osize, syms)])
        key.append(call_sites(func, binary))
        with tempfile.TemporaryDirectory() as tmp:
            obj, ipath = compile_c(src, binary, tmp)
            listing = run(["mipsel-linux-gnu-objdump", "-drz", "-j", ".text", obj])
            offsets = {}
            for line in run(["mipsel-linux-gnu-nm", obj]).splitlines():
                p = line.split()
                if len(p) == 3 and p[1] in "tT" and "." not in p[2] and not p[2].startswith("__gnu_compiled"):
                    offsets[p[2]] = int(p[0], 16)
            key.append(copies.object_key(listing, func, offsets, names))
            key.append(copies.c_key(open(ipath).read(), func, calls, names))
        return hashlib.sha256(repr(key).encode()).hexdigest()
    except (copies.Differs, RuntimeError, KeyError, StopIteration, OSError):
        return None


def same_as(jobs, imap):
    """{a job's number: the number of the earlier job it is a copy of}. A function with options is
    never a copy: they were checked for that function alone."""
    numbers = [i for i, (_, opts, _) in enumerate(jobs) if not opts]
    for with_c in (False, True):
        groups = {}
        for i, key in zip(numbers, imap(copy_key, [jobs[i][2][:3] + (with_c,) for i in numbers])):
            if key is not None:
                groups.setdefault(key, []).append(i)
        numbers = sorted(i for group in groups.values() if len(group) > 1 for i in group)
    return {i: group[0] for group in groups.values() for i in group[1:]}


def differences(co, wo, cd, wd, is_void, acknowledged=None):
    """What a caller or a callee could tell apart between one trial's run of the original (co, with
    the memory it wrote, wo) and of the C (cd, wd), and whether $v0 was left out of that because it
    is the register `acknowledged` (`undefined-return=`), never set."""
    diffs, returned = [], False
    finished = "call limit" not in co.events
    # An argument register the original never set isn't an argument, whatever the C left in it.
    calls_d = [(nd, tuple(LEFTOVER if x == LEFTOVER else y for x, y in zip(ao, ad)))
               if no == nd and len(ao) == len(ad) else (nd, ad)
               for (no, ao), (nd, ad) in zip(co.calls, cd.calls)] + cd.calls[len(co.calls):]
    if co.calls != calls_d:
        i = next((k for k in range(min(len(co.calls), len(calls_d))) if co.calls[k] != calls_d[k]),
                 min(len(co.calls), len(calls_d)))
        diffs.append("call #%d: orig %s, C %s" % (i, co.calls[i] if i < len(co.calls) else None,
                                                   calls_d[i] if i < len(calls_d) else None))
        for (n, arg), reg in sorted(co.unset_args.items()):
            if n == i and reg != co.undefined_arg:
                diffs.append("argument %d of call #%d: the original passes the caller's $%s, which it never set "
                             "in this trial%s" % (arg, i, reg, "" if co.undefined_arg is None else
                                                  " (equiv.txt acknowledges $%s)" % co.undefined_arg))
    elif co.at_call != cd.at_call:
        i = next(k for k in range(len(co.calls)) if co.at_call[k] != cd.at_call[k])
        diffs.append("call #%d (%s): %s differ by the time of the call" % (
            i, co.calls[i][0], " and ".join(
                what for what, k in (("the stores made", 0), ("the GTE registers", 1))
                if co.at_call[i][k] != cd.at_call[i][k])))
    for a in co.spilled():
        if not any(a + i in wd for i in range(4)):
            wo = {k: v for k, v in wo.items() if not a <= k < a + 4}
    if wo != wd:
        ks = sorted(k for k in set(wo) | set(wd) if wo.get(k) != wd.get(k))
        diffs.append("%d memory bytes differ, first at %08X: orig %s, C %s" % (
            len(ks), ks[0], wo.get(ks[0]), wd.get(ks[0])))
    leftover_reg = co.entry.get(co.r[2]) if not is_void and finished else None
    if leftover_reg is not None and leftover_reg == acknowledged:
        returned = True  # the caller's leftover, as the equiv.txt line acknowledges: not compared
    elif leftover_reg is not None:
        diffs.append("v0: the original returns the caller's $%s, which it never set in this trial%s" % (
            leftover_reg, "" if acknowledged is None else " (equiv.txt acknowledges $%s)" % acknowledged))
    elif not is_void and finished and co.r[2] != cd.r[2]:
        diffs.append("v0: orig %08X, C %08X" % (co.r[2], cd.r[2]))
    if co.gte_seen() != cd.gte_seen():
        diffs.append("the GTE registers end up different")
    if co.events != cd.events:
        diffs.append("events: orig %s, C %s" % (co.events, cd.events))
    return diffs, returned


def check(src, func, binary, trials, verbose, seed=0, opts=None):
    """Returns (agree, total, message, weak): weak lists why agreeing trials are thin evidence.
    opts: the function's options from equiv.txt (see parse_baseline_key)."""
    opts = opts or {}
    gte_ignore = opts.get("gte-ignore", frozenset())
    binaries = common.binaries()
    loaded = binaries[binary]["under"] + [binary]
    stale = built_nonmatching(loaded)
    if stale:
        return 0, 0, ("%s was built with NON_MATCHING=1, so the build holds the C and not the original; "
                      "run `make verify-%s` first" % (stale[0], common.short(binary))), []
    syms, index, images = original(binary)
    if func not in index:
        return 0, 0, "%s is not in %s's ELF" % (func, binary), []
    oaddr, osize = extent(index, func)

    callers = inline_callers(src, func, oaddr, images, index, sorted(set(syms.values())))
    if callers:
        return PART, PART, "returns through $at, so it is checked as part of %s" % ", ".join(callers), []

    for reg in sorted(gte_ignore):
        problem = gte_ignore_problem(images, oaddr, osize, reg)
        if problem:
            return 0, 0, "gte-ignore=%d refused: %s" % (reg, problem), []

    with tempfile.TemporaryDirectory() as tmp:
        obj, ipath = compile_c(src, binary, tmp)
        undef = [l.split()[-1] for l in run(["mipsel-linux-gnu-nm", "-u", obj]).splitlines()]
        # maspsx marks each INCLUDE_ASM with an unused reference of its own.
        undef = [u for u in undef if not u.startswith("__maspsx_include_asm_hack_")]
        missing = [u for u in undef if u not in syms]
        if missing:
            return 0, 0, "unresolved: " + " ".join(missing[:8]), []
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
        ipath_text = open(ipath).read()
        dimg = [(v, d + bytes(ms - len(d))) for v, d, ms in elf_loads(elf)]
    if func not in dsyms:
        return 0, 0, "%s is not defined with -DNON_MATCHING" % func, []
    dlo = min(v for v, _ in dimg)
    dhi = max(v + len(d) for v, d in dimg)
    # Sizes and other absolute symbols aren't code: a random pointer that equals one has no name.
    names = {v: k for k, v in syms.items() if v >= 0x80000000}
    # The file's other functions stand for the originals of the same name: calls to them are
    # compared as calls, not run (the original calls its own copy). gcc's marker labels at the
    # start of the text (`__gnu_compiled_c`, `gcc2_compiled.`) aren't functions, and no other
    # label at the function's own address may stop it before its first instruction.
    dglobal = {l.split()[2]: int(l.split()[0], 16) for l in dglobal_lines
               if l.split()[1] in "Tt" and "." not in l.split()[2] and not l.split()[2].startswith("__gnu_compiled")}
    dglobal = {k: v for k, v in dglobal.items() if k == func or v != dsyms.get(func)}
    alias = {int(l.split()[0], 16): syms[l.split()[2]] for l in dglobal_lines if l.split()[2] in syms}
    stops = {v for k, v in dglobal.items() if k != func}
    for k, v in dglobal.items():
        if k != func:
            names[v] = k
    inline = at_callees(images, oaddr, oaddr + osize, sorted(set(syms.values())))
    kept = {syms[name]: kept_registers(images, sorted(set(syms.values())), syms[name])
            for name in handwritten(src) if name in syms}
    kept.update((syms[name], regs) for name, regs in BIOS_KEEPS.items() if name in syms)
    indexed = table_addresses(images, oaddr, oaddr + osize)
    tables = {a: table for a, table in function_tables(ipath_text, syms).items() if a in indexed}
    only_tables = calls_only_tables(images, oaddr, oaddr + osize, tables)
    for name, a in dglobal.items():
        if any(syms.get(name) == start for start, _ in inline):
            stops.discard(a)
    n_args, is_void = protos.get(func, (4, False))
    n_args = 4 if n_args is None else n_args
    gp = BATTLE_GP if "battle" in loaded else None

    # A branch on a global against one exact value is rarely taken from random memory, so when the
    # original has such branches, half as many trials again start with those globals set to the
    # values compared against. The random trials stay as they are.
    extra = constant_tables(binary, loaded, images, oaddr, osize, syms)
    aligned, aligned_args = pointer_globals(ipath_text, syms, func)
    images = extra + images
    seeded_args = opts.get("args", {})
    sites = call_sites(func, binary)
    acknowledged = opts.get("undefined-return")
    undefined = unset_args = 0
    targets = compared_globals(images, oaddr, oaddr + osize)
    can_run, returns = reachable(images, oaddr, oaddr + osize)
    todo = [(t, False) for t in range(seed, seed + trials)]
    if targets:
        todo += [(t, True) for t in range(seed + trials, seed + trials + trials // 2)]
    paths, bad, hits, skipped, first = set(), 0, {}, 0, []
    fixed, code = {"orig": {}, "draft": {}}, {"orig": {}, "draft": {}}

    def run_one(which, t, seeded, call_limit, again, original=None):
        # Both runs see the compiled C: a read far out of range can land in it.
        mem = Mem(t, dimg + images, aligned=aligned, all_aligned=again,
                  fixed=fixed[which])
        if seeded:
            for (addr, size), values in sorted(targets.items()):
                h = hashlib.blake2b(struct.pack("<II", t, addr), digest_size=4).digest()
                if h[0] % 4:  # a quarter of them keep their random value
                    mem.seed_global(addr, size, values[int.from_bytes(h[1:], "little") % len(values)])
        args = [mem.base_word(0x7FF00000 + 4 * i) for i in range(4)]
        for i in range(n_args, 4):
            args[i] = 0xA0000000 + i
        for i in aligned_args:
            args[i] &= ~3 & MASK
        if sites or seeded_args:
            h = hashlib.blake2b(struct.pack("<II", t, 0xA4C5), digest_size=8).digest()
            if h[0] % 2:  # about half the trials start from a call site
                for i, values in sorted(seeded_args.items()):
                    args[i] = values[h[1 + i] % len(values)] & MASK
                if sites:
                    consts, copies = sites[h[6] % len(sites)]
                    for i, v in consts.items():
                        args[i] = v & MASK
                    for i, j in copies:
                        args[i] = args[j]
        lo, hi = (oaddr, oaddr + osize) if which == "orig" else (dlo, dhi)
        cpu = Cpu(mem, lo, hi, protos, names, t, args, stops if which == "draft" else (), gp, gte_ignore)
        if which == "draft":
            cpu.alias = alias
            cpu.acknowledged_args = original.acknowledge()
        else:
            # Data near the end of RAM has addresses inside the stack's range. alias names it for
            # the C, so it has to be named here too, or the two compare as different.
            cpu.alias = {v: v for v in alias.values()}
            cpu.undefined_arg = opts.get("undefined-arg")
            cpu.inline = inline
            cpu.kept = kept
        cpu.tables = tables
        cpu.only_tables = only_tables
        cpu.code = code[which]
        cpu.call_limit = call_limit
        if again:
            cpu.max_steps = MAX_STEPS // 8
        try:
            cpu.run(oaddr if which == "orig" else dsyms[func])
        except AddressError:
            cpu.events.append("address error")
        except RuntimeError as e:
            cpu.events.append(str(e))
        return cpu, {k: v for k, v in mem.w.items() if not in_stack(k)}, args

    def trials_to_run():
        """The trials, then all of them once more if none ran."""
        nonlocal skipped
        for n, (t, seeded) in enumerate(todo):
            if skipped == n >= MIN_RAN:  # none has run yet, so the rest won't either
                skipped = len(todo)
                break
            yield t, seeded, False
        if skipped == len(todo):
            for t, seeded in todo:
                yield t, seeded, True

    for t, seeded, again in trials_to_run():
        call_limit = ENDLESS_CALLS if again or not returns else None
        co, wo, args = run_one("orig", t, seeded, call_limit, again)
        if again and "step limit" in co.events and co.calls:
            call_limit = len(co.calls)
            co, wo, args = run_one("orig", t, seeded, call_limit, again)
        if "address error" in co.events or "step limit" in co.events:
            if not again:
                skipped += 1  # the original faults on a random pointer or doesn't finish: not a real state
            continue
        skipped -= again
        cd, wd, _ = run_one("draft", t, seeded, call_limit, again, co)
        paths.add(tuple(co.path[:4000]))
        for pc in co.seen:
            if oaddr <= pc < oaddr + osize:
                hits[pc] = hits.get(pc, 0) + 1
        diffs, returned = differences(co, wo, cd, wd, is_void, acknowledged)
        undefined += returned
        unset_args += any(reg == co.undefined_arg for reg in co.unset_args.values())
        if diffs:
            bad += 1
            if len(first) < (5 if verbose else 1):
                first.append("trial %d: args %s: %s" % (t, [hex(x) for x in args], "; ".join(diffs)))
    ran = len(todo) - skipped
    size = max(1, osize // 4) if returns else len(can_run)
    solid = 100 * sum(1 for n in hits.values() if n >= SOLID_TRIALS) // size
    msg = "%d/%d trials agree%s%s%s%s, %d paths, %d%% of the original's instructions ran, %d%% in %d or more trials" % (
        ran - bad, ran, " (%d skipped: the original faulted or hit the step limit)" % skipped if skipped else "",
        " ($v0 not compared in %d: the original returned the caller's $%s, as equiv.txt acknowledges)" % (
            undefined, acknowledged) if undefined else "",
        " (a call argument not compared in %d: the original passed the caller's $%s, as equiv.txt acknowledges)" % (
            unset_args, opts["undefined-arg"]) if unset_args else "",
        " (%d started with %d compared globals set)" % (len(todo) - trials, len(targets)) if len(todo) > trials else "",
        len(paths), 100 * len(hits) // size, solid, SOLID_TRIALS)
    weak = []
    if ran < MIN_RAN:
        weak.append("only %d trials ran (the floor is %d)" % (ran, MIN_RAN))
    if solid < MIN_SOLID:
        weak.append("%d%% of the instructions ran in %d or more trials (the floor is %d%%)" % (
            solid, SOLID_TRIALS, MIN_SOLID))
    if len(paths) == 1 and conditional_branches(images, oaddr, oaddr + osize):
        weak.append("every trial took the same path through a function that branches")
    return ran - bad, ran, "\n    ".join([msg] + first), weak


def part_of(sizes, copy_of, part, parts):
    """The numbers of the jobs in one of the parts, and copy_of with the places they have there. The largest
    check goes first, each to the part that has the least so far, and a copy goes where the check
    that stands for it goes. The same sizes always give the same parts."""
    total, share = [0] * parts, {}
    for i in sorted((i for i in range(len(sizes)) if i not in copy_of), key=lambda i: (-sizes[i], i)):
        share[i] = total.index(min(total))
        total[share[i]] += max(sizes[i], 1)
    mine = [i for i in range(len(sizes)) if share[copy_of.get(i, i)] == part - 1]
    place = {i: at for at, i in enumerate(mine)}
    return mine, {place[i]: place[copy_of[i]] for i in mine if i in copy_of}


def part_argument(text):
    m = re.fullmatch(r"(\d+)/(\d+)", text)
    if not m or not 1 <= int(m[1]) <= int(m[2]):
        raise argparse.ArgumentTypeError("%s isn't K/N with K from 1 to N" % text)
    return int(m[1]), int(m[2])


def parse_baseline_key(line):
    """An equiv.txt key (binary, function, file) and its options (see "Per-function options")."""
    words, opts = [], {}
    for w in line.split():
        name, eq, value = w.partition("=")
        if not eq:
            words.append(w)
        elif name == "gte-ignore":
            regs = value.split(",")
            if not all(r.isdigit() and int(r) <= 31 for r in regs):
                sys.exit("equiv.txt: gte-ignore takes GTE data register numbers 0 to 31: %s" % line)
            opts[name] = frozenset(int(r) for r in regs)
        elif re.fullmatch(r"arg[0-3]", name):
            try:
                lo, dots, hi = value.partition("..")
                values = list(range(int(lo, 0), int(hi, 0) + 1)) if dots else [int(v, 0) for v in value.split(",")]
            except ValueError:
                sys.exit("equiv.txt: %s takes numbers or LO..HI: %s" % (name, line))
            opts.setdefault("args", {})[int(name[3])] = values
        elif name in ("undefined-return", "undefined-arg"):
            if value not in [REG_NAMES[i] for i in LEFTOVER_REGS]:
                sys.exit("equiv.txt: %s takes a register name such as s3: %s" % (name, line))
            opts[name] = value
        else:
            sys.exit("equiv.txt: unknown option %s: %s" % (name, line))
    return " ".join(words), opts


def check_job(args):
    try:
        return check(*args)
    except RuntimeError as e:
        return 0, 0, str(e), []


def main(argv=None):
    ap = argparse.ArgumentParser(
        description="Check that NON_MATCHING C behaves like the asm it stands for.",
        epilog="Constant tables, aligned pointers and call-site arguments are modelled automatically. "
               "A line in config/portability/equiv.txt either accepts weak evidence (no option words) or "
               "sets options, never both: argN=V,... or argN=LO..HI adds argument values to the call-site "
               "trials; gte-ignore=N leaves a GTE data register out of the comparison; undefined-return=REG "
               "skips $v0 in the trials where the original returns the caller's REG unchanged; undefined-arg=REG "
               "skips a call argument where the original passes the caller's REG unchanged. Only a person "
               "adds an option, with a reason that says how it was checked. See "
               "\"Per-function options\" in this file's docstring.")
    ap.add_argument("src", nargs="?", help="default: every NON_MATCHING function under src/")
    ap.add_argument("--func", help="the function to check in SRC")
    ap.add_argument("--bin", help="the binary SRC belongs to (default: the first built one that has it)")
    ap.add_argument("--trials", type=int, default=200)
    ap.add_argument("--seed", type=int, default=0, help="the first trial's seed (trial N uses seed + N)")
    ap.add_argument("-j", type=int, default=os.cpu_count(), help="how many functions to check at once")
    ap.add_argument("-v", action="store_true", help="show up to five differing trials")
    ap.add_argument("--part", type=part_argument, default=(1, 1), metavar="K/N",
                    help="only the Kth of N parts, which together check every function once")
    a = ap.parse_args(argv)
    part, parts = a.part
    if a.src and parts > 1:
        sys.exit("--part is for a run over every function")
    if a.src:
        if not a.func:
            sys.exit("give --func")
        todo = [(a.src, a.func)]
    else:
        todo = nonmatching_functions()
    built = common.built_binaries()
    baseline, options = {}, {}
    for line, reason in common.load_baseline("equiv").items():
        key, opts = parse_baseline_key(line)
        if opts:
            for name, value in opts.items():  # one function's options may sit on several lines
                if isinstance(value, dict):
                    options.setdefault(key, {}).setdefault(name, {}).update(value)
                else:
                    options.setdefault(key, {})[name] = value
        else:
            baseline[key] = reason  # a plain line accepts weak evidence, and nothing else
    failed, thin, seen = 0, 0, set()
    jobs = []
    for src, func in todo:
        binary = a.bin or next((b for b in built if src in common.binaries()[b]["sources"]), None)
        if binary is None:
            print("%s %s: no built binary has this file" % (src, func))
            failed += 1
            continue
        key = "%s %s %s" % (common.group(binary), func, src)
        jobs.append((key, options.get(key, {}), (src, func, binary, a.trials, a.v, a.seed, options.get(key, {}))))
    # The functions don't depend on each other: one process each, printed in their order.
    pool = None
    if a.j > 1 and len(jobs) > 1:
        nonmatching_functions(), callers()  # once here, for every process
        pool = multiprocessing.get_context("fork").Pool(min(a.j, len(jobs)))
    imap = pool.imap if pool else map
    copy_of = same_as(jobs, imap)
    everything = {key for key, _, _ in jobs}
    if parts > 1:
        mine, copy_of = part_of([asm_size(*args[:2]) for _, _, args in jobs], copy_of, part, parts)
        jobs = [jobs[i] for i in mine]
    stands_for = collections.Counter(copy_of.values())
    checks = [args for i, (_, _, args) in enumerate(jobs) if i not in copy_of]
    if pool:
        # The largest first, so that no core is left with a long one at the end.
        started = {args[:3]: pool.apply_async(check_job, (args,))
                   for args in sorted(checks, key=lambda args: asm_size(*args[:2]), reverse=True)}
        checked = (started[args[:3]].get() for args in checks)
    else:
        checked = map(check_job, checks)
    results = []
    for i, (key, opts, (src, func, *_)) in enumerate(jobs):
        results.append(results[copy_of[i]] if i in copy_of else next(checked))
        agree, total, msg, weak = results[i]
        if i in copy_of:
            msg = "the same asm and C as %s in %s, whose check stands for it" % (
                jobs[copy_of[i]][2][1], jobs[copy_of[i]][2][0])
        elif i in stands_for:
            msg += "\n    this check stands for %d functions with the same asm and C" % (stands_for[i] + 1)
        if opts:
            if "gte-ignore" in opts:
                msg += "\n    GTE data registers %s left out, as %s documents" % (
                    ",".join(str(r) for r in sorted(opts["gte-ignore"])),
                    os.path.relpath(common.baseline_path("equiv"), ROOT))
        if total == PART:
            status = "part"
        elif not total:
            status = "ERR"
        elif agree != total:
            status = "DIFF"
        elif weak:
            status = "weak"
            seen.add(key)
            msg += "\n    weak evidence: " + "; ".join(weak)
            if key in baseline:
                msg += "\n    accepted in %s" % os.path.relpath(common.baseline_path("equiv"), ROOT)
        else:
            status = "ok"
        failed += status in ("ERR", "DIFF")
        thin += status == "weak" and key not in baseline
        print("%-4s %s %s: %s" % (status, src, func, msg), flush=True)
    if not a.src and a.trials >= 200:
        # With parts, each speaks for its own functions, and the first for the lines that have none.
        here = {key for key, _, _ in jobs}
        for key in sorted(k for k in baseline if k not in seen and (k in here or part == 1 and k not in everything)):
            print("not weak any more, remove from %s: %s" % (os.path.relpath(common.baseline_path("equiv"), ROOT), key))
    if parts > 1:
        print("equiv: part %d of %d, %d of the %d functions" % (part, parts, len(jobs), len(everything)))
    print("equiv: %d functions in %d checks, %d differ or failed, %d with weak evidence that the baseline "
          "doesn't list" % (len(jobs) if parts > 1 else len(todo), len(jobs) - len(copy_of), failed, thin))
    return 1 if failed or thin else 0


if __name__ == "__main__":
    sys.exit(main())
