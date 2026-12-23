#!/usr/bin/env python3
"""List the effect overlays battles need, the ones worth decompiling first at the top.

    python3 tools/agent/effects_order.py > agent/effects-order.md

It reads the extracted disc under rom/ (make extract). For each battle it takes the monsters, for each
monster the spells and attacks in its three ability lists, and for each of those the effect the kernel
gives it. The player's spells, GFs, limit breaks and items come from the kernel too. How many functions
an effect has left comes from the INCLUDE_ASMs in src/effect; guarded NON_MATCHING C counts as C.

An effect's weight is the number of battles with a monster that can use it. What the player can have on
disc 1 adds every battle once more, and what comes later a quarter of them. agent/effects-seen.txt has
the battles of a run of the port that went on without the effect: each adds as much as a hundred that only
could use it. The list is sorted by weight for each function left, but the effects that file puts first come first, in
its order.
"""
import collections
import glob
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
IMAGE = "rom/SLUS-00892/FF8DISC1.IMG"
SEEN = "agent/effects-seen.txt"
SEEN_WEIGHT = 100
LOCK = "config/SLUS_008.92_FF8DISC1.IMG.lock.yaml"
SECTOR = 2048

# Kernel (include/kernel.h): the offset of each array, its entries' size, how many there are, and where
# in one its effect is.
KERNEL = {
    "magic": (0x21C, 60, 57, 4),
    "GF": (0xF78, 132, 16, 4),
    "attack": (0x17B8, 20, 384, 2),
    "Renzokuken": (0x3744, 24, 4, 4),
    "item": (0x3930, 24, 33, 4),
    "other GF": (0x3EE0, 20, 16, 2),
    "command": (0x4020, 16, 12, 0),
    "guest limit break": (0x4480, 24, 5, 4),
    "Blue Magic": (0x44F8, 16, 16, 4),
    "Shot": (0x47F8, 24, 8, 4),
    "Duel": (0x48B8, 32, 10, 4),
    "Combine": (0x4A6C, 20, 5, 2),
}
# What the player can have on disc 1: MagicId (include/character.h), GF_* (include/gamestate.h), items'
# numbers, and the limit breaks that need nothing from later on.
DISC_1 = {
    "magic": {1, 2, 4, 5, 7, 8, 10, 11, 12, 21, 22, 24, 27, 28, 29, 30, 36, 38, 39, 40, 41, 42, 44, 46, 47, 48, 50},
    "GF": {0, 1, 2, 3, 4, 5, 6},
    "item": {1, 3, 7, 11, 12, 13, 14, 15, 16},
    "Renzokuken": {0},
    "guest limit break": {0},
    "Blue Magic": {0, 1},
    "Shot": {0, 1, 2},
    "Duel": {0, 1, 2, 3},
    "command": {2, 3, 4, 10, 11},
    "Combine": {0, 1},
    "other GF": {11, 12, 14},
}

# A battle in scene.out: its stage, a bit for each of its 8 monsters, and their numbers plus 0x10.
SCENE_SIZE, SCENE_USED, SCENE_MONSTERS = 128, 7, 0x38
# A monster's file: a count and offsets of its sections. The one with its numbers has three lists of 16
# abilities, each a kind, an animation and which one.
MONSTER_STATS, MONSTER_ABILITIES = 6, 0x34
ABILITY_KINDS = {2: "magic", 8: "attack"}


def read(path):
    with open(os.path.join(ROOT, path)) as f:
        return f.read()


def disc_files():
    path = os.path.join(ROOT, IMAGE)
    if not os.path.exists(path):
        sys.exit("no %s: make extract" % IMAGE)
    image = open(path, "rb")
    out = {}
    for name, sector, size in re.findall(r"- path: (\S+)\n\s+sector: (\d+)\n\s+size: (\d+)", read(LOCK)):
        if re.search(r"/(kernel\.bin|scene\.out|init\.out|mngrp\.bin|c0m\d+\.dat)$", name):
            image.seek(int(sector) * SECTOR)
            out[os.path.basename(name)] = image.read(int(size))
    return out


def monster_abilities(data):
    start = struct.unpack_from("<I", data, 4 + 4 * MONSTER_STATS)[0] + MONSTER_ABILITIES
    for i in range(48):
        kind, _, which = struct.unpack_from("<BBH", data, start + 4 * i)
        if kind in ABILITY_KINDS:
            yield ABILITY_KINDS[kind], which


def functions_left():
    """For each split effect, its functions that have no C, and whether its entry is one."""
    config = read("config/ff8.yaml")
    left = {}
    for name in re.findall(r"^- name: (effect_\d+)$", config, re.M):
        block = re.search(r"^- name: %s\n(.*?)(?=^- name: |\Z)" % name, config, re.M | re.S).group(1)
        if re.search(r"^\s+- \[0x[0-9A-Fa-f]+, c, ", block, re.M):
            left[int(name[7:])] = set()
    for path in glob.glob(os.path.join(ROOT, "src", "effect", "*.c")):
        text = re.sub(r"#ifdef NON_MATCHING.*?#endif", "", read(path), flags=re.S)
        for effect, func in re.findall(r'INCLUDE_ASM\("asm/ovl/effect_(\d+)/nonmatchings/[^"]*",\s*(\w+)\)', text):
            left[int(effect)].add(func)
    return left


def seen_effects():
    """From SEEN, for each effect: the battles that went on without it, its line if it goes first, and its note."""
    out = {}
    for number, line in enumerate(read(SEEN).splitlines(), 1):
        m = re.match(r"(\d+) (\d+)( first)?(?: # (.*))?$", line)
        if m:
            out[int(m.group(1))] = int(m.group(2)), number if m.group(3) else None, m.group(4)
        elif line and not line.startswith("#"):
            sys.exit("%s: not EFFECT BATTLES [first] [# note]: %s" % (SEEN, line))
    return out


def main():
    files = disc_files()
    effect = {}
    for table, (start, size, count, at) in KERNEL.items():
        for i in range(count):
            effect[table, i] = struct.unpack_from("<H", files["kernel.bin"], start + size * i + at)[0]

    scenes = files["scene.out"]
    battles = collections.defaultdict(set)
    total = len(scenes) // SCENE_SIZE
    for b in range(total):
        scene = scenes[b * SCENE_SIZE:(b + 1) * SCENE_SIZE]
        for i in range(8):
            data = files.get("c0m%03d.dat" % (scene[SCENE_MONSTERS + i] - 0x10))
            if scene[SCENE_USED] & (0x80 >> i) and data:
                for ability in monster_abilities(data):
                    if ability in effect:
                        battles[effect[ability]].add(b)

    player = collections.defaultdict(set)
    early = set()
    for (table, i), e in effect.items():
        if table != "attack" and e:
            player[e].add(table)
            if i in DISC_1.get(table, ()):
                early.add(e)

    left = functions_left()
    seen = seen_effects()
    rows = []
    for e in sorted(set(battles) | set(player) | set(seen)):
        if e == 0 or (e in left and not left[e]):
            continue
        weight = len(battles[e]) + (total if e in early else total // 4 if e in player else 0)
        missed, first, _ = seen.get(e, (0, None, None))
        weight += SEEN_WEIGHT * missed
        rows.append((first or float("inf"), -(weight / (1 + len(left[e])) if e in left else 0), e, len(battles[e]), missed))

    print("# Which effects to decompile first\n")
    print("Made by `python3 tools/agent/effects_order.py`; run it again when effects have gained C. How the order")
    print("comes about is at the top of the script. An effect that isn't here is finished, or nothing in a battle's")
    print("data uses it. The battles that missed it are from a run of the port (`%s`).\n" % SEEN)
    print("| Effect | Battles that missed it | Battles with a monster that uses it | Player, disc 1 | Player, any | "
          "Functions with no C |")
    print("|---|---|---|---|---|---|")
    for _, _, e, n, missed in sorted(rows):
        print("| %d | %d | %d | %s | %s | %s |" % (
            e, missed, n, "yes" if e in early else "", ", ".join(sorted(player.get(e, ()))),
            len(left[e]) if e in left else "not split"))
    notes = [(e, seen[e][2]) for *_, e, _, _ in sorted(rows) if e in seen and seen[e][2]]
    if notes:
        print("\nNotes:\n")
        for e, note in notes:
            print("- **%d:** %s" % (e, note))


if __name__ == "__main__":
    main()
