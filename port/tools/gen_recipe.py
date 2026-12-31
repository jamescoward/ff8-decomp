#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""What the install page (port/install/) needs to make psxrel.bin from the player's disc 1, for one build of the program.

    gen_recipe.py LINKINFO OUT

It is gen_relocs.py's knowledge without the disc: where each binary is, which of its bytes are data, where the program's functions
are, and port/config/'s two lists of pointers. It reads linkinfo.json and committed files only, never the disc or asm/, so it can be
given to anyone. port/install/psxrel.js does the rest, by the same rules as relocs_of() with split=False.

OUT is JSON. Function tables are [address, index, address, index, ...], each number the difference from the one two before it; index
-1 is a function that no pointer may mean.
"""
import hashlib
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402
import ff8link  # noqa: E402
import gen_relocs as g  # noqa: E402
import yaml  # noqa: E402


def packed(pairs):
    out, last = [], (0, 0)
    for pair in sorted(pairs):
        out += [pair[0] - last[0], pair[1] - last[1]]
        last = pair
    return out


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__.split("\n\n")[1])
    text = open(sys.argv[1]).read()
    info = json.loads(text)
    every = ff8bins.binaries()
    bins = {b: every[b] for b in info["bins"]}
    funcs = {b: dict(f) for b, f in info["funcs"].items()}
    res = ff8link.Resolver(bins, funcs, {b: set(v) for b, v in info["defined"].items()})
    index = {n: i for i, n in enumerate(info["index"])}
    known, listing = g.reviewed(), g.listed()
    conf = yaml.safe_load(open(os.path.join(ff8bins.ROOT, "config", "ff8.yaml")))
    sha1 = {ff8bins.short(b["name"]): b["sha1"] for b in conf["binaries"]}

    def target(b, value):
        """The function that a pointer in b with that value means, by its place in the index."""
        owner = res.owner_of_addr(b, value)
        if owner == ff8link.TRAMP:
            return index.get("xt_%08X" % value, -1)
        if owner is None or owner not in res.chain(b) and value == bins[owner].vram:
            return -1
        return index.get(res.qualified(owner, res.starts[owner][value]), -1)

    def ranges(b):
        bi = bins[b]
        out = [(bi.vram_of(lo), bi.vram_of(hi)) for lo, hi in bi.data_spans()]
        if bi.bss_size:
            out.append(bi.bss_range())
        return [(lo, min(hi, g.MODE_SLOT)) for lo, hi in out if lo < g.MODE_SLOT] if b == "main" else out

    out = []
    for b in sorted(bins, key=lambda x: (x != "main", x)):
        bi = bins[b]
        under = [x for x in (["menumain"] if "menumain" in bi.under else []) + ["main"] if x != b]
        # psxrel.js looks a value up in the binary itself, then in these: that has to be what the resolver says.
        for x in under:
            for value in res.starts.get(x, {}):
                first = next(y for y in [b] + under if value in res.starts.get(y, {}))
                if target(b, value) != target(first, value):
                    sys.exit("gen_recipe.py: %s and %s disagree on what 0x%08X is" % (b, first, value))
        place = ff8bins.disc_file(bi) if b != "main" else None
        entry = {"name": b, "id": info["ids"][b] if b != "main" else 0, "sha1": sha1[b], "vram": bi.vram, "start": bi.start, "end": bi.end,
                 "data": bi.data_spans(), "known": ranges(b), "under": under,
                 "asm": [(lo, hi) for lo, hi, kind, _ in bi.spans if kind == "text" and bi.types[lo] == "asm"],
                 "keep": [v for v, kind in sorted(known[b].items()) if kind == "keep"],
                 "ram": [v for v, owner in sorted(listing[b].items()) if owner == "ram"],
                 "code": [(v, owner) for v, owner in sorted(listing[b].items()) if owner != "ram"],
                 "functions": packed((v, target(b, v)) for v in res.starts.get(b, {}))}
        if place:
            entry["sector"], entry["size"], entry["lzs"] = place
        out.append(entry)
    recipe = {"version": g.FORMAT_VERSION, "link": int.from_bytes(hashlib.sha256(text.encode()).digest()[:4], "little"),
              "tocSize": g.TOC_SIZE, "zeroRun": g.ZERO_RUN, "fieldTables": g.FIELD_TABLES, "bins": out}
    with open(sys.argv[2], "w") as f:
        json.dump(recipe, f, separators=(",", ":"))
    print("gen_recipe: %s, %d bytes, %d binaries" % (sys.argv[2], os.path.getsize(sys.argv[2]), len(out)))


if __name__ == "__main__":
    main()
