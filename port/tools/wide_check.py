#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Look for seams in battles in widescreen (port/runtime/wide.c), on the host.

    wide_check.py --disc DISC [--every FRAMES] [--count N] [--jobs N] [--out DIR] [--battle N] [--lost] --effects N,N-N,...
    wide_check.py --disc DISC [--from VBLANK] ... FIXTURE...

With --effects it plays --battle (default 40) for each of these battle effects, in place of the monsters' own (effect_compare.py), and
takes a picture every --every frames of the battle (default 4 of its 15 a second) from where the effect starts to its end. One of a Guardian
Force goes in place of the one in port/scenarios/battle_summon.txt. A FIXTURE is a battle, with buttons at random: --count (default 120)
pictures from vblank --from (default 200) on.

Each picture is scored for a line along the edges of the PS1's picture, which is the middle of the larger one: how much more neighbours
differ there than a pixel further in or out, in the worst stretch of 24 pixels. And the middle has to be what the PS1's picture has in
the same run, which the program counts for each picture. Nothing here fails: a person looks at each high score. For that OUT/NAME.png has the
worst --worst (default 4) pictures of each, with marks beside the edges, and OUT/scores.txt a line for each, the highest first.

A sky, clouds or a tunnel that covers the PS1's picture and ends before the larger one's edges makes ragged holes there but no line. The
program finds those (port/runtime/host/wide_gaps.c), and they are in OUT/gaps.txt: how many of the 1500 squares of 4 by 4 pixels around
the old picture are bare at the worst moment, for each texture page and palette. OUT/NAME.gaps.png has the pictures nearest to the worst.
Look at each: another picture may lie behind the holes, or the scene may end there on purpose.

A model or an effect that loses a piece beside the PS1's picture, because the game leaves out what is wholly outside of that, makes no line and
no such hole. With --lost each is played twice more, with the scene moved so that what was beside one side or the other lies within the
old picture, and the pictures are compared. OUT/lost.txt has how much more of the new sides differs than of the middle, in percent, and
OUT/NAME.lost.png the worst pictures, above the same place in the moved scene. What isn't part of the scene doesn't move, so look here too.

Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import glob
import os
import re
import shutil
import subprocess
import sys
import time

import numpy as np
from PIL import Image

import ff8bins
from effect_compare import MONSTERS_ONLY, PARTY, VBLANKS_A_FRAME

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LEFT, TOP, W, H = 40, 12, 320, 216
STRETCH = 24


def shots(folder, vblanks):
    return [word for v in vblanks for word in ("--frame", "%d:%s" % (v, os.path.join(folder, "%d.ppm" % v)))]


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


def lost(p, q, x, y):
    """How much of what is beside the PS1's picture in p is missing, when q has the scene moved by x, y (each to one side only)."""
    h, w = p.shape[:2]
    a = p[max(0, -y):h - max(0, y), max(0, -x):w - max(0, x)].astype(np.int32)
    b = q[max(0, y):h - max(0, -y), max(0, x):w - max(0, -x)].astype(np.int32)
    differs = np.abs(a - b).max(axis=2) > 64
    beside = np.zeros(differs.shape, bool)
    if x < 0:
        beside[:, -LEFT:] = True
    else:
        beside[:, :LEFT] = True
    if y < 0:
        beside[-TOP:] = True
    else:
        beside[:TOP] = True
    return 100 * float(differs[beside].mean() - differs[~beside].mean())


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
    ap.add_argument("--lost", action="store_true")
    ap.add_argument("--program", default=os.path.join(ROOT, "build/port/host/ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build/port/psxrel.bin"))
    ap.add_argument("--out", default="build/port/wide")
    ap.add_argument("fixture", nargs="*")
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    if not args.fixture and not args.effects:
        ap.error("no fixture and no effect")
    # Those of the Guardian Forces run there, and the battle starts them another way.
    summons = {name for name, b in ff8bins.binaries().items() if b.vram == 0x80190000}

    def program(fixture, log, extra, ended=None):
        """Runs the program until it ends, or until its log has what ended matches, and returns the log."""
        command = [os.path.abspath(args.program), "--disc", os.path.abspath(args.disc), "--psxrel",
                   os.path.abspath(args.psxrel), "--software", "--no-wait", "--lower", "--extras", args.extras,
                   "--scenario", fixture, "--wide-gaps"] + extra
        until = time.monotonic() + args.seconds
        with open(log, "w") as f:
            process = subprocess.Popen(command, cwd=os.path.dirname(log), stdout=f, stderr=subprocess.STDOUT)
            while process.poll() is None:
                time.sleep(0.2)
                if time.monotonic() > until or (ended and ended.search(open(log, errors="replace").read())):
                    process.kill()
        return open(log, errors="replace").read()

    def play(job):
        name, fixture = job
        folder = os.path.join(out, name)
        shutil.rmtree(folder, ignore_errors=True)
        os.makedirs(folder)
        step = VBLANKS_A_FRAME * args.every
        log_file = os.path.join(folder, "port.log")
        if fixture:
            vblanks = range(args.start, args.start + step * args.count, step)
            ended, extra = None, ["--pad-random", str(args.seed), "--frames", str(vblanks[-1] + 4)]
            log = program(os.path.abspath(fixture), log_file, extra + shots(folder, vblanks))
        else:
            number, fixture = int(name), os.path.join(folder, "fixture.txt")
            summon = "effect_%03d" % number in summons
            text = open(os.path.join(ROOT, "port/scenarios/battle_summon.txt")).read() if summon else (
                "kind=battle\nbattle=%d\n%s%s" % (args.battle, PARTY, MONSTERS_ONLY))
            with open(fixture, "w") as f:
                f.write(text + "effect=%d\n" % number)
            vblanks = range(400, 400 + step * 1000, step)
            starts = r"effect: number %d loads at.*?effect: it starts in frame \d+, at vblank (\d+)" % number
            ended, extra = re.compile(starts + r".*?effect: (it ends in frame|it calls|one the port doesn't have)", re.S), []
            log = program(fixture, log_file, shots(folder, vblanks), ended)
            begun = re.search(starts, log, re.S)
            if not begun:
                return name, None, "it never started"
            if "effect: one the port doesn't have" in log:
                return name, None, "it has no C yet"
            vblanks = [v for v in vblanks if v > int(begun.group(1))]
        found, middle = [], []
        for v, differ in re.findall(r"vblank (\d+) \(400x240, (\d+) pixels of the middle differ", log):
            path = os.path.join(folder, "%s.ppm" % v)
            if int(v) in vblanks and os.path.exists(path) and os.path.getsize(path) == 400 * 240 * 3 + 15:
                found.append(score(np.asarray(Image.open(path))) + (int(v),))
                middle.append(int(differ))
        if not found:
            return name, None, "no wide pictures (%s)" % folder
        count = len(found)
        found.sort(reverse=True)
        rows = [marked(np.asarray(Image.open(os.path.join(folder, "%d.ppm" % v)))) for _, _, v in found[:args.worst]]
        Image.fromarray(np.concatenate(rows, axis=1)).save(os.path.join(out, name + ".png"))
        worst = {}
        for cells, v, material in re.findall(r"wide: gaps of (\d+) cells at vblank (\d+): (page \w+, palette \w+)", log):
            worst[material] = max(worst.get(material, (0, 0)), (int(cells), int(v)))
        largest = sorted(((n, v, material) for material, (n, v) in worst.items()), reverse=True)
        if largest:
            gaps[name] = largest
            taken = sorted({min((abs(int(v) - at), v) for _, _, v in found)[1] for _, at, _ in largest[:args.worst]})
            rows = [marked(np.asarray(Image.open(os.path.join(folder, "%d.ppm" % v)))) for v in taken]
            Image.fromarray(np.concatenate(rows, axis=1)).save(os.path.join(out, name + ".gaps.png"))
        if args.lost:
            worst = []
            for x, y in ((-LEFT, -TOP), (LEFT, TOP)):
                moved = os.path.join(folder, "moved")
                os.makedirs(moved, exist_ok=True)
                program(os.path.abspath(fixture), os.path.join(moved, "port.log"),
                        extra + ["--wide-shift", "%d,%d" % (x, y)] + shots(moved, sorted(v for _, _, v in found)), ended)
                for _, _, v in found:
                    pair = [os.path.join(where, "%d.ppm" % v) for where in (folder, moved)]
                    if all(os.path.exists(path) and os.path.getsize(path) == 400 * 240 * 3 + 15 for path in pair):
                        a, b = (np.asarray(Image.open(path)) for path in pair)
                        worst.append((lost(a, b, x, y), v, np.concatenate((marked(a), marked(b)))))
                shutil.rmtree(moved)
            worst.sort(key=lambda w: -w[0])
            if worst:
                pieces[name] = [w[:2] for w in worst[:args.worst]]
                Image.fromarray(np.concatenate([w[2] for w in worst[:args.worst]], axis=1)).save(os.path.join(out, name + ".lost.png"))
        for path in glob.glob(os.path.join(folder, "*.ppm")):
            os.remove(path)
        cut = re.search(r"effect: it calls (\S+)", log)
        return name, found[0][0], "%5.1f %-6s of %3d pictures, %s; the middle differs in %d, by %d pixels at most%s" % (
            found[0][0], found[0][1], count, " ".join("%.0f@%d" % (s, v) for s, _, v in found[:args.worst]),
            sum(n > 0 for n in middle), max(middle), "; it stops at %s" % cut.group(1) if cut else "")

    jobs = [("%03d" % e, None) for e in numbers(args.effects)]
    jobs += [(os.path.splitext(os.path.basename(f))[0], f) for f in args.fixture]
    results, gaps, pieces = [], {}, {}
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(play, job) for job in jobs]):
            results.append(done.result())
            print("%s: %s" % (results[-1][0], results[-1][2]), flush=True)
    results.sort(key=lambda r: -(r[1] if r[1] is not None else 1000))
    with open(os.path.join(out, "scores.txt"), "w") as f:
        f.write("".join("%s: %s\n" % (name, text) for name, _, text in results))
    if args.lost:
        with open(os.path.join(out, "lost.txt"), "w") as f:
            for name, worst in sorted(pieces.items(), key=lambda item: -item[1][0][0]):
                f.write("%s: %s\n" % (name, " ".join("%.1f@%d" % w for w in worst)))
    with open(os.path.join(out, "gaps.txt"), "w") as f:
        for name, largest in sorted(gaps.items(), key=lambda item: -item[1][0][0]):
            f.write("%s: %s\n" % (name, "; ".join("%d at %d, %s" % found for found in largest)))


if __name__ == "__main__":
    sys.exit(main())
