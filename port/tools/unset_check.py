#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Find what depends on a local variable that the game never sets.

    unset_check.py --disc DISC.cue [--battle N] [--frames N] [--jobs N] [--no-build] EFFECT|FIRST-LAST...
    unset_check.py --disc DISC.cue [--frames N] ... FIXTURE.txt...

The original uses some locals before it sets them, so it gets what an earlier function left on the PS1's stack. In the
port that is something else in each build: a picture can be right on the host and wrong on the 3DS, and a pointer can crash.

This builds the host program twice, with every such local filled with zeros and with a pattern (UNSET= in port/Makefile), into
build/port-zero and build/port-pattern. Then it plays each battle effect, in place of the monsters' own as effect_compare.py does,
or each fixture (port/scenarios/), with both and compares every picture and the log's lines about effects. SAME means that nothing it
played depends on one. DIFFERS and STOPS name the first frame or what the log says. It doesn't say which value the PS1 has: look at
the function, and read it in the emulator. An effect that is only right in its own fight needs a fixture with that fight.

It needs port-host built and the disc's files (make extract, make split). A build takes some two minutes, an effect 20 seconds.
"""
import argparse
import concurrent.futures
import os
import re
import subprocess
import sys

import effect_compare
import ram_compare

ROOT = ram_compare.ROOT
FILLS = ("zero", "pattern")
SUMMONS_AT = 0x80190000


def folder(fill):
    return os.path.join(ROOT, "build", "port-" + fill)


def build(fill):
    out = os.path.relpath(folder(fill), ROOT)
    subprocess.check_call(["make", "-f", "port/Makefile", "-j%d" % (os.cpu_count() or 1), "port-host", "UNSET=" + fill, "PORT_OUT=" + out,
                           "host_PSYZ=build/port/host/psyz", "PYTHON=" + sys.executable], cwd=ROOT, stdout=subprocess.DEVNULL)
    subprocess.check_call([sys.executable, "port/tools/gen_relocs.py", out + "/host/gen/linkinfo.json", out + "/psxrel.bin",
                           out + "/relocs.txt"], cwd=ROOT, stdout=subprocess.DEVNULL)


def pictures(path):
    """The film's pictures one after the other, each with the frame of the game (port/runtime/script.c)."""
    with open(path, "rb") as f:
        for line in iter(f.readline, b""):
            _, frame, w, h, _ = effect_compare.film_line(line)
            yield frame, f.read(w * h * 3)


def play(args, name, fixture, fill):
    out = os.path.join(folder(fill), "unset", name)
    os.makedirs(out, exist_ok=True)
    film, log = os.path.join(out, "film.rgb"), os.path.join(out, "log")
    status = ram_compare.run([os.path.join(folder(fill), "host", "ff8"), "--disc", args.disc, "--psxrel", os.path.join(folder(fill), "psxrel.bin"),
                              "--software", "--no-wait", "--scenario", fixture, "--frames", str(args.frames),
                              "--film", "%d:%d:%s" % (args.start, args.frames - args.start - 1, film)], log, args.seconds, cwd=out)
    said = re.findall(r"^(?:effect: it (?:starts|ends|calls)|fatal:).*", open(log, errors="replace").read(), re.M)
    return status, said, film


def span(what):
    """"5-8" is the effects 5 to 8. What isn't a number or a span of them is a fixture."""
    m = re.fullmatch(r"(\d+)-(\d+)", what)
    return range(int(m.group(1)), int(m.group(2)) + 1) if m else [what]


def check(args, what):
    name = os.path.splitext(os.path.basename(what))[0]
    if what.isdigit():
        summon = re.search(r"^- name: effect_%03d\n.*?vram: (\w+)" % int(what), args.config, re.M | re.S)
        summon = summon is not None and int(summon.group(1), 16) == SUMMONS_AT
        text = (open(os.path.join(ROOT, "port", "scenarios", "battle_summon.txt")).read() if summon
                else "kind=battle\nbattle=%d\n%s%s" % (args.battle, effect_compare.PARTY, effect_compare.MONSTERS_ONLY))
        fixture = os.path.join(folder("zero"), "unset", name + ".txt")
        with open(fixture, "w") as f:
            f.write(text + "\neffect=%s\n" % what)
    else:
        fixture = os.path.abspath(what)
    (status, said, film), (status2, said2, film2) = (play(args, name, fixture, fill) for fill in FILLS)
    result = "SAME"
    if status != 0 or status2 != 0:
        result = "STOPS with status %s and %s" % (status, status2)
    elif said != said2:
        result = "DIFFERS: %s | %s" % (said[-1:], said2[-1:])
    elif what.isdigit() and not any("it ends" in line for line in said):
        result = "SAME, but it didn't %s" % ("end" if said else "start")
    if status == 0 and status2 == 0:
        first = next((a[0] for a, b in zip(pictures(film), pictures(film2)) if a != b), None)
        if first is not None:
            result = "DIFFERS from frame %d on" % first
    for path in (film, film2):
        if os.path.exists(path):
            os.remove(path)
    return name, result


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--battle", type=int, default=40, help="where the effects play")
    ap.add_argument("--start", type=int, default=1, help="the first vblank whose picture counts")
    ap.add_argument("--frames", type=int, default=4400, help="how many vblanks to play")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--seconds", type=int, default=120)
    ap.add_argument("--no-build", action="store_true", help="both programs are there already")
    ap.add_argument("what", nargs="+", metavar="EFFECT|FIXTURE")
    args = ap.parse_args()
    args.disc = os.path.abspath(args.disc)
    args.what = [str(n) for what in args.what for n in span(what)]
    args.config = open(os.path.join(ROOT, "config", "ff8.yaml")).read()
    for fill in FILLS:
        if not args.no_build:
            build(fill)
        os.makedirs(os.path.join(folder(fill), "unset"), exist_ok=True)
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for name, result in pool.map(lambda what: check(args, what), args.what):
            bad += not result.startswith("SAME")
            print("%s: %s" % (name, result), flush=True)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
