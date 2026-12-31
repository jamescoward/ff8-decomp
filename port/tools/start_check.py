#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check in Azahar how the 3DS program starts for a player, from the .3dsx and from its ELF (port/runtime/3ds/title.c).

    start_check.py --disc DISC [--out build/port/start]

Azahar starts both without the Homebrew Launcher's environment, as the HOME Menu starts a title, so the data folder has to be
sdmc:/3ds/ff8/. Each file that the game needs is then left out once, and the page that
says so has to come up; so has the one for an old 3DS. OUT/NAME/end.window.png has each page. When there is a build/port/3ds/ff8.cia
(make -f port/Makefile port-cia), that is installed and started as a title too. Azahar doesn't hold a title to what its settings allow it
(port/title/title.rsf), so a console still has to show that they are enough.
"""
import argparse
import glob
import os
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import azahar  # noqa: E402

BUILD = os.path.join(azahar.ROOT, "build", "port", "3ds")
# name, program, what is done to the card (a number: by how much psxrel.bin gets longer), the page that has to come up (None: the game runs)
CASES = [
    ("elf", "ff8.elf", None, None),
    ("3dsx", "ff8.3dsx", None, None),
    ("no_disc", "ff8.elf", "disc", "page: no disc"),
    ("no_psxrel", "ff8.elf", "psxrel.bin", "page: no psxrel.bin"),
    ("other_psxrel", "ff8.elf", "other", "page: another psxrel.bin"),
    ("cut_by_one", "ff8.elf", -1, "page: cut psxrel.bin"),
    ("cut_in_half", "ff8.elf", -100000, "page: cut psxrel.bin"),
    ("cut_in_head", "ff8.elf", -246000, "page: cut psxrel.bin"),
    ("empty_psxrel", "ff8.elf", -10000000, "page: cut psxrel.bin"),
    ("long_psxrel", "ff8.elf", 4, "page: cut psxrel.bin"),
    ("no_sound", "ff8.elf", "dspfirm.cdc", "page: no sound"),
    ("no_sound_3dsx", "ff8.3dsx", "dspfirm.cdc", "page: no sound"),
    ("old", "ff8.elf", "old", "page: old model"),
    ("cia", "ff8.cia", None, None),
    ("cia_no_sound", "ff8.cia", "dspfirm.cdc", "page: no sound"),
    ("cia_old", "ff8.cia", "old", "page: old model"),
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
    elif change == "other" or isinstance(change, int):
        path = os.path.join(folder, "psxrel.bin")
        data = bytearray(open(path, "rb").read())
        if change == "other":
            data[8] ^= 1  # the link id
        else:
            data = data[:max(0, len(data) + change)] + bytes(max(0, change))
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


def install(args, user):
    """Have Azahar install the .cia, and return the program that it unpacked."""
    content = os.path.join(user, "sdmc", "Nintendo 3DS", "*", "*", "title", "00040000", "*", "content", "*.app")
    processes, _ = azahar.start_emulator(args, ["-i", args.program])
    end, size, found = time.monotonic() + 60, -1, []
    while time.monotonic() < end:
        time.sleep(1)
        found = glob.glob(content)
        if found and os.path.getsize(found[0]) == size:
            break
        size = os.path.getsize(found[0]) if found else -1
    azahar.stop_emulator(processes, args, user, os.path.join(user, azahar.DATA_FOLDER))
    if not found:
        raise RuntimeError("Azahar didn't install %s" % args.program)
    os.remove(os.path.join(user, "log", "azahar_log.txt"))  # azahar.play waits for the program's own
    return found[0]


def run(case, discs, out):
    name, program, change, page = case
    ap = argparse.ArgumentParser()
    azahar.add_run_options(ap)
    args = ap.parse_args(["--program", os.path.join(BUILD, program)] + ([] if page else ["--frames", "300"]))
    args.disc, args.data, args.renderer, args.azahar = discs, [], "vulkan", azahar.AZAHAR
    args.verbose, args.seconds, args.out = False, 90, os.path.join(out, name)
    azahar.prepare_out(args)
    user, folder = prepare(args, change)
    if program.endswith(".cia"):
        args.program = install(args, user)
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
        jobs = [pool.submit(run, case, discs, os.path.abspath(args.out)) for case in CASES if os.path.exists(os.path.join(BUILD, case[1]))]
        results = [job.result() for job in jobs]
    for _, line in results:
        print(line)
    sys.exit(0 if all(good for good, _ in results) else 1)


if __name__ == "__main__":
    main()
