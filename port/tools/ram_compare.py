#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run a scenario fixture in the host program and in the PS1 emulator, and compare their main RAM
at the same frame of the game (docs/port-plan.md task C8).

    ram_compare.py --disc DISC.cue [--frame N] [--seconds N] [--out build/port/ram]
                   [--program build/port/host/ff8] [--all] FIXTURE

Needs the emulator (bash tools/emu/setup.sh) and the disc as a .cue, which is what it reads.

1. The host program runs the fixture and writes psx_ram at the start of frame N of the fixture's
   mode (--ram-at; MARKS has the default), and the variables the fixture set (--scenario-pokes).
2. The emulator boots the disc, starts a new game the same way, sets the same variables, and
   writes its RAM when it reaches the same frame (tools/emu/scenario.lua). Frames are counted
   by the calls of a function the mode makes once a frame, since the PS1 takes more vblanks
   to load than the port does.
3. port/tools/ram_diff.py compares the two, with port/config/ram_diff.txt and the file beside
   the fixture (NAME.ram_diff.txt) as the differences that are expected.

Exits 1 when a difference is not explained. Everything it writes holds game data and stays in
build/.
"""
import argparse
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
EMU_ATTEMPTS = 3
EMU = os.path.join(ROOT, "emu", "squashfs-root", "usr", "bin", "pcsx-redux")

# For each kind of fixture: the overlay the mode runs in, the function it calls once in each frame,
# where the port's build has port_scenario_frame() (port/config/patches.txt), and the frame to
# compare at. The battle's counts from when its stage shows: while it loads, its frame function
# runs as often as the CPU allows. The world map has read the blocks around the player by frame 39,
# and draws the player's model from about frame 60.
MARKS = {
    "field": ("field", "func_80099180", 300),
    "world": ("world", "func_800A01DC", 200),
    "battle": ("battle", "func_800BAEE8", 80),
}

# The same for what a fixture can go through on its way: the menu, the screen after a battle, and Triple Triad.
OTHER_MARKS = [("menumain", "func_801F1584"), ("main", "flipResultsDisplay"), ("tripletriad", "flipBuffers")]

# The modes where the PS1 sees a button a frame later than the port, so the emulator holds it a frame earlier
# (LEAD in tools/emu/scenario.lua). Triple Triad reads the pad right after a vblank, before the console has asked it.
PAD_LEAD = {"flipBuffers": 1}

# The functions of that overlay that start a random sequence from a vblank count, which the port
# starts from the fixture's seed (port_scenario_seed, port/config/patches.txt).
SEEDS = {"field": [], "world": ["func_8009CCC8", "func_8009C8CC"], "battle": ["func_8009B198"]}


def kind_of(fixture):
    for line in open(fixture):
        m = re.match(r"kind=(\w+)", line)
        if m:
            return m.group(1)
    sys.exit("%s has no kind= line" % fixture)


def run(cmd, log_path, seconds, env=None, cwd=ROOT):
    with open(log_path, "wb") as log:
        try:
            return subprocess.run(cmd, cwd=cwd, env=env, stdout=log, stderr=subprocess.STDOUT,
                                  timeout=seconds).returncode
        except subprocess.TimeoutExpired:
            return None


def signature_of(binary, func):
    """"ADDRESS SIGNATURE" of a function, as tools/emu/scenario.lua takes it."""
    line = subprocess.check_output(
        [sys.executable, os.path.join(ROOT, "tools", "emu", "sigs.py"), binary, "--only", func],
        universal_newlines=True).strip()
    if not line:
        sys.exit("tools/emu/sigs.py doesn't know %s in %s" % (func, binary))
    return " ".join(line.split()[:2])


def run_emulator(cmd, log_path, seconds, env, cwd, result):
    """Now and then PCSX-Redux stops for good on a read from the CD, at the console's start or later. A
    run that hasn't written its RAM after that many seconds is ended and begun again."""
    for attempt in range(EMU_ATTEMPTS):
        run(cmd, log_path, seconds, env, cwd)
        if os.path.exists(result):
            return
        print("the emulator didn't finish (attempt %d of %d)" % (attempt + 1, EMU_ATTEMPTS), flush=True)


def player(path, kind):
    """Where the player stands and looks: in a field the actor's place in 4096ths, its triangle, speed and heading (Actor in
    include/field.h); on the world map the place and the view (D_800C9868, D_800C9770)."""
    data = open(path, "rb").read()
    read = lambda addr, form: struct.unpack_from("<" + form, data, addr & 0x1FFFFF)  # noqa: E731
    if kind == "world":
        return read(0x800C9868, "4i") + read(0x800C9770, "8h")
    actor = read(0x80085224, "I")[0] + 0x264 * read(0x8005F148, "B")[0]
    return read(actor + 0x190, "3i") + read(actor + 0x1FA, "H") + read(actor + 0x1FE, "h") + read(actor + 0x23F, "B")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--frame", type=int, help="the frame to compare at (default: the mode's in MARKS)")
    ap.add_argument("--seconds", type=int, default=240,
                    help="how long the program, and each try of the emulator, may take (a run takes about one minute)")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "ram"))
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--player", action="store_true", help="compare only where the player stands and looks")
    ap.add_argument("--all", action="store_true", help="list the expected differences too")
    ap.add_argument("fixture")
    args = ap.parse_args()

    fixture, disc, out = os.path.abspath(args.fixture), os.path.abspath(args.disc), os.path.abspath(args.out)
    kind = kind_of(fixture)
    if kind not in MARKS:
        sys.exit("no frame to count in a %s yet: the mode needs a port_scenario_frame() call and an "
                 "entry in MARKS" % kind)
    if not os.path.exists(EMU):
        sys.exit("no emulator: bash tools/emu/setup.sh")
    binary, _, frame = MARKS[kind]
    if args.frame is not None:
        frame = args.frame
    name = os.path.splitext(os.path.basename(fixture))[0]
    os.makedirs(out, exist_ok=True)
    path = lambda suffix: os.path.join(out, name + suffix)  # noqa: E731
    for suffix in (".port.bin", ".emu.bin", ".pokes"):
        if os.path.exists(path(suffix)):
            os.remove(path(suffix))

    status = run([args.program, "--disc", disc, "--scenario", fixture, "--scenario-pokes", path(".pokes"),
                  "--ram-at", "%d:%s" % (frame, path(".port.bin"))], path(".port.log"), args.seconds)
    if status != 0 or not os.path.exists(path(".port.bin")):
        sys.stdout.write(open(path(".port.log"), errors="replace").read()[-2000:])
        sys.exit("the host program didn't reach frame %d of %s (%s)" % (
            frame, name, "still running" if status is None else "status %d" % status))

    # The port counts the frames of every mode it goes through, so the emulator has to as well.
    marks = ["%s %d" % (signature_of(*mark[:2]), PAD_LEAD.get(mark[1], 0)) for mark in list(MARKS.values()) + OTHER_MARKS]
    seeds = [signature_of(MARKS[k][0], func) for k in MARKS for func in SEEDS[k]]
    env = dict(os.environ, EMU_SCENARIO=path(".pokes"), EMU_MARK=",".join(marks), EMU_SEED_AT=",".join(seeds),
               EMU_RAM_AT="%d:%s" % (frame, path(".emu.bin")))
    run_emulator([EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu",
                  "-memcard1=" + os.path.join(out, "card.mcd"), "-iso", disc, "-run", "-interpreter", "-debugger",
                  "-dofile", os.path.join(ROOT, "tools", "emu", "scenario.lua")], path(".emu.log"),
                 args.seconds, env, out, path(".emu.bin"))
    if not os.path.exists(path(".emu.bin")):
        sys.stdout.write(open(path(".emu.log"), errors="replace").read()[-2000:])
        sys.exit("the emulator didn't reach frame %d of %s" % (frame, name))

    if args.player:
        port, emu = (player(path(suffix), kind) for suffix in (".port.bin", ".emu.bin"))
        print("%s, frame %d: %s\n  port %s\n  PS1  %s" % (name, frame, "the same" if port == emu else "DIFFERENT", port, emu))
        return port != emu

    explained = [os.path.join(ROOT, "port", "config", "ram_diff.txt")]
    own = os.path.splitext(fixture)[0] + ".ram_diff.txt"
    if os.path.exists(own):
        explained.append(own)
    print("%s, frame %d of the %s:" % (os.path.relpath(fixture), frame, kind), flush=True)
    return subprocess.call(
        [sys.executable, os.path.join(ROOT, "port", "tools", "ram_diff.py"), "--port", path(".port.bin"),
         "--emu", path(".emu.bin"), "--program", args.program,
         "--linkinfo", os.path.join(os.path.dirname(args.program), "gen", "linkinfo.json"),
         "--binaries", binary, "--explained"] + explained + (["--all"] if args.all else []))


if __name__ == "__main__":
    sys.exit(main())
