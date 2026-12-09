#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check what the host program loaded into psx_ram against the disc's binaries
(docs/port-plan.md task C4).

    check_load.py [--no-main] LINKINFO PSXREL RAM_DUMP [OVERLAY...]

RAM_DUMP is psx_ram as `build/port/host/ff8 --no-game --ram-dump FILE` wrote it, with the
overlays named after it loaded (--overlay). Needs the disc's binaries in original/ (make extract).
--overlay loads through the game's own loader, which keeps its state and its LZS staging buffer
in main's data: --no-main leaves main out when overlays were loaded.

main's chunks and each overlay's file must be in psx_ram at their PS1 offsets, byte for byte,
except the words psxrel.bin relocates. Those must hold what the relocation makes of them: a
psx_ram or scratchpad address for a data pointer, and a function of the program for a code
pointer (the program's own address of it can't be checked here, only that it isn't a PS1 one).
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402

PSX_RAM = 0x02000000          # port/Makefile's host link
PSX_SCRATCHPAD = PSX_RAM - 0x1000


def sections(rel):
    if rel[:4] != b"FF8R":
        sys.exit("check_load.py: not a psxrel.bin")
    count = struct.unpack_from("<I", rel, 12)[0]
    out = {}
    for i in range(count):
        sid, at, size = struct.unpack_from("<III", rel, 16 + 12 * i)
        out[sid] = rel[at:at + size]
    return out


def relocations(body, at):
    """{psx_ram offset: kind} from a section's list, which starts at byte `at`."""
    out = {}
    while True:
        w = struct.unpack_from("<I", body, at)[0]
        if w == 0xFFFFFFFF:
            return out
        kind = w >> 29
        out[w & 0x1FFFFF] = kind
        at += 4 * (1 + (kind >= 2) + (kind == 3))


def expected(word, kind):
    if kind == 0:
        return PSX_RAM + (word & 0x1FFFFF)
    if kind == 1:
        return PSX_SCRATCHPAD + (word & 0x3FF)
    return None


def compare(name, ram, lo, data, relocs, errors):
    """Compare data, which belongs at psx_ram offset lo, with the dump."""
    relocated = 0
    for i in range(0, len(data) - 3, 4):
        off = lo + i
        want = struct.unpack_from("<I", data, i)[0]
        got = struct.unpack_from("<I", ram, off)[0]
        if off in relocs:
            relocated += 1
            exp = expected(want, relocs[off])
            if exp is None:
                if ff8bins.RAM_LO <= got < ff8bins.RAM_HI or got == 0:
                    errors.append("%s: code pointer at 0x%06X was not relocated (0x%08X)" % (name, off, got))
            elif got != exp:
                errors.append("%s: 0x%06X is 0x%08X, should be 0x%08X (from 0x%08X)" % (name, off, got, exp, want))
        elif got != want:
            errors.append("%s: 0x%06X is 0x%08X, the disc has 0x%08X" % (name, off, got, want))
    tail = len(data) & ~3
    if ram[lo + tail:lo + len(data)] != data[tail:]:
        errors.append("%s: its last bytes differ" % name)
    return relocated


def main():
    args = sys.argv[1:]
    no_main = "--no-main" in args
    args = [a for a in args if a != "--no-main"]
    if len(args) < 3:
        sys.exit(__doc__)
    info = json.load(open(args[0]))
    secs = sections(open(args[1], "rb").read())
    ram = open(args[2], "rb").read()
    bins = ff8bins.binaries()
    errors = []

    body = secs[0]
    size, _, nchunks = struct.unpack_from("<III", body, 0)
    chunks = [struct.unpack_from("<III", body, 12 + 12 * c) for c in range(nchunks)]
    relocs = relocations(body, 12 + 12 * nchunks)
    exe = bins["main"].bytes
    if len(exe) != size:
        sys.exit("check_load.py: original/'s main is %d bytes, psxrel.bin was made for %d" % (len(exe), size))
    if not no_main:
        count = sum(compare("main", ram, off, exe[at:at + n], relocs, errors) for off, n, at in chunks)
        print("main: %d chunks, %d relocated words" % (nchunks, count))

    for name in args[3:]:
        bi = bins.get(name)
        if bi is None or name not in info["ids"]:
            sys.exit("check_load.py: no overlay %s in the link" % name)
        relocs = relocations(secs[info["ids"][name]], 0)
        count = compare(name, ram, bi.vram & 0x1FFFFF, bi.bytes[bi.start:], relocs, errors)
        print("%s: %d bytes, %d relocated words" % (name, len(bi.bytes), count))

    for e in errors[:50]:
        print(e)
    if errors:
        sys.exit("check_load.py: %d differences" % len(errors))
    print("check_load: psx_ram holds the disc's binaries, relocated%s" % (" (main not checked)" if no_main else ""))


if __name__ == "__main__":
    main()
