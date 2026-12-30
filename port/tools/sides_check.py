#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the soft sides of the 3DS's upper screen (port/runtime/sides.c) in Azahar, with and without them.

    sides_check.py --disc DISC [--at VBLANK]... [--jobs N] [--out DIR] FIXTURE...

Plays each fixture three times to the same vblanks: in Azahar with black sides, in Azahar with soft ones, and on the host, which
works the soft ones out in a way of its own (--screens, port/runtime/host/sides.c). It fails when

- the sides aren't black without them, or the picture between them isn't the same with them,
- a pixel of the soft ones is more than LIMIT of 255 from the host's, on the average of the 8 by 8 pixels around it.

DIR/FIXTURE-VBLANK.png has the three, the host's last. Pictures that move differ a little, since Azahar's window shows a vblank or
two later than the one asked for. Needs numpy and Pillow. Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import os
import subprocess
import sys

import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
WIDTH, HEIGHT = 400, 240
LIMIT = 8


def run(command, log):
    with open(log, "wb") as f:
        return subprocess.run(command, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode


def read_screens(path):
    data = open(path, "rb").read()
    size = WIDTH * HEIGHT * 3
    head = len(b"P6\n400 240\n255\n")
    count = len(data) // (size + head)
    return np.frombuffer(data[:count * (size + head)], np.uint8).reshape(count, size + head)[:, head:].reshape(count, HEIGHT, WIDTH, 3)


def around(at, size):
    """The first and the last of a picture's rows or columns, from which of them it covers."""
    there = np.flatnonzero(at)
    return (there[0], there[-1] + 1) if len(there) else (0, size)


def check(args, fixture):
    name = os.path.splitext(os.path.basename(fixture))[0]
    base = os.path.join(args.out, name)
    os.makedirs(base, exist_ok=True)
    screens = os.path.join(base, "host.ppms")
    azahar = [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--disc", args.disc, "--scenario", fixture]
    shots = [word for at in args.at for word in ("--frame", str(at))]
    host = [os.path.join(ROOT, "build", "port", "host", "ff8"), "--software", "--no-wait", "--disc", args.disc, "--scenario", fixture,
            "--extras", "sides", "--frames", str(max(args.at) + 1), "--screens", "%d-%d:%s" % (min(args.at), max(args.at), screens)]
    commands = [azahar + shots + ["--extras", "original", "--out", os.path.join(base, "black")],
                azahar + shots + ["--extras", "sides", "--out", os.path.join(base, "soft")], host]
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        codes = list(pool.map(run, commands, (os.path.join(base, n + ".log") for n in ("black", "soft", "host"))))
    if any(codes):
        return "%s: ended with %s, see %s" % (name, codes, base), True
    said, bad = [], False
    reference = read_screens(screens)
    for at in args.at:
        black, soft = (np.asarray(Image.open(os.path.join(base, kind, "%d.window.png" % at)).convert("RGB"))[:HEIGHT] for kind in ("black", "soft"))
        theirs = reference[at - min(args.at)]
        left, right = around(black.any((0, 2)), WIDTH)
        top, bottom = around(black.any((1, 2)), HEIGHT)
        left, right = min(left, WIDTH - right), max(right, WIDTH - left)
        top, bottom = min(top, HEIGHT - bottom), max(bottom, HEIGHT - top)
        inside = np.zeros((HEIGHT, WIDTH), bool)
        inside[top:bottom, left:right] = True
        changed = int((black != soft).any(2)[inside].sum())
        apart = np.where(inside[..., None], 0, soft.astype(int) - theirs)
        apart = np.abs(apart.reshape(HEIGHT // 8, 8, WIDTH // 8, 8, 3).mean((1, 3)))
        light = soft[~inside].mean() if (~inside).any() else 0
        failed = changed > 0 or apart.max() > LIMIT
        bad |= failed
        said.append("%s %d: picture %dx%d, %d of its pixels changed, sides %.0f bright, at most %.1f from the host's%s"
                    % (name, at, right - left, bottom - top, changed, light, apart.max(), "  <-- look" if failed else ""))
        Image.fromarray(np.concatenate([black, soft, theirs])).save(os.path.join(args.out, "%s-%d.png" % (name, at)))
    return "\n".join(said), bad


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--at", type=int, action="append")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "sides"))
    ap.add_argument("fixture", nargs="+")
    args = ap.parse_args()
    args.disc, args.out, args.at = os.path.abspath(args.disc), os.path.abspath(args.out), sorted(args.at or [100, 300])
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(lambda fixture: check(args, os.path.abspath(fixture)), args.fixture))
    for said, _ in results:
        print(said)
    sys.exit(any(bad for _, bad in results))


if __name__ == "__main__":
    main()
