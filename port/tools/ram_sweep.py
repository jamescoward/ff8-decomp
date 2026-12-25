#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare the port's main RAM with the PS1's in many rooms or battles, a few seconds for each
(docs/port-plan.md task C8).

    ram_sweep.py --disc DISC.cue --kind field|world|battle|menu [--walk] [--seed N] [--frames N,N,...] [--party A,B]
                 [--jobs N] [--out build/port/sweep] [--program build/port/host/ff8] ID...

ram_compare.py boots the console for each fixture. This boots it once for each of --jobs emulators (default 2), and
starts every fixture from a saved state (ram_sweep.lua). An ID is a field's number, a battle's encounter or a world
map entrance, or START-END (END included). It needs the emulator (bash tools/emu/setup.sh), the extracted disc and
psxrel.bin.

A field starts with the player where a fixture without a place puts him, and nobody at the controls. With --walk he
comes in through one of the room's real entrances, taken from the exits and scripts that lead there, and walks, talks,
challenges to cards and opens the menu at random. On the world map he walks about. A battle is fought with random
commands by a party as strong as at the start of the game. For --kind menu an ID is any number: it opens the menu in
the hall of Balamb Garden, with everybody in it, all items and magic, and goes through it at random, another way for
each. The same --seed does the same.

It prints, for each frame of --frames, the bytes that differ for each data symbol, without what
port/config/ram_diff.txt and ram_sweep.txt explain (and battle.ram_diff.txt or world.ram_diff.txt), the packets the
two draw ("drawn"), and the unused fourth halfword of vectors ("padding"). What to look at is a difference in the
game's state that stays. Known and harmless:

  - a scene that waits for its music to load (LOADSYNC), or a battle for its files, goes on later on the PS1. For a
    battle the port is given the frames in which the PS1 had its first files;
  - the PS1 misses buttons pressed while a menu loads, and then does something else in it;
  - now and then the emulator never ends a read in the background, as a room read ahead or the world map's blocks;
  - the PS1 can be in the middle of reading the next room ahead ("read ahead");
  - through a door, or back from the menu, the two are a frame apart from then on, and so is whatever moves. In a menu
    the room behind it counts as "the field";
  - the gauges of a battle can be a tick apart;
  - an effect that the port has to stop, since a function of it has no C. The line says "stopped" then.

Everything in --out comes from the game: keep it in build/. Each fixture's folder there has fixture.txt, the two
images for each frame, and ram_diff.py's whole list.
"""
import argparse
import collections
import concurrent.futures
import glob
import os
import random
import re
import struct
import subprocess
import sys
import time

import ram_compare
import soak

ROOT = ram_compare.ROOT
sys.path.insert(0, os.path.join(ROOT, "tools", "extract"))
from unlzs import decompress  # noqa: E402

CROSS, CIRCLE, TRIANGLE, SQUARE, L1, R1 = 0x40, 0x20, 0x10, 0x80, 0x4, 0x8
UP, RIGHT, DOWN, LEFT = 0x1000, 0x2000, 0x4000, 0x8000
HALL = "field=165\nx=-2765\ny=-5421\ntriangle=212\nmembers=63\nabilities=1\n"  # everybody has joined
WAYS = [UP, RIGHT, DOWN, LEFT, UP | RIGHT, UP | LEFT, DOWN | RIGHT, DOWN | LEFT]
IMAGE = os.path.join(ROOT, "rom", "SLUS-00892", "FF8DISC1.IMG")
IMAGE_SECTOR = 826  # the disc's sector that IMAGE starts at (disc1.iso.xml), which the field's table counts from
FIELD_BASE = 0x800E1000  # where a field's data archive goes (include/field/field_data.h)
GATEWAYS, GATEWAY_SIZE, GATEWAY_COUNT = 0x64, 0x20, 12
MAPJUMP, MAPJUMP3, PUSH = 0x29, 0x2A, 0x07  # opcodes of the field's scripts
READ_DONE = ("battle", "func_800C52C4")
READS_TO_ALIGN, READS_GIVEN = 8, 60
BATTLE_STATE = [(0x82DD0, 0x84000), (0xEC000, 0xFB000)]
# Packets and ordering tables, the draw points, whose shimmer goes by the clock, and the scanlines the field took.
FIELD_DRAWN = {"g_packetBuffer", "g_textBlinkTint", "D_800706A0", "D_800C6DA0", "D_800C7218", "D_800CD1B0", "D_800D5EA0",
               "D_800D5EA8"}
BATTLE_DRAWN = {"g_packetBuffer", "D_800F1BE8", "D_800F606C", "D_800FB458", "D_80106000"}
# For each kind: the overlay whose symbols name what differs, the frames compared, and what is only drawn.
KINDS = {"field": ("field", [100, 600], FIELD_DRAWN),
         "world": ("world", [200, 600], {"g_packetBuffer"}),
         "battle": ("battle", [80, 160, 240, 320, 400], BATTLE_DRAWN),
         "menu": ("field", [400, 800, 1200], FIELD_DRAWN)}
# In the field: its code and data, its models, and the next room's file.
FIELD, MODELS, READ_AHEAD, READ_AHEAD_END = 0x80098000, 0x80100000, 0x801A0000, 0x801D5000


def entrances():
    """For each field, (x, y, triangle, facing) of every way in: the exits of other fields and their scripts."""
    overlay, out = open(soak.FIELD_OVERLAY, "rb").read(), collections.defaultdict(list)
    places = struct.unpack_from("<%dh" % soak.FIELDS, overlay, soak.FIELD_INDEX)
    with open(IMAGE, "rb") as image:
        for field in soak.fields():
            sector, size = struct.unpack_from("<2I", overlay, soak.FIELD_FILES + places[field] * 24)
            image.seek((sector - IMAGE_SECTOR) * 2048)
            data = decompress(image.read(size))
            members = [at - FIELD_BASE for at in struct.unpack_from("<12I", data)]
            for i in range(GATEWAY_COUNT):
                at = members[0] + GATEWAYS + i * GATEWAY_SIZE
                x, y, triangle, to = struct.unpack_from("<2h2H", data, at + 12)
                if soak.FIRST_FIELD <= to < soak.FIELDS and triangle != 0xFFFF:
                    out[to].append((x, y, triangle, data[at + 0x1C]))
            script = data[members[10]:members[11]]
            words = struct.unpack("<%dI" % (len(script) // 4), script[:len(script) // 4 * 4])
            for i, word in enumerate(words):
                count = {MAPJUMP: 4, MAPJUMP3: 5}.get(word >> 24)
                pushed = words[max(i - count, 0):i] if count else ()
                if count and len(pushed) == count and all(w >> 24 == PUSH for w in pushed):
                    values = [((w & 0xFFFFFF) ^ 0x800000) - 0x800000 for w in pushed]
                    out[values[0]].append((values[1], values[2], word & 0xFFFFFF, values[-1] & 0xFF))
    return out


def presses(pick, first, last, choose):
    """pad= lines: a button and how long, let go again, and a short wait, over and over."""
    out, frame = [], first
    while frame < last and len(out) < soak.MAX_CHANGES - 1:
        button, held = choose(pick)
        out += ["%d:%d" % (frame, button), "%d:0" % (frame + held)]
        frame += held + pick.randrange(4, 12)
    return "".join("pad=%s\n" % ",".join(out[i:i + 20]) for i in range(0, len(out), 20))


def walking(pick):
    if pick.random() < 0.5:
        return pick.choice(WAYS), pick.randrange(10, 60)
    return pick.choice([CROSS] * 40 + [SQUARE] * 5 + [CIRCLE] * 2 + [TRIANGLE] * 2), 3


def in_menus(pick):
    others = [UP, LEFT, SQUARE, L1, R1] * 2 + [CIRCLE]
    return pick.choice([CROSS] * 14 + [DOWN] * 8 + [TRIANGLE] * 7 + [RIGHT] * 4 + others), 4


def commands(pick):
    return pick.choice([CROSS] * 13 + [DOWN] * 6 + [UP] * 2 + [TRIANGLE]), 3


def fixture(args, number, ways_in):
    pick, last = random.Random("%d %d" % (args.seed, number)), max(args.frames)
    if args.kind == "menu":
        party = "party1=%d\nparty2=%d\nkit=4\nlevel=12\npad=60:%d,64:0\n" % (*args.party, CIRCLE)
        return "kind=field\nseed=%d\n" % args.seed + HALL + party + presses(pick, 150, last, in_menus)
    text = "kind=%s\n%s=%d\nseed=%d\n" % (args.kind, soak.KEYS[args.kind], number, args.seed)
    party = "party1=%d\nparty2=%d\nkit=1\n" % tuple(args.party)
    if args.kind == "battle":
        return text + party + presses(pick, 60, last, commands)
    if not args.walk:
        return text
    if args.kind == "world":
        return text + party + presses(pick, 50, last, lambda pick: (pick.choice(WAYS), pick.randrange(10, 60)))
    if ways_in[number]:
        text += "x=%d\ny=%d\ntriangle=%d\nfacing=%d\n" % pick.choice(ways_in[number])
    return text + party + "cards=3\n" + presses(pick, 50, last, walking)


class Sweep:
    def __init__(self, args):
        self.args = args
        self.explained = [os.path.join(ROOT, "port", "config", name) for name in ("ram_diff.txt", "ram_sweep.txt")]
        if args.kind in ("battle", "world"):
            self.explained.append(os.path.join(ROOT, "port", "scenarios", args.kind + ".ram_diff.txt"))

    def path(self, number, name):
        return os.path.join(self.args.out, "%s%d" % (self.args.kind, number), name)

    def port(self, number, text, frames, name="port"):
        """Run the fixture in the port. Returns whether it got to the last frame."""
        args = self.args
        with open(self.path(number, "fixture.txt"), "w") as f:
            f.write(text)
        command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario",
                   self.path(number, "fixture.txt"), "--scenario-pokes", self.path(number, "pokes")]
        for frame in frames:
            command += ["--ram-at", "%d:%s" % (frame, self.path(number, "%s%d.bin" % (name, frame)))]
        ram_compare.run(command, self.path(number, "port.log"), args.seconds)
        return os.path.exists(self.path(number, "%s%d.bin" % (name, frames[-1])))

    def emulator(self, job, numbers):
        """Run the fixtures in one emulator after the other: now and then PCSX-Redux stops for good on a read from the
        CD, and then a new one goes on from that fixture. Returns, for each battle, its first buffer and the frames of
        its reads."""
        folder, out, tried = os.path.join(self.args.out, "emulator%d" % job), {}, None
        os.makedirs(folder, exist_ok=True)
        while numbers:
            text = self.emulate(folder, numbers)
            count = len(re.findall(r"^JOB \d+ (?:done|gave up)", text, re.M))
            for i, n in enumerate(numbers[:count], 1):
                buffer = re.search(r"^BUFFER %d (\d+)" % i, text, re.M)
                reads = [int(frame) for frame in re.findall(r"^READ %d (\d+)" % i, text, re.M)]
                out[n] = int(buffer.group(1)) if buffer else 0, reads[:READS_GIVEN]
            numbers = numbers[count:]
            if numbers and tried == numbers[0]:
                out[numbers[0]] = 0, []
                numbers = numbers[1:]
            tried = numbers[0] if numbers else None
        return out

    def emulate(self, folder, numbers):
        """One emulator, until it is through or has finished no fixture for a while. Returns its log."""
        with open(os.path.join(folder, "jobs"), "w") as f:
            for n in numbers:
                f.write("%s %s\n" % (self.path(n, "pokes"), ",".join(
                    "%d:%s" % (frame, self.path(n, "ps1%d.bin" % frame)) for frame in self.args.frames)))
        marks = list(ram_compare.MARKS.values()) + ram_compare.OTHER_MARKS
        signature = ram_compare.signature_of
        env = dict(os.environ, SWEEP_JOBS=os.path.join(folder, "jobs"),
                   SWEEP_MARK=",".join("%s %d" % (signature(*m[:2]), ram_compare.PAD_LEAD.get(m[1], 0)) for m in marks),
                   SWEEP_SEED_AT=",".join(signature(ram_compare.MARKS[kind][0], name)
                                          for kind, names in ram_compare.SEEDS.items() for name in names),
                   SWEEP_READ=signature(*READ_DONE))
        command = [ram_compare.EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu",
                   "-memcard1=" + os.path.join(folder, "card.mcd"), "-iso", self.args.disc, "-run", "-interpreter",
                   "-debugger", "-dofile", os.path.join(ROOT, "port", "tools", "ram_sweep.lua")]
        path, seen = os.path.join(folder, "log"), -1
        with open(path, "wb") as log:
            emulator = subprocess.Popen(command, cwd=folder, env=env, stdout=log, stderr=subprocess.STDOUT)
        while emulator.poll() is None:
            time.sleep(1)
            text = open(path, errors="replace").read()
            count = len(re.findall(r"^JOB ", text, re.M))
            if count != seen:
                seen, since = count, time.time()
            elif time.time() - since > self.args.stuck:
                emulator.kill()
                emulator.wait()
        return open(path, errors="replace").read()

    def distance(self, number, name, frame):
        images = [open(self.path(number, "%s%d.bin" % (n, frame)), "rb").read() for n in (name, "ps1")]
        return sum(a != b for start, end in BATTLE_STATE for a, b in zip(*(image[start:end] for image in images)))

    def align(self, number, text, buffer, reads):
        """A file can be there after the battle has looked for it in that frame. So try each of the first one and two
        frames later, and keep what is nearest to the PS1 at the first frame compared."""
        frame, best = self.args.frames[0], None

        def given(reads):
            return text + "buffer=%d\n" % buffer + ("reads=%s\n" % ",".join(map(str, reads)) if reads else "")

        for i, later in [(0, 0)] + [(i, n) for i in range(min(READS_TO_ALIGN, len(reads))) for n in (1, 2)]:
            tried = [r + later * (k == i) for k, r in enumerate(reads)]
            if self.port(number, given(tried), [frame], "try"):
                now = self.distance(number, "try", frame)
                if best is None or now < best:
                    best, reads = now, tried
                os.remove(self.path(number, "try%d.bin" % frame))
        return given(reads)

    def compare(self, number, frame):
        args = self.args
        if not os.path.exists(self.path(number, "ps1%d.bin" % frame)):
            return "the PS1 didn't get there"
        if not os.path.exists(self.path(number, "port%d.bin" % frame)):
            return "the port didn't get there"
        overlay, _, drawn = KINDS[args.kind]
        command = [sys.executable, os.path.join(ROOT, "port", "tools", "ram_diff.py"), "--program", args.program,
                   "--port", self.path(number, "port%d.bin" % frame), "--emu", self.path(number, "ps1%d.bin" % frame),
                   "--linkinfo", os.path.join(os.path.dirname(args.program), "gen", "linkinfo.json"),
                   "--binaries", overlay, "--limit", "1000000", "--explained"] + self.explained
        done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True)
        with open(self.path(number, "diff%d.txt" % frame), "w") as f:
            f.write(done.stdout)
        if done.returncode not in (0, 1) or "Traceback" in done.stdout:
            sys.exit("ram_diff.py failed: %s" % done.stdout[-500:])
        count = collections.Counter()
        for start, size, name, port, ps1 in re.findall(
                r"unexplained 0x(\w+)\.\.0x\w+ +(\d+) bytes +(\w+)\S*: port (\w+) emu (\w+)", done.stdout):
            at = int(start, 16)
            if name in drawn:
                name = "drawn"
            elif args.kind == "menu" and FIELD <= at < READ_AHEAD:
                name = "the field"
            elif args.kind in ("field", "menu") and READ_AHEAD <= at < READ_AHEAD_END:
                name = "read ahead"
            elif args.kind in ("field", "menu") and at >= MODELS:
                name = "padding" if at % 4 >= 2 and port[4:] == ps1[4:] else "0x%08X" % (at & ~0xFFF)
            count[name] += int(size)
        shown = ["%s %d" % item for item in count.most_common(8)]
        return ", ".join(shown + ["and %d more" % (len(count) - 8)] * (len(count) > 8)) or "the same"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--kind", choices=sorted(KINDS), required=True)
    ap.add_argument("--walk", action="store_true")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--frames", type=lambda text: sorted(int(n) for n in text.split(",")))
    ap.add_argument("--party", type=lambda text: [int(n) for n in text.split(",")], default=[3, 1])
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--seconds", type=int, default=120, help="how long each run of the port may take")
    ap.add_argument("--stuck", type=int, default=300, help="after how long without a finished fixture an emulator is stuck")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "sweep"))
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build", "port", "psxrel.bin"))
    ap.add_argument("ids", nargs="+", type=soak.ids, metavar="ID")
    args = ap.parse_args()
    args.disc, args.out, args.program = map(os.path.abspath, (args.disc, args.out, args.program))
    args.frames = args.frames or KINDS[args.kind][1]
    if not os.path.exists(ram_compare.EMU):
        sys.exit("no emulator: bash tools/emu/setup.sh")
    sweep, numbers = Sweep(args), [number for some in args.ids for number in some]
    ways_in = entrances() if args.walk and args.kind == "field" else {}
    texts = {n: fixture(args, n, ways_in) for n in numbers}

    def first(n):
        """The port writes the variables the fixture sets, for the emulator, whether it gets to the end or not."""
        os.makedirs(os.path.dirname(sweep.path(n, "")), exist_ok=True)
        for old in glob.glob(sweep.path(n, "*.bin")):
            os.remove(old)
        sweep.port(n, texts[n], args.frames if args.kind != "battle" else [1])

    def second(n):
        if args.kind == "battle":
            texts[n] = sweep.align(n, texts[n], *starts[n])
            sweep.port(n, texts[n], args.frames)
        stopped = "which has no C yet, and ends there" in open(sweep.path(n, "port.log"), errors="replace").read()
        return n, stopped, [sweep.compare(n, frame) for frame in args.frames]

    starts = {}
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        list(pool.map(first, numbers))
        shares = [numbers[i::args.jobs] for i in range(args.jobs) if numbers[i::args.jobs]]
        for done in pool.map(sweep.emulator, range(len(shares)), shares):
            starts.update(done)
        for n, stopped, found in pool.map(second, numbers):
            print("%s %d%s" % (args.kind, n, ": the port stopped an effect" * stopped))
            for frame, what in zip(args.frames, found):
                print("  %5d  %s" % (frame, what), flush=True)


if __name__ == "__main__":
    main()
