#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Fail if a .3dsx holds a relocation the 3DS's loader refuses.

    check_3dsx.py build/port/3ds/ff8.3dsx

A .3dsx's absolute relocation stores an offset into the program, in the low 28 bits of the word,
and the loader refuses the whole program when the top 4 bits aren't 0 (Azahar's
src/core/loader/3dsx.cpp, as the Homebrew Launcher's loader). 3dsxtool writes such a word, without
a warning, when the linker resolved a symbol plus a large negative addend: gcc folds
`(uintptr_t)array + (addr - 0x1F800000)` into one relocation of `array - 0x1F800000`, which points
below the program. Each one is listed with its address, for addr2line on the ELF.
"""
import struct
import sys


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.split("\n\n")[1])
    path = sys.argv[1]
    data = open(path, "rb").read()
    magic, header_size, reloc_header_size, _, _, code, rodata, data_size, bss = struct.unpack_from("<4sHHIIIIII", data)
    if magic != b"3DSX":
        sys.exit("%s: not a .3dsx" % path)
    at = header_size
    counts = []
    for _ in range(3):
        counts.append(struct.unpack_from("<II", data, at))
        at += reloc_header_size
    segments = []
    for size in (code, rodata, data_size - bss):
        segments.append(data[at:at + size])
        at += size
    page = lambda n: (n + 0xFFF) & ~0xFFF
    bases = [0x100000, 0x100000 + page(code), 0x100000 + page(code) + page(rodata)]
    bad = []
    for s, segment in enumerate(segments):
        for table in range(2):
            pos = 0
            for _ in range(counts[s][table]):
                skip, patch = struct.unpack_from("<HH", data, at)
                at += 4
                pos += skip
                for _ in range(patch):
                    if table == 0 and pos * 4 + 4 <= len(segment):
                        word = struct.unpack_from("<I", segment, pos * 4)[0]
                        if word >> 28:
                            bad.append((bases[s] + pos * 4, word))
                    pos += 1
    for addr, word in bad:
        print("%s: the relocation at 0x%08X holds 0x%08X, which the loader refuses" % (path, addr, word),
              file=sys.stderr)
    if bad:
        sys.exit(1)


if __name__ == "__main__":
    main()
