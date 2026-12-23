#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the host program from many places with random buttons, and list what stops it
(docs/port-plan.md task D5).

    soak.py --disc DISC [--kind field|battle|world] [--frames N] [--seed N] [--party A,B] [--var256 N]
            [--disc-number N] [--continue-missing] [--jobs N] [--seconds N] [--program build/port/host/ff8] [--out build/port/soak] [ID...]

An ID is a field's number, a battle's encounter or a world map entrance, or START-END (END included).
Without any, every field on the disc is run (it takes the extracted disc: make extract). A few of those
are leftovers that the PS1 doesn't start either: 83, 99, 329 and 718. Each one runs as a fixture for N frames (vblanks, default 2000) with --pad-random, --no-wait and --software, which is
several times faster than the game. The same seed presses the same buttons.

For another disc than the first, give its image and --disc-number, and name the fields: the list without any
is disc 1's (docs/port-plan.md has disc 2's).

With --continue-missing a function with no C yet returns 0, and the names of all that were called come
at the end. The game may then hang or go wrong by itself.

A run passes when it reaches its frames. For the others it prints why they stopped, a stop at a
function with no C yet included, and for a crash the stack, from gdb. Everything in --out comes from
the game: keep it in build/.
"""
import argparse
import collections
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
KEYS = {"field": "field", "battle": "battle", "world": "entrance"}

FIELD_OVERLAY = os.path.join(ROOT, "original", "bin", "field", "field.ovl")
FIELD_INDEX = 0x800C2568 - 0x80098000  # a halfword for each field: its place in the next table, or 0
FIELD_FILES = 0x800C0908 - 0x80098000  # three files a field, a sector and a size each
FIELDS = 982
FIRST_FIELD = 0x49  # lower numbers are the world map's


def fields():
    """The fields the disc has. The files of an empty one are a sector long."""
    if not os.path.exists(FIELD_OVERLAY):
        sys.exit("no %s: make extract, or name the fields" % os.path.relpath(FIELD_OVERLAY))
    data = open(FIELD_OVERLAY, "rb").read()
    places = struct.unpack_from("<%dh" % FIELDS, data, FIELD_INDEX)
    size = lambda place, file: struct.unpack_from("<I", data, FIELD_FILES + place * 24 + file * 8 + 4)[0]  # noqa: E731
    return [n for n in range(FIRST_FIELD, FIELDS)
            if places[n] > 0 and size(places[n], 0) != 2048 and size(places[n], 1) != 2048]


def ids(text):
    first, _, last = text.partition("-")
    return range(int(first), int(last or first) + 1)


def stack(command, seconds):
    """Run it again in gdb. Returns the game's functions on the stack, innermost first."""
    gdb = ["gdb", "-q", "-batch", "-ex", "handle SIGFPE nostop noprint pass", "-ex", "run", "-ex", "bt 12", "--args"]
    try:
        text = subprocess.run(gdb + command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              timeout=seconds, errors="replace").stdout
    except (OSError, subprocess.TimeoutExpired):
        return "no stack"
    names = re.findall(r"^#\d+ +(?:0x\w+ in )?(\S+) \(", text, re.M)
    return " < ".join(names) or "it didn't crash in gdb"


def run(args, number):
    name = "%s%d" % (args.kind, number)
    fixture = os.path.join(args.out, name + ".txt")
    with open(fixture, "w") as f:
        f.write("kind=%s\n%s=%d\nseed=%d\n" % (args.kind, KEYS[args.kind], number, args.seed))
        for key, value in zip(("party1", "party2"), args.party):
            f.write("%s=%d\n" % (key, value))
        if args.disc_number is not None:
            f.write("disc=%d\n" % args.disc_number)
        if args.var256 is not None:
            f.write("var256=%d\n" % args.var256)
    command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario", fixture,
               "--pad-random", str(args.seed + number), "--frames", str(args.frames)]
    command += ["--continue-missing"] * args.continue_missing
    log = os.path.join(args.out, name + ".log")
    with open(log, "wb") as f:
        try:
            status = subprocess.run(command, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, timeout=args.seconds).returncode
        except subprocess.TimeoutExpired:
            return number, "still running after %d seconds" % args.seconds
    text = open(log, errors="replace").read()
    fatal = re.search(r"^fatal: (.*)", text, re.M)
    if status == 0 and "\nframes: stopping" in text:
        return number, None
    if fatal:
        return number, fatal.group(1)
    if status < 0:
        return number, "signal %d: %s" % (-status, stack(command, args.seconds))
    return number, "ended with status %d" % status


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--kind", choices=sorted(KEYS), default="field")
    ap.add_argument("--frames", type=int, default=2000)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--party", type=lambda text: [int(n) for n in text.split(",")], default=[])
    ap.add_argument("--var256", type=int)
    ap.add_argument("--disc-number", type=int)
    ap.add_argument("--continue-missing", action="store_true")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build", "port", "psxrel.bin"))
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "soak"))
    ap.add_argument("ids", nargs="*", type=ids, metavar="ID")
    args = ap.parse_args()
    args.disc, args.out = os.path.abspath(args.disc), os.path.abspath(args.out)
    os.makedirs(args.out, exist_ok=True)
    if not args.ids and (args.kind != "field" or args.disc_number not in (None, 1)):
        ap.error("name the %s IDs" % args.kind)
    numbers = [number for some in args.ids for number in some] or fields()
    stopped = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(run, args, number) for number in numbers]):
            number, why = done.result()
            stopped += why is not None
            if why:
                print("%s %d: %s" % (args.kind, number, why), flush=True)
    if args.continue_missing:
        missing = collections.Counter()
        for number in numbers:
            text = open(os.path.join(args.out, "%s%d.log" % (args.kind, number)), errors="replace").read()
            missing.update(set(re.findall(r"^missing: (\S+)", text, re.M)))
        for name, runs in missing.most_common():
            print("no C: %s, in %d runs" % (name, runs))
    print("%d of %d reached %d frames" % (len(numbers) - stopped, len(numbers), args.frames))
    return 1 if stopped else 0


if __name__ == "__main__":
    sys.exit(main())
