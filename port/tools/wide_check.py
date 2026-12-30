#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Look for seams in battles in widescreen (port/runtime/wide.c), on the host.

    wide_check.py --disc DISC [--every FRAMES] [--count N] [--jobs N] [--out DIR] [--battle N] --effects N,N-N,...
    wide_check.py --disc DISC [--from VBLANK] ... FIXTURE...

With --effects it plays --battle (default 40) for each of these battle effects, in place of the monsters' own (effect_compare.py), and
takes a picture every --every frames of the battle (default 4 of its 15 a second) from where the effect starts to its end, but at most
--count (default 120). A FIXTURE is a battle, with buttons at random, from --from (default 200) on.

Each picture is scored for a line along the edges of the PS1's picture, which is the middle of the larger one: how much more neighbours
differ there than a pixel further in or out, in the worst stretch of 24 pixels. And the middle has to be what the PS1's picture has in
the same run, which the program counts for each picture. Nothing here fails: a person looks at each high score. For that OUT/NAME.png has the
worst --worst (default 4) pictures of each, with marks beside the edges, and OUT/scores.txt a line for each, the highest first.

Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys

import numpy as np
from PIL import Image

from effect_compare import MONSTERS_ONLY, PARTY, VBLANKS_A_FRAME

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LEFT, TOP, W, H = 40, 12, 320, 216
STRETCH = 24


def numbers(text):
    for part in filter(None, text.split(",")):
        ends = [int(n) for n in part.split("-")]
        yield from range(ends[0], ends[-1] + 1)


def edge_score(a):
    """a: the rows across an edge, two pixels on either side of it, by how long the edge is, by colour."""
    steps = np.abs(np.diff(a.astype(np.int32), axis=0)).max(axis=2)
    # by how much the step at the edge is larger than its neighbours'
    more = steps[1] - np.maximum(steps[0], steps[2])
    sums = np.convolve(more, np.ones(STRETCH), "valid") / STRETCH
    return float(sums.max())


def score(p):
    """The highest for the four edges, and which one that is."""
    across = np.transpose(p, (1, 0, 2))
    found = {
        "left": edge_score(across[LEFT - 2:LEFT + 2]), "right": edge_score(across[LEFT + W - 2:LEFT + W + 2]),
        "top": edge_score(p[TOP - 2:TOP + 2]), "bottom": edge_score(p[TOP + H - 2:TOP + H + 2])}
    return max((v, k) for k, v in found.items())


def marked(p):
    """The picture with a border that says where the edges are."""
    h, w = p.shape[:2]
    out = np.zeros((h + 8, w + 8, 3), np.uint8)
    out[4:-4, 4:-4] = p
    for x in (LEFT, LEFT + W):
        out[:3, 4 + x - 1:4 + x + 1] = out[-3:, 4 + x - 1:4 + x + 1] = 255
    for y in (TOP, TOP + H):
        out[4 + y - 1:4 + y + 1, :3] = out[4 + y - 1:4 + y + 1, -3:] = 255
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--effects", default="")
    ap.add_argument("--battle", type=int, default=40)
    ap.add_argument("--every", type=int, default=4)
    ap.add_argument("--count", type=int, default=120)
    ap.add_argument("--from", type=int, default=200, dest="start")
    ap.add_argument("--seed", type=int, default=5)
    ap.add_argument("--worst", type=int, default=4)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--extras", default="wide")
    ap.add_argument("--out", default="build/port/wide")
    ap.add_argument("fixture", nargs="*")
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    if not args.fixture and not args.effects:
        ap.error("no fixture and no effect")

    def program(fixture, log, extra):
        command = [os.path.join(ROOT, "build/port/host/ff8"), "--disc", os.path.abspath(args.disc), "--psxrel",
                   os.path.join(ROOT, "build/port/psxrel.bin"), "--software", "--no-wait", "--lower", "--extras", args.extras,
                   "--scenario", fixture] + extra
        with open(log, "w") as f:
            try:
                subprocess.run(command, cwd=os.path.dirname(log), stdout=f, stderr=subprocess.STDOUT, timeout=args.seconds)
            except subprocess.TimeoutExpired:
                f.write("\nout of time\n")
        return open(log, errors="replace").read()

    def play(job):
        name, fixture = job
        folder = os.path.join(out, name)
        shutil.rmtree(folder, ignore_errors=True)
        os.makedirs(folder)
        extra = []
        begin, last = args.start, args.start + VBLANKS_A_FRAME * args.every * args.count
        if fixture is None:
            fixture = os.path.join(folder, "fixture.txt")
            with open(fixture, "w") as f:
                f.write("kind=battle\nbattle=%d\n%seffect=%d\n%s" % (args.battle, PARTY, int(name), MONSTERS_ONLY))
            log = program(fixture, os.path.join(folder, "find.log"), ["--frames", "6000"])
            start = re.search(r"^effect: number %d loads at.*\n(?:.*\n)*?effect: it starts in frame \d+, at vblank (\d+)" % int(name),
                              log, re.M)
            if not start:
                return name, None, "it never started"
            begin = int(start.group(1)) + 1
            end = re.search(r"effect: it ends in frame \d+, at vblank (\d+)", log[start.end():])
            last = min(begin + VBLANKS_A_FRAME * args.every * args.count, int(end.group(1)) if end else 6000)
        else:
            extra = ["--pad-random", str(args.seed)]
        vblanks = range(begin, last, VBLANKS_A_FRAME * args.every)
        for v in vblanks:
            extra += ["--frame", "%d:%d.ppm" % (v, v)]
        log = program(os.path.abspath(fixture), os.path.join(folder, "port.log"), extra + ["--frames", str(last + 4)])
        found = []
        for v in vblanks:
            path = os.path.join(folder, "%d.ppm" % v)
            if not os.path.exists(path):
                break
            p = np.asarray(Image.open(path))
            if p.shape == (240, 400, 3):
                found.append(score(p) + (v,))
        if not found:
            return name, None, "no wide pictures (%s)" % folder
        found.sort(reverse=True)
        rows = [marked(np.asarray(Image.open(os.path.join(folder, "%d.ppm" % v)))) for _, _, v in found[:args.worst]]
        Image.fromarray(np.concatenate(rows, axis=1)).save(os.path.join(out, name + ".png"))
        middle = [int(n) for n in re.findall(r"400x240, (\d+) pixels of the middle differ", log)]
        text = "%5.1f %-6s of %3d pictures, %s; the middle differs in %d, by %d pixels at most%s" % (
            found[0][0], found[0][1], len(found), " ".join("%.0f@%d" % (s, v) for s, _, v in found[1:args.worst]),
            sum(n > 0 for n in middle), max(middle, default=0), "; it stopped" if "fatal" in log or "out of time" in log else "")
        for v in vblanks:
            path = os.path.join(folder, "%d.ppm" % v)
            if os.path.exists(path):
                os.remove(path)
        return name, found[0][0], text

    jobs = [("%03d" % e, None) for e in numbers(args.effects)]
    jobs += [(os.path.splitext(os.path.basename(f))[0], f) for f in args.fixture]
    results = []
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(play, job) for job in jobs]):
            results.append(done.result())
            print("%s: %s" % (results[-1][0], results[-1][2]), flush=True)
    results.sort(key=lambda r: -(r[1] if r[1] is not None else 1000))
    with open(os.path.join(out, "scores.txt"), "w") as f:
        f.write("".join("%s: %s\n" % (name, text) for name, _, text in results))


if __name__ == "__main__":
    sys.exit(main())
