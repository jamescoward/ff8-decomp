#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Fail if the program makes a system call that the installed title may not.

    check_title.py ELF TITLE.RSF [--objdump OBJDUMP]

A title may make only the calls in its SystemCallAccess list, and ends with an error at any other. A .3dsx has the Homebrew Launcher's
rights, and Azahar doesn't look, so without this only a console would tell.
"""
import argparse
import re
import subprocess
import sys


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("elf")
    ap.add_argument("rsf")
    ap.add_argument("--objdump", default="/opt/devkitpro/devkitARM/bin/arm-none-eabi-objdump")
    args = ap.parse_args()
    listed = re.search(r"SystemCallAccess:\n((?:    \w+: \d+\n)+)", open(args.rsf).read())
    allowed = {int(n) for n in re.findall(r": (\d+)", listed.group(1))} if listed else set()
    code = subprocess.run([args.objdump, "-d", args.elf], check=True, capture_output=True, text=True).stdout
    used, name = {}, "?"
    for line in code.splitlines():
        head = re.match(r"[0-9a-f]+ <(.+)>:$", line)
        call = re.search(r"\tsvc\t(0x[0-9a-f]+)", line)
        if head:
            name = head.group(1)
        elif call:
            used.setdefault(int(call.group(1), 16), name)
    if not used:
        sys.exit("check_title.py: %s makes no system call at all" % args.elf)
    missing = ["%s (%d)" % (used[n], n) for n in sorted(set(used) - allowed)]
    if missing:
        sys.exit("check_title.py: %s doesn't allow %s" % (args.rsf, ", ".join(missing)))


if __name__ == "__main__":
    main()
