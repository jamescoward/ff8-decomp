#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check that three times the speed (port/runtime/speed.c) changes nothing in what the game does, and that no random encounters come without them.

    speed_check.py --disc DISC [--frames N,N,...] [--seeds N] [--jobs N] [--out DIR] FIXTURE...

Each fixture runs twice on the host, with a tap on the button for the speed and without, once as it is and then --seeds times (default 2) with
buttons at random, the same in both. At each frame of --frames (default 300,900,1800), which are the game's own, all that a save has must be
the same, to the byte, and so must be all else in the game's memory but for what NOT_THE_SAME lists, each with its reason.
The fast run also has to leave out pictures. Exits with 1 otherwise, and says what differs.

With --quiet, each fixture runs without random encounters in the place of that, and with them: the second must come to a battle and the first
must not. With --story a battle must come in both, since the fixture's own story has one: there random buttons go through the scene before it.
"""
import argparse
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ram_diff  # noqa: E402

GAME_STATE, GAME_STATE_SIZE = 0x77378, 0x13A0  # g_gameState (include/gamestate.h)
KERNEL = 0x10000  # below it PSY-Z has its own buffers, and lists that the port draws
TAP = ["--touch", "200:290,228", "--touch", "204:off"]  # a battle has to be there first
# Where drawNumber has the digits of the number that it draws, and a battle's windows, each with whether it is to be drawn again.
NOT_THE_SAME = re.compile(r"^(D_80083908|D_80102E78)$")
BATTLE_LISTS = range(0xFB458, 0x102C60)  # what a battle draws over its picture at each vblank goes by the picture that is shown


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--frames", default="300,900,1800")
    ap.add_argument("--seeds", type=int, default=2)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="build/port/speed")
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--story", action="store_true")
    ap.add_argument("fixture", nargs="+")
    args = ap.parse_args()
    if args.story:
        args.quiet = True
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    frames = args.frames.split(",")
    program = os.path.join(ram_diff.ROOT, "build", "port", "host", "ff8")
    syms = ram_diff.program_symbols(program)
    owners = {kind: ram_diff.Owners(syms, syms["psx_ram"], ram_diff.names_of(program, [kind, "menumain"])) for kind in ("field", "world", "battle")}

    def run(job):
        which, fixture, seed = job
        stem = os.path.join(out, "%s-%s-%d" % (os.path.basename(fixture)[:-4], seed, which))
        command = [program, "--disc", os.path.abspath(args.disc), "--psxrel", os.path.join(ram_diff.ROOT, "build", "port", "psxrel.bin"),
                   "--software", "--no-wait", "--scenario", os.path.abspath(fixture)]
        if args.quiet:
            command += ["--frames", frames[-1]] + (["--extras", "encounters"] if which else [])
        else:
            command += ["--extras", "speed,map"] + (TAP if which else [])
            for frame in frames:
                command += ["--ram-at", "%s:%s-%s.ram" % (frame, stem, frame)]
        if seed or args.story:
            command += ["--pad-random", str(seed or 1)]
        with open(stem + ".log", "w") as log:
            subprocess.run(command, cwd=out, stdout=log, stderr=subprocess.STDOUT, timeout=600)
        with open(stem + ".log", errors="replace") as log:
            return stem, log.read()

    runs = [(f, s) for f in args.fixture for s in range(args.seeds + 1)]
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        done = list(pool.map(run, [(w, f, s) for f, s in runs for w in (0, 1)]))
    bad = 0
    for i, (fixture, seed) in enumerate(runs):
        (slow, slow_log), (fast, fast_log) = done[2 * i:2 * i + 2]
        with open(fixture) as f:
            kind = re.search(r"^kind=(\w+)", f.read(), re.M).group(1)
        what = "%s, %s" % (os.path.basename(fixture), "seed %d" % seed if seed else "no buttons")
        if args.quiet:
            battles = ["bin/battle/battle.ovl" in log for log in (slow_log, fast_log)]
            print("%s: a battle %s, and without random ones %s" % (what, *("came" if b else "didn't come" for b in battles)))
            bad += battles != [True, args.story]
            continue
        if "speed: three times" not in fast_log:
            print("%s: the button did nothing" % what)
            bad += 1
        for frame in frames:
            paths = ["%s-%s.ram" % (stem, frame) for stem in (slow, fast)]
            there = [os.path.exists(p) for p in paths]
            if not all(there):
                print("%s, frame %s: %s" % (what, frame, "neither run got there" if not any(there) else "only one of them got there"))
                bad += any(there)
                continue
            a, b = (open(p, "rb").read() for p in paths)
            found, battle = {}, "bin/battle/battle.ovl" in fast_log
            if a[GAME_STATE:GAME_STATE + GAME_STATE_SIZE] != b[GAME_STATE:GAME_STATE + GAME_STATE_SIZE]:
                found["THE SAVE"] = 1
            for at, (x, y) in enumerate(zip(struct.iter_unpack("<I", a), struct.iter_unpack("<I", b))):
                if at >= KERNEL // 4 and x != y and not (battle and at * 4 in BATTLE_LISTS):
                    name = owners[kind].name(at * 4).split("+")[0]
                    if not NOT_THE_SAME.match(name):
                        found[name] = found.get(name, 0) + 1
            print("%s, frame %s: %s" % (what, frame, " ".join("%s:%d" % x for x in found.items()) or "the same"))
            bad += bool(found)
            for p in paths:
                os.remove(p)
    sys.exit(bad != 0)


if __name__ == "__main__":
    main()
