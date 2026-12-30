#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/gen_relocs.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed for FF8's binaries and the memory model of docs/port-design.md.
"""The program's relocation tables, from the user's disc: psxrel.bin (docs/port-design.md
section 5).

    gen_relocs.py LINKINFO OUT [REPORT]

Needs the disc's binaries (make extract) and the decompilation's split of them (make split).
The program (port/tools/gen_link.py) is built without the disc and holds none of its bytes. This
is the half of the link that reads them: it finds every word in the binaries' data that is a
pointer, and what each must become. A data pointer becomes a psx_ram address, a scratchpad
pointer a psx_scratchpad one, and a function pointer the native function, by its position in
the program's native index (linkinfo.json).

Where a pointer can be: splat's typed `.word`s with a symbol operand, then a second pass over
every other aligned word of the binary's data whose value is a function start, or an aligned address
in the binary's own data, or in what a battle effect keeps after its file. That pass catches the pointers in data splat didn't type (`bin` subsegments,
words typed as halfwords), and lists each one, because those are where a wrong guess would come from:
two texture coordinates or four pixels can look like an address. So it leaves out an address in main's
data, which no overlay's untyped data has, and a battle stage, whose untyped data is only its model,
camera and texture.

The other discs have the same overlays elsewhere, and a field overlay with longer tables. Two more
sections tell the runtime how to find both from the disc in the drive (port/runtime/load.c), so disc 1's
binaries are enough to make a psxrel.bin for all four.

psxrel.bin, little-endian: "FF8R", version, the link id, section count; per section {id,
offset, size}. Section 0 is main, 0xFFFF0001 and 0xFFFF0002 are below, and any other id is an overlay's
id in linkinfo.json.
  main:     the executable's size, FNV-1a of the chunks' bytes, chunk count, chunks
            {psx_ram offset, size, file offset}, relocations
  overlay:  relocations
  0xFFFF0001, the entries of the game's tables that say where the overlays are on the disc: {overlay
            id, id of the overlay that has the table or 0 for the disc's table of contents, the entry's
            place in that or in psx_ram}, then 0xFFFFFFFF
  0xFFFF0002, the field overlay's tables: psx_ram offsets of the fields' files, the index of the field
            numbers, the movies, what follows them and the overlay's end, and of the instruction pairs that
            make the second to fourth address (the lui, then the one with the low half)
Relocations, by address: (psx_ram offset | kind << 29), kind 0 a PS1 data address to psx_ram,
1 a scratchpad address, 2 code (then its native index position), 3 code + addend (then the
position, then the addend); 0xFFFFFFFF ends the list.

It holds positions only, none of the game's bytes, but it is derived from them, so it is made on
the user's machine and never committed or published.
"""
import collections
import hashlib
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402
import ff8link  # noqa: E402
from ff8bins import RAM_LO, RAM_HI, SPAD_LO, SPAD_HI  # noqa: E402
from ff8link import TRAMP  # noqa: E402

FORMAT_VERSION = 2
SECTION_PLACES, SECTION_FIELD_TABLES = 0xFFFF0001, 0xFFFF0002
TOC = "rom/SLUS-00892/data/img_toc.bin"  # where make extract leaves the disc's table of contents
TOC_SIZE = 1064
# The field overlay's streaming table (three files for each field), the entry in it of each field
# number, the movies, and what follows (include/field/fe_object1.h, config/symbols.field.txt).
FIELD_TABLES = [0x800C0900, 0x800C2568, 0x800C2D14, 0x800C2E14]
ZERO_RUN = 0x1000  # zero runs this long are left out of main's chunks: psx_ram starts zeroed
MODE_SLOT = 0x80098000
DATA_USE = re.compile(r"%lo\(D_([0-9A-F]{8})")
WORD_LINE = re.compile(r"/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+\.word\s+(\S+)")


def data_words(bi, bins):
    """vram -> (value, operand) for every `.word` splat wrote in the binary's split."""
    root = os.path.join(ff8bins.ROOT, bi.asm_path)
    others = [os.path.join(ff8bins.ROOT, b.asm_path) for b in bins.values() if b is not bi]
    out = {}
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if os.path.join(dirpath, d) not in others]
        for fn in sorted(filenames):
            if fn.endswith(".s"):
                for m in WORD_LINE.finditer(open(os.path.join(dirpath, fn), errors="replace").read()):
                    raw = bytes.fromhex(m.group(3))
                    out[int(m.group(2), 16)] = (int.from_bytes(raw, "little"), m.group(4))
    return out


# Words in the data of battle effects that look like an address of their own and are something else, found by the
# words around them: colours that three effects share, faces, vertices and streams of bits.
NOT_POINTERS = {
    "effect_005": {0x801B8BBC},
    "effect_007": {0x801C9B68},
    "effect_021": {0x801A63E4},
    "effect_035": {0x801B9218},
    "effect_047": {0x801DFB90, 0x801E09CC, 0x801E29C8, 0x801E3804, 0x801E580C, 0x801E6648, 0x801E74E8},
    "effect_118": {0x801A540C},
    "effect_200": {0x801ABEE4},
    "effect_203": {0x801AC9F8, 0x801ACDA0},
    "effect_206": {0x801BBB54},  # the start of Eden's animation: as a pointer it breaks the pose
    "effect_263": {0x801B0AA8},
}


def past_file(bi):
    """[lo, hi) of what a battle effect keeps in RAM after its file, which its split doesn't name: up to the last
    address its code uses there."""
    lo = hi = bi.vram_of(bi.end)
    for dirpath, _, filenames in os.walk(os.path.join(ff8bins.ROOT, bi.asm_path)):
        for fn in filenames:
            if fn.endswith(".s"):
                text = open(os.path.join(dirpath, fn), errors="replace").read()
                hi = max([hi] + [v + 4 for v in (int(m, 16) for m in DATA_USE.findall(text)) if lo <= v < RAM_HI])
    return lo, hi


def in_run(bi, vram, lo, hi, area):
    """Whether this word and the ones beside it, three or more in a row, all point into the area."""
    def points(at):
        off = bi.off_of(at)
        value = int.from_bytes(bi.bytes[off:off + 4], "little")
        return value % 4 == 0 and area[0] <= value < area[1]

    if not points(vram):
        return False
    first = last = vram
    while first - 4 >= lo and points(first - 4):
        first -= 4
    while last + 8 <= hi and points(last + 4):
        last += 4
    return last - first >= 8


def relocs_of(b, bins, res, report, func_names):
    """vram -> target for binary b: "psx_ram + 0x..", "psx_scratchpad + 0x..", or a native symbol
    (with " + addend")."""
    bi = bins[b]
    funcs, starts = res.funcs, res.starts
    regions = [(bi.vram_of(lo), bi.vram_of(hi)) for lo, hi in bi.data_spans()]
    in_region = lambda v: any(lo <= v < hi for lo, hi in regions)
    own_lo, own_hi = bi.ram_range()
    relocs = {}

    def code_target(value):
        target = res.owner_of_addr(b, value)
        if target == TRAMP:
            return "xt_%08X" % value
        if target is not None and target not in res.chain(b) and value == bins[target].vram:
            return None  # where the game loads that overlay, not a call to its first function
        if target is not None:
            return res.qualified(target, starts[target][value])
        return None

    words = data_words(bi, bins)
    for vram, (value, operand) in sorted(words.items()):
        if not in_region(vram) or vram % 4 or operand.startswith(".L"):
            continue
        name = None if operand.startswith("0x") or not re.match(r"[A-Za-z_]", operand) else \
            re.match(r"\w+", operand).group(0)
        if name is not None and name in func_names:
            target = res.owner_of_name(b, name)
            if target == TRAMP:
                relocs[vram] = "xt_" + name
            elif target is None:
                report.append("unresolved function pointer: %s 0x%08X -> %s (kept raw)" % (b, vram, name))
            else:
                start = funcs[target].get(name)
                addend = value - start if start is not None else 0
                relocs[vram] = res.qualified(target, name) + (" + %d" % addend if addend else "")
            continue
        if RAM_LO <= value < RAM_HI:
            if b != "main" and own_lo <= value < own_hi and not bi.in_text(value):
                relocs[vram] = "psx_ram + 0x%X" % (value & 0x1FFFFF)
                continue
            if name is None or ff8bins.ADDR_NAME.match(name) and name.startswith("func_"):
                t = code_target(value)
                if t is not None:
                    relocs[vram] = t
                    continue
                if bi.in_text(value) or bins["main"].in_text(value):
                    report.append("mid-code: %s data word at 0x%08X = 0x%08X (kept raw)" % (b, vram, value))
                    continue
            relocs[vram] = "psx_ram + 0x%X" % (value & 0x1FFFFF)
        elif SPAD_LO <= value < SPAD_HI:
            relocs[vram] = "psx_scratchpad + 0x%X" % (value & 0x3FF)

    def data_ranges(x):
        """A binary's data and .bss while it is loaded. main's file runs on past its data into
        the mode slot, which holds an overlay at run time, so main's ranges stop there."""
        xb = bins[x]
        out = [(xb.vram_of(lo), xb.vram_of(hi)) for lo, hi in xb.data_spans()]
        if xb.bss_size:
            out.append(xb.bss_range())
        return [(lo, min(hi, MODE_SLOT)) for lo, hi in out if lo < MODE_SLOT] if x == "main" else out

    if b.startswith("stage_"):
        return relocs
    known_data = data_ranges(b)
    after = past_file(bi) if b.startswith("effect_") else (0, 0)
    # Effects 173 and 186 reach a part of it only through a table, so no line of their code names those addresses.
    further = (after[0], after[0] + 0x4000) if b.startswith("effect_") else (0, 0)
    # A menu screen's tables also point at menumain's functions. A battle effect's data has too many
    # words that only look like the battle's.
    callable_in = [b, "main"] + (["menumain"] if "menumain" in bi.under else [])
    for lo, hi in regions:
        for vram in range(lo + (-lo % 4), hi - 3, 4):
            if vram in relocs or vram in words or vram in NOT_POINTERS.get(b, ()):
                continue
            off = bi.off_of(vram)
            value = int.from_bytes(bi.bytes[off:off + 4], "little")
            if not RAM_LO <= value < RAM_HI:
                continue
            if any(value in starts.get(x, {}) for x in callable_in):
                t = code_target(value)
                if t is not None:
                    relocs[vram] = t
                    report.append("untyped pointer: %s 0x%08X -> function %s" % (b, vram, t))
            # Pixels are often round numbers, and pointers into this small area hardly ever.
            elif value % 4 == 0 and (any(rl <= value < rh for rl, rh in known_data) or
                                     after[0] <= value < after[1] and value % 0x8000 or
                                     in_run(bi, vram, lo, hi, further)):
                relocs[vram] = "psx_ram + 0x%X" % (value & 0x1FFFFF)
                report.append("untyped pointer: %s 0x%08X -> data 0x%08X" % (b, vram, value))
    # An asm subsegment can hold tables among its data, as the card game's does. In code, a word that is a
    # function's address would be a load from near address 0, which no function here has.
    for lo, hi, kind, _ in bi.spans:
        if kind != "text" or bi.types[lo] != "asm":
            continue
        for vram in range(bi.vram_of(lo + (-lo % 4)), bi.vram_of(hi) - 3, 4):
            off = bi.off_of(vram)
            value = int.from_bytes(bi.bytes[off:off + 4], "little")
            t = code_target(value) if value in starts.get(b, {}) and vram not in relocs else None
            if t is not None:
                relocs[vram] = t
                report.append("untyped pointer: %s 0x%08X -> function %s" % (b, vram, t))
    return relocs


def encode(relocs, index):
    out = []
    for v in sorted(relocs):
        target, off = relocs[v], v & 0x1FFFFF
        if target.startswith("psx_ram + "):
            out.append(off)
        elif target.startswith("psx_scratchpad + "):
            out.append(off | 1 << 29)
        else:
            m = ff8link.ADDEND.match(target)
            name, addend = (m.group(1), int(m.group(2))) if m else (target, 0)
            if name not in index:
                sys.exit("gen_relocs.py: %s (a data word at 0x%08X) isn't in the program's native index. If it is "
                         "a trampoline, add its address to port/config/trampolines.txt; then rebuild the program"
                         % (target, v))
            out += [off | 3 << 29, index[name], addend & 0xFFFFFFFF] if addend else [off | 2 << 29, index[name]]
    out.append(0xFFFFFFFF)
    return struct.pack("<%dI" % len(out), *out)


def fnv(data, h=0x811C9DC5):
    for byte in data:
        h = ((h ^ byte) * 0x01000193) & 0xFFFFFFFF
    return h


def main_chunks(bi, relocs):
    """main's byte ranges to copy (psx_ram offset, size, file offset), with zero runs of ZERO_RUN
    or more that hold no relocation left out."""
    data = bi.bytes
    table = []

    def chunk(lo, hi):
        table.append((bi.vram_of(lo) & 0x1FFFFF, hi - lo, lo))

    for lo, hi in sorted(bi.data_spans()):
        start = zeros = None
        for off in range(lo, hi, 4):
            if data[off:off + 4] == b"\0\0\0\0" and bi.vram_of(off) not in relocs:
                if zeros is None:
                    zeros = off
                continue
            if start is None:
                start = off
            elif zeros is not None and off - zeros >= ZERO_RUN:
                chunk(start, zeros)
                start = off
            zeros = None
        if start is not None:
            chunk(start, zeros if zeros is not None else hi)
    return table


def places(bins, ids):
    """Section SECTION_PLACES. A table has an absolute sector and a size for each file."""
    path = os.path.join(ff8bins.ROOT, TOC)
    if not os.path.exists(path):
        sys.exit("gen_relocs.py: no %s: make extract" % TOC)
    toc = open(path, "rb").read()[:TOC_SIZE]
    img = 826  # FF8DISC1.IMG's first sector, which the game has as a constant too (IMG_TOC_SECTOR in src/main.c)
    tables = [(0, 0, toc)] + [(ids[b], bins[b].vram & 0x1FFFFF, bins[b].bytes) for b in ("battle", "field")]
    out = []
    for b in sorted(ids, key=ids.get):
        sector, size, _ = ff8bins.disc_file(bins[b])
        for owner, base, data in tables:
            # The tables give an LZS-packed file up to 15 bytes less than it has.
            at = [i for i in range(0, len(data) - 7, 4) if int.from_bytes(data[i:i + 4], "little") == img + sector
                  and 0 <= size - int.from_bytes(data[i + 4:i + 8], "little") < 16]
            if at:
                out += [ids[b], owner, base + at[0]]
                break
        else:
            sys.exit("gen_relocs.py: no table of the game's says where %s is on the disc" % b)
    return struct.pack("<%dI" % (len(out) + 1), *out, 0xFFFFFFFF)


def field_tables(bi):
    """Section SECTION_FIELD_TABLES."""
    words = struct.unpack("<%dI" % (len(bi.bytes) // 4), bi.bytes[:len(bi.bytes) // 4 * 4])

    def pair(address):
        """A lui of the address's high half, and soon after it an instruction with the low half that uses
        its register or a sum with it."""
        for i, w in enumerate(words):
            if w >> 21 == 0x0F << 5 and w & 0xFFFF == (address + 0x8000) >> 16:
                for j in range(i + 1, min(i + 6, len(words))):
                    if words[j] & 0xFFFF == address & 0xFFFF and words[j] >> 26 in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25):
                        return [bi.vram_of(4 * i) & 0x1FFFFF, bi.vram_of(4 * j) & 0x1FFFFF]
        sys.exit("gen_relocs.py: no code in the field overlay uses 0x%08X" % address)

    return struct.pack("<11I", *[a & 0x1FFFFF for a in FIELD_TABLES + [bi.vram_of(bi.end)]],
                       *[offset for a in FIELD_TABLES[1:] for offset in pair(a)])


def build(linkinfo_path, out_path, report_path=None):
    text = open(linkinfo_path).read()
    info = json.loads(text)
    all_bins = ff8bins.binaries()
    if sorted(info["bins"]) != sorted(b for b in info["bins"] if b in all_bins):
        sys.exit("gen_relocs.py: the program was linked from binaries this tree doesn't have")
    bins = {b: all_bins[b] for b in info["bins"]}
    funcs = {b: dict(fs) for b, fs in info["funcs"].items()}
    defined = {b: set(v) for b, v in info["defined"].items()}
    res = ff8link.Resolver(bins, funcs, defined)
    index = {n: i for i, n in enumerate(info["index"])}
    report = []

    func_names = set().union(*funcs.values())
    sections = []
    counts = collections.Counter()
    for b in sorted(bins, key=lambda x: (x != "main", x)):
        bi = bins[b]
        relocs = relocs_of(b, bins, res, report, func_names)
        counts["words"] += len(relocs)
        if b == "main":
            chunks = main_chunks(bi, relocs)
            h = 0x811C9DC5
            for _, n, at in chunks:
                h = fnv(bi.bytes[at:at + n], h)
            body = struct.pack("<III", len(bi.bytes), h, len(chunks))
            body += b"".join(struct.pack("<III", *c) for c in chunks)
            sections.append((0, body + encode(relocs, index)))
            past = [v for v in range(MODE_SLOT, bi.vram_of(bi.end), 4)
                    if bi.bytes[bi.off_of(v):bi.off_of(v) + 4] != b"\0\0\0\0"]
            report.append("main past the mode slot: %d nonzero words from 0x%08X to 0x%08X, %d of them relocated"
                          % (len(past), past[0] if past else 0, past[-1] if past else 0,
                             sum(1 for v in past if v in relocs)))
        else:
            sections.append((info["ids"][b], encode(relocs, index)))
    sections += [(SECTION_PLACES, places(bins, info["ids"])), (SECTION_FIELD_TABLES, field_tables(bins["field"]))]
    report += res.report
    head = b"FF8R" + struct.pack("<III", FORMAT_VERSION,
                                 int.from_bytes(hashlib.sha256(text.encode()).digest()[:4], "little"),
                                 len(sections))
    at = len(head) + 12 * len(sections)
    table, blob = b"", b""
    for sid, body in sections:
        table += struct.pack("<III", sid, at + len(blob), len(body))
        blob += body
        blob += bytes(-len(blob) % 4)
    with open(out_path, "wb") as f:
        f.write(head + table + blob)
    if report_path:
        with open(report_path, "w") as f:
            f.write("".join(r + "\n" for r in sorted(set(report))))
    kinds = collections.Counter(r.split(":")[0] for r in set(report))
    print("gen_relocs: %s, %d bytes, %d sections, %d words relocated; %s"
          % (out_path, len(head + table + blob), len(sections), counts["words"],
             ", ".join("%s %d" % kv for kv in sorted(kinds.items()))))


if __name__ == "__main__":
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    build(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
