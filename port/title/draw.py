#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Draw the title's icon and banner (port/title/icon.png and banner.png), four discs one behind another. Our own drawing: nothing of
Square's or the game's may go in here.

    draw.py [FONT.ttf]

The pictures are committed, so a build doesn't need this. It needs Pillow, and the font Liberation Sans Bold for the name.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
FONT = "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"
FINE = 8  # drawn so many times larger, then made smaller, for smooth edges
TOP, BOTTOM, EDGE = (48, 38, 88), (24, 18, 48), (30, 24, 58)
DISCS = [(86, 72, 150), (150, 84, 160), (224, 104, 124), (255, 190, 110)]


def background(width, height):
    image = Image.new("RGB", (width, height))
    draw = ImageDraw.Draw(image)
    for y in range(height):
        draw.line((0, y, width, y), fill=tuple(round(a + (b - a) * y / (height - 1)) for a, b in zip(TOP, BOTTOM)))
    return image


def circle(draw, x, y, radius, colour):
    draw.ellipse((x - radius, y - radius, x + radius, y + radius), fill=colour)


def discs(draw, x, y, unit):
    """In a square of 48 units around x, y."""
    for i, colour in enumerate(DISCS):
        at = x + (6.4 * i - 9.6) * unit, y + (5 * i - 7.5) * unit
        rim = tuple(c * 4 // 5 for c in colour)
        for radius, fill in ((11.4, EDGE), (10, rim), (9.3, colour), (3.4, rim), (1.7, EDGE)):
            circle(draw, *at, radius * unit, fill)


def main():
    icon = background(48 * FINE, 48 * FINE)
    discs(ImageDraw.Draw(icon), 24 * FINE, 24 * FINE, FINE)
    icon.resize((48, 48), Image.LANCZOS).save(os.path.join(HERE, "icon.png"))
    # The banner is 256x128 of the HOME Menu's pixels. Twice that keeps the name sharp.
    unit = 2 * FINE
    banner = background(256 * unit, 128 * unit)
    draw = ImageDraw.Draw(banner)
    discs(draw, 62 * unit, 64 * unit, 2 * unit)
    font = ImageFont.truetype(sys.argv[1] if len(sys.argv) > 1 else FONT, 31 * unit)
    draw.text((120 * unit, 64 * unit), "ff8-3ds", font=font, fill=(255, 255, 255), anchor="lm")
    mask = Image.new("L", banner.size)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, banner.width - 1, banner.height - 1), 8 * unit, fill=255)
    banner.putalpha(mask)
    banner.resize((512, 256), Image.LANCZOS).save(os.path.join(HERE, "banner.png"))


if __name__ == "__main__":
    main()
