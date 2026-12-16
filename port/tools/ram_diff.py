#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/ram_diff.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed to compare the host program with a PS1 emulator instead of two builds of
# the port, and to fail on differences nobody has explained.
"""Compare the host program's psx_ram with a PS1 emulator's main RAM at the same frame of the game
(docs/port-plan.md task C8), to find where the port behaves differently.

    ram_diff.py --port PORT.bin --emu EMU.bin [--explained port/config/ram_diff.txt ...]
                [--binaries field ...] [--program build/port/host/ff8]
                [--linkinfo build/port/host/gen/linkinfo.json] [--limit N] [--all]

PORT.bin is what the host program wrote with --ram-at, EMU.bin what tools/emu/scenario.lua wrote
for the same scenario and frame (port/tools/ram_compare.py makes both). Both hold game data and
stay in build/.

The port keeps native pointers in psx_ram, so the images are compared a word at a time, and two
words match when they are equal or mean the same address:

  - a pointer into psx_ram, against the PS1 address of the same offset;
  - a pointer into the scratchpad, against 0x1F800000 plus the same offset;
  - the address of a function of the program, against the PS1 address of that function;
  - a link to the packet that ends an ordering table, which libgpu and PSY-Z keep in different
    places.

The bytes of the words that still differ are listed as ranges, each named by the data symbol it starts in: one of
main's, or of an overlay --binaries names (overlays share addresses). The files
--explained names list the differences that are expected, one per line:

    SYMBOL                  # why      the symbol, up to the next one
    SYMBOL+0x10-0x20        # why      those bytes of it (the end is not included)
    SYMBOL+0x8-0xC@0x18x8   # why      those bytes of each of 8 entries, 0x18 bytes apart
    0x80010000-0x80050000   # why      an address range

Exits 1 when a difference lies outside every explained range, and prints those. --all prints the
explained ones too, with the reason.
"""
import argparse
import bisect
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ff8link import qualified  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
RAM = 0x200000
PSX = 0x80000000
SCRATCH = 0x400
# The packet ClearOTag and ClearOTagR end an ordering table with. libgpu keeps it in its own data;
# PSY-Z allocates it in psx_ram, the first thing it allocates there (port/runtime/host/main.c).
OT_END_PS1 = 0x05EAAC
OT_END_PSYZ = 0x008000


def program_symbols(program):
    """name -> address for every symbol of the program."""
    out = {}
    text = subprocess.check_output(["nm", program], universal_newlines=True)
    for line in text.splitlines():
        parts = line.split()
        if len(parts) == 3:
            out[parts[2]] = int(parts[0], 16)
    return out


def names_of(program, binaries):
    """The names main and the given overlays use. Overlays share addresses, so only the symbols
    of the ones the scenario loads can name a place in psx_ram."""
    out = {"psx_ram"}
    for binary in ["main"] + binaries:
        obj = os.path.join(os.path.dirname(program), "ns", binary + ".o")
        text = subprocess.check_output(["nm", obj], universal_newlines=True)
        out.update(line.split()[-1] for line in text.splitlines() if line.strip())
    return out


def function_addresses(syms, linkinfo):
    """The program's address of each function -> the PS1 addresses it has (one per binary that
    holds the same function under the same name)."""
    out = {}
    info = json.load(open(linkinfo))
    for binary, funcs in info["funcs"].items():
        for name, addr in funcs.items():
            native = syms.get(qualified(binary, name))
            if native is not None and addr is not None:
                out.setdefault(native, set()).add(addr)
    # A function the split doesn't list (a static one the C defines) keeps its address in its name.
    for binary in info["bins"]:
        for name in info["defined"].get(binary, ()):
            m = re.match(r"^func_([0-9A-F]{8})$", name)
            native = syms.get(qualified(binary, name))
            if m and native is not None:
                out.setdefault(native, set()).add(int(m.group(1), 16))
    return out


class Owners:
    """The data symbols placed in psx_ram, to name an offset and to find a symbol's extent."""

    def __init__(self, syms, base, known):
        rows = sorted((a - base, n) for n, a in syms.items() if base <= a < base + RAM and n in known)
        self.starts = [r[0] for r in rows]
        self.names = [r[1] for r in rows]
        self.by_name = {}
        for off, name in rows:
            self.by_name.setdefault(name, off)

    def name(self, off):
        i = bisect.bisect_right(self.starts, off) - 1
        if i < 0:
            return "0x%08X" % (PSX + off)
        extra = off - self.starts[i]
        return self.names[i] + ("+0x%X" % extra if extra else "")

    def extent(self, name):
        """[start, end) of a symbol: up to the next symbol at a higher address."""
        start = self.by_name[name]
        i = bisect.bisect_right(self.starts, start)
        return start, self.starts[i] if i < len(self.starts) else RAM


def read_explained(path, owners):
    """[(start offset, end offset, reason, line)]"""
    out = []
    for lineno, line in enumerate(open(path), 1):
        what, _, reason = line.partition("#")
        what, reason = what.strip(), reason.strip()
        if not what:
            continue
        where = "%s:%d" % (path, lineno)
        if not reason:
            sys.exit("%s: no reason after #" % where)
        stride, count = 0, 1
        m = re.match(r"^0x([0-9A-Fa-f]+)-0x([0-9A-Fa-f]+)$", what)
        if m:
            start, end = int(m.group(1), 16) - PSX, int(m.group(2), 16) - PSX
        else:
            m = re.match(r"^(\w+)(?:\+0x([0-9A-Fa-f]+)-0x([0-9A-Fa-f]+)(?:@0x([0-9A-Fa-f]+)x(\d+))?)?$", what)
            if not m or m.group(1) not in owners.by_name:
                sys.exit("%s: %s is neither a data symbol of the scenario's binaries nor a range" % (where, what))
            start, end = owners.extent(m.group(1))
            if m.group(2):
                start, end = start + int(m.group(2), 16), start + int(m.group(3), 16)
            if m.group(4):
                stride, count = int(m.group(4), 16), int(m.group(5))
        for i in range(count):
            if not 0 <= start + i * stride < end + i * stride <= RAM:
                sys.exit("%s: %s is not a range inside main RAM" % (where, what))
            out.append((start + i * stride, end + i * stride, reason, where))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--port", required=True)
    ap.add_argument("--emu", required=True)
    ap.add_argument("--explained", nargs="*", metavar="FILE",
                    default=[os.path.join(ROOT, "port", "config", "ram_diff.txt")])
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--linkinfo", default=os.path.join(ROOT, "build", "port", "host", "gen", "linkinfo.json"))
    ap.add_argument("--binaries", nargs="*", default=[], metavar="BINARY",
                    help="the overlays the scenario loads (field, world, battle, ...)")
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()

    syms = program_symbols(args.program)
    base, scratch = syms["psx_ram"], syms["psx_scratchpad"]
    funcs = function_addresses(syms, args.linkinfo)
    owners = Owners(syms, base, names_of(args.program, args.binaries))
    explained = [x for path in args.explained for x in read_explained(path, owners)]

    port, emu = open(args.port, "rb").read(), open(args.emu, "rb").read()
    if len(port) != RAM or len(emu) != RAM:
        sys.exit("both images must be 2 MiB of main RAM")
    pw = struct.unpack("<%dI" % (RAM // 4), port)
    ew = struct.unpack("<%dI" % (RAM // 4), emu)

    def same(p, e):
        if base <= p < base + RAM:
            return (e & 0x1FFFFFFF) == p - base and e >> 28 in (0x8, 0xA, 0x0)
        if scratch <= p < scratch + SCRATCH:
            return e == 0x1F800000 + p - scratch
        if p & 0xFFFFFF == OT_END_PSYZ and e & 0xFFFFFF == OT_END_PS1 and p >> 24 == e >> 24:
            return True
        return e in funcs.get(p, ())

    # The bytes that differ, in the words that don't mean the same, as ranges.
    ranges = []
    for i in range(RAM // 4):
        if pw[i] == ew[i] or same(pw[i], ew[i]):
            continue
        for at in range(i * 4, i * 4 + 4):
            if port[at] == emu[at]:
                continue
            if ranges and ranges[-1][1] == at:
                ranges[-1][1] = at + 1
            else:
                ranges.append([at, at + 1])

    # Cut each range at the explained ones: what is left over is unexplained.
    used, unexplained, expected = set(), [], []
    for start, end in ranges:
        at = start
        while at < end:
            hit = next((x for x in explained if x[0] <= at < x[1]), None)
            if hit:
                stop = min(end, hit[1])
                expected.append((at, stop, hit[2]))
                used.add(hit[3])
            else:
                stop = min([end] + [x[0] for x in explained if at < x[0]])
                unexplained.append((at, stop))
            at = stop

    def show(start, end):
        word = start // 4
        return "0x%08X..0x%08X %6d bytes  %s: port %08x emu %08x" % (
            PSX + start, PSX + end - 1, end - start, owners.name(start), pw[word], ew[word])

    total = sum(e - s for s, e in ranges)
    left = sum(e - s for s, e in unexplained)
    print("%d bytes differ in %d ranges; %d bytes in %d ranges are not explained" % (
        total, len(ranges), left, len(unexplained)))
    if args.all:
        for start, end, reason in expected:
            print("  expected   " + show(start, end) + "  # " + reason)
    for start, end in unexplained[:args.limit]:
        print("  unexplained " + show(start, end))
    if len(unexplained) > args.limit:
        print("  ... and %d more ranges (--limit)" % (len(unexplained) - args.limit))
    for start, end, reason, where in explained:
        if where not in used:
            print("  %s explains nothing that differs" % where)
    return 1 if unexplained else 0


if __name__ == "__main__":
    sys.exit(main())
