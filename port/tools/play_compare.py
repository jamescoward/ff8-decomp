#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare what a route did to the game's state in the port and on the PS1.

    play_compare.py PORT_STATES PS1_STATES [--lines N] [--all]

Both files are play.py's --states, from the same routes: one with --emulator, one without. After each line of the
routes it compares g_gameState, what the game saves to a memory card. The two are never at the same moment of a
scene, so only a difference that lasts for N lines (default 10) or until the end counts. It is printed with the
lines where it begins and ends, the state's offset, and what both had at its last line. What differs between any two
runs is left out without --all: see IGNORED. A fight goes differently in each run too, so HP, experience, magic
drawn and items won differ from the first battle on.
"""
import argparse

# Offsets in g_gameState (include/gamestate.h) and why they differ.
IGNORED = [
    (0x000, 0x050, "the head of the last save"),
    (0xCD0, 0xCD8, "the play time and the countdown"),
    (0xD40, 0xD5E, "where the party stood when the last battle or menu began"),
    (0xD64, 0xD70, "steps walked"),
    (0xDB0, 0xDB4, "the movie's frame"),
    (0xE14, 0xE16, "steps walked"),
    (0xE54, 0xE58, "steps walked"),
    (0x1160, 0x1260, "variables that last as long as a room"),
]


def read(path):
    """The state after each line of the routes. A lost battle repeats lines, so a line's last time counts."""
    out = {}
    with open(path) as f:
        for text in f:
            place, line, _, _, state = text.rstrip("\n").split("\t")
            out[place] = line, bytes.fromhex(state)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("port")
    ap.add_argument("ps1")
    ap.add_argument("--lines", type=int, default=10)
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()
    ignored = set() if args.all else {at for start, end, _ in IGNORED for at in range(start, end)}
    port, ps1 = read(args.port), read(args.ps1)
    places = [place for place in port if place in ps1]
    begun, found = {}, {}
    for i, place in enumerate(places + [None]):
        a, b = (port[place][1], ps1[place][1]) if place else (b"", b"")
        differ = {at for at in range(len(a)) if a[at] != b[at]} - ignored
        for at in set(begun) - differ:
            first = begun.pop(at)
            if i - first >= args.lines or place is None:
                found.setdefault((first, i - 1), []).append(at)
        for at in differ - set(begun):
            begun[at] = i
    for (first, last), offsets in sorted(found.items()):
        end = "the end" if last == len(places) - 1 else places[last]
        print("%s to %s, from (%s):" % (places[first], end, port[places[first]][0]))
        a, b = port[places[last]][1], ps1[places[last]][1]
        for at in sorted(offsets):
            if at - 1 not in offsets:
                stop = next(n for n in range(at, len(a) + 1) if n not in offsets)
                print("    0x%03X %s; PS1: %s" % (at, a[at:stop].hex(), b[at:stop].hex()))
    print("%d lines compared" % len(places))


if __name__ == "__main__":
    main()
