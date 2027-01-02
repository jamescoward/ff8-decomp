#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the net for black pictures in a room (port/runtime/black.c) on the 3DS program in Azahar.

    black_check.py --disc DISC.cue [--out build/port/black] [--room N] [LOSE]...

The fault that it is for has never come in the emulator. So the program loses every other picture of a room on purpose, for 300 of
them (lose= in a fixture): LOSE is 1 for on the way to the upper screen, 2 for in the video memory, and 0 for none. All three run,
one after the other, when none is named, each about 40 seconds.

It films the upper screen as it is at each of the 3DS's frames (film.py), and counts how often the picture goes black. With 1 and 2 that may be as
often as the net needs to be sure, 4 times, and the log has to say where the picture was lost, and when that was over. With 0 it may never
be, and the log may say nothing. Otherwise this exits with 1. It needs what film.py needs. Everything in --out comes from the game: keep it in build/.
"""
import argparse
import glob
import os
import re
import sys

import numpy as np

import film
import play

PICTURES = 600  # of the room, two vblanks each
MOST = 4
SAYS = {1: "lost on the way to the screen", 2: "lost while it was drawn"}


def run(args, lose):
    out = os.path.join(args.out, str(lose))
    os.makedirs(out, exist_ok=True)
    fixture = os.path.join(out, "fixture.txt")
    with open(fixture, "w") as f:
        f.write("kind=field\nfield=%d\nseed=1\nlose=%d\n" % (args.room, lose))
    game = film.Film(argparse.Namespace(disc=args.disc, out=out, scenario=fixture, card=None, autosaves=None))
    try:
        for _ in range(100):
            if game.mode() == play.MODES["field"] and game.field() == args.room:
                break
            game.seconds(0.2)
        game.seconds(PICTURES / 30)
    finally:
        game.close()
    size = 80, 48
    light = [np.frombuffer(data, np.uint8).max() for data in film.decode(out, "crop=300:200:50:20,scale=%d:%d:flags=area" % size, size)]
    frames = light[-PICTURES * 2 + 120:]  # the room is there by then
    went_black = sum(a > 12 >= b for a, b in zip(frames, frames[1:]))
    with open(max(glob.glob(os.path.join(out, "user/sdmc/3ds/ff8/logs/*.log"))), errors="replace") as f:
        said = re.findall(r"black pictures: (.*)", f.read())
    good = went_black <= MOST and len([s for s in said if s.startswith("over")]) == 1 and SAYS[lose] in said[0] if lose and said else \
        not lose and not went_black and not said
    print("lose %d: black %d times in %d frames: %s" % (lose, went_black, len(frames), "good" if good else "WRONG"))
    for line in said:
        print("    " + line)
    return good


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--out", default="build/port/black")
    ap.add_argument("--room", type=int, default=321)
    ap.add_argument("lose", type=int, nargs="*", choices=[0, 1, 2], default=[])
    args = ap.parse_args()
    args.out = os.path.abspath(args.out)
    return 0 if all([run(args, lose) for lose in args.lose or (0, 1, 2)]) else 1


if __name__ == "__main__":
    sys.exit(main())
