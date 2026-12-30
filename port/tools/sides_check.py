#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the soft sides of the 3DS's upper screen (port/runtime/sides.c) in Azahar, with and without them.

    sides_check.py --disc DISC [--at VBLANK]... [--jobs N] [--out DIR] FIXTURE...

Plays each fixture three times to the same vblanks: in Azahar with black sides, in Azahar with soft ones, and on the host, which
works the soft ones out in a way of its own (--screens, port/runtime/host/sides.c). It fails when

- the sides aren't black without them,
- a frame that the program read back from the GPU isn't the same with and without them, or the picture on the screen isn't that frame,
- a pixel of the soft ones is more than LIMIT of 255 from the host's, on the average of the 8 by 8 pixels around it.

DIR/FIXTURE-VBLANK.png has the three, the host's last. Needs numpy and Pillow. Everything in --out comes from the game: keep it in build/.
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
NEAR = 3  # the window shows a vblank or two later than the one asked for, and not always by as many


def run(command, log):
    with open(log, "wb") as f:
        return subprocess.run(command, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode


def read_screens(path):
    data = open(path, "rb").read()
    size = WIDTH * HEIGHT * 3
    head = len(b"P6\n400 240\n255\n")
    count = len(data) // (size + head)
    return np.frombuffer(data[:count * (size + head)], np.uint8).reshape(count, size + head)[:, head:].reshape(count, HEIGHT, WIDTH, 3)


def window(base, kind, at):
    return np.asarray(Image.open(os.path.join(base, kind, "%d.window.png" % at)).convert("RGB"))[:HEIGHT]


def frame(base, kind, at):
    return np.asarray(Image.open(os.path.join(base, kind, "%d.png" % at)).convert("RGB"))


def distance(soft, inside, reference):
    apart = np.where(inside[..., None], 0, soft.astype(int) - reference)
    return float(np.abs(apart.reshape(HEIGHT // 8, 8, WIDTH // 8, 8, 3).mean((1, 3))).max())


def check(args, fixture):
    name = os.path.splitext(os.path.basename(fixture))[0]
    base = os.path.join(args.out, name)
    os.makedirs(base, exist_ok=True)
    screens = os.path.join(base, "host.ppms")
    azahar = [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--disc", args.disc, "--scenario", fixture]
    shots = [word for at in args.at for i in range(NEAR + 1) for word in ("--frame", str(at + i))]
    host = [os.path.join(ROOT, "build", "port", "host", "ff8"), "--software", "--no-wait", "--disc", args.disc, "--scenario", fixture,
            "--extras", "sides", "--frames", str(max(args.at) + NEAR + 1), "--screens", "%d-%d:%s" % (min(args.at), max(args.at) + NEAR, screens)]
    commands = [azahar + shots + ["--extras", "original", "--out", os.path.join(base, "black")],
                azahar + shots + ["--extras", "sides", "--out", os.path.join(base, "soft")], host]
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        codes = list(pool.map(run, commands, (os.path.join(base, n + ".log") for n in ("black", "soft", "host"))))
    if any(codes):
        return "%s: ended with %s, see %s" % (name, codes, base), True
    said, bad = [], False
    reference = read_screens(screens)
    for at in args.at:
        black, soft = window(base, "black", at), window(base, "soft", at)
        height, width = frame(base, "black", at).shape[:2]
        left, top = (WIDTH - width) // 2, (HEIGHT - height) // 2
        inside = np.zeros((HEIGHT, WIDTH), bool)
        inside[top:top + height, left:left + width] = True
        near = [at + i for i in range(NEAR + 1)]
        lit = int(black[~inside].any(1).sum())
        # 5 bits a channel, which the screen and the frames that are read back widen in different ways
        shown = max(min(int((screen[inside] >> 3 != frame(base, kind, i).reshape(-1, 3) >> 3).any(1).sum()) for i in near)
                    for kind, screen in (("black", black), ("soft", soft)))
        changed = max(int((frame(base, "black", i) != frame(base, "soft", i)).any(2).sum()) for i in near)
        apart, theirs = min((distance(soft, inside, reference[i - min(args.at)]), i) for i in near)
        theirs = reference[theirs - min(args.at)]
        light = soft[~inside].mean() if (~inside).any() else 0
        failed = lit + shown + changed > 0 or apart > LIMIT
        bad |= failed
        said.append("%s %d: picture %dx%d, %d pixels changed, %d not on the screen as they are, %d lit beside it without the sides; "
                    "these %.0f bright, at most %.1f from the host's%s"
                    % (name, at, width, height, changed, shown, lit, light, apart, "  <-- look" if failed else ""))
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
