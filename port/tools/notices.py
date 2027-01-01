#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""The credits and licences that go with the 3DS program: whose code is in it, under which terms, and where its source is.

    notices.py OUT [--narrow OUT2]

OUT is for the install page and the SD card. OUT2 is the same text in lines of 39 letters, which the program has in it and shows itself
(port/runtime/3ds/title.c). The texts are in port/notices/, and PSY-Z's own are read from port/psyz. What the program is linked from is in
build/port/3ds/ff8.map: a new library there needs its text here.
"""
import argparse
import os
import subprocess
import textwrap

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OURS, PSYZ = "https://github.com/jamescoward/ff8-decomp", "https://github.com/jamescoward/psyz"
MARK = "====="  # a part starts with it and a space: the program's L and R look for that


def read(*path):
    with open(os.path.join(ROOT, *path), encoding="utf-8") as f:
        return f.read().strip("\n")


def source(url, *folder):
    """The link to the commit that is built."""
    run = subprocess.run(["git", "-C", os.path.join(ROOT, *folder), "rev-parse", "HEAD"], capture_output=True, text=True)
    return "%s/tree/%s" % (url, run.stdout.strip()) if run.returncode == 0 else url


def parts():
    ours, psyz = source(OURS), source(PSYZ, "port", "psyz")
    yield "ff8-3ds", """ff8-3ds is made by fans. It isn't affiliated with Square Enix, Sony or Nintendo, and it has no files of the game in it: you need your own copy of Final Fantasy VIII.

Its source, with what it takes to build it:
%s
%s

The port is free software under the GNU General Public License, version 3 or later, without any warranty. The decompilation that it is built on is under CC0 1.0, and was started by roengstrom and contributors:
https://github.com/roengstrom/ff8-decomp

These others' work is in the program. Their licences follow, in this order:
- ff9-3ds by maurizi: GPL-3.0-or-later
- Mednafen: GPL-2.0-or-later
- PSY-Z by Xeeynamo and contributors: MPL 2.0 and MIT, with parts of P3P3DS by endercodezz and contributors: MIT
- libctru and citro3d by devkitPro, fincs and contributors: zlib
- devkitARM's start-up code: MPL 2.0
- newlib and its system calls: several licences, BSD and the like
- GCC's runtime library: GPL-3.0-or-later with the GCC Runtime Library Exception
- the start logo of the title for the HOME Menu, from makerom by 3DSGuy, applestash and Jakcron: MIT""" % (ours, psyz)
    yield "ff8-3ds and ff9-3ds", """The sound chip's emulation, the movie decoder and parts of the 3DS program come from ff9-3ds, a port of Final Fantasy IX. Each file says what was changed, and port/README.md lists them.

Source: https://github.com/maurizi/ff9-3ds
Licence of both: GPL-3.0-or-later, as follows.

""" + read("port", "LICENSE")
    yield "Mednafen", read("port", "notices", "mednafen.txt")
    yield "PSY-Z", """PSY-Z stands in for Sony's SDK. This program has a changed version of it.

Source, as it is in this program: %s
Original: https://github.com/Xeeynamo/psyz

What PSY-Z says of its licences:

%s""" % (psyz, read("port", "psyz", "LICENSE"))
    yield "PSY-Z: decomp", "PSY-Z's decompilation of Sony's library, of which parts are in this program.\n\n" + read("port", "psyz", "decomp", "LICENSE")
    yield "PSY-Z: P3P3DS", "Source: https://github.com/endercodezz/P3P3DS\n\n" + read("port", "psyz", "psyz", "src", "3ds", "LICENSE.P3P3DS")
    yield "MPL 2.0", "PSY-Z's own code and devkitARM's start-up code are under this one. Source of the latter: https://github.com/devkitPro/devkitarm-crtls\n\n" + \
        read("port", "psyz", "psyz", "src", "psyz", "LICENSE")
    yield "libctru", "Source: https://github.com/devkitPro/libctru\n\n" + read("port", "notices", "libctru.txt")
    yield "citro3d", "Source: https://github.com/devkitPro/citro3d\n\n" + read("port", "notices", "citro3d.txt")
    yield "newlib", "Source: https://sourceware.org/newlib/ with the changes in https://github.com/devkitPro/buildscripts\n\n" + \
        read("port", "notices", "newlib.txt")
    yield "newlib: libgloss", read("port", "notices", "libgloss.txt")
    yield "GCC's runtime library", "libgcc, Copyright (C) Free Software Foundation, Inc. Source: https://gcc.gnu.org\nLicence: GPL-3.0-or-later, whose text is above, with this exception.\n\n" + \
        read("port", "notices", "gcc-exception.txt")
    yield "makerom", "Source: https://github.com/3DSGuy/Project_CTR\n\n" + read("port", "notices", "makerom.txt")


def whole():
    return "\n\n\n".join("%s %s %s\n\n%s" % (MARK, name, MARK, text.replace("\r", "").replace("\t", "    ").replace("\f", ""))
                         for name, text in parts()) + "\n"


def narrow(text, width=39):
    """For the console's letters, which are ASCII. A line that has to be broken keeps its indent, up to a few letters."""
    out = []
    for line in text.replace("\u00f6", "o").encode("ascii", "replace").decode().split("\n"):
        indent = " " * min(4, len(line) - len(line.lstrip()))
        out += textwrap.wrap(line.strip(), width, initial_indent=indent, subsequent_indent=indent, break_on_hyphens=False) or [""]
    return "\n".join(line for i, line in enumerate(out) if line or i == 0 or out[i - 1]) + "\n"


def write(path, text):
    """Only when it changes, so that nothing is built again for nothing."""
    data = text.encode("utf-8")
    if not os.path.exists(path) or open(path, "rb").read() != data:
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("out")
    ap.add_argument("--narrow")
    args = ap.parse_args()
    text = whole()
    write(args.out, text)
    if args.narrow:
        write(args.narrow, narrow(text))


if __name__ == "__main__":
    main()
