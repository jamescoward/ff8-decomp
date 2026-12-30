#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the pictures that smoother battles put between the game's (port/runtime/smooth.c), on the host.

    smooth_check.py --disc DISC [--from VBLANK] [--count N] [--seed N] [--worst N] [--jobs N] [--out DIR] FIXTURE...
    smooth_check.py --disc DISC --effects N,N-N,... [--battle N] ...

Each fixture is a battle, played with buttons at random unless it has pad= lines of its own. With --effects it is --battle (default 40) for each of these battle
effects, in place of the monsters' own (effect_compare.py) and from where it starts. It runs twice, with the extra and without, and for each of --count
vblanks (default 600) from --from on (default 200) both pictures are kept. Then:

- where the second run doesn't show a picture between, both must show the same. And psx_ram has to be the same after the last of them. Otherwise this exits with 1.
- each picture between is held against its neighbours. A pixel counts as odd when it is brighter or darker than everything
  within two pixels of it in both of them, by a good margin. The --worst (default 6) are put in OUT/NAME-odd.png, one row for
  each: the game's picture before, the one between, the game's after it, and the odd pixels. Look at those: what moves fast is
  odd too, so there is no number that would be wrong.
"""
import argparse
import concurrent.futures
import os
import re
import subprocess
import sys

import numpy as np
from PIL import Image

from effect_compare import MONSTERS_ONLY, PARTY

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MARGIN = 40
NEAR = 2


def spread(a, pick):
    """The highest or lowest value within NEAR pixels of each."""
    padded = np.pad(a, ((NEAR, NEAR), (NEAR, NEAR), (0, 0)), "edge")
    h, w = a.shape[:2]
    out = a
    for dy in range(2 * NEAR + 1):
        for dx in range(2 * NEAR + 1):
            out = pick(out, padded[dy:dy + h, dx:dx + w])
    return out


def odd(before, between, after):
    high = np.maximum(spread(before, np.maximum), spread(after, np.maximum))
    low = np.minimum(spread(before, np.minimum), spread(after, np.minimum))
    return ((between > high + MARGIN) | (between < low - MARGIN)).any(axis=2)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--from", type=int, default=200, dest="start")
    ap.add_argument("--count", type=int, default=600)
    ap.add_argument("--seed", type=int, default=5)
    ap.add_argument("--worst", type=int, default=6)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="build/port/smooth")
    ap.add_argument("--effects")
    ap.add_argument("--battle", type=int, default=40)
    ap.add_argument("fixture", nargs="*")
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)

    first = {}
    for part in (args.effects or "").split(","):
        numbers = [int(n) for n in part.split("-") if n]
        for effect in range(numbers[0], numbers[-1] + 1) if numbers else ():
            fixture = os.path.join(out, "effect%03d.txt" % effect)
            with open(fixture, "w") as f:
                f.write("kind=battle\nbattle=%d\n%seffect=%d\n%s" % (args.battle, PARTY, effect, MONSTERS_ONLY))
            args.fixture.append(fixture)
            first[fixture] = effect

    def find(fixture):
        """The vblank at which the fixture's effect starts, or None."""
        path = fixture[:-4] + "-find.log"
        with open(path, "w") as log:
            subprocess.run(program(fixture, "original") + ["--frames", "4000"], cwd=out, stdout=log, stderr=subprocess.STDOUT,
                           timeout=600)
        start = re.search(r"^effect: number %d loads at.*\n(?:.*\n)*?effect: it starts in frame \d+, at vblank (\d+)"
                          % first[fixture], open(path, errors="replace").read(), re.M)
        return int(start.group(1)) if start else None

    def program(fixture, extra):
        return [os.path.join(ROOT, "build/port/host/ff8"), "--disc", os.path.abspath(args.disc), "--psxrel",
                os.path.join(ROOT, "build/port/psxrel.bin"), "--software", "--no-wait", "--lower", "--extras", extra,
                "--scenario", os.path.abspath(fixture)] + ([] if fixture in first or "\npad=" in open(fixture).read() else ["--pad-random", str(args.seed)])

    def run(fixture, extra, begin):
        name = os.path.basename(fixture)[:-4]
        stem = os.path.join(out, "%s-%s" % (name, extra))
        # Every vblank's picture goes into a file of its own, for a moment.
        command = program(fixture, extra) + ["--ram-at", "%d:%s.ram" % ((begin + args.count) // 4, stem)]
        for i in range(args.count):
            command += ["--frame", "%d:%s-%04d.ppm" % (begin + i, stem, i)]
        with open(stem + ".log", "w") as log:
            subprocess.run(command, cwd=out, stdout=log, stderr=subprocess.STDOUT, timeout=600)
        pictures = []
        for i in range(args.count):
            path = "%s-%04d.ppm" % (stem, i)
            if not os.path.exists(path):
                break
            pictures.append(np.asarray(Image.open(path)).astype(np.int16))
            os.remove(path)
        ram = open(stem + ".ram", "rb").read() if os.path.exists(stem + ".ram") else None
        return pictures, ram, open(stem + ".log").read()

    def check(fixture):
        name = os.path.basename(fixture)[:-4]
        begin = find(fixture) if fixture in first else args.start
        if begin is None:
            return "%s: it never started" % name, False
        plain, ram, _ = run(fixture, "original", begin)
        smooth, ram_smooth, log = run(fixture, "smooth", begin)
        text, bad, found = [], False, []
        if not plain or len(plain) != len(smooth):
            return "%s: %d pictures without, %d with" % (name, len(plain), len(smooth)), True
        between = {int(v) - begin for v in re.findall(r"frame: vblank (\d+) \(\d+x\d+, between\)", log)}
        others = [i for i in range(len(plain)) if i not in between and not np.array_equal(plain[i], smooth[i])]
        for i in sorted(between):
            end = i
            while end in between:
                end += 1
            if i - 1 in between or i == 0 or end >= len(plain) or not plain[i - 1].shape == smooth[i].shape == plain[end].shape:
                continue
            marks = odd(plain[i - 1], smooth[i], plain[end])
            found.append((int(marks.sum()), begin + i, plain[i - 1], smooth[i], plain[end], marks))
        text.append("%d pictures between, %d of the game's own not as without them" % (len(found), len(others)))
        bad |= len(others) > 0 or not found
        if ram is None or ram_smooth is None:
            text.append("no memory to compare")
        else:
            a, b = (np.frombuffer(r, "<u4")[0x10000 // 4:] for r in (ram, ram_smooth))
            differs = np.nonzero(a != b)[0]
            text.append("memory %s" % ("the same" if not len(differs) else "differs in %d words, the first at 0x%08X" % (
                len(differs), 0x80010000 + int(differs[0]) * 4)))
            bad |= len(differs) > 0
        found.sort(key=lambda f: -f[0])
        rows = [np.concatenate([f[2], f[3], f[4], np.repeat(f[5][:, :, None] * 255, 3, axis=2)], axis=1)
                for f in found[:args.worst]]
        if rows:
            Image.fromarray(np.concatenate(rows).astype(np.uint8)).save(os.path.join(out, name + "-odd.png"))
            text.append("odd pixels " + " ".join("%d@%d" % f[:2] for f in found[:args.worst]))
        text += re.findall(r"smooth: (.*)", log)[-1:]
        return "%s: %s" % (name, "; ".join(text)), bad

    failed = False
    if not args.fixture:
        ap.error("no fixture and no effect")
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for line, bad in pool.map(check, args.fixture):
            print(("FAIL " if bad else "") + line, flush=True)
            failed |= bad
    sys.exit(failed)


if __name__ == "__main__":
    main()
