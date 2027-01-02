#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Play a battle effect in the host program and in the PS1 emulator, and put their pictures next to each other.

    effect_compare.py --disc DISC.cue [--battle N] [--every FRAMES] [--count N] [--start FRAME] [--natural]
                      [--fixture FILE] [--seconds N] [--jobs N] [--out build/port/effects] EFFECT...
    effect_compare.py --disc DISC.cue --film [--summon] [--smooth] [--azahar] [--worst N] ... EFFECT...

It needs the emulator (bash tools/emu/setup.sh) and psxrel.bin. Both play a battle (9 by default) from the same
fixture, with the effect in place of every action of the monsters (effect= in port/runtime/scenario.c), or, with
--natural, in place of nothing: then --fixture has to be a fight in which the effect shows. From the frame in which the
effect starts it takes a picture every --every frames of the battle (15 a second), --count in all. The PS1 takes longer to
load an effect, so the frames count from its start in each.

For each effect it writes OUT/N.png, with the port's pictures above the PS1's, and prints how many pixels differ in
each pair by more than two steps of the 32 a colour has. A person has to look: the fight around the effect can be a
frame apart, and an effect that takes its random numbers from the game's own shows them elsewhere.

--film looks for what flickers. It takes every picture from the effect's start to its end and a little after, and lines them up by the
battle's own frames. For each frame it says how much of the picture changed since the one before in another way than on the PS1, by the
mean of each square of 8 by 8 pixels: what blinks on one side only shows there, and what blinks on both doesn't. OUT/N-film.png has the
--worst (default 6) with the picture before and after, the port's above the PS1's, and OUT/N-film.mp4 the PS1's film and the port's side by
side. A flash is no fault when the PS1 has it too. --summon plays port/scenarios/battle_summon.txt, which a Guardian Force's effect needs. --azahar
films the 3DS program (azahar.py) and not the host's. --smooth films the host with smoother battles too, and says how
much of each picture between is brighter or darker than both its neighbours. It needs numpy, Pillow and ffmpeg, and two to four minutes.

Everything in --out comes from the game: keep it in build/.
"""
import argparse
import concurrent.futures
import glob
import os
import re
import shutil
import sys

import ram_compare
from azahar import read_ppm, write_png

ROOT = ram_compare.ROOT
sys.path.insert(0, os.path.join(ROOT, "tools", "emu"))
from run import rgb_rows  # noqa: E402

PARTY = "kit=3\nparty1=3\nparty2=1\nseed=5\n"
VBLANKS_A_FRAME = 4
COLUMNS = 6
STEP = 8  # of the 256 of a channel: the PS1 has 32
MONSTERS_ONLY = "effect_monsters=1\n"


def host(args, fixture, out, extra, log):
    command = [args.program, "--disc", args.disc, "--psxrel", args.psxrel, "--software", "--no-wait", "--scenario", fixture]
    ram_compare.run(command + extra, os.path.join(out, log), args.seconds, cwd=out)
    return open(os.path.join(out, log), errors="replace").read()


def differ(a, b):
    """The share of pixels of two rows-of-RGB pictures of the same size with a channel more than two steps apart."""
    count = 0
    for i in range(0, len(a), 3):
        if any(abs(a[i + c] - b[i + c]) > 2 * STEP for c in range(3)):
            count += 1
    return 100.0 * count / (len(a) // 3)


def sheet(path, pairs):
    """Each row has COLUMNS of the port's pictures and then the PS1's below them."""
    w, h = pairs[0][0][0], pairs[0][0][1]
    rows = []
    for first in range(0, len(pairs), COLUMNS):
        for side in (0, 1):
            pictures = [pair[side][2] for pair in pairs[first:first + COLUMNS]]
            pictures += [b"\0" * (w * h * 3)] * (COLUMNS - len(pictures))
            for y in range(h):
                rows.append(b"\xff\xff\xff".join(p[y * w * 3:(y + 1) * w * 3] for p in pictures))
        rows.append(b"\xff" * len(rows[-1]))
    write_png(path, len(rows[0]) // 3, len(rows), b"".join(rows))


def prepare(args, effect):
    """An empty folder for the effect, and the fixture that shows it."""
    out = os.path.join(args.out, str(effect))
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, "shots"))
    fixture = os.path.join(out, "fixture.txt")
    text = open(args.fixture).read() if args.fixture else "kind=battle\nbattle=%d\n%s" % (args.battle, PARTY)
    with open(fixture, "w") as f:
        f.write(text + ("" if args.natural else "effect=%d\n%s" % (effect, "" if args.summon else MONSTERS_ONLY)))
    return out, fixture


def play_ps1(args, out, what, last, seconds):
    """Play the fixture whose pokes are in out in the emulator, until it has written the file last."""
    env = dict(os.environ, EMU_SCENARIO=os.path.join(out, "pokes"), EMU_SHOTS=os.path.join(out, "shots"),
               EMU_MARK=",".join(ram_compare.signature_of(*mark[:2]) + " 0" for mark in ram_compare.MARKS.values()),
               EMU_SEED_AT=",".join(ram_compare.signature_of("battle", func) for func in ram_compare.SEEDS["battle"]), **what)
    ram_compare.run_emulator([ram_compare.EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu",
                              "-memcard1=" + os.path.join(out, "card.mcd"), "-iso", args.disc, "-run", "-interpreter",
                              "-debugger", "-dofile", os.path.join(ROOT, "tools", "emu", "scenario.lua")],
                             os.path.join(out, "ps1.log"), seconds, env, out, last)


def compare(args, effect):
    out, fixture = prepare(args, effect)
    offsets = [args.start + i * args.every for i in range(args.count)]

    log = host(args, fixture, out, ["--scenario-pokes", "pokes", "--frames", str(args.vblanks)], "port.log")
    start = re.search(r"^effect: number %d loads at.*\n(?:.*\n)*?effect: it starts in frame \d+, at vblank (\d+)" % effect,
                      log, re.M)
    if not start:
        return effect, "it never started in the port (%s)" % os.path.join(out, "port.log")
    note = re.search(r"^effect: it calls (\S+), which has no C yet", log[start.start():], re.M)
    shots = ["--frame=%d:%d.ppm" % (int(start.group(1)) + VBLANKS_A_FRAME * o + 1, o) for o in offsets]
    extra = [word for shot in shots for word in shot.split("=")]
    host(args, fixture, out, extra + ["--frames", str(int(start.group(1)) + VBLANKS_A_FRAME * offsets[-1] + 8)], "port2.log")

    play_ps1(args, out, {"EMU_EFFECT_SHOTS": "%d %s" % (effect, ",".join(map(str, offsets)))},
             os.path.join(out, "shots", "f%05d.raw" % offsets[-1]), args.seconds)
    sizes = dict((int(m.group(1)), (int(m.group(2)), int(m.group(3)))) for m in re.finditer(
        r"SHOT f(\d+) (\d+) (\d+)", open(os.path.join(out, "ps1.log"), errors="replace").read()))
    pairs, shares = [], []
    for o in offsets:
        path = os.path.join(out, "%d.ppm" % o)
        port = read_ppm(path) if os.path.exists(path) else None
        if port is None or o not in sizes:
            break
        w, h = sizes[o]
        rows = rgb_rows(open(os.path.join(out, "shots", "f%05d.raw" % o), "rb").read(), w, h)
        cw, ch = min(w, port[0]), min(h, port[1])
        ps1 = b"".join(bytes(r[:cw * 3]) for r in rows[:ch])
        mine = b"".join(port[2][y * port[0] * 3:(y * port[0] + cw) * 3] for y in range(ch))
        pairs.append(((cw, ch, mine), (cw, ch, ps1)))
        shares.append("%.1f" % differ(mine, ps1))
    if not pairs:
        return effect, "no pictures of both (%s)" % out
    path = os.path.join(args.out, "%d.png" % effect)
    sheet(path, pairs)
    for raw in glob.glob(os.path.join(out, "shots", "*.raw")):
        os.remove(raw)
    return effect, "%s%% of the pixels differ, %s%s" % (
        " ".join(shares), path, ", the port stops at %s" % note.group(1) if note else "")


# --film

AFTER = 8  # frames after the effect's end
BLOCK = 8
MARGIN = 32  # of 256: how much further the mean of a square has to go on one side, for it to count
FPS = 15


def film_line(line):
    """What the line before each picture of a film says: the vblank, the frame, the width, the height and whether it is one between."""
    return map(int, re.match(rb"FILM vblank (\d+) frame (\d+) (\d+)x(\d+) between (\d)", line).groups())


def read_film(path):
    """[(vblank, frame, whether it is one between, picture)] from what --film wrote (port/runtime/script.c)."""
    import numpy as np
    data, at, film = open(path, "rb").read(), 0, []
    while at < len(data):
        end = data.index(b"\n", at)
        vblank, frame, w, h, between = film_line(data[at:end])
        film.append((vblank, frame, between, np.frombuffer(data, np.uint8, w * h * 3, end + 1).reshape(h, w, 3)))
        at = end + 1 + w * h * 3
    return film


def ps1_film(shots):
    """The PS1's last picture in each frame of the battle. One that is there for several is there for all of them."""
    import numpy as np
    film = {}
    for line in open(os.path.join(shots, "film.txt")):
        name, w, h, _, frame = line.split()
        v = np.fromfile(os.path.join(shots, name + ".raw"), "<u2").reshape(int(h), int(w))
        film[int(frame)] = np.stack([(v >> 5 * c & 31) << 3 for c in range(3)], axis=2).astype(np.uint8)
    return film


def squares(picture):
    h, w = picture.shape[0] // BLOCK, picture.shape[1] // BLOCK
    return picture[:h * BLOCK, :w * BLOCK].reshape(h, BLOCK, w, BLOCK, 3).mean(axis=(1, 3))


def around(means, pick):
    import numpy as np
    padded = np.pad(means, ((1, 1), (1, 1), (0, 0)), "edge")
    h, w = means.shape[:2]
    return pick.reduce([padded[y:y + h, x:x + w] for y in range(3) for x in range(3)])


def worst_between(film):
    """For each picture between two of the game's: how much of it is outside what both have there, in percent."""
    import numpy as np
    found = []
    for i in range(1, len(film)):
        after = next((p for p in film[i:] if not p[2]), None)
        if not film[i][2] or film[i - 1][2] or not after or not film[i - 1][3].shape == film[i][3].shape == after[3].shape:
            continue
        a, m, b = (squares(p[3]) for p in (film[i - 1], film[i], after))
        high = np.maximum(around(a, np.maximum), around(b, np.maximum)) + MARGIN / 2
        low = np.minimum(around(a, np.minimum), around(b, np.minimum)) - MARGIN / 2
        found.append((100 * float(((m > high) | (m < low)).any(axis=2).mean()), film[i][1], (film[i - 1][3], film[i][3], after[3])))
    return sorted(found, key=lambda f: -f[0])


def write_film(path, pairs):
    """The PS1's pictures and the port's side by side, each pixel two by two, at the battle's speed."""
    import numpy as np
    h, w = pairs[0][0].shape[:2]
    ffmpeg = ram_compare.subprocess.Popen(
        ["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", "%dx%d" % (w * 2 + 8, h), "-r", str(FPS), "-i", "-",
         "-vf", "scale=iw*2:ih*2:flags=neighbor", "-r", "30", "-c:v", "libx264", "-crf", "16", "-pix_fmt", "yuv420p", "-movflags", "+faststart",
         path], stdin=ram_compare.subprocess.PIPE)
    for ps1, port in pairs:
        ffmpeg.stdin.write(np.concatenate([ps1, np.zeros((h, 8, 3), np.uint8), port], axis=1).tobytes())
    ffmpeg.stdin.close()
    return ffmpeg.wait() == 0


def film(args, effect):
    import numpy as np
    from PIL import Image
    out, fixture = prepare(args, effect)
    log = host(args, fixture, out, ["--scenario-pokes", "pokes", "--frames", str(args.vblanks)], "port.log")
    times = re.search(r"^effect: number %d loads at vblank (\d+).*\n(?:.*\n)*?effect: it starts in frame (\d+), at vblank (\d+)\n"
                      r"(?:.*\n)*?effect: it ends in frame (\d+), at vblank (\d+)" % effect, log, re.M)
    if not times:
        return effect, "it didn't start and end in the port (%s)" % os.path.join(out, "port.log")
    start, begin, end = int(times.group(2)), int(times.group(3)), int(times.group(5))
    count = end - begin + AFTER * VBLANKS_A_FRAME
    frames = (int(times.group(4)) - start) + AFTER

    def film_host(name, extra):
        path = os.path.join(out, name + ".rgb")
        host(args, fixture, out, ["--film", "%d:%d:%s" % (begin, count, path), "--frames", str(begin + count + 4)] + extra, name + ".log")
        return path

    def film_azahar():
        folder = os.path.join(out, "3ds")
        ram_compare.run([sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--disc", args.disc, "--scenario", fixture,
                         "--one-screen", "--signs", "ps1", "--film", "%d:%d" % (begin, count), "--frames", str(begin + count + 4), "--out", folder],
                        os.path.join(out, "azahar.out"), args.seconds * 2)
        return os.path.join(folder, "film.rgb")

    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        ours = pool.submit(film_azahar) if args.azahar else pool.submit(film_host, "film", [])
        smooth = pool.submit(film_host, "smooth", ["--lower", "--extras", "smooth"]) if args.smooth else None
        play_ps1(args, out, {"EMU_EFFECT_FILM": "%d %d" % (effect, frames)}, os.path.join(out, "shots", "film.txt"), args.seconds * 2)
    if not os.path.exists(ours.result()) or not os.path.exists(os.path.join(out, "shots", "film.txt")):
        return effect, "no film of both (%s)" % out
    port = {frame - start: picture for _, frame, _, picture in read_film(ours.result())}
    ps1 = ps1_film(os.path.join(out, "shots"))
    last, both = None, []
    for frame in range(max(0, min(port)), max(port) + 1):
        last = ps1.get(frame, last)
        if last is not None and frame in port:
            h, w = min(last.shape[0], port[frame].shape[0]), min(last.shape[1], port[frame].shape[1])
            both.append((frame, last[:h, :w], port[frame][:h, :w]))
    found = []
    for before, now in zip(both, both[1:]):
        if before[1].shape == now[1].shape and now[0] == before[0] + 1:
            theirs, mine = (squares(now[side]) - squares(before[side]) for side in (1, 2))
            found.append((100 * float((np.abs(theirs - mine) > MARGIN).any(axis=2).mean()), now[0]))
    if not found:
        return effect, "no frame that both have (%s)" % out
    worst = sorted(found, key=lambda f: (-f[0], f[1]))[:args.worst]
    pictures = {frame: (theirs, mine) for frame, theirs, mine in both}
    rows = []
    for _, frame in worst:
        for side in (1, 0):
            rows.append(np.concatenate([pictures.get(f, pictures[frame])[side] for f in (frame - 1, frame, frame + 1)], axis=1))
        rows.append(np.full((4,) + rows[-1].shape[1:], 255, np.uint8))
    path = os.path.join(args.out, "%d-film" % effect)
    Image.fromarray(np.concatenate(rows)).save(path + ".png")
    said = "%d frames, changes that only one side has: %s; %s.png%s" % (
        len(both), " ".join("%.1f%%@%d" % f for f in worst), path,
        " and .mp4" if write_film(path + ".mp4", [(b[1], b[2]) for b in both]) else "")
    if smooth:
        between = worst_between(read_film(smooth.result()))
        said += "; %d pictures between, outside both neighbours: %s" % (
            len(between), " ".join("%.1f%%@%d" % (share, frame - start) for share, frame, _ in between[:args.worst]))
        if between:
            Image.fromarray(np.concatenate([np.concatenate(p, axis=1) for _, _, p in between[:args.worst]])).save(path + "-smooth.png")
            said += ", %s-smooth.png" % path
    shutil.rmtree(os.path.join(out, "shots"))
    for name in glob.glob(os.path.join(out, "*.rgb")) + glob.glob(os.path.join(out, "3ds", "*.rgb")):
        os.remove(name)
    return effect, said


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--battle", type=int, default=9)
    ap.add_argument("--every", type=int, default=10)
    ap.add_argument("--count", type=int, default=12)
    ap.add_argument("--start", type=int, default=2)
    ap.add_argument("--natural", action="store_true")
    ap.add_argument("--fixture")
    ap.add_argument("--film", action="store_true", help="compare every picture, to find what flickers")
    ap.add_argument("--summon", action="store_true", help="the effects are Guardian Forces'")
    ap.add_argument("--smooth", action="store_true", help="with --film: the pictures between of smoother battles too")
    ap.add_argument("--azahar", action="store_true", help="with --film: the 3DS program in place of the host's")
    ap.add_argument("--worst", type=int, default=6)
    ap.add_argument("--vblanks", type=int, default=6000, help="how long the port looks for the effect")
    ap.add_argument("--seconds", type=int, default=240)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "host", "ff8"))
    ap.add_argument("--psxrel", default=os.path.join(ROOT, "build", "port", "psxrel.bin"))
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "effects"))
    ap.add_argument("effects", nargs="+", type=int, metavar="EFFECT")
    args = ap.parse_args()
    if args.natural and not args.fixture:
        ap.error("--natural needs --fixture")
    if args.summon and not args.fixture:
        args.fixture = os.path.join(ROOT, "port", "scenarios", "battle_summon.txt")
    args.disc, args.out, args.program, args.psxrel = map(os.path.abspath, (args.disc, args.out, args.program, args.psxrel))
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for done in concurrent.futures.as_completed([pool.submit(film if args.film else compare, args, e) for e in args.effects]):
            effect, result = done.result()
            failed += "differ" not in result and "only one side" not in result
            print("effect %d: %s" % (effect, result), flush=True)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
