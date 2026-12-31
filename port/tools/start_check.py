#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check in Azahar how the 3DS program starts for a player, from the .3dsx and from its ELF (port/runtime/3ds/title.c).

    start_check.py --disc DISC [--out build/port/start]

Azahar starts both without the Homebrew Launcher's environment, as the HOME Menu starts a title, so the data folder has to be
sdmc:/3ds/ff8/. Each file that the game needs is then left out once, and the page that
says so has to come up; so has the one for an old 3DS. OUT/NAME/end.window.png has each page. It can't tell what a title may use
on a console (its access list).
"""
import argparse
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import azahar  # noqa: E402

BUILD = os.path.join(azahar.ROOT, "build", "port", "3ds")
# name, program, what is done to the card, the page that has to come up (None: the game runs)
CASES = [
    ("elf", "ff8.elf", None, None),
    ("3dsx", "ff8.3dsx", None, None),
    ("no_disc", "ff8.elf", "disc", "page: no disc"),
    ("no_psxrel", "ff8.elf", "psxrel.bin", "page: no psxrel.bin"),
    ("other_psxrel", "ff8.elf", "other", "page: another psxrel.bin"),
    ("no_sound", "ff8.elf", "dspfirm.cdc", "page: no sound"),
    ("no_sound_3dsx", "ff8.3dsx", "dspfirm.cdc", "page: no sound"),
    ("old", "ff8.elf", "old", "page: old model"),
]


def prepare(args, change):
    user = os.path.join(args.out, "user")
    folder = azahar.make_sd_card(args, user)
    if change == "disc":
        for name in os.listdir(folder):
            if name.lower().endswith((".cue", ".bin", ".iso")) and name != "psxrel.bin":
                os.remove(os.path.join(folder, name))
    elif change == "psxrel.bin":
        os.remove(os.path.join(folder, change))
    elif change == "other":
        path = os.path.join(folder, "psxrel.bin")
        data = bytearray(open(path, "rb").read())
        data[8] ^= 1  # the link id
        os.remove(path)
        with open(path, "wb") as f:
            f.write(data)
    elif change == "dspfirm.cdc":
        os.remove(os.path.join(user, "sdmc", "3ds", change))
    elif change == "old":
        path = os.path.join(user, "config", "qt-config.ini")
        text = open(path).read()
        with open(path, "w") as f:
            f.write(re.sub("is_new_3ds=true", "is_new_3ds=false", text))
    return user, folder


def run(case, discs, out):
    name, program, change, page = case
    ap = argparse.ArgumentParser()
    azahar.add_run_options(ap)
    args = ap.parse_args(["--program", os.path.join(BUILD, program)] + ([] if page else ["--frames", "300"]))
    args.disc, args.data, args.renderer, args.azahar = discs, [], "vulkan", azahar.AZAHAR
    args.verbose, args.seconds, args.out = False, 90, os.path.join(out, name)
    azahar.prepare_out(args)
    user, folder = prepare(args, change)
    happened = azahar.play(args, user, folder)
    good = happened == page
    return good, "%-14s %s: %s" % (name, "good" if good else "WRONG", happened or "the game runs")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", action="append", required=True)
    ap.add_argument("--out", default=os.path.join(azahar.ROOT, "build", "port", "start"))
    args = ap.parse_args()
    discs = [os.path.abspath(d) for d in args.disc]
    azahar.make_psxrel(os.path.join(BUILD, "ff8.3dsx"))  # once, before they run side by side
    with ProcessPoolExecutor(3) as pool:
        jobs = [pool.submit(run, case, discs, os.path.abspath(args.out)) for case in CASES]
        results = [job.result() for job in jobs]
    for _, line in results:
        print(line)
    sys.exit(0 if all(good for good, _ in results) else 1)


if __name__ == "__main__":
    main()
