#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Print the script of a room of the game, to plan a route for play.py.

    field_script.py ROOM...      rooms by number (726) or by the name of their files (glfury1)
    field_script.py --rooms      the number and the name of every room on disc 1
    field_script.py --disc FILE ROOM...
                                 the same for a room of another disc, from its .cue or raw .bin, by number only

Without --disc it reads disc 1's files as "make extract" unpacks them (rom/SLUS-00892). For each room it prints the exits, the number
of lines and actors, and then every script, one instruction a line. Behind an instruction that shows text comes that
text, after its number, for each value on the stack that could be one. Nothing here is the PS1's order of things: a
script runs when the game or another script asks for it. Script 0 sets its owner up, 1 runs all the time, and 2 when the
player talks to it. A line's 4 and 5 run when the player goes over it or touches it.

play.py counts actors without those that the room's script has taken away (UNUSE), so its numbers can be lower. Its
"where" shows where each stands. The output comes from the disc: keep it out of git.
"""
import argparse
import collections
import glob
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAPS = os.path.join(ROOT, "rom", "SLUS-00892", "data", "eng", "field", "mapdata")
FIELD_DATA = 0x800E1000  # where the game unpacks a room's .dat (include/field/field_data.h)
INFO, MESSAGES, PARTICLES, SCRIPT, END = 0, 8, 9, 10, 11  # words of FieldData
GATEWAYS, GATEWAY_SIZE, UNUSED = 0x64, 0x20, (0x7FFF, 0xFFFF)
FIELD_BASE, FILES, ROOMS = 0x80098000, 0x800C0900, 0x800C2568  # the field's overlay: its files, and a room's place there
FIELD_ENTRY = 2  # the field's overlay in the archive's table of contents
ROOMS_CODE = 271  # the word of that overlay where it loads the address ROOMS, which each disc has elsewhere
CAL = "ADD SUB MUL DIV MOD NEG EQ GT GE LT LE NE AND OR EOR NOT RSH LSH".split()
MARKS = {0x20: " ", 0x2D: ":", 0x2E: "!", 0x2F: "?", 0x32: "-", 0x36: "'", 0x38: "(", 0x39: ")", 0x3B: ".", 0x3C: ",",
         0x3E: '"', 0x3F: '"', 0x43: "'"}


def opcodes():
    """The names of the instructions, from the comments of g_fieldOpcodeTable, whose first 18 entries are CAL's."""
    with open(os.path.join(ROOT, "src", "field", "opcodes.c")) as f:
        return {int(n, 16) - len(CAL): name for n, name in re.findall(r"/\* 0x([0-9A-F]+)\s+op\w+\s+(\S+)", f.read())}


def unpack(data):
    """LZS, as src/lzs.c does it."""
    end, at, out = 4 + struct.unpack_from("<I", data)[0], 4, bytearray()
    while at < end:
        flags = data[at]
        at += 1
        for bit in range(8):
            if at >= end:
                break
            if flags >> bit & 1:
                out.append(data[at])
                at += 1
                continue
            low, high = data[at:at + 2]
            at += 2
            start = len(out) - ((len(out) - 18 - (low | (high & 0xF0) << 4)) & 0xFFF)
            for i in range(start, start + (high & 0xF) + 3):
                out.append(out[i] if i >= 0 else 0)
    return bytes(out)


def text(data, at):
    out = ""
    while data[at]:
        c = data[at]
        if c in (1, 2):
            out += " / "
        elif c < 0x20:  # a name, a colour or a button, which the next byte says
            at += 1
            out += "<%x %x>" % (c, data[at])
        elif 0x21 <= c <= 0x2A:
            out += chr(c - 0x21 + ord("0"))
        elif 0x45 <= c <= 0x5E:
            out += chr(c - 0x45 + ord("A"))
        elif 0x5F <= c <= 0x78:
            out += chr(c - 0x5F + ord("a"))
        else:
            out += MARKS.get(c, "{%x}" % c)
        at += 1
    return out


def rooms():
    """The name of each room's files, by the room's number."""
    with open(os.path.join(ROOT, "config", "SLUS_008.92_FF8DISC1.IMG.lock.yaml")) as f:
        files = {int(sector): path.split("/")[-2] for path, sector in
                 re.findall(r"path: (\S+/mapdata/\S+)\n  sector: (\d+)", f.read())}
    with open(os.path.join(ROOT, "original", "bin", "field", "field.ovl"), "rb") as f:
        overlay = f.read()
    found = []
    for room in range(72, 982):
        place = struct.unpack_from("<H", overlay, ROOMS - FIELD_BASE + room * 2)[0]
        if place:
            found.append((room, struct.unpack_from("<I", overlay, FILES - FIELD_BASE + place * 24)[0]))
    # The table has sectors of the disc, and the list those of FF8DISC1.IMG.
    start = collections.Counter(at - sector for _, at in found[:8] for sector in files).most_common(1)[0][0]
    return {room: files[at - start] for room, at in found if at - start in files}


def data_on_disc1(name):
    paths = glob.glob(os.path.join(MAPS, "*", name, name + ".dat"))
    if not paths:
        sys.exit("no room %s in %s" % (name, MAPS))
    with open(paths[0], "rb") as f:
        return unpack(f.read())


class Disc:
    """The rooms of any disc of the game, from its image with 2352 bytes a sector."""

    def __init__(self, path):
        if path.lower().endswith(".cue"):
            with open(path, errors="replace") as f:
                path = os.path.join(os.path.dirname(path), re.search(r'FILE\s+"([^"]+)"', f.read())[1])
        self.image = open(path, "rb")
        root = struct.unpack_from("<I", self.read(16, 2048), 158)[0]  # in the volume's description
        listing = self.read(root, 2048)
        name = re.search(rb"FF8DISC\d\.IMG", listing)
        start = struct.unpack_from("<I", listing, name.start() - 31)[0]
        self.overlay = unpack(self.read(*struct.unpack_from("<II", self.read(start, 2048), FIELD_ENTRY * 8)))
        high, low = struct.unpack_from("<Hxxh", self.overlay, ROOMS_CODE * 4)
        self.rooms = (high << 16) + low

    def read(self, sector, size):
        out = b""
        while len(out) < size:
            self.image.seek(sector * 2352 + 24)
            out += self.image.read(2048)
            sector += 1
        return out  # in whole sectors, as a packed file can be a few bytes longer than its entry says

    def data(self, room):
        place = struct.unpack_from("<H", self.overlay, self.rooms - FIELD_BASE + room * 2)[0] if 72 <= room < 982 else 0
        if not place:
            sys.exit("room %d isn't on this disc" % room)
        # each room has three files, of which the second is its .dat
        return unpack(self.read(*struct.unpack_from("<II", self.overlay, FILES - FIELD_BASE + place * 24 + 8)))


def show(name, data, names):
    at = [word - FIELD_DATA for word in struct.unpack_from("<12I", data)]
    print("room %s" % name)
    for i in range(12):
        gate = struct.unpack_from("<6h4H", data, at[INFO] + GATEWAYS + i * GATEWAY_SIZE)
        if gate[9] not in UNUSED:
            print("exit to %d: %d %d to %d %d" % ((gate[9],) + gate[0:2] + gate[3:5]))

    messages, start = [], at[MESSAGES]
    if at[PARTICLES] - start > 4:
        count = struct.unpack_from("<I", data, start)[0] // 4
        messages = [text(data, start + offset) for offset in struct.unpack_from("<%dI" % count, data, start)]

    script = data[at[SCRIPT]:at[END]]
    doors, lines, backgrounds, actors, entries, code = struct.unpack_from("<4B2H", script)
    print("%d lines, %d doors, %d backgrounds, %d actors" % (lines, doors, backgrounds, actors))
    owners = [(kind, i) for kind, count in
              (("line", lines), ("door", doors), ("background", backgrounds), ("actor", actors)) for i in range(count)]
    starts = collections.defaultdict(list)
    for (kind, i), group in zip(owners, struct.unpack_from("<%dH" % len(owners), script, 8)):
        for j in range((group & 0x7F) + 1):
            label = (group >> 7) + j
            entry = struct.unpack_from("<H", script, entries + label * 2)[0] & 0x7FFF
            starts[entry].append("%s %d script %d (label %d)" % (kind, i, j, label))

    stack = []
    for i, word in enumerate(struct.unpack_from("<%dI" % ((len(script) - code) // 4), script, code)):
        for owner in starts[i]:
            print("--- " + owner)
            stack = []
        opcode, value = word >> 24, (word & 0xFFFFFF) - ((word & 0x800000) << 1)
        if not opcode:
            opcode, value = word, None
        op = names.get(opcode, "%x" % opcode)
        line = op if value is None else "%s %d" % (op, value)
        if op == "CAL" and value < len(CAL):
            line = "CAL " + CAL[value]
        elif op.startswith(("JMP", "JPF")):
            line += " to %d" % (i + value)
        elif "MES" in op or "ASK" in op:
            line += "".join(" | %d: %s" % (n, messages[n]) for n in stack if 0 <= n < len(messages))
        if op.startswith("PSHN"):
            stack.append(value)
        elif not op.startswith(("PSH", "CAL")):
            stack = []
        print("%5d %s" % (i, line))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rooms", action="store_true")
    ap.add_argument("--disc")
    ap.add_argument("room", nargs="*")
    args = ap.parse_args()
    disc = Disc(args.disc) if args.disc else None
    if disc and not all(room.isdigit() for room in args.room):
        ap.error("with --disc, rooms go by number")
    numbers = rooms() if not disc and (args.rooms or any(room.isdigit() for room in args.room)) else {}
    if args.rooms:
        for number, name in numbers.items():
            print(number, name)
    for room in args.room:
        if not disc and room.isdigit() and int(room) not in numbers:
            sys.exit("room %s isn't on disc 1" % room)
        try:
            name = numbers[int(room)] if room.isdigit() and not disc else room
            show(name, disc.data(int(room)) if disc else data_on_disc1(name), opcodes())
        except (IndexError, struct.error):
            print("room %s has a file that can't be read, as some of the test rooms do" % room)


if __name__ == "__main__":
    main()
