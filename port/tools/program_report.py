#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Sort what the whole program's link still needs, after port/tools/gen_link.py's renaming.

    program_report.py --log build/port/<target>/program.log --gen build/port/<target>/gen
                      --out build/port/<target>/program.txt

The log is the linker's, run with --warn-unresolved-symbols. Each unresolved name is traced back
through the redefine maps to the binary and name it had, and sorted into the kinds of
port/tools/link_report.py. Data and other should be empty: a data symbol nothing places, or a
reference gen_link.py couldn't resolve. The kinds are written to <out>, one `<kind> <name>` per
line with the binary and original name where they differ, and counted.
"""
import argparse
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link_report  # noqa: E402

UNDEFINED = re.compile(r"undefined reference to [`']([^']+)'")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--log", required=True)
    ap.add_argument("--gen", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    origin = {}
    for f in sorted(os.listdir(args.gen)):
        if f.startswith("redefine_") and f.endswith(".txt"):
            b = f[len("redefine_"):-len(".txt")]
            for line in open(os.path.join(args.gen, f)):
                old, new = line.split()
                origin.setdefault(new, (b, old))
    names = sorted(set(UNDEFINED.findall(open(args.log, errors="replace").read())))
    asm = link_report.asm_functions()
    types = link_report.symbol_types()
    sdk = link_report.sdk_functions()
    counts = collections.Counter()
    lines = []
    for n in names:
        b, old = origin.get(n, ("", n))
        kind = "trampoline" if n.startswith("xt_") else link_report.classify(old, asm, types, sdk)
        counts[kind] += 1
        lines.append("%s %s%s" % (kind, n, " (%s %s)" % (b, old) if old != n else ""))
    with open(args.out, "w") as f:
        f.write("".join(l + "\n" for l in sorted(lines)))
    print("%s: %s" % (os.path.relpath(args.out, link_report.ROOT),
                      ", ".join("%s %d" % kv for kv in sorted(counts.items()) if kv[0] != "toolchain")))


if __name__ == "__main__":
    main()
