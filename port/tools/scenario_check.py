#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the host program from scenario fixtures and check each one starts
(docs/port-plan.md task C7, port/runtime/scenario.c).

    scenario_check.py --disc DISC [--frames N] [--seconds N] [--allow-missing]
                      [--program build/port/host/ff8] [--out build/port/scenarios]
                      FIXTURE...

Each fixture runs for N frames (vblanks, default 300) counted from where the game reaches it,
without --continue-missing. A fixture passes when the program gets there and then runs its
frames, and the last one it showed isn't a single colour. With --allow-missing it also passes
when it started and then stopped at a function with no C yet, which is named: that is how far
the mode gets today. A crash, a stop on any other error or a run still going after --seconds
(default 300) fails.

The log and the last frame (a PPM) of each fixture go to --out, named after the fixture. Both
come from the game, so they stay in build/.
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def colours(path):
    """How many different colours a binary PPM holds, 0 if it isn't one."""
    try:
        data = open(path, "rb").read()
    except OSError:
        return 0
    m = re.match(rb"P6\s+(\d+)\s+(\d+)\s+255\s", data)
    if not m:
        return 0
    pixels = data[m.end():m.end() + int(m.group(1)) * int(m.group(2)) * 3]
    return len(set(pixels[i:i + 3] for i in range(0, len(pixels), 3)))


def run(args, fixture):
    """Run one fixture. Returns (passed, what happened)."""
    name = os.path.splitext(os.path.basename(fixture))[0]
    log_path = os.path.join(args.out, name + ".log")
    frame_path = os.path.join(args.out, name + ".ppm")
    if os.path.exists(frame_path):
        os.remove(frame_path)
    cmd = [args.program, "--disc", args.disc, "--scenario", fixture, "--frames", str(args.frames),
           "--frame", "%d:%s" % (args.frames - 1, frame_path)]
    timed_out = False
    with open(log_path, "wb") as log:
        try:
            status = subprocess.run(cmd, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT,
                                    timeout=args.seconds).returncode
        except subprocess.TimeoutExpired:
            timed_out = True
    text = open(log_path, errors="replace").read()
    if not re.search(r"^scenario: \w+ started", text, re.M):
        fatal = re.search(r"^fatal: (.*)", text, re.M)
        return False, "never reached the fixture" + (": " + fatal.group(1) if fatal else "")
    if timed_out:
        return False, "started, still running after %d seconds" % args.seconds
    if re.search(r"^frames: stopping at vblank", text, re.M) and status == 0:
        n = colours(frame_path)
        if n < 2:
            return False, "ran %d frames, but the last one is %s" % (
                args.frames, "one colour" if n else "missing")
        return True, "ran %d frames (%d colours in the last one)" % (args.frames, n)
    missing = re.search(r"^fatal: the game called (\S+), which has no C yet", text, re.M)
    if missing:
        return args.allow_missing, "started, then stopped at %s, which has no C yet" % missing.group(1)
    fatal = re.search(r"^fatal: (.*)", text, re.M)
    if fatal:
        return False, "started, then stopped: " + fatal.group(1)
    return False, "started, then ended with status %d" % status


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--frames", type=int, default=300)
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--allow-missing", action="store_true")
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "scenarios"))
    ap.add_argument("fixtures", nargs="+")
    args = ap.parse_args()
    if args.frames < 2:
        ap.error("--frames must be at least 2")
    args.disc = os.path.abspath(args.disc)
    args.out = os.path.abspath(args.out)
    os.makedirs(args.out, exist_ok=True)

    failed = 0
    for fixture in args.fixtures:
        passed, what = run(args, os.path.abspath(fixture))
        print("%s %s: %s" % ("ok  " if passed else "FAIL", os.path.relpath(fixture), what), flush=True)
        failed += not passed
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
