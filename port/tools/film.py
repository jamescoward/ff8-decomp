#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Film the 3DS program in Azahar: both screens and its sound, at the game's own speed.

    film.py record --disc DISC.cue --out DIR [--scenario FILE] [--card DIR] [--autosaves DIR] ROUTE...
    film.py sheet DIR SHEET.png [FROM TO [STEP]]
    film.py cut LIST FILM.mp4 [--crf N]

record plays a route of play.py as a person would: it starts the program from its start menu, holds the buttons and
the stylus of the emulated console, and reads the game's memory from outside. The game never waits for it, so
battles run at 15 pictures a second, which they don't with play.py --azahar. Azahar writes both screens at 1:1 and
the sound to DIR/dump.mkv, one frame for each of the 3DS's. DIR/film.json has the stylus and the marks. --card copies DIR's
saves into the first card and --autosaves the title's. The lines of a route are play.py's, but for frame, lower, cards random and
the battle's late and random, and these are added:

    title               from the start to the title menu
    seconds S           let S seconds pass, by the emulated clock
    pen X Y             tap the lower screen there, in its own pixels, 320 by 240, for as long as a person does
    stroke X Y X Y...   drag the stylus from place to place, 0.7 seconds each
    stick X Y S         push the Circle Pad to the right and up by so many per cent, 100 at most, for S seconds
    mark NAME           note the frame, for the cuts
    orders ORDER...     in a battle, give each of these orders once at a person's pace, then attack until it is won

sheet makes a picture of every STEPth frame (default 60) with its number, to choose cuts by.

cut joins pieces of recordings into an mp4 for a phone, each pixel three by three, with a ring where the stylus is, and the Circle Pad beside the lower screen where a route uses it. For
that, the route has to tap somewhere once: the cut finds by the taps which frame is when. LIST has a line for
each piece: DIR FROM TO [CAPTION], in frames of its dump, TO left out. A caption shows for four seconds above the
upper screen. # begins a comment. Nothing is sped up.

Needs what azahar.py needs, and ffmpeg, numpy and Pillow. Two recordings can't run at once unless each has a network of its own
(unshare -n), since Azahar's port for reading memory is fixed. Everything it writes holds the game's
pictures and music: keep it in build/, and never put it in git.
"""
import argparse
import json
import math
import os
import re
import shutil
import socket
import struct
import subprocess
import sys
import time

import azahar
import play
import play_battle

NM = "/opt/devkitpro/devkitARM/bin/arm-none-eabi-nm"
RPC = ("127.0.0.1", 45987)  # Azahar's src/core/rpc/packet.h
RPC_VERSION, READ_MEMORY, SET_INPUT, TOUCH, CIRCLE_PAD = 2, 1, 11, 4, 8
PAD = {"cross": 0, "triangle": 1, "select": 2, "start": 3, "right": 4, "left": 5, "up": 6, "down": 7, "r1": 8, "l1": 9,
       "circle": 10, "square": 11, "l2": 14, "r2": 15}  # the 3DS's button for each, as the bit of its pad
TICKS = 4481136  # of the system's clock in a frame, at 268111856 a second
FPS = 268111856 / TICKS
RATE = 32728  # samples a second in Azahar's dump
SCREENS = (400, 480)
CIRCLE = 154  # how far the Circle Pad goes each way
LOWER = (40, 240)  # its corner in the dump
DUMP = {"output_format": "matroska", "format_options": "", "video_encoder": "libx264rgb",
        "video_encoder_options": '"crf:0,preset:ultrafast"', "video_bitrate": "0", "audio_encoder": "pcm_s16le",
        "audio_encoder_options": "", "audio_bitrate": "64000"}
SCALE, BAND, MARGIN = 3, 150, 10  # of the film: the captions' band above the screens, and what is left below
FADE = 0.06  # seconds of sound at each cut


class Film(play.Game):
    def __init__(self, args):
        self.at = play.symbols()
        self.out = os.path.abspath(args.out)
        self.log, self.pen, self.circle, self.held, self.packet, self.vblank = [], None, (0, 0), 0, 0, 0
        self.battles, self.flee, self.ps1, self.by_touch = "none", False, False, False
        self.states, self.arrived = None, lambda: False
        os.makedirs(self.out, exist_ok=True)
        names = subprocess.run([NM, os.path.join(play.ROOT, "build/port/3ds/ff8.elf")], stdout=subprocess.PIPE,
                               universal_newlines=True, check=True).stdout
        find = lambda name: max(int(a, 16) for a in re.findall(r"^(\w+) \w %s$" % name, names, re.M))
        # script.c has a vblanks too, which stands still when a person plays
        self.vblanks, self.clock, self.last_hand, self.last_sight = map(find, ("vblanks", "vsync_start", "last_hand", "sight"))
        self.start(args)

    def start(self, args):
        dump = os.path.join(self.out, "dump.mkv")
        if os.path.exists(dump):
            os.remove(dump)
        azahar.SETTINGS["VideoDumping"] = DUMP
        azahar.SETTINGS["Debugging"]["enable_rpc_server"] = "true"
        options = argparse.Namespace(
            disc=[os.path.abspath(args.disc)], program=os.path.join(play.ROOT, "build", "port", "3ds", "ff8.3dsx"),
            out=self.out, data=[], scenario=None, replay=None, frames=0, renderer="opengl",  # only that one dumps
            azahar=azahar.AZAHAR, dump=dump)
        user = os.path.join(self.out, "user")
        folder = azahar.make_sd_card(options, user)
        os.makedirs(os.path.join(folder, "tests"))  # so that the start menu comes, and a person plays
        for source, name in ((args.card, "bu00"), (args.autosaves, "autosave")):
            if source:
                shutil.copytree(source, os.path.join(folder, name))
        if args.scenario:
            shutil.copy(args.scenario, os.path.join(folder, "tests", "film.txt"))
        processes, _ = azahar.start_emulator(options)
        self.program = processes[0]
        self.end = lambda: azahar.stop_emulator(processes, options, user, folder)
        self.link = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.link.settimeout(2)
        time.sleep(4)
        for button in ["down"] * bool(args.scenario) + ["cross"]:
            for held in (play.BUTTONS[button], 0):
                self.press(held)
                time.sleep(0.15)
        for _ in range(400):
            try:
                self.vblank = self.word(self.vblanks)
            except play.Stop:
                pass  # the program isn't loaded yet
            if self.vblank:
                return
            time.sleep(0.05)
        self.end()
        sys.exit("the game didn't start: see %s/azahar.log" % self.out)

    # The emulator

    def ask(self, kind, data):
        self.packet += 1
        for _ in range(5):
            self.link.sendto(struct.pack("<4I", RPC_VERSION, self.packet, kind, len(data)) + data, RPC)
            try:
                while True:
                    answer = self.link.recv(1 << 16)
                    if struct.unpack_from("<I", answer, 4)[0] == self.packet:
                        return answer[16:]
            except socket.timeout:
                pass
        raise play.Stop("Azahar doesn't answer")

    def memory(self, addr, size):
        data = self.ask(READ_MEMORY, struct.pack("<2I", addr, size))
        if len(data) < size:
            raise play.Stop("no memory at 0x%X" % addr)
        return data[:size]

    def word(self, addr):
        return struct.unpack("<I", self.memory(addr, 4))[0]

    def read(self, addr, fmt):
        return struct.unpack("<" + fmt, self.memory(0x08000000 + (addr & 0x1FFFFF), struct.calcsize("<" + fmt)))

    def now(self):
        """The emulated clock, in frames."""
        return struct.unpack("<Q", self.memory(self.clock, 8))[0] / TICKS

    def press(self, held):
        self.held = held
        bits = sum(1 << bit for name, bit in PAD.items() if held & play.BUTTONS[name])
        self.ask(SET_INPUT, struct.pack("<2I2H2h", bits, (TOUCH if self.pen else 0) | CIRCLE_PAD, *(self.pen or (0, 0)), *self.circle))

    # What play.py asks for over its link

    def order(self, text):
        name, *words = text.split()
        if name == "pad":
            self.press(int(words[0], 16))
        elif name == "touch":
            x, y = map(int, words)
            pen = None if x < 0 else (x, y)
            if pen != self.pen:
                self.pen = pen
                self.press(self.held)
                self.log.append(["pen", self.now(), pen])
        elif name in ("hand", "sight"):
            self.asked = name
        else:
            raise play.Stop("%s can't be used in a film" % name)

    def answer(self):
        if self.asked == "hand":
            return "hand %d %d" % struct.unpack("<2i", self.memory(self.last_hand, 8))
        kind, steady, count, areas = struct.unpack("<3iI", self.memory(self.last_sight, 16))  # touch.c
        if not areas or not 0 < count <= 16:
            return "sight %d %d" % (0 if areas else -1, steady)
        numbers = struct.unpack("<%dh" % (count * 6), self.memory(areas, count * 12))
        return " ".join(map(str, ("sight", kind, steady) + numbers))

    def run(self, vblanks):
        end, waited = self.vblank + vblanks, time.monotonic()
        while True:
            self.vblank = self.word(self.vblanks)
            if self.vblank >= end:
                return
            if time.monotonic() - waited > 60 + vblanks / 10:
                raise play.Stop("the game stands still")
            time.sleep(0.002 if end - self.vblank < 3 else 0.02)

    def frame(self, name):
        self.mark(name)

    # A person's hand

    def mark(self, name):
        self.log.append(["mark", self.now(), name])

    def seconds(self, seconds):
        end = self.now() + seconds * FPS
        while self.now() < end:
            time.sleep(0.01)
        self.vblank = self.word(self.vblanks)

    def stick(self, right, up, seconds):
        """Push the Circle Pad there, and let go."""
        self.circle = (round(right * CIRCLE / 100), round(up * CIRCLE / 100))
        self.press(self.held)
        self.log.append(["stick", self.now(), [right, up]])
        self.seconds(seconds)
        self.circle = (0, 0)
        self.press(self.held)
        self.log.append(["stick", self.now(), None])

    def stroke(self, places, seconds=0.7):
        """Hold the stylus at the first place, take it to the others, slowly at both ends, and lift it."""
        self.order("touch %d %d" % places[0])
        self.seconds(0.14 if len(places) == 1 else 0.3)
        for (x0, y0), (x1, y1) in zip(places, places[1:]):
            start, share = self.now(), 0
            while share < 1:
                share = min(1, (self.now() - start) / (seconds * FPS))
                way = share * share * (3 - 2 * share)
                self.order("touch %d %d" % (round(x0 + (x1 - x0) * way), round(y0 + (y1 - y0) * way)))
                time.sleep(0.01)
            self.seconds(0.15)
        self.order("touch -1 -1")
        self.seconds(0.05)

    def title(self):
        self.run(max(1, 700 - self.vblank))  # before, the intro doesn't listen
        overlays = lambda: self.end_of_log().count("menusav.ovl")
        for _ in range(30):
            if overlays():
                self.seconds(1.5)
                return
            self.hold(play.BUTTONS["cross"], 5)
            self.hold(0, 60)
        raise play.Stop("the title didn't come")

    def end_of_log(self):
        with open(os.path.join(self.out, "user", "log", "azahar_log.txt"), errors="replace") as f:
            return f.read()

    def close(self):
        self.press(0)
        time.sleep(1.5)  # the dump is behind
        self.end()
        with open(os.path.join(self.out, "film.json"), "w") as f:
            json.dump(self.log, f)


class Battle(play_battle.Battle):
    """Gives its orders by touch, and looks before each tap."""
    def __init__(self, game):
        super().__init__(game, play.Stop, photos=False)

    def tap(self, x, y, vblanks=4):
        self.game.seconds(0.75)
        self.game.stroke([(x, y)])
        self.taps += 1

    def page(self, sight):
        return sight

    def play(self, orders):
        orders = iter(orders)
        while self.fighting():
            order = next(orders, "attack")
            self.game.mark("order " + order)
            self.give(order)
        self.results()


def do(game, line):
    name, *words = line.split()
    if name == "title":
        game.title()
    elif name == "seconds":
        game.seconds(float(words[0]))
    elif name in ("pen", "stroke"):
        n = list(map(int, words))
        game.stroke(list(zip(n[::2], n[1::2])))
    elif name == "stick":
        game.stick(*map(float, words))
    elif name == "mark":
        game.mark(" ".join(words))
    elif name == "orders":
        Battle(game).play(words)
    else:
        play.do(game, line)


def record(args):
    game = Film(args)
    try:
        for route in args.route:
            with open(route) as f:
                for number, line in enumerate(f, 1):
                    line = line.split("#")[0].strip()
                    if line:
                        print("%7d %s" % (game.vblank, line), flush=True)
                        try:
                            do(game, line)
                        except play.Stop as e:
                            sys.exit("film: %s:%d: %s: %s" % (route, number, line, e))
    finally:
        game.close()
    folder = os.path.join(args.out, "")
    print("film: %d frames in %sdump.mkv" % (frames_of(folder), folder))


# --- the dump --------------------------------------------------------------------------------------------


def decode(folder, options, size):
    """The frames of a dump that ffmpeg's options leave. An emulator that is stopped doesn't finish the file, so ffmpeg complains."""
    ffmpeg = subprocess.Popen(["ffmpeg", "-v", "quiet", "-i", os.path.join(folder, "dump.mkv"), "-vf", options + ",format=rgb24",
                               "-vsync", "0", "-f", "rawvideo", "-"], stdout=subprocess.PIPE)
    bytes_ = size[0] * size[1] * 3
    try:
        while True:
            data = ffmpeg.stdout.read(bytes_)
            if len(data) < bytes_:
                return
            yield data
    finally:
        ffmpeg.stdout.close()
        ffmpeg.kill()
        ffmpeg.wait()


def frames_of(folder):
    return int(subprocess.run(["ffprobe", "-v", "quiet", "-select_streams", "v", "-count_packets", "-show_entries",
                               "stream=nb_read_packets", "-of", "csv=p=0", os.path.join(folder, "dump.mkv")],
                              stdout=subprocess.PIPE, universal_newlines=True).stdout.strip().split(",")[0])


def sheet(args):
    from PIL import Image, ImageDraw
    end = args.end or frames_of(args.dir)
    size, columns = (SCREENS[0] // 2, SCREENS[1] // 2), 10
    chosen = "select='between(n,%d,%d)*not(mod(n-%d,%d))',scale=%d:%d:flags=area" % ((args.start, end, args.start, args.step) + size)
    pictures = list(decode(args.dir, chosen, size))
    if not pictures:
        sys.exit("no frames there")
    out = Image.new("RGB", (columns * size[0], math.ceil(len(pictures) / columns) * size[1]))
    for i, data in enumerate(pictures):
        picture = Image.frombytes("RGB", size, data)
        ImageDraw.Draw(picture).text((2, 1), str(args.start + i * args.step), fill=(255, 255, 0))
        out.paste(picture, (i % columns * size[0], i // columns * size[1]))
    out.save(args.png)


class Pen:
    """Where the stylus is in each frame. The clock doesn't begin with the dump, but both end together, nearly."""
    def __init__(self, folder):
        with open(os.path.join(folder, "film.json")) as f:
            log = json.load(f)
        self.steps = [(at, pen) for kind, at, pen in log if kind == "pen"]
        self.first = offset(folder, self.steps)
        self.sticks = [(at, stick) for kind, at, stick in log if kind == "stick"]

    def stick(self, frame):
        """Where the Circle Pad is, in per cent to the right and up, or None in a recording without it."""
        now, place = frame + self.first, (0, 0)
        for at, stick in self.sticks:
            if at > now:
                break
            place = stick or (0, 0)
        return place if self.sticks else None

    def at(self, frame):
        """The place and how much of the ring shows: it goes slowly once the stylus is lifted."""
        now, place, left = frame + self.first, None, 0
        for at, pen in self.steps:
            if at > now:
                break
            if pen:
                place, left = pen, 1
            else:
                left = max(0, 1 - (now - at) / 16)
        return (place, left) if place and left else None


def offset(folder, steps):
    """How far the emulated clock is ahead of the dump's frames: where most touches are followed at once by a change of
    the lower screen that was still before."""
    import numpy
    small = 80, 60
    crop = "crop=320:240:%d:%d,scale=%d:%d:flags=area" % (LOWER + small)
    frames = [numpy.frombuffer(data, numpy.uint8).astype(numpy.int16) for data in decode(folder, crop, small)]
    if not steps or len(frames) < 100:
        return 0
    changes = numpy.array([0] + [abs(b - a).max() for a, b in zip(frames, frames[1:])]) > 25
    downs = [round(at) for i, (at, pen) in enumerate(steps) if pen is None or i == 0 or steps[i - 1][1] is None]
    best = (-1, 0)
    for first in range(0, round(steps[-1][0])):
        at = [t - first for t in downs if 8 < t - first < len(changes) - 5]
        good = sum(changes[t + 1:t + 5].any() and not changes[t - 6:t + 1].any() for t in at)
        best = max(best, (good - (len(downs) - len(at)), first))
    return best[1]


def read_list(path):
    pieces = []
    with open(path) as f:
        for line in f:
            words = line.split("#")[0].split(None, 3)
            if words:
                pieces.append((words[0], int(words[1]), int(words[2]), words[3].strip() if len(words) > 3 else None))
    return pieces


def caption(text, width):
    import numpy
    from PIL import Image, ImageDraw, ImageFont
    band = Image.new("RGB", (width, BAND), (22, 22, 26))
    if text:
        font = ImageFont.load_default(56)
        ImageDraw.Draw(band).text((width / 2, BAND / 2), text, font=font, fill=(240, 240, 240), anchor="mm")
    return numpy.asarray(band).astype(numpy.float32)


def ring(picture, place, left):
    import numpy
    x, y = ((place[i] + LOWER[i] + 0.5) * SCALE for i in (0, 1))
    r = 11 * SCALE
    x0, x1 = max(0, int(x) - r - 6), min(picture.shape[1], int(x) + r + 7)
    y0, y1 = max(0, int(y) - r - 6), min(picture.shape[0], int(y) + r + 7)
    v, u = numpy.mgrid[y0:y1, x0:x1]
    far = numpy.hypot(u - x, v - y)
    part = picture[y0:y1, x0:x1].astype(numpy.float32)
    for share, colour in ((numpy.clip(r + 4 - far, 0, 1) * 0.5, 0), (numpy.clip(r - far, 0, 1) * 0.35, 255),
                          (numpy.clip(3 - abs(far - r + 3), 0, 1), 255)):
        share = (share * left)[..., None]
        part = part * (1 - share) + colour * share
    picture[y0:y1, x0:x1] = part.astype(numpy.uint8)


def circle_pad(picture, place):
    """The Circle Pad in the black beside the lower screen."""
    import numpy
    x, y, reach = 20 * SCALE, (LOWER[1] + 120) * SCALE, 9 * SCALE
    size = 18 * SCALE
    v, u = numpy.mgrid[y - size:y + size, x - size:x + size]
    part = picture[y - size:y + size, x - size:x + size].astype(numpy.float32)
    far = min(1, 100 / max(1, math.hypot(*place))) / 100
    knob = numpy.hypot(u - x - place[0] * far * reach, v - y + place[1] * far * reach)
    around = numpy.hypot(u - x, v - y)
    for share, colour in ((numpy.clip(3 - abs(around - size + 4), 0, 1), 120), (numpy.clip(8 * SCALE - knob, 0, 1), 235)):
        part = part * (1 - share[..., None]) + colour * share[..., None]
    picture[y - size:y + size, x - size:x + size] = part.astype(numpy.uint8)


def sound(folder, start, end):
    import numpy
    data = subprocess.run(["ffmpeg", "-v", "quiet", "-i", os.path.join(folder, "dump.mkv"), "-map", "0:a", "-f", "s16le", "-"],
                          stdout=subprocess.PIPE).stdout
    samples = numpy.frombuffer(data, numpy.int16).reshape(-1, 2)
    first, last = round(start / FPS * RATE), round(end / FPS * RATE)
    piece = numpy.zeros((last - first, 2), numpy.float32)
    there = samples[first:last]
    piece[:len(there)] = there
    n = min(int(FADE * RATE), len(piece) // 2)
    slope = numpy.linspace(0, 1, n)[:, None]
    piece[:n] *= slope
    piece[-n:] *= slope[::-1]
    return piece.astype(numpy.int16).tobytes()


def cut(args):
    import numpy
    pieces = read_list(args.list)
    width, height = SCREENS[0] * SCALE, BAND + SCREENS[1] * SCALE + MARGIN
    silent = args.film + ".silent.mp4"
    encoder = subprocess.Popen(
        ["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", "%dx%d" % (width, height), "-r",
         "268111856/%d" % TICKS, "-i", "-", "-vf", "scale=out_color_matrix=bt709", "-c:v", "libx264", "-crf", str(args.crf),
         "-maxrate", "9M", "-bufsize", "18M", "-pix_fmt", "yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709",
         "-color_trc", "bt709", silent], stdin=subprocess.PIPE)
    empty, band, since, pens, heard = caption(None, width), caption(None, width), math.inf, {}, []
    for folder, start, end, text in pieces:
        if text:
            band, since = caption(text, width), 0
        pens[folder] = pen = pens.get(folder) or Pen(folder)
        frame = start
        for data in decode(folder, "select='between(n,%d,%d)'" % (start, end - 1), SCREENS):
            small = numpy.frombuffer(data, numpy.uint8).reshape(SCREENS[1], SCREENS[0], 3)
            screens = small.repeat(SCALE, 0).repeat(SCALE, 1)
            if pen.at(frame):
                ring(screens, *pen.at(frame))
            if pen.stick(frame):
                circle_pad(screens, pen.stick(frame))
            shown = max(0, min(1, since / 15, (4 * FPS - since) / 20))
            out = numpy.empty((height, width, 3), numpy.uint8)
            out[:] = empty[0, 0]
            out[:BAND] = empty * (1 - shown) + band * shown
            out[BAND:BAND + len(screens)] = screens
            encoder.stdin.write(out.tobytes())
            frame, since = frame + 1, since + 1
        if frame != end:
            sys.exit("%s has no frame %d" % (folder, frame))
        heard.append(sound(folder, start, end))
        print("%s %d to %d" % (folder, start, end), flush=True)
    encoder.stdin.close()
    if encoder.wait():
        sys.exit("ffmpeg failed")
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", silent, "-f", "s16le", "-ar", str(RATE), "-ac", "2", "-i", "-", "-c:v",
                    "copy", "-c:a", "aac", "-b:a", "192k", "-ar", "48000", "-movflags", "+faststart", args.film],
                   input=b"".join(heard), check=True)
    os.remove(silent)
    print("%s: %.1f seconds" % (args.film, sum(end - start for _, start, end, _ in pieces) / FPS))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    commands = ap.add_subparsers(dest="command", required=True)
    p = commands.add_parser("record")
    p.add_argument("--disc", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--scenario")
    p.add_argument("--card")
    p.add_argument("--autosaves")
    p.add_argument("route", nargs="+")
    p = commands.add_parser("sheet")
    p.add_argument("dir")
    p.add_argument("png")
    p.add_argument("start", type=int, nargs="?", default=0)
    p.add_argument("end", type=int, nargs="?")
    p.add_argument("step", type=int, nargs="?", default=60)
    p = commands.add_parser("cut")
    p.add_argument("list")
    p.add_argument("film")
    p.add_argument("--crf", type=int, default=20)
    args = ap.parse_args()
    {"record": record, "sheet": sheet, "cut": cut}[args.command](args)


if __name__ == "__main__":
    main()
