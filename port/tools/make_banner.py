#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""The title's banner for the HOME Menu, from port/title/banner.png (512x256): one flat picture, with no sound.

    make_banner.py OUT.bnr

It needs Pillow. The model is port/tools/banner_model.py's. The compression and the sound's container are adapted from ff9-3ds
tools/banner3d.py (https://github.com/maurizi/ff9-3ds, commit c7566b9), which is CC0.
"""
import os
import struct
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import banner_model  # noqa: E402

PICTURE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "title", "banner.png")
LEFT, RIGHT, BOTTOM, TOP = -13.0, 13.0, -7.5, 5.5  # the flat banner's place, in the menu's units
DITHER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def picture():
    """(width, height, RGBA) in the 16 steps of each colour that the texture has, dithered so that the fade shows none."""
    image = Image.open(PICTURE).convert("RGBA")
    pixels = bytearray(image.tobytes())
    for i in range(0, len(pixels), 4):
        x, y = i // 4 % image.width, i // 4 // image.width
        for c in range(3):
            pixels[i + c] = min(15, int(pixels[i + c] / 17 + (DITHER[y & 3][x & 3] + 0.5) / 16)) * 17
    return image.width, image.height, pixels


def model():
    corners = [(LEFT, BOTTOM, 0, 0, 1), (RIGHT, BOTTOM, 0, 1, 1), (LEFT, TOP, 0, 0, 0), (RIGHT, TOP, 0, 1, 0)]
    upright = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
    return banner_model.build([("picture", picture())], [("picture", 0, True)], [("card", None, (0, 0, 0), upright, 1.0)],
                              [("card", 0, corners, [0, 1, 2, 1, 3, 2], [0] * 4)], {})


def lz11(data):
    """Greedy, with the last few places where each three bytes were seen."""
    out = bytearray(b"\x11" + struct.pack("<I", len(data))[:3])
    seen, at = {}, 0
    while at < len(data):
        flag_at, flags = len(out), 0
        out.append(0)
        for bit in range(8):
            if at >= len(data):
                break
            best, back = 0, 0
            for j in reversed(seen.get(data[at:at + 3], ())):
                n, most = 3, min(0x110, len(data) - at)
                if at - j > 0x1000 or most < 3:
                    break
                while n < most and data[j + n] == data[at + n]:
                    n += 1
                if n > best:
                    best, back = n, at - j - 1
            if best > 0x10:
                n = best - 0x11
                out += bytes((n >> 4, (n & 0xF) << 4 | back >> 8, back & 0xFF))
            elif best:
                out += bytes(((best - 1) << 4 | back >> 8, back & 0xFF))
            else:
                out.append(data[at])
            flags |= (0x80 >> bit) if best else 0
            for q in range(at, min(at + max(best, 1), len(data) - 2)):
                places = seen.setdefault(data[q:q + 3], [])
                places.append(q)
                del places[:-8]
            at += max(best, 1)
        out[flag_at] = flags
    return bytes(out)


def silence(rate=32728, count=3200, channels=2):
    """A CWAV of 16-bit samples: a tenth of a second of nothing, since a banner has to have a sound."""
    info = struct.pack("<BBHIIII", 1, 0, 0, rate, 0, count, 0) + struct.pack("<I", channels)
    table = 4 + 8 * channels
    info += b"".join(struct.pack("<HHI", 0x7100, 0, table + 0x14 * c) for c in range(channels))
    info += b"".join(struct.pack("<HHIHHII", 0x1F00, 0, 0x18 + 2 * count * c, 0, 0, 0xFFFFFFFF, 0) for c in range(channels))
    info = b"INFO" + struct.pack("<I", (8 + len(info) + 0x1F) // 0x20 * 0x20) + info
    info += bytes(-len(info) % 0x20)
    samples = bytes(2 * count * channels)
    data = b"DATA" + struct.pack("<I", 0x20 + len(samples)) + bytes(0x18) + samples
    head = b"CWAV" + struct.pack("<HHIIHH", 0xFEFF, 0x40, 0x02010000, 0x40 + len(info) + len(data), 2, 0)
    head += struct.pack("<HHII", 0x7000, 0, 0x40, len(info)) + struct.pack("<HHII", 0x7001, 0, 0x40 + len(info), len(data))
    return head.ljust(0x40, b"\0") + info + data


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.split("\n\n")[1])
    body = lz11(model())
    sound_at = (0x88 + len(body) + 15) // 16 * 16
    head = bytearray(0x88)
    head[:4] = b"CBMD"
    struct.pack_into("<I", head, 8, 0x88)
    struct.pack_into("<I", head, 0x84, sound_at)
    with open(sys.argv[1], "wb") as f:
        f.write((bytes(head) + body).ljust(sound_at, b"\0") + silence())


if __name__ == "__main__":
    main()
