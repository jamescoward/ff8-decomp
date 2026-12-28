#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/gen_link.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed for FF8's binaries and the memory model of docs/port-design.md.
"""Generate what links every binary's port object into one program, from the committed configs
and the objects. Needs no disc: the half of the link that does is port/tools/gen_relocs.py.

    gen_link.py --nm NM --bin-dir build/port/<target>/bin --out build/port/<target>/gen

Writes to the output directory:

  redefine_<binary>.txt  objcopy --redefine-syms maps. Every symbol a binary other than main
                 defines gets the binary's prefix (docs/port-design.md section 6), and each
                 reference to another binary's function is pointed at that binary's name.
  psx_syms.ld    PROVIDE(name = psx_ram + offset) for every data symbol, so C that names a PS1
                 global reaches the same byte as code that uses its address. A data name two
                 binaries give different addresses gets one prefixed PROVIDE per binary.
  tramp_x86.s, tramp_arm.s  the trampolines: calls whose target is whichever overlay is loaded
                 in a slot, dispatched on psx_ovl_resident[slot]. Also the overlay table
                 (psx_overlays: id, slot, load address, size in RAM, the file's sector and size
                 in FF8DISC1.IMG and whether it is LZS-packed, path) and psx_native_index,
                 the functions a data word may point to.
  linkinfo.json  what gen_relocs.py needs from the link. Its hash is the link id
                 (psx_linkinfo_id), which psxrel.bin must carry.
  report.txt     everything that needed a guess or a decision.
"""
import argparse
import collections
import hashlib
import json
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402
import ff8link  # noqa: E402
from ff8link import TRAMP, prefix, qualified  # noqa: E402

LINKINFO_VERSION = 1
TRAMPOLINES = os.path.join(ff8bins.ROOT, "port", "config", "trampolines.txt")
PSX_DATA = os.path.join(ff8bins.ROOT, "port", "config", "psx_data.txt")


def nm(tool, path):
    """(defined globals, defined functions, undefined, static functions) of an object. A static
    function is listed only if its name is unique in the object and no global has it."""
    out = subprocess.run([tool, path], capture_output=True, text=True, check=True).stdout
    defined, funcs, undefined = set(), set(), set()
    statics = collections.Counter()
    for line in out.splitlines():
        f = line.split()
        if len(f) == 2 and f[0] == "U":
            undefined.add(f[1])
        elif len(f) == 3 and f[1] in "TDBRCGSVW" and not f[2].startswith("__"):
            defined.add(f[2])
            if f[1] in "TW":
                funcs.add(f[2])
        elif len(f) == 3 and f[1] == "t" and not f[2].startswith((".", "__")):
            statics[f[2]] += 1
    statics = {n for n, k in statics.items() if k == 1 and n not in defined}
    return defined, funcs, {u for u in undefined if not u.startswith("__")}, statics


def overlay_ids(bins):
    """binary -> its id in psx_ovl_resident: its position among the slotted binaries, from 1."""
    return {b: i + 1 for i, b in enumerate(sorted(b for b in bins if bins[b].slot is not None))}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--nm", required=True)
    ap.add_argument("--bin-dir", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    os.makedirs(args.out, exist_ok=True)

    all_bins = ff8bins.binaries()
    built = {f[:-2] for f in os.listdir(args.bin_dir) if f.endswith(".o")}
    bins = {b: bi for b, bi in all_bins.items() if b in built}
    funcs = ff8bins.functions(bins)
    data = ff8bins.data_symbols(bins)
    defined, undefined = {}, {}
    for b in bins:
        defined[b], dfuncs, undefined[b], statics = nm(args.nm, os.path.join(args.bin_dir, b + ".o"))
        # A static function can be in a data table (a handler list, say): it is made global, so
        # gen_relocs.py can point the table's word at it like any other function.
        with open(os.path.join(args.out, "globalize_%s.txt" % b), "w") as f:
            # objcopy fails on an empty list, so it always has a comment.
            f.write("# static functions made global\n" + "".join(n + "\n" for n in sorted(statics)))
        defined[b] |= statics
        for n in dfuncs | statics:
            if n not in funcs[b]:
                # A function with C is in no symbol file, but its name may still say where it was.
                m = ff8bins.ADDR_NAME.match(n) if n.startswith("func_") else None
                at = int(m.group(1), 16) if m else None
                funcs[b][n] = at if at is not None and bins[b].in_text(at) else None
    report = []
    res = ff8link.Resolver(bins, funcs, defined)

    # A data name two binaries give different addresses: each binary's references get its prefix.
    owners = collections.defaultdict(dict)
    for b, names in data.items():
        for n, a in names.items():
            owners[n][b] = a
    shared_data = {n: o for n, o in owners.items() if len(set(o.values())) > 1}

    def by_address(src, name):
        """A placeholder name (func_XXXXXXXX, or a D_XXXXXXXX that is code elsewhere) resolved by
        the address in it."""
        vram = int(name[-8:], 16)
        lo, hi = bins[src].ram_range()
        if name.startswith("D_") and src != "main" and lo <= vram < hi:
            return None
        # A data name is code only in a binary that is always loaded under src. In any other, src has
        # its own memory there: battle's buffer at 0x801E8000 is where movie's first function would be.
        if name.startswith("D_"):
            return next((b for b in res.chain(src) if vram in res.starts.get(b, {})), None)
        return res.owner_of_addr(src, vram)

    # --- redefine maps --------------------------------------------------------------------------
    for b in sorted(bins):
        mapping = {}
        for n in defined[b] | set(funcs[b]):
            mapping[n] = qualified(b, n)
        for n in sorted(undefined[b]):
            if n in shared_data and b in shared_data[n]:
                mapping[n] = prefix(b) + n
                continue
            if n in mapping or n in defined[b]:
                continue
            is_code = any(n in funcs[x] or n in defined[x] for x in bins)
            target = res.owner_of_name(b, n) if is_code else None
            if target is None and ff8bins.ADDR_NAME.match(n) and n.startswith(("func_", "D_")):
                target = by_address(b, n)
                if target == TRAMP:
                    mapping[n] = "xt_" + n[-8:]
                elif target is not None:
                    real = res.starts[target][int(n[-8:], 16)]
                    mapping[n] = prefix(target) + real
                    if real != n or target not in res.chain(b):
                        report.append("by address: %s %s -> %s %s" % (b, n, target, real))
                continue
            if target == TRAMP:
                mapping[n] = "xt_" + n
            elif target is not None and target != "main":
                mapping[n] = prefix(target) + n
        # objcopy can't rename two symbols to one: a placeholder that resolves to a name the
        # binary also uses becomes a link-time alias in psx_syms.ld instead.
        by_target = collections.defaultdict(list)
        for k, v in mapping.items():
            by_target[v].append(k)
        aliases = []
        for v, ks in by_target.items():
            if len(ks) > 1:
                for k in ks:
                    if ff8bins.ADDR_NAME.match(k) and k != v[-len(k):]:
                        aliases.append((prefix(b) + k if b != "main" else k, v))
                        mapping[k] = prefix(b) + k if b != "main" else k
        with open(os.path.join(args.out, "redefine_%s.txt" % b), "w") as f:
            f.write("".join("%s %s\n" % (k, v) for k, v in sorted(mapping.items()) if k != v))
        with open(os.path.join(args.out, "aliases_%s.txt" % b), "w") as f:
            f.write("".join("%s %s\n" % a for a in sorted(aliases)))

    # --- data symbols ---------------------------------------------------------------------------
    lines = ["/* Generated by port/tools/gen_link.py: PS1 data symbols in psx_ram. */"]

    def place(name, addr):
        if ff8bins.RAM_LO <= addr < ff8bins.RAM_HI:
            return "PROVIDE(%s = psx_ram + 0x%X);" % (name, addr & 0x1FFFFF)
        if ff8bins.SPAD_LO <= addr < ff8bins.SPAD_HI:
            return "PROVIDE(%s = psx_scratchpad + 0x%X);" % (name, addr & 0x3FF)
        report.append("not placed: %s at 0x%08X is outside main RAM and the scratchpad" % (name, addr))
        return None

    psx_data = {l.split("#")[0].strip() for l in open(PSX_DATA)} - {""}
    placed = set()
    every_defined = set().union(*defined.values())
    for n in sorted(owners):
        if n in shared_data:
            for b, a in sorted(shared_data[n].items()):
                line = place(prefix(b) + n, a)
                if line:
                    lines.append(line)
            continue
        b, a = next(iter(owners[n].items()))
        if n in defined.get(b, ()) and n in psx_data:
            # A plain assignment, which the linker takes over the C's definition: the object is
            # where the PS1 has it, with what the binary's load put there.
            line = place(qualified(b, n), a)
            if line:
                lines.append(line.replace("PROVIDE(", "", 1)[:-2] + ";")
                report.append("defined in C: %s %s (0x%08X) is in psx_ram (psx_data.txt)" % (b, n, a))
            continue
        if n in defined.get(b, ()):
            report.append("defined in C: %s %s (0x%08X) is in the program's data, not psx_ram" % (b, n, a))
            continue
        line = place(n, a)
        if line:
            lines.append(line)
            placed.add(n)
    for n in sorted(set().union(*undefined.values()) - set(owners) - every_defined):
        m = ff8bins.ADDR_NAME.match(n)
        if m and n.startswith(("D_", "jtbl_")):
            line = place(n, int(m.group(1), 16))
            if line:
                lines.append(line)
                placed.add(n)
    for b in sorted(bins):
        for alias, target in (l.split() for l in open(os.path.join(args.out, "aliases_%s.txt" % b))):
            lines.append("PROVIDE(%s = %s);" % (alias, target))
    with open(os.path.join(args.out, "psx_syms.ld"), "w") as f:
        f.write("\n".join(lines) + "\n")

    # --- trampolines, overlay table, native index, linkinfo -------------------------------------
    extra = [int(l.split("#")[0], 16) for l in open(TRAMPOLINES) if l.split("#")[0].strip()]
    for sym, targets in res.possible_trampolines(extra).items():
        res.tramps.setdefault(sym, targets)
    index = ff8link.native_index(bins, funcs, res.tramps)
    ids = overlay_ids(bins)
    info = json.dumps({
        "version": LINKINFO_VERSION,
        "bins": sorted(bins),
        "funcs": {b: dict(sorted(fs.items())) for b, fs in sorted(funcs.items())},
        "defined": {b: sorted(defined[b]) for b in sorted(bins)},
        "ids": ids,
        "index": index,
    }, indent=0, sort_keys=True)
    with open(os.path.join(args.out, "linkinfo.json"), "w") as f:
        f.write(info)
    link_id = int.from_bytes(hashlib.sha256(info.encode()).digest()[:4], "little")

    def tables(word):
        out = ["", '    .section .rodata.psx_overlays,"a"', "    .balign 4", "    .global psx_overlays",
               "psx_overlays:"]
        for b, i in sorted(ids.items(), key=lambda t: t[1]):
            bi = bins[b]
            lo, hi = bi.ram_range()
            disc = ff8bins.disc_file(bi)
            if disc is None:
                sys.exit("gen_link.py: %s isn't in %s and %s" % (bi.target, ff8bins.BIN_CONFIG, ff8bins.IMG_LOCK))
            out.append("    %s %d, %d, 0x%08X, 0x%X, %d, %d, %d, psx_ovl_path_%d"
                       % (word, i, bi.slot, bi.vram, hi - lo, disc[0], disc[1], disc[2], i))
        out.append("    %s 0, 0, 0, 0, 0, 0, 0, 0" % word)
        out += ["    .global psx_overlay_count", "psx_overlay_count:", "    %s %d" % (word, len(ids))]
        out += ['    .section .rodata.psx_ovl_paths,"a"']
        for b, i in sorted(ids.items(), key=lambda t: t[1]):
            out.append('psx_ovl_path_%d: .asciz "%s"' % (i, bins[b].target[len("original/"):]))
        out += ["", '    .section .rodata.psx_native_index,"a"', "    .balign 4", "    .global psx_native_index",
                "psx_native_index:"]
        for n in index:
            out += ["    .weak %s" % n, "    %s %s" % (word, n)]
        out += ["    .global psx_native_count", "psx_native_count:", "    %s %d" % (word, len(index)),
                # so that a console can find the id in a new program's file (port/runtime/3ds/kit.c)
                '    .ascii "ff8 link id:"', "    .global psx_linkinfo_id", "psx_linkinfo_id:", "    %s 0x%X" % (word, link_id)]
        return out

    head = "/* Generated by port/tools/gen_link.py: calls whose target is whichever overlay is loaded. */"
    arm = [head, "    .syntax unified", "    .arm", '    .section .text.psx_tramp,"ax"']
    x86 = [head, '    .section .text.psx_tramp,"ax"']
    for sym, targets in sorted(res.tramps.items()):
        for out in (arm, x86):
            out += ["", "    .balign 4", "    .global %s" % sym, "    .type %s, %%function" % sym, "%s:" % sym]
        for k, (b, target) in enumerate(targets):
            slot, i = bins[b].slot, ids[b]
            if k and k % 32 == 0:
                # a long dispatch: keep the literal pool within reach of the loads
                arm += ["    b 1f", "    .ltorg", "1:"]
            # ip is the only register free here, and an ARM immediate is 8 bits: take off the
            # id's high byte, then compare the low one.
            arm += ["    ldr ip, =psx_ovl_resident", "    ldrh ip, [ip, #%d]" % (slot * 2)]
            if i > 0xFF:
                arm.append("    sub ip, ip, #0x%X" % (i & 0xFF00))
            arm += ["    cmp ip, #0x%X" % (i & 0xFF), "    ldreq ip, =%s" % target, "    bxeq ip"]
            x86 += ["    movzwl psx_ovl_resident+%d, %%eax" % (slot * 2), "    cmpl $%d, %%eax" % i,
                    "    je %s" % target]
        arm += ["    ldr r0, =%s_name" % sym, "    b psx_bad_overlay_call", "    .pool",
                '    .section .rodata.psx_tramp_names,"a"', '%s_name: .asciz "%s"' % (sym, sym),
                '    .section .text.psx_tramp,"ax"']
        x86 += ["    pushl $%s_name" % sym, "    call psx_bad_overlay_call",
                '    .section .rodata.psx_tramp_names,"a"', '%s_name: .asciz "%s"' % (sym, sym),
                '    .section .text.psx_tramp,"ax"']
    with open(os.path.join(args.out, "tramp_arm.s"), "w") as f:
        f.write("\n".join(arm + tables(".4byte")) + "\n")
    with open(os.path.join(args.out, "tramp_x86.s"), "w") as f:
        f.write("\n".join(x86 + tables(".long")) + "\n")

    report += res.report
    with open(os.path.join(args.out, "report.txt"), "w") as f:
        f.write("".join(r + "\n" for r in sorted(set(report))))
    kinds = collections.Counter(r.split(":")[0] for r in set(report))
    print("gen_link: %d binaries, %d data symbols placed, %d trampolines, %d native functions; %s"
          % (len(bins), len(placed), len(res.tramps), len(index),
             ", ".join("%s %d" % kv for kv in sorted(kinds.items())) or "nothing to report"))


if __name__ == "__main__":
    main()
