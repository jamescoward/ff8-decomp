#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Pack the 3DS program for a test on a console, and look up the addresses in the log that comes back
(docs/port-plan.md task D5, "A first test on a console" in port/README.md).

    console_kit.py [--out build/port/kit] [--note TEXT]... [--save FILE=TEXT]...
    console_kit.py --check DISC [--out build/port/kit]
    console_kit.py --lookup LOG [--elf ELF]

The first writes ff8-console-kit.zip, whose 3ds/ folder goes onto the SD card: the program, psxrel.bin made for it,
the fixtures of port/scenarios/console/ for its start menu, READ ME.txt, and build.txt, which says what it was
built from and which the program copies into its logs. The disc isn't in it. psxrel.bin is made from your disc, so neither
is the zip for anyone else (port/tools/gen_relocs.py). The program's ELF is kept beside the zip, with the start of
the program's SHA-256 in its name, for the third: the functions at the addresses of a crash or a hang. The zip's mac/
folder stays on the computer: hwrun.py with what it needs, a list of runs, instructions, and restart/boot.3dsx for the card
("Runs that go on after a crash" in port/README.md). Each --save puts a save of
port/tools/play.py's memory card (OUT/bu00) on the card in slot 2, so that a test can start in the middle of the story.
Slot 1 is left alone: a player's own saves are there.

The second runs the packed program in Azahar and walks through an exit of a field and back. A link that puts the
scratchpad where the field can't use it breaks exactly that, while everything else goes on working. It ends with
status 1 when the kit isn't fit to send.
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
BOOT = os.path.join(ROOT, "build", "port", "3ds", "boot.3dsx")
FOLDER = "3ds/ff8/"
README = os.path.join(ROOT, "port", "README.md")
SECTION = "### A first test on a console\n"
RUNS_SECTION = "### Runs that go on after a crash\n"
# The kit's mac/ folder is laid out like the repository, which is where hwrun.py looks for things.
MAC_FILES = ["port/tools/hwrun.py", "port/tools/azahar.py", "port/LICENSE", "port/scenarios/field.txt", "port/scenarios/battle.txt"]
RUNS_LIST = """# A list for hwrun.py --list: two failures between runs that are fine.
--scenario port/scenarios/field.txt --frame 300
--scenario port/scenarios/field.txt --frame 300 --cause hang
--scenario port/scenarios/battle.txt --frame 600
--scenario port/scenarios/field.txt --frame 300 --cause abort
--scenario port/scenarios/field.txt --frame 300
"""
DISC_NOTE = """Copy disc 1 of your own Final Fantasy VIII (USA) into this folder: the .bin with its .cue, the .bin alone, or an .iso.
"""


def commit(folder):
    run = lambda *args: subprocess.run(["git", "-C", folder] + list(args), check=True, capture_output=True, text=True).stdout
    changed = run("status", "--porcelain", "--untracked-files=no", "--ignore-submodules=dirty").strip()
    return run("rev-parse", "--short=12", "HEAD").strip() + (" with changes" if changed else "")


# The game's saves on a card, by the number of the block (0 to 14).
SAVE_NAME = "BASLUSP008920426%02d"
SAVE_SIZE = 8192


def read_saves(args):
    """The files of --save and what each is, in order. They go on the second card, as the first has the player's own."""
    saves = []
    for save in args.save:
        path, _, text = save.partition("=")
        data = open(path, "rb").read()
        if not text or len(data) != SAVE_SIZE or data[:2] != b"SC":
            sys.exit("--save takes FILE=TEXT, with a file of %d bytes from a memory card: %s" % (SAVE_SIZE, save))
        saves.append((SAVE_NAME % len(saves), data, text))
    if len(saves) > 15:
        sys.exit("a card holds 15 saves")
    return saves


def instructions(build, saves):
    """The README's section on the test, for the SD card, with the saves in the kit and what was built."""
    text = open(README).read()
    text = text[text.index(SECTION) + len(SECTION):]
    text = text[text.index("Copy, with the console off"):text.index("`python3 port/tools/console_kit.py --lookup")]
    if saves:
        text += "Saves on the memory card in slot 2 (The game, then Continue, then slot 2):\n\n"
        text += "".join("%d. %s\n" % (n, what) for n, (_, _, what) in enumerate(saves, 1)) + "\n"
    return "A first test of ff8 on a console\n\n" + text + "Built from:\n\n" + "".join("- %s\n" % line for line in build)


def runs_instructions():
    """The README's section on runs for a computer, from its first step on."""
    text = open(README).read()
    text = text[text.index(RUNS_SECTION) + len(RUNS_SECTION):]
    return "Runs of ff8 on a console, from a Mac\n\n" + text[text.index("**What you need"):text.index("\n### ")]


def pack(args):
    program = open(PROGRAM, "rb").read()
    sha = hashlib.sha256(program).hexdigest()[:12]
    build = ["ff8.3dsx %s" % sha, "ff8-decomp %s" % commit(ROOT), "psyz %s" % commit(os.path.join(ROOT, "port", "psyz"))]
    saves = read_saves(args)
    files = {
        "ff8.3dsx": program,
        "READ ME.txt": instructions(build + args.note, saves).encode(),
        "psxrel.bin": open(make_psxrel(PROGRAM), "rb").read(),
        "build.txt": "".join(line + "\n" for line in build + args.note).encode(),
        "PUT DISC 1 HERE.txt": DISC_NOTE.encode(),
    }
    tests = os.path.join(ROOT, "port", "scenarios", "console")
    for name in sorted(os.listdir(tests)):
        if not re.fullmatch(r"\d[A-Za-z0-9 ()-]*\.txt", name):
            sys.exit("%s: \"Update from a phone\" refuses a kit with such a name (port/runtime/3ds/kit.c)" % name)
        files["tests/" + name] = open(os.path.join(tests, name), "rb").read()
    for name, data, _ in saves:
        files["bu10/" + name] = data
    files = {FOLDER + name: data for name, data in files.items()}
    for name in MAC_FILES:
        files["mac/" + name] = open(os.path.join(ROOT, name), "rb").read()
    files["mac/runs.txt"] = RUNS_LIST.encode()
    files["mac/READ ME.txt"] = runs_instructions().encode()
    files["mac/restart/boot.3dsx"] = open(BOOT, "rb").read()
    os.makedirs(args.out, exist_ok=True)
    path = os.path.join(args.out, "ff8-console-kit.zip")
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in files.items():
            z.writestr(name, data)
            print("%9d %s" % (len(data), name))
    elf = os.path.join(args.out, "ff8-%s.elf" % sha)
    shutil.copy(os.path.splitext(PROGRAM)[0] + ".elf", elf)
    print("%s (%d bytes), and %s to look addresses up" % (path, os.path.getsize(path), elf))


# The path to Balamb Garden, where the player stands 10 units inside the exit to the next room. He walks away from it,
# then through it, then back. Each step is its name, the pads, the vblank to look at, and the rooms he comes to in it.
EXIT_FIXTURE = "kind=field\nfield=161\nx=0\ny=5343\ntriangle=4\nfacing=0\nseed=1\n"
EXIT_STEPS = [
    ("away from the exit", ["150:0x4000", "164:0"], 390, [161]),
    ("through the exit", ["400:0x1000", "460:0"], 750, [162]),
    ("back", ["760:0x4000", "1000:0"], 1260, [161]),
]


def check(args):
    path = os.path.join(args.out, "ff8-console-kit.zip")
    with zipfile.ZipFile(path) as z:
        for name, built in (("ff8.3dsx", PROGRAM), ("psxrel.bin", make_psxrel(PROGRAM))):
            if z.read(FOLDER + name) != open(built, "rb").read():
                sys.exit("%s has another %s than %s: pack it again" % (path, name, built))
    out = os.path.join(args.out, "check")
    os.makedirs(out, exist_ok=True)
    fixture = os.path.join(out, "exit.txt")
    with open(fixture, "w") as f:
        f.write(EXIT_FIXTURE)
    run = [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--disc", args.check, "--program", PROGRAM,
           "--scenario", fixture, "--out", out,
           "--disc-speed", "100000"]  # in the background, as when a person plays, and faster than any card
    for number, (_, pads, vblank, _) in enumerate(EXIT_STEPS):
        run += [word for pad in pads for word in ("--pad", pad)] + ["--frame", "%d:step%d" % (vblank, number)]
    ran = subprocess.run(run).returncode == 0
    log_path = os.path.join(out, "game.log")
    log = open(log_path, errors="replace").read() if os.path.exists(log_path) else ""
    scratchpad = re.search(r"scratchpad at 0x([0-9a-f]+)", log)
    wrong = []
    if not ran:
        wrong.append("the run didn't get to its end")
    if not scratchpad or int(scratchpad.group(1), 16) % 0x400:
        wrong.append("the scratchpad is at %s, not at a multiple of 1 KiB" % (scratchpad.group(1) if scratchpad else "?"))
    for (name, _, _, expected), part in zip(EXIT_STEPS, re.split(r"^frame: vblank .*", log, flags=re.M)):
        rooms = [int(room) for room in re.findall(r"^field: room (\d+)", part, re.M)]
        if rooms != expected:
            wrong.append("walking %s, the player came to rooms %s, not %s" % (name, rooms, expected))
    for line in wrong:
        print("not fit to send: " + line)
    if wrong:
        sys.exit(1)
    print("%s: the exit and the way back work, and the scratchpad is at 0x%s" % (path, scratchpad.group(1)))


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
        if not line.startswith(("fatal: ", "hang: ")):
            continue
        print(line)
        found = re.findall(r"(?:pc|lr) ([0-9a-f]{8})", line)
        if line.split()[1] == "calls":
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
    ap.add_argument("--save", action="append", default=[], metavar="FILE=TEXT",
                    help="put this save on the kit's second memory card, and TEXT in its instructions")
    ap.add_argument("--check", metavar="DISC", help="walk through a field exit and back with the packed program")
    ap.add_argument("--lookup", metavar="LOG")
    ap.add_argument("--elf")
    args = ap.parse_args()
    if args.lookup:
        lookup(args)
    elif args.check:
        check(args)
    else:
        pack(args)


if __name__ == "__main__":
    main()
