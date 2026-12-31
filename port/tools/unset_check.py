#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Find what depends on a local variable that the game never sets.

    unset_check.py --disc DISC.cue [--battle N] [--frames N] [--jobs N] [--no-build] EFFECT|FIRST-LAST...
    unset_check.py --disc DISC.cue --frames N [--seed N] [--level N] ... battle:ID|field:ID|world:ID|FIXTURE.txt...

The original uses some locals before it sets them, so it gets what an earlier function left on the PS1's stack. In the
port that is something else in each build: a picture can be right on the host and wrong on the 3DS, and a pointer can crash.

This builds the host program twice, with every such local filled with zeros and with a pattern (UNSET= in port/Makefile), into
build/port-zero and build/port-pattern. Then it plays each battle effect, in place of the monsters' own as effect_compare.py does,
or each fixture (port/scenarios/), with both and compares every picture and the log's lines about effects. battle:9 is a whole fight by a
party that has everything, and field:180 or world:3 a walk, all with random buttons (soak.py). It stops at the first difference. SAME means that nothing it
played depends on one. DIFFERS and STOPS name the first frame or what the log says. It doesn't say which value the PS1 has: look at
the function, and read it in the emulator. An effect that is only right in its own fight needs a fixture with that fight.

It needs port-host built and the disc's files (make extract, make split). A build takes some two minutes, an effect 20 seconds.
"""
import argparse
import concurrent.futures
import itertools
import os
import re
import subprocess
import sys
import threading

import effect_compare
import ram_compare
import soak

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


def pictures(film):
    """The film's pictures one after the other, each with the frame of the game (port/runtime/script.c)."""
    with film as f:
        for line in iter(f.readline, b""):
            _, frame, w, h, _ = effect_compare.film_line(line)
            yield frame, f.read(w * h * 3)


def play(args, name, fixture, extra, fill):
    """Start the program, with its film going into a pipe: that of a long fight would fill the disk."""
    out = os.path.join(folder(fill), "unset", name)
    os.makedirs(out, exist_ok=True)
    log = os.path.join(out, "log")
    film, into = os.pipe()
    command = [os.path.join(folder(fill), "host", "ff8"), "--disc", args.disc, "--psxrel", os.path.join(folder(fill), "psxrel.bin"),
               "--software", "--no-wait", "--scenario", fixture, "--frames", str(args.frames),
               "--film", "%d:%d:/dev/fd/%d" % (args.start, args.frames - args.start - 1, into)] + extra
    with open(log, "wb") as f:
        program = subprocess.Popen(command, cwd=out, stdout=f, stderr=subprocess.STDOUT, pass_fds=[into])
    os.close(into)
    return program, os.fdopen(film, "rb", 1 << 20), log


def fixture_of(args, what):
    """The fixture for an effect, for soak.py's fight or walk ("battle:9", "field:180", "world:3"), or the one that is named."""
    kind, _, number = what.partition(":")
    name = re.sub(r"\W", "", os.path.splitext(os.path.basename(what))[0])
    path = os.path.join(folder("zero"), "unset", "%s-%d.txt" % (name, args.seed))
    if what.isdigit():
        summon = re.search(r"^- name: effect_%03d\n.*?vram: (\w+)" % int(what), args.config, re.M | re.S)
        summon = summon is not None and int(summon.group(1), 16) == SUMMONS_AT
        text = (open(os.path.join(ROOT, "port", "scenarios", "battle_summon.txt")).read() if summon
                else "kind=battle\nbattle=%d\n%s%s" % (args.battle, effect_compare.PARTY, effect_compare.MONSTERS_ONLY))
        text += "\neffect=%s\n" % what
        extra = []
    elif kind in soak.KEYS and number.isdigit():
        text = "kind=%s\n%s=%s\nseed=%d\n" % (kind, soak.KEYS[kind], number, args.seed)
        if args.disc_number:
            text += "disc=%d\n" % args.disc_number
        if kind == "battle":
            text += "\n".join(soak.fight(argparse.Namespace(kind=kind, seed=args.seed, fight=args.level), int(number))) + "\n"
        extra = ["--after-battle", "120"] if kind == "battle" else ["--pad-random", str(args.seed + int(number))]
    else:
        return name, os.path.abspath(what), ["--pad-random", str(args.seed)] if args.pad_random else []
    with open(path, "w") as f:
        f.write(text)
    return name, path, extra


def check(args, what):
    name, fixture, extra = fixture_of(args, what)
    played = [play(args, name, fixture, extra, fill) for fill in FILLS]
    ends = threading.Timer(args.seconds, lambda: [p.kill() for p, _, _ in played])
    ends.start()
    first, count = None, 0
    for a, b in itertools.zip_longest(*(pictures(film) for _, film, _ in played)):
        if a != b:
            first = (a or b)[0]
            break
        count += 1
    if first is not None:
        for program, _, _ in played:
            program.kill()
    status = [program.wait() for program, _, _ in played]
    late = not ends.is_alive()
    ends.cancel()
    said = [re.findall(r"^(?:effect: it (?:starts|ends|calls)|fatal:).*", open(log, errors="replace").read(), re.M) for _, _, log in played]
    after = " after %d pictures" % count
    if first is not None:
        return name, "DIFFERS from frame %d on," % first + after
    if late:
        return name, "SAME, but time was up" + after
    if any(status):
        return name, "STOPS with status %d and %d" % tuple(status) + after
    if said[0] != said[1]:
        return name, "DIFFERS: %s | %s" % (said[0][-1:], said[1][-1:])
    if what.isdigit() and not any("it ends" in line for line in said[0]):
        return name, "SAME, but it didn't %s" % ("end" if said[0] else "start")
    return name, "SAME" + after


def span(what):
    """"5-8" is the effects 5 to 8, and "battle:5-8" the battles."""
    m = re.fullmatch(r"(\w+:)?(\d+)-(\d+)", what)
    return ["%s%d" % (m.group(1) or "", n) for n in range(int(m.group(2)), int(m.group(3)) + 1)] if m else [what]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--battle", type=int, default=40, help="where the effects play")
    ap.add_argument("--start", type=int, default=1, help="the first vblank whose picture counts")
    ap.add_argument("--frames", type=int, default=4400, help="how many vblanks to play")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--seconds", type=int, default=600)
    ap.add_argument("--seed", type=int, default=1, help="for the buttons of a fight or a walk")
    ap.add_argument("--level", type=int, default=60, help="of the party in a fight")
    ap.add_argument("--disc-number", type=int, help="which of the four --disc is, for the rooms that only it has")
    ap.add_argument("--pad-random", action="store_true", help="press buttons at random in the fixtures too")
    ap.add_argument("--no-build", action="store_true", help="both programs are there already")
    ap.add_argument("what", nargs="+", metavar="EFFECT|KIND:ID|FIXTURE")
    args = ap.parse_args()
    args.disc = os.path.abspath(args.disc)
    args.what = [n for what in args.what for n in span(what)]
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
