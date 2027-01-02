#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Adapted from ff9-3ds tools/render_diff.py (https://github.com/maurizi/ff9-3ds, commit c38de6b),
# which is CC0. Changed to run this port's two programs from the same options, without a build of its
# own for the 3DS, and to need only Python's standard library.
"""Compare the 3DS program's frames in Azahar with the host program's at the same vblanks
(docs/port-plan.md tasks D2 and D5). The host's renderer is the reference.

    render_compare.py --disc DISC [--scenario FIXTURE | --replay FRAME.gpu] [--pad VBLANK:BUTTONS]... --at VBLANK...
                      [--late VBLANKS] [--name NAME] [--out build/port/render] [--threshold 1.0] [--seconds 300]
                      [--skip-host] [--skip-3ds] [--continue-missing]

Runs the host program and port/tools/azahar.py (bash port/tools/setup_3ds.sh first) with the same
fixture and --pad steps, and takes the frames shown at the --at vblanks. The 3DS's are read back
from its copy of VRAM, so they show the renderer and not how the picture is scaled to the screen:
OUT/NAME/3ds/VBLANK.window.png shows that. The menus and a battle's windows are on the upper screen
(--one-screen), and the PS1's symbols in place of the 3DS's buttons (--signs ps1), as in the host's frames.

Colours are compared as the PS1 holds them, 5 bits a channel: the two programs widen them to 8 bits
differently. For each frame it prints the share of pixels that differ, the share where a channel
differs by more than one step, and the largest difference. OUT/NAME-VBLANK.png shows the host's
frame, the 3DS's and their difference, eight times as bright, side by side. Exits 1 when a frame is
missing or of another size, or when more than --threshold percent of its pixels differ by more than
one step. --skip-host and --skip-3ds use the last run's frames.

Two fights drift apart after a while, by whole pictures. Where both logs have an "effect: number N loads at vblank" line for the
same effect, --late takes the 3DS's vblank less the host's, and its frames are taken that much later, or earlier.

--replay draws a frame captured from the PS1 game (gpu_capture.py) instead of running the port, and also
compares both pictures with the PS1 emulator's.

Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import os
import subprocess
import sys

from azahar import read_ppm, write_png

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def frame(path):
    return read_ppm(path) if os.path.exists(path) else None


def crop(image, w, h):
    width, _, rgb = image
    return w, h, b"".join(rgb[y * width * 3:(y * width + w) * 3] for y in range(h))


def side_by_side(images):
    """Images of the same height next to each other, with a white line between them."""
    h = images[0][1]
    rows = []
    for y in range(h):
        rows.append(b"\xff\xff\xff".join(rgb[y * w * 3:(y + 1) * w * 3] for w, _, rgb in images))
    return sum(w for w, _, _ in images) + len(images) - 1, h, b"".join(rows)


def compare(host, ctr):
    """(share that differ, share that differ by more than one step, largest difference in steps,
    difference image)."""
    w, h, a = host
    steps = bytes(abs((x >> 3) - (y >> 3)) for x, y in zip(a, ctr[2]))
    worst = [max(p) for p in zip(steps[0::3], steps[1::3], steps[2::3])]
    n = w * h
    shown = (w, h, bytes(min(255, d * 64) for d in steps))
    return 100.0 * sum(d > 0 for d in worst) / n, 100.0 * sum(d > 1 for d in worst) / n, max(worst), shown


def run(cmd, log_path, seconds):
    with open(log_path, "wb") as log:
        try:
            return subprocess.run(cmd, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, timeout=seconds).returncode
        except subprocess.TimeoutExpired:
            return "timeout"


def commands(args, out):
    """The two programs' runs: (who, command, seconds)."""
    options = [word for pad in args.pad for word in ("--pad", pad)]
    options += ["--scenario", args.scenario] if args.scenario else []
    options += ["--replay", args.replay] if args.replay else []
    options += ["--continue-missing"] if args.continue_missing else []
    host, ctr = [args.host, "--software"] + options, [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--one-screen", "--signs", "ps1"] + options
    for at in args.at:
        host += ["--frame", "%d:%s" % (at, os.path.join(out, "host", "%d.ppm" % at))]
        ctr += ["--frame", "%d:%d" % (at + args.late, at)]
    host += ["--disc", args.disc, "--frames", str(max(args.at) + 1)]
    ctr += ["--disc", args.disc, "--out", os.path.join(out, "3ds"), "--seconds", str(args.seconds)]
    return [("host", host, args.seconds)] * (not args.skip_host) + [("3ds", ctr, args.seconds + 60)] * (not args.skip_3ds)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True)
    ap.add_argument("--scenario")
    ap.add_argument("--replay")
    ap.add_argument("--pad", action="append", default=[])
    ap.add_argument("--at", type=int, nargs="+", required=True)
    ap.add_argument("--late", type=int, default=0)
    ap.add_argument("--out", default=os.path.join(ROOT, "build/port/render"))
    ap.add_argument("--name")
    ap.add_argument("--threshold", type=float, default=1.0)
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--host", default=os.path.join(ROOT, "build/port/host/ff8"))
    ap.add_argument("--skip-host", action="store_true")
    ap.add_argument("--skip-3ds", action="store_true")
    ap.add_argument("--continue-missing", action="store_true")
    args = ap.parse_args()
    args.at.sort()
    args.scenario = args.scenario and os.path.abspath(args.scenario)
    args.replay = args.replay and os.path.abspath(args.replay)
    args.out, args.disc = os.path.abspath(args.out), os.path.abspath(args.disc)
    name = args.name or (os.path.splitext(os.path.basename(args.scenario or args.replay))[0]
                         if args.scenario or args.replay else "boot")
    out = os.path.join(args.out, name)
    for who in ("host", "3ds"):
        os.makedirs(os.path.join(out, who), exist_ok=True)

    with concurrent.futures.ThreadPoolExecutor() as pool:
        runs = []
        for who, cmd, seconds in commands(args, out):
            for at in args.at:
                path = os.path.join(out, who, "%d.ppm" % at)
                if os.path.exists(path):
                    os.remove(path)
            log = os.path.join(out, who + ".log")
            runs.append((who, log, pool.submit(run, cmd, log, seconds)))
    for who, log, result in runs:
        if result.result() != 0:
            print("%s: ended with status %s, see %s" % (who, result.result(), log))

    failed = False
    for at in args.at:
        host, ctr = (frame(os.path.join(out, who, "%d.ppm" % at)) for who in ("host", "3ds"))
        if not host or not ctr:
            print("%s %d: no frame from the %s" % (name, at, "host" if not host else "3DS"))
            failed = True
            continue
        if host[:2] != ctr[:2]:
            print("%s %d: the host's frame is %dx%d, the 3DS's %dx%d: comparing what both have" %
                  ((name, at) + host[:2] + ctr[:2]))
            failed = True
            w, h = min(host[0], ctr[0]), min(host[1], ctr[1])
            host, ctr = crop(host, w, h), crop(ctr, w, h)
        differ, far, most, shown = compare(host, ctr)
        png = os.path.join(args.out, "%s-%d.png" % (name, at))
        write_png(png, *side_by_side([host, ctr, shown]))
        print("%s %d: %.2f%% differ, %.2f%% by more than one step, at most %d  %s" %
              (name, at, differ, far, most, os.path.relpath(png)))
        failed = failed or far > args.threshold
        ps1 = frame(os.path.splitext(args.replay)[0] + ".ppm") if args.replay else None
        for who, image in (("host", host), ("3DS", ctr)):
            if ps1 and ps1[:2] == image[:2]:
                print("  the PS1 emulator's picture and the %s's: %.2f%% differ, %.2f%% by more than one step, at most %d" %
                      ((who,) + compare(ps1, image)[:3]))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
