#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Capture what the PS1 game sends the GPU in one frame, to draw it with the port's renderers
(docs/port-plan.md task D2).

    gpu_capture.py --disc DISC.cue --frame N [--transition] [--out build/port/render/captures] FIXTURE

The PS1 emulator runs the fixture (port/scenarios/) up to frame N of its mode, counted as
port/tools/ram_compare.py counts them, and this writes two files:

    OUT/FIXTURE-N.gpu   the frame's display lists and the VRAM before them, for the programs' --replay
                        (port/runtime/replay.c has the layout)
    OUT/FIXTURE-N.ppm   the emulator's own picture of the frame

    render_compare.py --disc DISC.cue --replay OUT/FIXTURE-N.gpu --at 5

then compares the host's, the 3DS's and the emulator's pictures. A frame goes from the list with
its drawing environment to the next one. Lists at its end that only move images are left out: they
prepare the next frame.

With --transition and the world map's fixture, it walks until a battle starts and N counts vblanks
from the start of the transition to it. Each of its frames is drawn from the one before, so only
the replay's first (--at 1) can be the emulator's.

Needs the emulator (bash tools/emu/setup.sh) and the host program. Everything it writes comes from
the game and stays in build/.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys

import ram_compare as rc

VRAM_SIZE = 1024 * 512 * 2
LIST_BASE = 0x10000  # REPLAY_LIST in port/runtime/replay.c


def varint(data, at):
    value = shift = 0
    while True:
        byte = data[at]
        at += 1
        value |= (byte & 0x7F) << shift
        shift += 7
        if byte < 0x80:
            return value, at


def fields(data):
    """The fields of a protocol buffers message, which PCSX-Redux's states are: {number: value}."""
    at, found = 0, {}
    while at < len(data):
        key, at = varint(data, at)
        kind = key & 7
        if kind == 0:
            value, at = varint(data, at)
        else:
            size = {1: 8, 5: 4}.get(kind)
            if kind == 2:
                size, at = varint(data, at)
            value = data[at:at + size]
            at += size
        found[key >> 3] = value
    return found


def read_state(path):
    """(main RAM, VRAM) of a saved state."""
    state = fields(memoryview(open(path, "rb").read()))
    ram = next(v for v in fields(state[3]).values() if isinstance(v, memoryview) and len(v) >= 0x200000)
    return ram[:0x200000], bytes(fields(state[5])[3][:VRAM_SIZE])


def packets(ram, at):
    """The packets of a display list, each a tuple of GP0 words."""
    found = []
    while True:
        at &= 0x1FFFFC
        tag, = struct.unpack_from("<I", ram, at)
        if tag >> 24:
            found.append(struct.unpack_from("<%dI" % (tag >> 24), ram, at + 4))
        if tag & 0x800000:
            return found
        at = tag


def is_environment(packs):
    return len(packs) == 1 and packs[0][0] >> 24 == 0xE3 and packs[0][1] >> 24 == 0xE4


def only_moves(packs):
    return all(p[0] >> 24 in (0x01, 0x80, 0xA0) for p in packs)


def find_frame(lists):
    """The first frame's lists: (first, the one after the last)."""
    starts = [i for i, packs in enumerate(lists) if is_environment(packs)]
    if len(starts) < 2:
        sys.exit("no whole frame in %d display lists (--lists)" % len(lists))
    end = starts[1]
    while only_moves(lists[end - 1]):
        end -= 1
    return starts[0], end


def drawing_area(packs):
    start, end = packs[0][0], packs[0][1]
    x, y = start & 0x3FF, start >> 10 & 0x1FF
    return x, y, (end & 0x3FF) - x + 1, (end >> 10 & 0x1FF) - y + 1


def write_gpu(path, area, packs, vram):
    words = []
    for p in packs:
        words += [len(p) << 24 | LIST_BASE + 4 * (len(words) + 1 + len(p)), *p]
    words.append(0xFFFFFF)
    with open(path, "wb") as f:
        f.write(b"FF8GPU1\0" + struct.pack("<5I", *area, len(words)) + struct.pack("<%dI" % len(words), *words) + vram)


def write_ppm(path, area, vram):
    x, y, w, h = area
    rgb = bytearray()
    for row in range(y, y + h):
        for pixel in struct.unpack_from("<%dH" % w, vram, (row * 1024 + x) * 2):
            rgb += bytes((pixel << 3 & 0xF8, pixel >> 2 & 0xF8, pixel >> 7 & 0xF8))
    with open(path, "wb") as f:
        f.write(b"P6\n%d %d\n255\n" % (w, h) + rgb)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True)
    ap.add_argument("--frame", type=int, required=True)
    ap.add_argument("--transition", action="store_true")
    ap.add_argument("--lists", type=int, default=24, help="how many display lists to look for the frame in")
    ap.add_argument("--out", default=os.path.join(rc.ROOT, "build", "port", "render", "captures"))
    ap.add_argument("--seconds", type=int, default=1200)
    ap.add_argument("fixture")
    args = ap.parse_args()
    if not os.path.exists(rc.EMU):
        sys.exit("no emulator: bash tools/emu/setup.sh")
    disc, fixture = os.path.abspath(args.disc), os.path.abspath(args.fixture)
    name = "%s-%d" % ("transition" if args.transition else os.path.splitext(os.path.basename(fixture))[0], args.frame)
    out = os.path.abspath(args.out)
    work = os.path.join(out, name)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)

    pokes, log = os.path.join(work, "pokes.txt"), os.path.join(work, "emu.log")
    host_log = os.path.join(work, "host.log")
    # Only the settings matter: the port may well stop in a mode it can't run yet.
    rc.run([os.path.join(rc.ROOT, "build", "port", "host", "ff8"), "--disc", disc, "--scenario", fixture,
            "--scenario-pokes", pokes, "--frames", "3"], host_log, 45)
    if not os.path.exists(pokes) or not os.path.getsize(pokes):
        sys.exit("the host program didn't write the fixture's settings, see %s" % host_log)
    binary, mark, _ = rc.MARKS[rc.kind_of(fixture)]
    sig = subprocess.check_output([sys.executable, os.path.join(rc.ROOT, "tools", "emu", "sigs.py"), binary,
                                   "--only", mark], text=True).strip()
    env = dict(os.environ, EMU_SCENARIO=pokes, EMU_MARK=sig, CAPTURE_OUT=work, CAPTURE_FRAME=str(args.frame),
               CAPTURE_COUNT=str(args.lists))
    if args.transition:
        symbols = open(os.path.join(rc.ROOT, "config", "symbols.main.txt")).read()
        env["CAPTURE_TRANSITION"] = re.search(r"^startBattleTransition = 0x(\w+)", symbols, re.M).group(1)
    rc.run([rc.EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu", "-memcard1=" +
            os.path.join(work, "card.mcd"), "-iso", disc, "-run", "-interpreter", "-debugger", "-dofile",
            os.path.join(rc.ROOT, "tools", "emu", "scenario.lua"), "-dofile",
            os.path.join(rc.ROOT, "port", "tools", "gpu_capture.lua")], log, args.seconds, env, work)

    sent = [int(m, 16) for m in re.findall(r"CAPTURE \d+ list (\w+)", open(log, errors="replace").read())]
    if len(sent) != args.lists:
        sys.exit("%d of %d display lists captured, see %s" % (len(sent), args.lists, log))
    states = [os.path.join(work, "%d.state" % i) for i in range(len(sent))]
    lists = [packets(read_state(path)[0], at) for path, at in zip(states, sent)]
    first, end = find_frame(lists)
    area, packs = drawing_area(lists[first]), [p for packs in lists[first:end] for p in packs]
    base = os.path.join(out, name)
    write_gpu(base + ".gpu", area, packs, read_state(states[first])[1])
    write_ppm(base + ".ppm", area, read_state(states[end])[1])
    for path in states:
        os.remove(path)
    print("%s: %d packets in %d lists, drawn at %d,%d %dx%d" %
          ((os.path.relpath(base + ".gpu"), len(packs), end - first) + area))


if __name__ == "__main__":
    main()
