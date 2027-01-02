# SPDX-License-Identifier: GPL-3.0-or-later
"""Which pictures of buttons a frame has, for the line "signs" of play.py: the 3DS's own (port/runtime/signs.c) or the PS1's symbols.

The symbols come from the disc ("make extract"), and the game's table of icons says where they are on its sheet. A picture is only
found where nothing tints it and nothing is drawn over it.
"""
import os
import re
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SHEET = os.path.join(ROOT, "rom", "SLUS-00892", "data", "eng", "icon.tim")
NAMES = ("ZL", "ZR", "L", "R", "B", "X", "A", "Y")  # in the order of the icons, as in signs.c
FIRST = 0x80  # ICON_BUTTON_L2
PALETTE, PIXELS, SHEET_WIDTH = 20, 20 + 512 + 12, 256
WHITE, KEY = 1, 15  # of a letter and of the button around it, in the symbols' palette


def sheet(game):
    """{name: the PS1's symbol, {name: our letters}: each a list of lines, of colours or None for what shows the picture behind."""
    with open(SHEET, "rb") as f:
        data = f.read()
    with open(os.path.join(ROOT, "port", "runtime", "signs.c")) as f:
        drawn = re.findall(r"\{'(\w)', \{([^}]*)\}", f.read())
    letters = {letter: re.findall(r'"([^"]*)"', lines) for letter, lines in drawn}
    table = game.at["g_iconTable"]
    symbols, ours = {}, {}
    for i, name in enumerate(NAMES):
        descriptor, = game.read(table + 4 + (FIRST + i) * 4, "I")
        info, size = game.read(table + (descriptor & 0xFFFF), "2I")
        u, v, row, width, height = info & 0xFF, info >> 8 & 0xFF, info >> 22 & 31, size & 0xFF, size >> 16 & 0xFF
        palette = struct.unpack_from("<16H", data, PALETTE + row * 32)
        at = [[(data[PIXELS + ((v + y) * SHEET_WIDTH + u + x) // 2] >> 4 * (x & 1)) & 15 for x in range(width)] for y in range(height)]
        symbols[name] = [[palette[c] & 0x7FFF if c else None for c in line] for line in at if any(line)]
        lines = [" ".join(line) for line in zip(*(letters[letter] for letter in name))]
        ours[name] = [[palette[KEY if c == " " else WHITE] & 0x7FFF for c in line] for line in lines]
        if name in "LR":  # with more of its button on the left than beside the L of ZL
            ours[name] = [[palette[KEY] & 0x7FFF] * 2 + line for line in ours[name]]
    return symbols, ours


def found(picture, sign):
    """Where the sign is in the picture (width, lines of 2 bytes for each pixel)."""
    width, lines = picture
    first = max(range(len(sign)), key=lambda y: len({c for c in sign[y] if c is not None}))
    solid = [x for x, c in enumerate(sign[first]) if c is not None]
    left, right = solid[0], solid[-1] + 1
    places = []
    if None in sign[first][left:right]:
        raise ValueError("a symbol with a hole")
    row = struct.pack("<%dH" % (right - left), *sign[first][left:right])
    for y in range(first, len(lines) - len(sign) + first + 1):
        at = lines[y].find(row)
        while at >= 0:
            x = at // 2 - left
            if at % 2 == 0 and x >= 0 and x + len(sign[0]) <= width and all(
                    c is None or lines[y - first + j][(x + i) * 2:(x + i) * 2 + 2] == struct.pack("<H", c)
                    for j, line in enumerate(sign) for i, c in enumerate(line)):
                places.append((x, y - first))
            at = lines[y].find(row, at + 1)
    return places


def check(game, wanted):
    width, height, rgb = game.picture("frame")
    colours = [(rgb[i] >> 3) | (rgb[i + 1] >> 3) << 5 | (rgb[i + 2] >> 3) << 10 for i in range(0, width * height * 3, 3)]
    picture = width, [struct.pack("<%dH" % width, *colours[y * width:(y + 1) * width]) for y in range(height)]
    symbols, ours = ({name: found(picture, sign) for name, sign in signs.items()} for signs in sheet(game))
    has, others, whose = (ours, symbols, "the PS1's") if game.signs == "3ds" else (symbols, ours, "the 3DS's")
    wrong = [name for name in NAMES if others[name]]
    missing = [name for name in wanted if not has[name]]
    print("  " + ", ".join("%s %d" % (name, len(places)) for name, places in has.items() if places))
    if wrong:
        raise ValueError("%s picture of %s at %s" % (whose, wrong[0], others[wrong[0]][0]))
    if missing:
        raise ValueError("no picture of " + " ".join(missing))
