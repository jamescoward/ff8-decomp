#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the host program from many places with random buttons, and list what stops it
(docs/port-plan.md task D5).

    soak.py --disc DISC [--kind field|battle|world|effect] [--frames N] [--seed N] [--party A,B] [--var256 N]
            [--fight LEVEL] [--disc-number N] [--continue-missing] [--jobs N] [--seconds N]
            [--program build/port/host/ff8] [--out build/port/soak] [ID...]

An ID is a field's number, a battle's encounter or a world map entrance, or START-END (END included).
Without any, every field on the disc is run (it takes the extracted disc: make extract). A few of those
are leftovers that the PS1 doesn't start either: 83, 99, 329 and 718. Each one runs as a fixture for N frames (vblanks, default 2000) with --pad-random, --no-wait and --software, which is
several times faster than the game. The same seed presses the same buttons.

For another disc than the first, give its image and --disc-number, and name the fields: the list without any
is disc 1's (docs/port-plan.md has disc 2's).

With --fight each battle is played to its end by a party of that level that has everything (kit=4 in
port/runtime/scenario.c): the buttons go through the command menus at random, and one battle in ten is
run from. The party, its commands and the buttons go by the seed and the battle, and are all in the fixture,
so the emulator can play the same (tools/emu/scenario.lua). A run passes when the battle ends, however it ends,
and the game goes on for two more seconds. For each it prints how it ended and what the port left out. Give
--frames enough: 30000 is about eight minutes.

With --kind effect an ID is a battle effect, 1 to 343, and battle 147 is played with --fight and that effect in
place of every action's (effect= in port/runtime/scenario.c), or of the monsters' only when nothing else has it. It
says whether the effect ran, and to which end. It needs the extracted disc.
Five can't be shown there and are no fault: 20, 76 and 280 crash (20 moves a monster that only battle 63 has, 76
needs its own stage, and 280 has room for the party's three), and the battle stands still after 101 and 211, which
take a fighter or the menus away for what comes next in battles 431 and 796.

With --disc-speed N the game's files come in the background, at N KB a second, as they do on the 3DS.
A run with the same seed then isn't the same again.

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
import random
import re
import struct
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
KEYS = {"field": "field", "battle": "battle", "world": "entrance", "effect": "effect"}
EFFECT_BATTLE = 147  # a monster in it soon uses an ability
LAST_EFFECT = 343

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


CROSS, CIRCLE, TRIANGLE, UP, RIGHT, DOWN, LEFT, ESCAPE = 0x40, 0x20, 0x10, 0x1000, 0x2000, 0x4000, 0x8000, 0x3
CHOICES = [CROSS] * 55 + [DOWN] * 22 + [UP] * 8 + [LEFT] * 4 + [RIGHT] * 4 + [CIRCLE] * 2 + [TRIANGLE] * 3 + [0] * 2
LIMIT_BREAK = [RIGHT, RIGHT | CROSS, RIGHT, 0]  # on Attack, when the character has one: Right has to stay held
MENU_FRAME = 60  # the first menus come up soon after
MAX_CHANGES = 4096  # as many as a fixture takes (MAX_PADS)


def fight(args, number):
    """The fixture's lines for a party that fights the battle, with its buttons by the battle's frames."""
    pick = random.Random("%d %d" % (args.seed, number))
    party = pick.sample(range(1, 6), 2)
    lines = ["buffer=1", "party1=%d" % party[0], "party2=%d" % party[1], "kit=4", "level=%d" % args.fight]
    presses, frame = [], MENU_FRAME
    if args.kind == "battle" and pick.random() < 0.1:
        presses.append("%d:%d" % (frame, ESCAPE))
    else:
        while len(presses) < MAX_CHANGES - len(LIMIT_BREAK):
            for button in LIMIT_BREAK if pick.random() < 0.05 else [pick.choice(CHOICES), 0]:
                presses.append("%d:%d" % (frame, button))
                frame += 3 if button else 2 + pick.randrange(3)
    return lines + ["pad=" + ",".join(presses[i:i + 30]) for i in range(0, len(presses), 30)]


def ending(text):
    """How a battle ended, and what the port left out of it, from the log."""
    over = re.search(r"^battle: over at vblank (\d+), (\d+) won, (\d+) lost, (\d+) escaped", text, re.M)
    how = [name for name, count in zip(("won", "lost", "escaped"), over.groups()[1:]) if count != "0"]
    left_out = sorted(set(re.findall(r"^effect: it calls e(\d+)_", text, re.M)))
    return "%s after %s vblanks%s" % (" and ".join(how) or "over, but not counted", over.group(1),
                                      ", without effects " + " ".join(left_out) if left_out else "")


def monsters_only():
    """The effects that nothing of the party's has, from the disc's kernel (make extract)."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "agent"))
    from effects_order import KERNEL, disc_files
    kernel, party = disc_files()["kernel.bin"], set()
    for table, (start, size, count, at) in KERNEL.items():
        if table != "attack":
            party |= {struct.unpack_from("<H", kernel, start + size * i + at)[0] for i in range(count)}
    return set(range(1, LAST_EFFECT + 1)) - party


def run(args, number):
    name = "%s%d" % (args.kind, number)
    fixture = os.path.join(args.out, name + ".txt")
    with open(fixture, "w") as f:
        kind = "battle\nbattle=%d" % EFFECT_BATTLE if args.kind == "effect" else args.kind
        f.write("kind=%s\n%s=%d\nseed=%d\n" % (kind, KEYS[args.kind], number, args.seed))
        if args.kind == "effect" and number in args.monsters_only:
            f.write("effect_monsters=1\n")
        for key, value in zip(("party1", "party2"), args.party):
            f.write("%s=%d\n" % (key, value))
        if args.disc_number is not None:
            f.write("disc=%d\n" % args.disc_number)
        if args.var256 is not None:
            f.write("var256=%d\n" % args.var256)
        if args.fight is not None:
            f.write("\n".join(fight(args, number)) + "\n")
    command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario", fixture,
               "--frames", str(args.frames)]
    command += ["--pad-random", str(args.seed + number)] if args.fight is None else ["--after-battle", "120"]
    command += ["--continue-missing"] * args.continue_missing
    command += ["--disc-speed", str(args.disc_speed)] if args.disc_speed else []
    log = os.path.join(args.out, name + ".log")
    with open(log, "wb") as f:
        try:
            status = subprocess.run(command, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, timeout=args.seconds).returncode
        except subprocess.TimeoutExpired:
            return number, "still running after %d seconds" % args.seconds
    text = open(log, errors="replace").read()
    fatal = re.search(r"^fatal: (.*)", text, re.M)
    if args.fight is not None and status == 0:
        if "\nbattle: stopping" not in text:
            loads = re.findall(r"^effect: number \d+ loads at vblank (\d+)", text, re.M)
            return number, "it doesn't end, and the last effect loads at vblank %s" % (loads[-1] if loads else "none")
        times = "" if args.kind == "battle" else "the effect ran %d times, " % text.count("\neffect: number %d for" % number)
        print("%s %d: %s%s" % (args.kind, number, times, ending(text)), flush=True)
        return number, None
    if status == 0 and "\nframes: stopping" in text:
        return number, "it never drew a frame" if "\nscenario: 0 frames" in text else None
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
    ap.add_argument("--fight", type=int, metavar="LEVEL")
    ap.add_argument("--disc-number", type=int)
    ap.add_argument("--continue-missing", action="store_true")
    ap.add_argument("--disc-speed", type=int)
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
    if args.fight is not None and args.kind not in ("battle", "effect"):
        ap.error("--fight is for --kind battle and effect")
    if args.fight is None and args.kind == "effect":
        ap.error("--kind effect needs --fight")
    if args.fight is not None and args.party:
        ap.error("--fight picks its own party")
    args.monsters_only = monsters_only() if args.kind == "effect" else set()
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
    print("%d of %d %s" % (len(numbers) - stopped, len(numbers),
                           "reached %d frames" % args.frames if args.fight is None else "battles ended"))
    return 1 if stopped else 0


if __name__ == "__main__":
    sys.exit(main())
