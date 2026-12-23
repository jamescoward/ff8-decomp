#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the host program from many places with random buttons, and list what stops it
(docs/port-plan.md task D5).

    soak.py --disc DISC [--kind field|battle|world] [--frames N] [--seed N] [--party A,B] [--var256 N]
            [--jobs N] [--seconds N] [--program build/port/host/ff8] [--out build/port/soak] [ID...]

An ID is a field's number or a battle's encounter, or START-END (END included). Each one runs as a
fixture for N frames (vblanks, default 2000) with --pad-random, --no-wait and --software, which is
several times faster than the game. The same seed presses the same buttons.

A run passes when it reaches its frames. For the others it prints why they stopped, a stop at a
function with no C yet included, and for a crash the stack, from gdb. Everything in --out comes from
the game: keep it in build/.
"""
import argparse
import concurrent.futures
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
KEYS = {"field": "field", "battle": "battle", "world": "entrance"}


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
        if args.var256 is not None:
            f.write("var256=%d\n" % args.var256)
    command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario", fixture,
               "--pad-random", str(args.seed + number), "--frames", str(args.frames)]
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
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build", "port", "psxrel.bin"))
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "soak"))
    ap.add_argument("ids", nargs="+", type=ids, metavar="ID")
    args = ap.parse_args()
    args.disc, args.out = os.path.abspath(args.disc), os.path.abspath(args.out)
    os.makedirs(args.out, exist_ok=True)
    numbers = [number for some in args.ids for number in some]
    stopped = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(run, args, number) for number in numbers]):
            number, why = done.result()
            stopped += why is not None
            if why:
                print("%s %d: %s" % (args.kind, number, why), flush=True)
    print("%d of %d reached %d frames" % (len(numbers) - stopped, len(numbers), args.frames))
    return 1 if stopped else 0


if __name__ == "__main__":
    sys.exit(main())
