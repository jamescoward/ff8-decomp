#!/usr/bin/env python3
"""List the PS1-only sites a native port has to handle: fixed RAM addresses, NULL reads and
number-or-pointer sign tests.

    python3 tools/portability/raw_addr.py [--kind KIND] [--summary]

include/common.h has a macro for each kind. In the PS1 build each one is the plain C the
original compiles from; the port redefines them:

  RAM       PSX_RAM(type, addr): a fixed main RAM address used as memory, where a linker
            symbol would change the output.
  NULLABLE  PSX_NULLABLE(p): a pointer the original dereferences while it can be NULL.
  IS_PTR    PSX_IS_PTR(v): a value holding a number or a pointer, told apart by its sign.

Besides the marked sites it lists the ones still to look at:

  RAW       an address-like literal (0x80xxxxxx, 0xA0xxxxxx, 0x1F80xxxx) outside PSX_RAM. Some
            are flag constants, not addresses; an address should become a symbol or PSX_RAM.
            Lines that #define one are tagged "define".
  SIGN      a test of bit 31 (& 0x80000000, & 0xF0000000): a PSX_IS_PTR candidate.

NULL reads can't be found from the source; mark them as they turn up. The Psy-Q SDK headers and
sources are skipped, since the port replaces the SDK. Comments are ignored.

Adapted from the idea of ff9-decomp's tools/raw_addr.py (CC0).
"""
import argparse
import os
import re
import subprocess
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common  # noqa: E402

MARKED = {
    "RAM": re.compile(r"\bPSX_RAM\s*\("),
    "NULLABLE": re.compile(r"\bPSX_NULLABLE\s*\("),
    "IS_PTR": re.compile(r"\bPSX_IS_PTR\s*\("),
}
RAW = re.compile(r"\b0x(80|A0|1[fF]80)[0-9A-Fa-f]{4,6}\b")
SIGN = re.compile(r"&\s*0x[8F]0000000\b")
# An address argument inside PSX_RAM(...), allowing one level of parentheses in the type.
IN_PSX_RAM = re.compile(r"\bPSX_RAM\s*\([^(),]*(\([^()]*\)[^(),]*)*,\s*0x80[0-9A-Fa-f]{6}\s*\)")
DEFINE = re.compile(r"^\s*#\s*define\b")


def strip_comments(text):
    """The text with comments blanked, keeping line breaks so line numbers stay right."""
    text = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def sources():
    out = subprocess.run(["git", "ls-files", "src", "include"], cwd=common.ROOT,
                         capture_output=True, text=True, check=True).stdout.split()
    return [p for p in out if p.endswith((".c", ".h")) and not common.is_sdk(p)]


def sites():
    """(kind, path, line, note, code) for every site."""
    found = []
    for path in sources():
        text = open(os.path.join(common.ROOT, path), errors="replace").read()
        if path == "include/common.h":
            continue  # the macros' own definitions
        for n, line in enumerate(strip_comments(text).splitlines(), 1):
            for kind, rx in MARKED.items():
                for _ in rx.finditer(line):
                    found.append((kind, path, n, "", line.strip()))
            rest = IN_PSX_RAM.sub("PSX_RAM()", line)
            for _ in RAW.finditer(rest):
                found.append(("RAW", path, n, "define" if DEFINE.match(line) else "", line.strip()))
            for _ in SIGN.finditer(line):
                found.append(("SIGN", path, n, "", line.strip()))
    return found


def area(path):
    """The directory under src/ or include/ a file belongs to, for the summary."""
    parts = path.split("/")
    return "/".join(parts[:2]) if len(parts) > 2 else parts[0]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--kind", choices=sorted(list(MARKED) + ["RAW", "SIGN"]), help="list one kind only")
    ap.add_argument("--summary", action="store_true", help="count the sites per kind and directory")
    args = ap.parse_args(argv)

    found = [s for s in sites() if not args.kind or s[0] == args.kind]
    if args.summary:
        by_kind = Counter(s[0] for s in found)
        by_area = Counter((s[0], area(s[1])) for s in found)
        for kind in sorted(by_kind):
            print("%-9s %4d" % (kind, by_kind[kind]))
            for (k, a), c in sorted(by_area.items(), key=lambda x: -x[1]):
                if k == kind:
                    print("    %-28s %4d" % (a, c))
        return 0
    for kind, path, n, note, code in found:
        print("%-9s %s:%d: %s%s" % (kind, path, n, "[define] " if note else "", code[:120]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
