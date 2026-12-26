#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check that two builds of the host program leave the same in the game's memory, such as main's and a branch's with its
extras off (docs/port-plan.md, "Autosave").

    same_ram.py --disc DISC --other DIR [--seeds N] [--frames N,N,...] [--jobs N] [--out DIR] FIXTURE...

DIR is another checkout with build/port/host/ff8 and build/port/psxrel.bin. Each fixture runs in both, once as it is and then
--seeds times (default 2) with buttons at random, the same in both. At each frame of --frames (default 300,900,1800) psx_ram
must be the same, word for word, but for the addresses of the same place in the same function, which differ between two
builds, and PSY-Z's own buffers. Exits with 1 and lists what differs otherwise.
"""
import argparse
import bisect
import concurrent.futures
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ram_diff  # noqa: E402

KERNEL = 0x10000  # below it PSY-Z has its own buffers, and lists that the port draws


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--other", required=True)
    ap.add_argument("--seeds", type=int, default=2)
    ap.add_argument("--frames", default="300,900,1800")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="build/port/same")
    ap.add_argument("fixture", nargs="+")
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    os.makedirs(out, exist_ok=True)
    frames = args.frames.split(",")
    trees = [ram_diff.ROOT, os.path.abspath(args.other)]
    programs = [os.path.join(t, "build", "port", "host", "ff8") for t in trees]
    names = []
    for program in programs:
        syms = ram_diff.program_symbols(program)
        base = syms["psx_ram"]
        names.append(sorted((a, n) for n, a in syms.items() if not base <= a < base + ram_diff.RAM))
    owners = ram_diff.Owners(syms, base, ram_diff.names_of(programs[1], ["field", "menumain"]))

    def place(which, address):
        """The function that an address is in, and where in it."""
        i = bisect.bisect_right(names[which], (address, "~")) - 1
        if i < 0 or i == len(names[which]) - 1:
            return which  # in none
        return names[which][i][1], address - names[which][i][0]

    def run(job):
        which, fixture, seed = job
        stem = os.path.join(out, "%s-%s-%d" % (os.path.basename(fixture)[:-4], seed, which))
        command = [programs[which], "--disc", os.path.abspath(args.disc), "--psxrel",
                   os.path.join(trees[which], "build", "port", "psxrel.bin"), "--software", "--no-wait", "--scenario",
                   os.path.abspath(fixture)]
        for frame in frames:
            command += ["--ram-at", "%s:%s-%s.ram" % (frame, stem, frame)]
        if seed:
            command += ["--pad-random", str(seed)]
        with open(stem + ".log", "w") as log:
            subprocess.run(command, cwd=out, stdout=log, stderr=subprocess.STDOUT, timeout=600)
        return stem

    runs = [(f, s) for f in args.fixture for s in range(args.seeds + 1)]
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        stems = list(pool.map(run, [(w, f, s) for f, s in runs for w in (0, 1)]))
    bad = 0
    for i, (fixture, seed) in enumerate(runs):
        for frame in frames:
            paths = ["%s-%s.ram" % (stem, frame) for stem in stems[2 * i:2 * i + 2]]
            there = [os.path.exists(p) for p in paths]
            what = "%s, %s, frame %s" % (os.path.basename(fixture), "seed %d" % seed if seed else "no buttons", frame)
            if not all(there):
                print("%s: %s" % (what, "neither run got there" if not any(there) else "only one of them got there"))
                bad += any(there)
                continue
            a, b = (struct.unpack("<%dI" % (ram_diff.RAM // 4), open(p, "rb").read()) for p in paths)
            found = {}
            for at in range(KERNEL // 4, len(a)):
                if a[at] != b[at] and place(0, a[at]) != place(1, b[at]):
                    name = owners.name(at * 4)
                    found[name.split("+")[0]] = found.get(name.split("+")[0], 0) + 1
            print("%s: %s" % (what, " ".join("%s:%d" % x for x in found.items()) or "the same"))
            bad += bool(found)
            for p in paths:
                os.remove(p)
    sys.exit(bad != 0)


if __name__ == "__main__":
    main()
