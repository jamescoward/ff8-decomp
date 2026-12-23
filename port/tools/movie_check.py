#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Play the disc's movies in the port and check each plays to its end with its sound in step
(docs/port-plan.md task D4).

    movie_check.py --disc DISC.cue [--3ds] [--jobs N] [--out DIR] [MOVIE...]

MOVIE is a number, 0 to 30 on disc 1 (all of them when none is given). Each one is played in place of
the opening movie, in the first field (the fixture's movie=, port/runtime/scenario.c), by the host
program or, with --3ds, by the 3DS program in Azahar (azahar.py).

A movie's frame is ten sectors: two of sound, one a channel, and eight of picture. The tool reads them
from the disc, decodes the sound itself, and looks for each second of it after the first in what the
program recorded.
The program's log says which picture it decoded at which sample. A movie passes when its last second
of sound and its last pictures are there, the sound never moves against the disc's, and no picture is
decoded more than LIMIT frames early or late.

Everything in --out (default build/port/movies) comes from the game: keep it in build/.
Needs numpy (.venv/bin/pip install numpy).
"""
import argparse
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

try:
    import numpy as np
except ImportError:
    sys.exit("movie_check.py needs numpy: .venv/bin/pip install numpy")

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
FIELD_OVERLAY = os.path.join(ROOT, "original", "bin", "field", "field.ovl")  # make extract
MOVIE_TABLE = 0x800C2D14 - 0x80098000  # each entry a sector and a size: movie.ovl, then the movies
MOVIES = 31
VBLANKS_AROUND = 200  # before the first picture and after the last
RATE = 44100
SECTOR = 2352
FRAME_SECTORS = 10
SOUND_AT = 368  # in a sound sector's 2048 bytes: 105 blocks of ADPCM follow
FRAME_SAMPLES = 2940  # 1/15 second
PICTURE_BYTES = 1024  # PORT_SCENARIO_PICTURE_BYTES
QUIET = 30  # a second with less in it than this (RMS of 16 bits) says nothing about where it is
LIMIT = 3
FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))


def picture_hash(data):
    value = 0x811C9DC5
    for byte in data:
        value = (value ^ byte) * 0x01000193 & 0xFFFFFFFF
    return "%08X" % value


def adpcm(data):
    out = []
    old = older = 0
    for at in range(0, len(data), 16):
        shift, kind = data[at] & 15, data[at] >> 4
        first, second = FILTERS[kind] if kind < 5 else (0, 0)
        for byte in data[at + 2:at + 16]:
            for nibble in (byte & 15, byte >> 4):
                value = ((nibble ^ 8) - 8) * 4096 >> shift
                value += (old * first + older * second + 32) >> 6
                older, old = old, max(-32768, min(32767, value))
                out.append(old)
    return out


def read_movie(image, sector, size):
    """The movie's sound, a column a channel, and the hash of each frame's picture data."""
    channels, pictures = (bytearray(), bytearray()), []
    with open(image, "rb") as f:
        for first in range(sector, sector + size // 2048 - FRAME_SECTORS + 1, FRAME_SECTORS):
            f.seek(first * SECTOR)
            data = f.read(FRAME_SECTORS * SECTOR)
            sectors = [data[i * SECTOR + 24:i * SECTOR + 24 + 2048] for i in range(FRAME_SECTORS)]
            kinds = b"".join(s[2:3] for s in sectors)
            if kinds != b"NR" + b"J" * 8:
                sys.exit("sector %d: not a movie's frame (%r)" % (first, kinds))
            for channel, s in zip(channels, sectors):
                channel += s[SOUND_AT:]
            pictures.append(picture_hash(sectors[2][8:8 + PICTURE_BYTES]))
    sound = [np.array(adpcm(channel), dtype=np.float64) for channel in channels]
    return np.stack(sound, axis=1), pictures


def movie_table():
    if not os.path.exists(FIELD_OVERLAY):
        sys.exit("no %s: make extract" % os.path.relpath(FIELD_OVERLAY))
    data = open(FIELD_OVERLAY, "rb").read()[MOVIE_TABLE + 8:][:MOVIES * 8]
    return list(struct.iter_unpack("<II", data))


def read_wav(path):
    data = open(path, "rb").read()[44:]
    return np.frombuffer(data[:len(data) // 4 * 4], "<i2").reshape(-1, 2).astype(np.float64)


def find(piece, where):
    """Where piece fits best in where, and how well (a correlation)."""
    size = 1 << (len(where) + len(piece)).bit_length()
    match = np.fft.irfft(np.fft.rfft(where, size) * np.conj(np.fft.rfft(piece, size)), size)
    match = match[:len(where) - len(piece) + 1]
    energy = np.concatenate([[0], np.cumsum(where * where)])
    energy = energy[len(piece):] - energy[:-len(piece)]
    match /= np.sqrt(np.maximum(energy, 1) * max(piece @ piece, 1))
    at = int(match.argmax())
    return at, match[at]


def play(args, movie):
    """Run the program. Returns its log and the sound's path."""
    base = os.path.join(args.out, "%s%02d" % ("3ds-" if args.on_3ds else "", movie))
    fixture, wav, log = base + ".txt", base + ".wav", base + ".log"
    with open(fixture, "w") as f:
        f.write("kind=field\nfield=74\nseed=1\nmovie=%d\n" % movie)
    if os.path.exists(wav):
        os.remove(wav)
    frames = args.table[movie][1] // 2048 // FRAME_SECTORS + VBLANKS_AROUND
    options = ["--disc", args.disc, "--scenario", fixture, "--frames", str(frames), "--wav", wav, "--continue-missing"]
    if args.on_3ds:
        command = [sys.executable, os.path.join(ROOT, "port", "tools", "azahar.py"), "--out", base,
                   "--seconds", str(300 + frames // 4)]
    else:
        command = [os.path.join(ROOT, "build", "port", "host", "ff8")]
    with open(log, "wb") as f:
        subprocess.run(command + options, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT)
    if args.on_3ds:
        log = os.path.join(base, "game.log")
    text = open(log, errors="replace").read() if os.path.exists(log) else ""
    return text, wav


def check_sound(disc, wav):
    """Follow the movie's sound a second at a time. Returns what is wrong, and the sample it starts at."""
    disc, wav = disc.sum(axis=1), wav.sum(axis=1)
    offsets = {}
    # The music from before the movie fades out over its first second, louder than a quiet start.
    first = RATE if len(disc) >= 2 * RATE else 0
    for at in range(first, len(disc) - RATE + 1, RATE):
        piece = disc[at:at + RATE]
        if np.sqrt((piece * piece).mean()) >= QUIET:
            found, match = find(piece, wav)
            offsets[at // RATE] = (found - at, match)
    if not offsets:
        return ["no sound to check"], None
    good = [offset for offset, match in offsets.values() if match > 0.9]
    if not good:
        return ["the sound isn't there"], None
    start = int(np.median(good))
    wrong = []
    for second, (offset, match) in offsets.items():
        if abs(offset - start) > 2:
            # A second that repeats or is nearly silent can fit better elsewhere: look where it should be.
            here = wav[start + second * RATE:start + (second + 1) * RATE]
            piece = disc[second * RATE:(second + 1) * RATE]
            if len(here) < RATE or here @ piece < 0.8 * np.sqrt((here @ here) * (piece @ piece)):
                wrong.append("second %d of the sound is off by %.3f s (correlation %.2f)" %
                             (second, (offset - start) / RATE, match))
    return wrong, start


def check_pictures(pictures, log, start):
    decoded = [(m.group(1), int(m.group(2))) for m in re.finditer(r"^movie: picture (\w+) at sample (\d+)", log, re.M)]
    places = {}
    for number, value in enumerate(pictures):
        places.setdefault(value, []).append(number)
    wrong, shown, leads = [], set(), []
    for value, sample in decoded:
        due = (sample - start) / FRAME_SAMPLES
        if value not in places:
            wrong.append("a picture that isn't the movie's, at %.1f s" % (sample / RATE))
            continue
        number = min(places[value], key=lambda n: abs(n - due))
        shown.add(number)
        leads.append(number - due)
    if not decoded:
        return ["no picture was decoded"], ""
    # The pictures' own distance from the sound is the same all along: what counts is how it changes.
    middle = float(np.median(leads))
    far = max(leads, key=lambda lead: abs(lead - middle))
    if abs(far - middle) > LIMIT:
        wrong.append("a picture is %.1f frames from its place" % (far - middle))
    if max(shown) < len(pictures) - 2:
        wrong.append("the pictures stop at %d" % max(shown))
    return wrong, "%d of %d pictures, %+.1f to %+.1f frames from the sound" % (
        len(shown), len(pictures), min(leads), max(leads))


def check(args, movie):
    log, wav = play(args, movie)
    fatal = re.search(r"^fatal: (.*)", log, re.M)
    if fatal or not os.path.exists(wav):
        return movie, ["stopped: " + fatal.group(1) if fatal else "never started"], ""
    sound, pictures = read_movie(args.image, *args.table[movie])
    wrong, start = check_sound(sound, read_wav(wav))
    if start is None:
        return movie, wrong, ""
    more, what = check_pictures(pictures, log, start)
    return movie, wrong + more, "%d s, %s" % (len(sound) // RATE, what)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--3ds", dest="on_3ds", action="store_true")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "movies"))
    ap.add_argument("movies", nargs="*", type=int, metavar="MOVIE")
    args = ap.parse_args()
    args.disc, args.out = os.path.abspath(args.disc), os.path.abspath(args.out)
    args.image = os.path.splitext(args.disc)[0] + ".bin"
    args.table = movie_table()
    os.makedirs(args.out, exist_ok=True)
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for movie, wrong, what in pool.map(lambda movie: check(args, movie), args.movies or range(MOVIES)):
            failed += bool(wrong)
            print("%s movie %d: %s" % ("FAIL" if wrong else "ok  ", movie, what), flush=True)
            for line in wrong[:5] + (["and %d more" % (len(wrong) - 5)] if len(wrong) > 5 else []):
                print("       " + line, flush=True)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
