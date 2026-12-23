#!/usr/bin/env python3
"""Write a trace list for trace.lua: every function in one binary's symbols file,
with the first bytes of its code taken from the original binary. --only also takes a function the
symbols file doesn't list, by its func_XXXXXXXX name.

Usage:
    python3 tools/emu/sigs.py BINARY [--only NAME ...] > emu/trace.txt

BINARY is a name from config/ff8.yaml, or main for the executable.
"""
import argparse
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SIG_BYTES = 12


def segment(binary):
    # The main executable has its disc name in the config, and a header before its code.
    if binary == "main":
        binary = "SLUS_008.92"
    text = open(os.path.join(ROOT, "config", "ff8.yaml")).read()
    m = re.search(r"^- name: %s\n(.*?)(?=^- name: |\Z)" % re.escape(binary), text, re.M | re.S)
    if not m:
        sys.exit("no binary %s in config/ff8.yaml" % binary)
    block = m.group(1)
    target = re.search(r"target_path: (\S+)", block).group(1)
    start, vram = (int(x, 16) for x in re.search(
        r"start: (0x[0-9A-Fa-f]+)\n\s+vram: (0x[0-9A-Fa-f]+)", block).groups())
    return target, start, vram


def main():
    p = argparse.ArgumentParser()
    p.add_argument("binary")
    p.add_argument("--only", nargs="*")
    args = p.parse_args()
    target, start, vram = segment(args.binary)
    data = open(os.path.join(ROOT, target), "rb").read()
    syms = os.path.join(ROOT, "config", "symbols.%s.txt" % args.binary)
    funcs = []
    for line in open(syms):
        m = re.match(r"(\w+) = 0x([0-9A-Fa-f]+);.*type:func", line)
        if m:
            funcs.append((m.group(1), int(m.group(2), 16)))
    if args.only:
        funcs = [f for f in funcs if f[0] in args.only]
        for name in args.only:
            m = re.match(r"func_([0-9A-F]{8})$", name)
            if m and name not in [f[0] for f in funcs]:
                funcs.append((name, int(m.group(1), 16)))
    for name, addr in funcs:
        off = addr - vram + start
        if 0 <= off < len(data) - SIG_BYTES:
            print("%08X %s %s" % (addr, data[off:off + SIG_BYTES].hex(), name))


if __name__ == "__main__":
    main()
