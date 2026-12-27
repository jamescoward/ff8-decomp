#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Play a battle effect in the host program and in the PS1 emulator, and put their pictures next to each other.

    effect_compare.py --disc DISC.cue [--battle N] [--every FRAMES] [--count N] [--start FRAME] [--natural]
                      [--fixture FILE] [--seconds N] [--jobs N] [--out build/port/effects] EFFECT...

It needs the emulator (bash tools/emu/setup.sh) and psxrel.bin. Both play a battle (9 by default) from the same
fixture, with the effect in place of every action of the monsters (effect= in port/runtime/scenario.c), or, with
--natural, in place of nothing: then --fixture has to be a fight in which the effect shows. From the frame in which the
effect starts it takes a picture every --every frames of the battle (15 a second), --count in all. The PS1 takes longer to
load an effect, so the frames count from its start in each.

For each effect it writes OUT/N.png, with the port's pictures above the PS1's, and prints how many pixels differ in
each pair by more than two steps of the 32 a colour has. A person has to look: the fight around the effect can be a
frame apart, and an effect that takes its random numbers from the game's own shows them elsewhere.

Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import glob
import os
import re
import shutil
import sys

import ram_compare
from azahar import read_ppm, write_png

ROOT = ram_compare.ROOT
sys.path.insert(0, os.path.join(ROOT, "tools", "emu"))
from run import rgb_rows  # noqa: E402

PARTY = "kit=3\nparty1=3\nparty2=1\nseed=5\n"
VBLANKS_A_FRAME = 4
COLUMNS = 6
STEP = 8  # of the 256 of a channel: the PS1 has 32
MONSTERS_ONLY = "effect_monsters=1\n"


def host(args, fixture, out, extra, log):
    command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario", fixture]
    ram_compare.run(command + extra, os.path.join(out, log), args.seconds, cwd=out)
    return open(os.path.join(out, log), errors="replace").read()


def differ(a, b):
    """The share of pixels of two rows-of-RGB pictures of the same size with a channel more than two steps apart."""
    count = 0
    for i in range(0, len(a), 3):
        if any(abs(a[i + c] - b[i + c]) > 2 * STEP for c in range(3)):
            count += 1
    return 100.0 * count / (len(a) // 3)


def sheet(path, pairs):
    """Each row has COLUMNS of the port's pictures and then the PS1's below them."""
    w, h = pairs[0][0][0], pairs[0][0][1]
    rows = []
    for first in range(0, len(pairs), COLUMNS):
        for side in (0, 1):
            pictures = [pair[side][2] for pair in pairs[first:first + COLUMNS]]
            pictures += [b"\0" * (w * h * 3)] * (COLUMNS - len(pictures))
            for y in range(h):
                rows.append(b"\xff\xff\xff".join(p[y * w * 3:(y + 1) * w * 3] for p in pictures))
        rows.append(b"\xff" * len(rows[-1]))
    write_png(path, len(rows[0]) // 3, len(rows), b"".join(rows))


def compare(args, effect):
    out = os.path.join(args.out, str(effect))
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, "shots"))
    fixture = os.path.join(out, "fixture.txt")
    text = open(args.fixture).read() if args.fixture else "kind=battle\nbattle=%d\n%s" % (args.battle, PARTY)
    with open(fixture, "w") as f:
        f.write(text + ("" if args.natural else "effect=%d\n%s" % (effect, MONSTERS_ONLY)))
    offsets = [args.start + i * args.every for i in range(args.count)]

    log = host(args, fixture, out, ["--scenario-pokes", "pokes", "--frames", str(args.vblanks)], "port.log")
    start = re.search(r"^effect: number %d loads at.*\n(?:.*\n)*?effect: it starts in frame \d+, at vblank (\d+)" % effect,
                      log, re.M)
    if not start:
        return effect, "it never started in the port (%s)" % os.path.join(out, "port.log")
    note = re.search(r"^effect: it calls (\S+), which has no C yet", log[start.start():], re.M)
    shots = ["--frame=%d:%d.ppm" % (int(start.group(1)) + VBLANKS_A_FRAME * o + 1, o) for o in offsets]
    extra = [word for shot in shots for word in shot.split("=")]
    host(args, fixture, out, extra + ["--frames", str(int(start.group(1)) + VBLANKS_A_FRAME * offsets[-1] + 8)], "port2.log")

    env = dict(os.environ, EMU_SCENARIO=os.path.join(out, "pokes"), EMU_SHOTS=os.path.join(out, "shots"),
               EMU_MARK=",".join(ram_compare.signature_of(*mark[:2]) + " 0" for mark in ram_compare.MARKS.values()),
               EMU_SEED_AT=",".join(ram_compare.signature_of("battle", func) for func in ram_compare.SEEDS["battle"]),
               EMU_EFFECT_SHOTS="%d %s" % (effect, ",".join(map(str, offsets))))
    last = os.path.join(out, "shots", "f%05d.raw" % offsets[-1])
    ram_compare.run_emulator([ram_compare.EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu",
                              "-memcard1=" + os.path.join(out, "card.mcd"), "-iso", args.disc, "-run", "-interpreter",
                              "-debugger", "-dofile", os.path.join(ROOT, "tools", "emu", "scenario.lua")],
                             os.path.join(out, "ps1.log"), args.seconds, env, out, last)
    sizes = dict((int(m.group(1)), (int(m.group(2)), int(m.group(3)))) for m in re.finditer(
        r"SHOT f(\d+) (\d+) (\d+)", open(os.path.join(out, "ps1.log"), errors="replace").read()))
    pairs, shares = [], []
    for o in offsets:
        path = os.path.join(out, "%d.ppm" % o)
        port = read_ppm(path) if os.path.exists(path) else None
        if port is None or o not in sizes:
            break
        w, h = sizes[o]
        rows = rgb_rows(open(os.path.join(out, "shots", "f%05d.raw" % o), "rb").read(), w, h)
        cw, ch = min(w, port[0]), min(h, port[1])
        ps1 = b"".join(bytes(r[:cw * 3]) for r in rows[:ch])
        mine = b"".join(port[2][y * port[0] * 3:(y * port[0] + cw) * 3] for y in range(ch))
        pairs.append(((cw, ch, mine), (cw, ch, ps1)))
        shares.append("%.1f" % differ(mine, ps1))
    if not pairs:
        return effect, "no pictures of both (%s)" % out
    path = os.path.join(args.out, "%d.png" % effect)
    sheet(path, pairs)
    for raw in glob.glob(os.path.join(out, "shots", "*.raw")):
        os.remove(raw)
    return effect, "%s%% of the pixels differ, %s%s" % (
        " ".join(shares), path, ", the port stops at %s" % note.group(1) if note else "")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--battle", type=int, default=9)
    ap.add_argument("--every", type=int, default=10)
    ap.add_argument("--count", type=int, default=12)
    ap.add_argument("--start", type=int, default=2)
    ap.add_argument("--natural", action="store_true")
    ap.add_argument("--fixture")
    ap.add_argument("--vblanks", type=int, default=6000, help="how long the port looks for the effect")
    ap.add_argument("--seconds", type=int, default=240)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build", "port", "psxrel.bin"))
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "effects"))
    ap.add_argument("effects", nargs="+", type=int, metavar="EFFECT")
    args = ap.parse_args()
    if args.natural and not args.fixture:
        ap.error("--natural needs --fixture")
    args.disc, args.out, args.program, args.psxrel = map(os.path.abspath, (args.disc, args.out, args.program, args.psxrel))
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(compare, args, e) for e in args.effects]):
            effect, result = done.result()
            failed += "differ" not in result
            print("effect %d: %s" % (effect, result), flush=True)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
