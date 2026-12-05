#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/check_nodata.py (https://github.com/maurizi/ff9-3ds, commit 41c3c74),
# which is CC0. Changed to read FF8's binaries from config/ff8.yaml.
"""Check that built files carry none of the game's bytes.

    check_nodata.py FILE...

Needs the disc's binaries (make extract). Every 64-byte window of each binary's data (at 4-byte
steps) is looked for in each file, at any alignment. Windows with few distinct bytes (zeros,
padding, small tables) and mostly-text windows are skipped: the decompilation's C keeps the
game's debug messages as string literals, so those are in the source anyway.

Code bytes are not checked: the port's code is native and can't contain MIPS code by accident.

Exits 1, naming the binary and offset of the first windows found, when a file holds game data.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ff8bins  # noqa: E402

WINDOW = 64


def windows():
    """The first 16 bytes of a window -> [(window, binary, file offset)]."""
    out = {}
    for b, bi in sorted(ff8bins.binaries().items()):
        if not os.path.exists(os.path.join(ff8bins.ROOT, bi.target)):
            sys.exit("check_nodata: %s isn't there (run make extract)" % bi.target)
        data = bi.bytes
        for lo, hi in bi.data_spans():
            for off in range(lo + (-lo % 4), min(hi, len(data)) - WINDOW + 1, 4):
                w = data[off:off + WINDOW]
                text = sum(32 <= c < 127 or c in (0, 9, 10) for c in w)
                if len(set(w)) >= 24 and text < WINDOW * 7 // 8:
                    out.setdefault(w[:16], []).append((w, b, off))
    return out


def main():
    targets = sys.argv[1:]
    if not targets:
        sys.exit(__doc__)
    table = windows()
    bad = 0
    for t in targets:
        data = open(t, "rb").read()
        hits = []
        for i in range(len(data) - WINDOW + 1):
            cands = table.get(data[i:i + 16])
            if cands:
                for w, b, off in cands:
                    if data[i:i + WINDOW] == w:
                        hits.append((i, b, off))
                        break
        if hits:
            bad = 1
            print("%s: %d windows of game data, e.g. %s" % (t, len(hits), ", ".join(
                "0x%X = %s+0x%X" % h for h in hits[:5])))
        else:
            print("%s: no game data" % t)
    sys.exit(bad)


if __name__ == "__main__":
    main()
