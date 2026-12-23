#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Pack the 3DS program for a test on a console, and look up the addresses in the log that comes back
(docs/port-plan.md task D5, "A first test on a console" in port/README.md).

    console_kit.py [--out build/port/kit] [--note TEXT]...
    console_kit.py --lookup LOG [--elf ELF]

The first writes ff8-console-kit.zip, whose 3ds/ folder goes onto the SD card: the program, psxrel.bin made for it,
the fixtures of port/scenarios/console/ for its start menu, READ ME.txt, and build.txt, which says what it was
built from and which the program copies into its logs. The disc isn't in it. psxrel.bin is made from your disc, so neither
is the zip for anyone else (port/tools/gen_relocs.py). The program's ELF is kept beside the zip, with the start of
the program's SHA-256 in its name, for the second: the functions at the addresses of a crash.
"""
import argparse
import hashlib
import os
import re
import shutil
import subprocess
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from azahar import ROOT, make_psxrel  # noqa: E402

PROGRAM = os.path.join(ROOT, "build", "port", "3ds", "ff8.3dsx")
FOLDER = "3ds/ff8/"
README = os.path.join(ROOT, "port", "README.md")
SECTION = "### A first test on a console\n"
DISC_NOTE = """Copy disc 1 of your own Final Fantasy VIII (USA) into this folder: the .bin with its .cue, the .bin alone, or an .iso.
"""


def commit(folder):
    run = lambda *args: subprocess.run(["git", "-C", folder] + list(args), check=True, capture_output=True, text=True).stdout
    changed = run("status", "--porcelain", "--untracked-files=no", "--ignore-submodules=dirty").strip()
    return run("rev-parse", "--short=12", "HEAD").strip() + (" with changes" if changed else "")


def instructions(build):
    """The README's section on the test, for the SD card, with what was built."""
    text = open(README).read()
    text = text[text.index(SECTION) + len(SECTION):]
    text = text[text.index("Copy, with the console off"):text.index("`python3 port/tools/console_kit.py --lookup")]
    return "A first test of ff8 on a console\n\n" + text + "Built from:\n\n" + "".join("- %s\n" % line for line in build)


def pack(args):
    program = open(PROGRAM, "rb").read()
    sha = hashlib.sha256(program).hexdigest()[:12]
    build = ["ff8.3dsx %s" % sha, "ff8-decomp %s" % commit(ROOT), "psyz %s" % commit(os.path.join(ROOT, "port", "psyz"))]
    files = {
        "ff8.3dsx": program,
        "READ ME.txt": instructions(build + args.note).encode(),
        "psxrel.bin": open(make_psxrel(PROGRAM), "rb").read(),
        "build.txt": "".join(line + "\n" for line in build + args.note).encode(),
        "PUT DISC 1 HERE.txt": DISC_NOTE.encode(),
    }
    tests = os.path.join(ROOT, "port", "scenarios", "console")
    for name in sorted(os.listdir(tests)):
        files["tests/" + name] = open(os.path.join(tests, name), "rb").read()
    os.makedirs(args.out, exist_ok=True)
    path = os.path.join(args.out, "ff8-console-kit.zip")
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in files.items():
            z.writestr(FOLDER + name, data)
            print("%9d %s" % (len(data), FOLDER + name))
    elf = os.path.join(args.out, "ff8-%s.elf" % sha)
    shutil.copy(os.path.splitext(PROGRAM)[0] + ".elf", elf)
    print("%s (%d bytes), and %s to look addresses up" % (path, os.path.getsize(path), elf))


def lookup(args):
    text = open(args.lookup, errors="replace").read()
    elf = args.elf
    if not elf:
        sha = re.search(r"build: ff8\.3dsx (\w+)", text)
        elf = os.path.join(args.out, "ff8-%s.elf" % (sha.group(1) if sha else "unknown"))
    if not os.path.exists(elf):
        sys.exit("%s isn't here: give the build's ELF with --elf" % elf)
    tool = os.path.join(os.environ.get("DEVKITPRO", "/opt/devkitpro"), "devkitARM", "bin", "arm-none-eabi-addr2line")
    for line in text.splitlines():
        if not line.startswith("fatal: "):
            continue
        print(line)
        found = re.findall(r"(?:pc|lr) ([0-9a-f]{8})", line)
        if line.startswith("fatal: calls"):
            # a call's own address, not the one it returns to
            found = ["%08x" % (int(at, 16) - 4) for at in line.split()[2:]]
        if found:
            names = subprocess.run([tool, "-f", "-e", elf] + found, check=True, capture_output=True, text=True).stdout
            for at, name in zip(found, names.splitlines()[::2]):
                print("    %s %s" % (at, name))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "kit"))
    ap.add_argument("--note", action="append", default=[], help="another line for build.txt")
    ap.add_argument("--lookup", metavar="LOG")
    ap.add_argument("--elf")
    args = ap.parse_args()
    if args.lookup:
        lookup(args)
    else:
        pack(args)


if __name__ == "__main__":
    main()
