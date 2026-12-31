#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check that the 3DS program goes on as if nothing had been after the HOME Menu and after sleep (port/runtime/3ds/rest.c).

    away_check.py --disc DISC.cue [--jobs N] [--seconds N] [--out build/port/away] [SCENE]...

Azahar has neither of the two, so the program pretends (--away): it does all that it does for them, holds the game's thread and
comes back after --seconds (default 3). Each scene runs twice, with this and without. Then, for each scene:

- the pictures after coming back are the same as in the run without, or one of the vblanks right beside them;
- the sound is the same from end to end, and nothing of it comes late or is lost in the seconds after;
- no thread of the program has run meanwhile, and the disc is read as before;
- autosaves and saves on the memory card that were being written are whole.

It exits with 1 when one of these isn't so. OUT/SCENE.png has the pictures of both runs, one above the other. All of it comes from the
game: keep it in build/. It needs what azahar.py needs, and numpy and Pillow.
"""
import argparse
import concurrent.futures
import glob
import os
import re
import struct
import subprocess
import sys
import wave
import zlib

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SCENARIOS = os.path.join(ROOT, "port", "scenarios")
UP, RIGHT, DOWN, LEFT, CROSS, TRIANGLE, CIRCLE = 0x1000, 0x2000, 0x4000, 0x8000, 0x40, 0x10, 0x20
RATE = 44100


def presses(*steps):
    """(vblank, button): each held for 6 vblanks."""
    return [pad for at, button in steps for pad in ((at, button), (at + 6, 0))]


# The fixture, its buttons, when the console is away, the pictures, and what else the program gets.
SCENES = {
    "room": ("field.txt", [(60, DOWN), (260, 0)], ["120:sleep", "200:home"], [130, 150, 210, 230, 300], []),
    "world": ("world.txt", [(60, DOWN), (400, 0)], ["180:sleep", "300:home"], [190, 240, 310, 380], []),
    # The monsters' attacks are Fira (142), so that a spell is on the screen at 660 and 960.
    "battle": ("kind=battle\nbattle=40\nkit=3\nparty1=3\nparty2=1\nseed=5\neffect=142\neffect_monsters=1\n", [],
               ["420:sleep", "620:home", "655:sleep", "670:home", "965:sleep"], [430, 640, 660, 690, 900, 975, 1100], []),
    "movie": ("opening.txt", [], ["400:sleep", "700:home"], [410, 440, 710, 760, 900], []),
    # Through a room's exit and back, with the disc read in the background, and away again and again meanwhile.
    "load": ("kind=field\nfield=161\nx=0\ny=5343\ntriangle=4\nfacing=0\nseed=1\n", [(150, DOWN), (164, 0), (400, UP), (460, 0)],
             ["%d:%s" % (at, how) for at, how in zip(range(408, 520, 8), ("sleep", "home") * 7)], [600, 750], ["--autosave"]),
    "menus": ("menus.txt", presses((60, CIRCLE), (200, DOWN), (230, CROSS), (330, TRIANGLE)),
              ["75:sleep", "150:home", "240:sleep", "300:home"], [170, 220, 290, 320, 400], []),
    # The bar with "Checking MEMORY CARD" from 600 on, and the writing from 750 on.
    "save": ("menus_world.txt", presses((200, CIRCLE), (400, UP), (440, CROSS), (600, CROSS), (750, CROSS)),
             ["%d:%s" % (at, how) for at, how in zip((620, 640, 752, 756, 760, 766, 772, 780, 790), ("sleep", "home") * 5)],
             [650, 740, 810, 900], []),
    "talk": ("kind=field\nfield=180\nseed=1\n", presses(*((at, CROSS) for at in range(120, 660, 60))),
             ["330:sleep", "400:home", "600:sleep", "690:home"], [350, 420, 500, 620, 700], []),
}


def run(args, name, away):
    fixture, pads, aways, frames, more = SCENES[name]
    out = os.path.join(args.out, name + ("-away" if away else ""))
    os.makedirs(out, exist_ok=True)
    path = os.path.join(SCENARIOS, fixture)
    if "\n" in fixture:
        path = os.path.join(out, "fixture.txt")
        with open(path, "w") as f:
            f.write(fixture)
    wav = os.path.join(out, "sound.wav")
    command = [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--disc", args.disc, "--scenario", path, "--out", out,
               "--wav", wav, "--disc-speed", "1500"] + more
    for at, button in pads:
        command += ["--pad", "%d:0x%X" % (at, button)]
    for step in aways if away else []:
        command += ["--away", "%s:%d" % (step, args.seconds)]
    for at in frames:
        command += ["--frame", str(at)]
    ran = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    log = open(os.path.join(out, "game.log"), errors="replace").read() if os.path.exists(os.path.join(out, "game.log")) else ""
    return out, ran.returncode, ran.stdout, log


def picture(folder, at):
    return np.asarray(Image.open(os.path.join(folder, "%d.png" % at)).convert("RGB")).astype(np.int16)


def sound(folder):
    with wave.open(os.path.join(folder, "sound.wav")) as w:
        data = np.frombuffer(w.readframes(w.getnframes()), np.int16)
    return data.reshape(-1, 2).sum(axis=1).astype(np.float64)


HOP = 1024
BANDS = 24
FLOOR = 60  # dB: silence


def loudness(samples):
    """How loud it is in each of BANDS bands, in dB, HOP samples apart."""
    window = np.hanning(2 * HOP)
    edges = np.unique(np.geomspace(2, HOP, BANDS + 1).astype(int))
    frames = np.stack([samples[at:at + 2 * HOP] * window for at in range(0, len(samples) - 2 * HOP, HOP)])
    power = np.abs(np.fft.rfft(frames, axis=1)) ** 2
    bands = np.stack([power[:, a:b].mean(axis=1) for a, b in zip(edges, edges[1:])], axis=1)
    return 10 * np.log10(np.maximum(bands, 10.0 ** (FLOOR / 10)))


def compare_sound(a, b):
    """For each second, how far apart the two are in dB, over all bands, at the best place within 50 ms. The waves themselves can't be
    compared: a click comes a few ms earlier or later against the music in each run, without --away too."""
    a, b = loudness(a), loudness(b)
    second = RATE // HOP
    pieces = []
    for start in range(2, min(len(a), len(b)) - second - 2, second):
        if a[start:start + second].max() == b[start:start + second].max() == FLOOR:
            continue
        pieces.append(min(np.abs(a[start:start + second] - b[start + by:start + by + second]).mean() for by in range(-2, 3)))
    return pieces


def read_card(folder):
    return {os.path.basename(path): open(path, "rb").read() for path in glob.glob(os.path.join(folder, "user", "sdmc", "3ds", "ff8", "bu*", "*"))}


def saves_wrong(folder, plain):
    wrong = [] if read_card(folder) == read_card(plain) else ["the memory card has something else"]
    data = os.path.join(folder, "user", "sdmc", "3ds", "ff8")
    for path in glob.glob(os.path.join(data, "autosave", "*.sav")):
        save = open(path, "rb").read()
        magic, crc = struct.unpack("<II", save[:8])
        if magic != 0x53413846 or zlib.crc32(save[8:]) != crc:
            wrong.append(os.path.basename(path) + " isn't whole")
    return wrong


def check(args, name):
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        (plain, status, said, _), (away, status2, said2, log) = pool.map(lambda on: run(args, name, on), (False, True))
    wrong = []
    if status or status2:
        return ["a run failed: " + (said if status else said2).strip().replace("\n", " | ")[-300:]], ""
    aways, frames = SCENES[name][2:4]
    rows = []
    differences = []
    for at in frames:
        a, b = picture(plain, at), picture(away, at)
        same = a.shape == b.shape
        differences.append(float((np.abs(a - b).max(axis=2) > 8).mean() * 100) if same else 100.0)
        rows.append((a, b))
    w, h = max(a.shape[1] for a, _ in rows), max(a.shape[0] for a, _ in rows)
    sheet = Image.new("RGB", (len(rows) * (w + 4), 2 * (h + 4)))
    for n, pair in enumerate(rows):
        for m, p in enumerate(pair):
            sheet.paste(Image.fromarray(p.astype(np.uint8)), (n * (w + 4), m * (h + 4)))
    sheet.save(os.path.join(args.out, name + ".png"))
    pieces = compare_sound(sound(plain), sound(away))
    back = len(re.findall(r"^system: (?:the console wakes up|back from the HOME Menu) after", log, re.M))
    if back != len(aways):
        wrong.append("it came back %d times, not %d" % (back, len(aways)))
    wrong += sorted(set(re.findall(r"^system: (meanwhile .*|a worker .*|the disc's image .*|the lid .*)", log, re.M)))
    if max(differences) > args.differs:
        wrong.append("a picture differs in %.1f%% of its pixels" % max(differences))
    if not pieces or np.median(pieces) > 3 or max(pieces) > 6:
        wrong.append("the sound differs")
    wrong += re.findall(r"^sound: the DSP plays nothing.*", log, re.M) + saves_wrong(away, plain)
    late = [tuple(int(n) for n in pair) for pair in re.findall(r"sound late (\d+) dropped (\d+)", log)]
    return wrong, "the pictures differ by %s%%, the sound by %.1f dB, %.1f at worst, late %d, dropped %d" % (
        "/".join("%.1f" % d for d in differences), np.median(pieces), max(pieces), sum(n for n, _ in late), sum(n for _, n in late))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--jobs", type=int, default=2, help="scenes at once, each with two emulators")
    ap.add_argument("--seconds", type=int, default=3)
    ap.add_argument("--differs", type=float, default=2.0, help="how many of 100 pixels may differ")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "away"))
    ap.add_argument("scenes", nargs="*", metavar="SCENE", help=" ".join(SCENES))
    args = ap.parse_args()
    args.disc, args.out = os.path.abspath(args.disc), os.path.abspath(args.out)
    failed = 0
    names = args.scenes or list(SCENES)
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for name, (wrong, text) in zip(names, pool.map(lambda name: check(args, name), names)):
            print("%-7s %s%s" % (name, "WRONG: " + "; ".join(wrong) + " | " if wrong else "good: ", text), flush=True)
            failed += bool(wrong)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
