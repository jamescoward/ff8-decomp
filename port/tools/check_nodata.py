#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/check_nodata.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed to read FF8's binaries from config/ff8.yaml.
"""Check that built files carry none of the game's bytes.

    check_nodata.py [--linkinfo LINKINFO] FILE...

Needs the disc's binaries (make extract). Every 64-byte window of each binary's data (at 4-byte
steps) is looked for in each file, at any alignment. Windows with few distinct bytes (zeros,
padding, small tables) and mostly-text windows are skipped: the decompilation's C keeps the
game's debug messages as string literals, so those are in the source anyway. For the same
reason, with --linkinfo (gen_link.py's linkinfo.json), the data objects the C defines with an
initial value are skipped: the port carries what the repository's C carries.

Code bytes are not checked: the port's code is native and can't contain MIPS code by accident.

Exits 1, naming the binary and offset of the first windows found, when a file holds game data.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402

WINDOW = 64
KEY = 8
TEXT = bytes(c for c in range(256) if 32 <= c < 127 or c in (0, 9, 10))


def worth_checking(w):
    """Windows with few distinct bytes (zeros, padding, small tables) and mostly-text windows are
    left out."""
    return len(set(w)) >= 24 and len(w.translate(None, TEXT)) > WINDOW - WINDOW * 7 // 8


def c_defined(bins, linkinfo):
    """binary -> [(lo, hi)] file offsets of the data objects its C defines, each up to the next
    symbol."""
    if not linkinfo:
        return {}
    defined = json.load(open(linkinfo))["defined"]
    data = ff8bins.data_symbols(bins)
    out = {}
    for b, bi in bins.items():
        mine = set(defined.get(b, ())) & set(data.get(b, ()))
        if not mine:
            continue
        addrs = sorted({a for a, t in ff8bins.symbols_of(bi).values() if a is not None})
        for n in mine:
            lo = data[b][n]
            hi = next((a for a in addrs if a > lo), bi.vram_of(bi.end))
            out.setdefault(b, []).append((bi.off_of(lo), bi.off_of(hi)))
    return out


def check(path, bins, skip=None):
    """[(file offset, binary, binary offset)] of the windows of game data found in a file."""
    data = open(path, "rb").read()
    # The file is the small side: index its 8-byte keys, then look up each window of the game's
    # data. Indexing the game's data instead takes gigabytes.
    first = {}
    for i in range(len(data) - WINDOW + 1):
        first.setdefault(data[i:i + KEY], i)
    hits = []
    skip = skip or {}
    for b, bi in sorted(bins.items()):
        game = bi.bytes
        mine = skip.get(b, ())
        for lo, hi in bi.data_spans():
            for off in range(lo + (-lo % 4), min(hi, len(game)) - WINDOW + 1, 4):
                at = first.get(game[off:off + KEY])
                if at is None:
                    continue
                w = game[off:off + WINDOW]
                if not worth_checking(w) or any(lo < off + WINDOW and off < hi for lo, hi in mine):
                    continue
                if data[at:at + WINDOW] != w:
                    at = data.find(w)
                    if at < 0:
                        continue
                hits.append((at, b, off))
    return hits


def main():
    args = sys.argv[1:]
    linkinfo = None
    if args[:1] == ["--linkinfo"] and len(args) > 1:
        linkinfo, args = args[1], args[2:]
    targets = args
    if not targets:
        sys.exit(__doc__)
    bins = ff8bins.binaries()
    for b, bi in sorted(bins.items()):
        if not os.path.exists(os.path.join(ff8bins.ROOT, bi.target)):
            sys.exit("check_nodata: %s isn't there (run make extract)" % bi.target)
    skip = c_defined(bins, linkinfo)
    bad = 0
    for t in targets:
        hits = check(t, bins, skip)
        if hits:
            bad = 1
            print("%s: %d windows of game data, e.g. %s" % (t, len(hits), ", ".join(
                "0x%X = %s+0x%X" % h for h in sorted(hits)[:5])))
        else:
            print("%s: no game data" % t)
    sys.exit(bad)


if __name__ == "__main__":
    main()
