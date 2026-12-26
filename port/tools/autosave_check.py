#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Load autosaves that play.py --autosave has kept, and go on playing from each (docs/port-plan.md, "Autosave").

    autosave_check.py --disc DISC [--jobs N] [--rooms N] [--only FILE,...] [--out DIR] PLAYED...

PLAYED is the --out folder of a play.py run with --autosave. Each of its autosaves is loaded in a program of its own, which
goes on with the route from the line that the player came through the door with, through the doors of the next --rooms
autosaves (default 2; "all": to the route's end). What it prints for each:

  - ok, or the line of the route that failed. The program's log and what play.py printed are in DIR/NAME;
  - what of the game's memory differs, once the player can walk, from the run that made the autosave: the data symbols with
    how many bytes, without the sound driver, clocks and what a room draws. The pictures since the door say whether both
    are at the same moment. When a scene needs buttons before the player can walk, they aren't.
"""
import argparse
import collections
import concurrent.futures
import glob
import os
import re
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ram_diff  # noqa: E402

ROOT = ram_diff.ROOT
LOAD = "port/scenarios/load_autosave.route"
# The menus' and the intro's memory, which the title menu leaves; the kernel's; the sound driver's.
OTHERS = [(0x0, 0x10000), (0x70D60, 0x77400), (0x1F8000, 0x200000)]
CLOCKS = re.compile(r"g_secondTicker|g_countdownTicker|D_800516A[048]|D_80072F6[08]")


def differences(a, b, owners):
    with open(a, "rb") as f, open(b, "rb") as g:
        a, b = f.read(), g.read()
    count = collections.Counter()
    for page in range(0, len(a), 256):
        if a[page:page + 256] != b[page:page + 256]:
            for at in range(page, page + 256):
                if a[at] != b[at] and not any(lo <= at < hi for lo, hi in OTHERS):
                    count[owners.name(at).split("+")[0]] += 1
    return {n: c for n, c in count.items() if not CLOCKS.match(n)}


def ram_of(folder, room, loaded, nth=0):
    found = sorted(p for p in glob.glob(os.path.join(folder, "autosaves", "*.ram"))
                   if os.path.basename(p).split("-")[1] == str(room) and p.endswith("-loaded.ram") == loaded)
    return found[nth] if nth < len(found) else None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--rooms", default="2")
    ap.add_argument("--only")
    ap.add_argument("--out", default="build/port/autosaves")
    ap.add_argument("played", nargs="+")
    args = ap.parse_args()
    program = os.path.join(ROOT, "build", "port", "host", "ff8")
    syms = ram_diff.program_symbols(program)
    owners = ram_diff.Owners(syms, syms["psx_ram"], ram_diff.names_of(program, ["field"]))

    jobs = []
    for played in args.played:
        with open(os.path.join(played, "autosaves", "list")) as f:
            rows = [line.rstrip("\n").split("\t") for line in f]
        seen = collections.Counter()
        for i, (name, room, start, battles) in enumerate(rows):
            nth, seen[room] = seen[room], seen[room] + 1
            if args.only and name not in args.only.split(","):
                continue
            route, first = start.split("@")
            later = [r[2].split("@") for r in rows[i + 1:]]
            routes = ["%s@%s" % (route, first)]
            if args.rooms != "all":
                to = later[min(int(args.rooms), len(later)) - 1] if later else [route, None]
                if to[0] == route and to[1] and int(to[1]) > int(first):
                    routes = ["%s@%s-%d" % (route, first, int(to[1]) - 1)]
            jobs.append((played, name, room, nth, routes, battles))

    def one(job):
        played, name, room, nth, routes, battles = job
        out = os.path.join(args.out, os.path.basename(played.rstrip("/")) + "-" + name[:-4])
        shutil.rmtree(out, ignore_errors=True)
        os.makedirs(out)
        before = [LOAD]
        if battles:
            before.append(os.path.join(out, "battles.route"))
            with open(before[-1], "w") as f:
                f.write(battles + "\n")
        command = [sys.executable, os.path.join(ROOT, "port", "tools", "play.py"), "--disc", args.disc, "--out", out,
                   "--autosave-from", os.path.join(played, "autosaves", name)] + before + routes
        run = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True, cwd=ROOT)
        with open(os.path.join(out, "play.txt"), "w") as f:
            f.write(run.stdout)
        said = "ok" if run.returncode == 0 else "FAILED " + run.stdout.strip().splitlines()[-1][:160]
        if run.returncode:
            said = "FAILED " + " ".join(re.findall(r"^play: .*", run.stdout, re.M))[-200:]
        a, b = ram_of(played, room, False, nth), ram_of(out, room, True)
        if a and b:
            pictures = [os.path.basename(p).split("-")[2].split(".")[0] for p in (a, b)]
            found = differences(a, b, owners)
            top = sorted(found.items(), key=lambda x: -x[1])
            said += "\n    pictures %s, %s: %s" % (*pictures, " ".join("%s:%d" % t for t in top[:14]) or "the same memory")
        for path in glob.glob(os.path.join(out, "autosaves", "*.ram")):
            os.remove(path)
        return run.returncode, "%s room %s, %s: %s" % (name, room, " ".join(routes), said)

    failed = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for code, text in pool.map(one, jobs):
            failed += code != 0
            print(text, flush=True)
    print("autosave_check: %d of %d loads failed" % (failed, len(jobs)))
    sys.exit(failed != 0)


if __name__ == "__main__":
    main()
