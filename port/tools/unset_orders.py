#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Give each order that a battle allows once, and find what depends on a local variable that the game never sets.

    unset_orders.py --disc DISC.cue [--jobs N] [--out DIR] [ORDER...]

It plays both programs of unset_check.py side by side, sends them the same buttons and compares every picture and all that is read from
their memory. Each ORDER has a battle of its own, by a party that has everything (kit=4 in port/runtime/scenario.c), and is one of:

    item:N              an item by its number, 1 to 32
    magic:N             a spell, 1 to 50, but not 20, which nobody can have
    gf:N                a Guardian Force as an ability, 64 to 79
    limit:WHO:N         a limit break. WHO is the character: Zell (1) ends his Duel with move N, 6 to 9, Irvine (2) has ammunition
                        N, 0 to 7, and Quistis (3) Blue Magic N, 0 to 15. For Squall (0), Rinoa (4) and Selphie (5) chance decides,
                        and N is the seed, as for Seifer (6), Edea (7), Laguna (8), Kiros (9) and Ward (10), who have one each
    command:N           the party's third commands, which go by the seed N, 0 to 17
    draw:BATTLE:LEVEL   every spell of each enemy in that battle, stocked and cast

Without any it is all of them, with the battles that have every spell between them. For each it prints SAME, DIFFERS or what stopped it,
and the effects that the party's orders loaded, as command:ability=effect. An order that chance or a fighter's end got in the way of shows
none. The party and the monsters get their HP back all the time. Build the two programs with unset_check.py first.
"""
import argparse
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

import play
import play_battle as windows
import play_fight
import unset_check

BATTLE, LEVEL = 40, 100
ZELL, IRVINE, QUISTIS, RINOA, SELPHIE, SEIFER, EDEA, LAGUNA, KIROS, WARD = range(1, 11)
DRAWS = [(270, 100), (366, 100), (461, 100), (187, 25), (205, 8), (462, 8), (118, 25), (368, 100), (431, 8), (71, 100), (326, 8), (354, 8),
         (372, 8), (377, 8), (410, 8), (441, 8), (795, 100)]
HP = 0x172  # in a member: what it is and what it can be
SPELLS, GFS = (0x82, 32), (0x122, 16)  # in a member: the magic and the Guardian Forces, as arguments of a command
KERNEL = 0x80078E00  # g_kernel
DUEL_MOVES, DUEL_GRAPH, DUEL_NODES = KERNEL + 0x48B8, KERNEL + 0x49F8, 25  # duel[], 32 bytes each, and duelParams[]
DUEL = 0x80103340  # D_80103340: the time left, and at 0x19, 0x1A and 0x1D the state, the three moves offered and their nodes
DUEL_ASKS = 4


class Differs(Exception):
    pass


class Twins(play.Game):
    """Both programs, as one game."""
    def start_host(self, args):
        self.pair, self.pictures, self.asked = [], 0, "the start"
        for fill in unset_check.FILLS:
            out, folder = os.path.join(self.out, fill), unset_check.folder(fill)
            os.makedirs(out, exist_ok=True)
            (orders, to), (back, answers) = os.pipe(), os.pipe()
            command = [os.path.join(folder, "host", "ff8"), "--psxrel", os.path.join(folder, "psxrel.bin"), "--software", "--no-wait",
                       "--remote", "%d:%d" % (orders, answers), "--disc", args.disc[0], "--scenario", args.scenario]
            with open(os.path.join(out, "log"), "w") as log:
                program = subprocess.Popen(command, cwd=out, stdout=log, stderr=subprocess.STDOUT, pass_fds=(orders, answers))
            os.close(orders)
            os.close(answers)
            self.pair.append((program, os.fdopen(to, "wb"), os.fdopen(back, "rb")))

    def end(self):
        for program, _, _ in self.pair:
            program.kill()
            program.wait()

    def order(self, text):
        self.asked = text
        for _, to, _ in self.pair:
            try:
                to.write(text.encode() + b"\n")
                to.flush()
            except ConnectionError:
                raise Differs("a program stopped at vblank %d" % self.vblank)

    def same(self, got):
        if got[0] != got[1]:
            raise Differs("DIFFERS at vblank %d in the answer to %s" % (self.vblank, self.asked))
        if not got[0]:
            raise Differs("both programs stopped at vblank %d" % self.vblank)
        return got[0]

    def answer(self):
        return self.same([back.readline() for _, _, back in self.pair]).decode().strip()

    def run(self, vblanks):
        for at in range(0, vblanks, 4):  # as often as a battle draws
            super().run(min(4, vblanks - at))
            self.order("frame")
            width, height, size = map(int, (self.answer().split()[1:] + ["3"])[:3])
            self.same([back.read(width * height * size) for _, _, back in self.pair])
            self.pictures += 1


class Orders(play_fight.Fighter):
    def __init__(self, game, member, number):
        super().__init__(game, play.Stop)
        self.member, self.number = member, number  # who has the turn that is waited for, or None
        self.enemy, self.tried = 0, set()

    def heal(self, low=False):
        """Give everybody their HP back, or so little that a limit break comes."""
        for i in range(3):
            most = self.game.read(windows.CHARS + i * windows.CHAR_SIZE + HP, "2h")[1]
            now = max(most // 9, 1) if low else most
            if most > 0:
                self.game.write(windows.CHARS + i * windows.CHAR_SIZE + HP, struct.pack("<h", now))
                self.game.write(windows.ENTITIES + i * 0xD0 + 0x18, struct.pack("<i", now))
        for i in range(3, 7):
            now, most = self.game.read(windows.ENTITIES + i * 0xD0 + 0x18, "2i")
            if now > 0 and most > 0:
                self.game.write(windows.ENTITIES + i * 0xD0 + 0x18, struct.pack("<i", max(most, 900000)))

    def target(self, member=None):
        super().target(member)

    def item(self, s, who, row, _):
        self.wish = self.number, None
        super().item(s, who, row, _)
        return None, 4, self.number

    def borrow(self, s, who, row, where):
        """Whoever has the spell or Guardian Force, this member can use it."""
        for member in range(3):
            for argument in self.arguments(member, *where):
                if argument[0] == self.number:
                    self.game.write(windows.CHARS + who * windows.CHAR_SIZE + where[0], bytes(argument))
        self.choose(s, row)
        self.from_list(self.arguments(who, *where), lambda argument: argument[0] == self.number)
        self.target()

    def magic(self, s, who, row, _):
        self.borrow(s, who, row, SPELLS)
        return None, 2, self.number

    def gf(self, s, who, row, _):
        self.borrow(s, who, row, GFS)
        return None, 3, self.number

    def press(self, which, cursor):
        """A list of limit breaks has pages."""
        super().press(self.number if self.listed and cursor == windows.CURSORS[windows.LIST] else which, cursor)

    listed = False

    def limit(self, s, who):
        self.listed = self.game.read(windows.CHARS + who * windows.CHAR_SIZE + 0x1E + 16, "B")[0] in (14, 15)  # Shot and Blue Magic
        try:
            return super().limit(s, who)
        finally:
            self.listed = False

    def duel(self):
        """Zell's moves lead to others. Take the shortest way to the one to end with, with time to spare."""
        graph = [self.game.read(DUEL_GRAPH + 4 * i, "4B") for i in range(DUEL_NODES)]

        def far(node):
            seen, edge = {node}, {node}
            for steps in range(DUEL_NODES):
                if any(graph[i][0] == self.number for i in edge):
                    return steps
                edge = {to for i in edge for to in graph[i][1:] if to < DUEL_NODES} - seen
                seen |= edge
            return DUEL_NODES

        asked = self.game.vblank
        while self.fighting() and self.game.vblank < asked + 1200:
            if self.game.read(DUEL + 0x19, "B")[0] != DUEL_ASKS:
                self.game.hold(0, 4)
                continue
            asked = self.game.vblank
            self.game.write(DUEL, struct.pack("<h", 400))
            offered = self.game.read(DUEL + 0x1A, "6B")
            move, _ = min(((offered[i] & 0x3F, offered[i + 3]) for i in range(3) if offered[i + 3] < DUEL_NODES), key=lambda m: far(m[1]))
            for button in self.game.read(DUEL_MOVES + 32 * move + 16, "5H"):
                if button != 0xFFFF:
                    self.game.hold(button & 0xF0FF, 4)
                    self.game.hold(0, 4)
            if move == self.number:
                break
        self.dueling = False

    def draw(self, s, who, row, _):
        """The next spell of this enemy, to stock or cast."""
        self.choose(s, row)
        self.await_(windows.TARGETS)
        for _ in range(self.enemy):
            self.button(play_fight.DOWN)
            self.game.hold(0, 8)
        self.button(play_fight.CROSS)
        s = self.await_(windows.SPELLS, windows.NOTICE)
        spells = [] if s.kind == windows.NOTICE else [a[1] for a in s.rows()]
        left = [(self.enemy, spell, cast) for spell in spells for cast in (1, 0) if (self.enemy, spell, cast) not in self.tried]
        if not left:
            self.enemy += 1
            self.button(play_fight.CROSS if s.kind == windows.NOTICE else play_fight.TRIANGLE)
            raise windows.Closed
        self.tried.add(left[0])
        self.choose(s, left[0][1])
        s = self.await_(windows.STOCK)
        if self.game.read(windows.CHARS + who * windows.CHAR_SIZE, "8B")[left[0][2] * 4 + 3] & play_fight.UNUSABLE:
            raise windows.Closed
        self.choose(s, left[0][2])
        if left[0][2]:
            self.target()
        return None, 6, None

    def command(self, who):
        """The commands without a list, but for the first."""
        commands = self.commands(who)
        rows = [i for i in range(1, 4) if commands[i][0] and commands[i][1] & windows.NO_SUB_MENU and
                not commands[i][3] & play_fight.UNUSABLE and (who, i) not in self.tried]
        if rows:
            self.tried.add((who, rows[0]))
            self.choose(self.sight(), rows[0])
            if self.await_(windows.TARGETS, windows.NOTHING).kind == windows.TARGETS:
                self.target()

    def give_all(self, what):
        """Give the order, or for draws and commands all of them."""
        needs = {"item": windows.ITEM, "magic": windows.MAGIC, "gf": windows.GF, "draw": windows.DRAW}
        start = self.game.vblank
        while self.fighting() and self.game.vblank < start + (30000 if what == "draw" else 9000) and self.enemy < 4:
            self.heal(what == "limit")
            try:
                s = self.await_(windows.COMMANDS)
                who = self.who()
                if what == "command":
                    if len(self.tried) == 2:
                        return
                    self.command(who)
                elif self.can(who, needs[what]) if what in needs else who == self.member and s.rows(windows.LIMIT):
                    if self.try_to_give(what) and what != "draw":
                        return
                self.button(play_fight.CIRCLE)  # somebody else's turn, or a new chance for a limit break
                self.game.hold(0, 16)
            except (windows.Closed, play.Stop):
                if self.fighting() and self.sight().kind not in (windows.COMMANDS, windows.NOTHING):
                    self.tap(*windows.BACK)
                self.game.hold(0, 30)


def check(args, order):
    what, *numbers = order.split(":")
    numbers = [int(n) for n in numbers]
    battle, level, seed, party, member = BATTLE, LEVEL, 1, [QUISTIS, RINOA], None
    if what == "draw":
        battle, level = numbers
    elif what == "command":
        seed, = numbers
    elif what == "limit":
        who, seed = numbers
        party, member = ([who, RINOA if who == QUISTIS else QUISTIS], 1) if who else (party, 0)
        if who >= LAGUNA:
            party, member = None, who - LAGUNA
        if who >= SEIFER:
            level = 8  # a new game's have few HP, and the monsters' level goes by the party's
    out = os.path.join(args.out, order.replace(":", "-"))
    os.makedirs(out, exist_ok=True)
    fixture = os.path.join(out, "fixture.txt")
    with open(fixture, "w") as f:
        f.write("kind=battle\nbattle=%d\nbuffer=1\nseed=%d\nkit=4\nlevel=%d\n" % (battle, seed, level) +
                ("party1=%d\nparty2=%d\n" % tuple(party) if party else "dream=1\n"))
    game = Twins(argparse.Namespace(disc=[args.disc], out=out, card=None, scenario=fixture, emulator=False, azahar=False, autosave=False,
                                    battles_by_touch=False, states=None))
    result = "SAME"
    try:
        while not game.mode() == windows.BATTLE:
            game.hold(0, 20)
        orders = Orders(game, member, numbers[-1])
        orders.give_all(what)
        if orders.dueling:
            orders.duel()
        for _ in range(40):  # until it is over
            orders.heal()
            game.hold(0, 50)
    except Differs as e:
        result = str(e)
    except play.Stop as e:
        result = "SAME, but %s" % e
    finally:
        game.end()
    with open(os.path.join(out, "zero", "log"), errors="replace") as f:
        ran = re.findall(r"^effect: number (\d+) loads.*entity [012], command (\d+), ability (\d+)", f.read(), re.M)
    return order, "%s after %d pictures, %s" % (result, game.pictures, " ".join("%s:%s=%s" % (c, a, n) for n, c, a in ran) or "no effect")


def everything():
    limits = [(0, range(1, 9)), (ZELL, range(6, 10)), (IRVINE, range(8)), (QUISTIS, range(16)), (RINOA, range(1, 9)),
              (SELPHIE, range(1, 9)), (SEIFER, range(1, 3)), (EDEA, range(1, 3)),
              (LAGUNA, range(1, 3)), (KIROS, range(1, 3)), (WARD, range(1, 3))]
    return (["item:%d" % n for n in range(1, 33)] + ["magic:%d" % n for n in range(1, 51) if n != 20] +
            ["gf:%d" % n for n in range(64, 80)] +
            ["limit:%d:%d" % (who, n) for who, numbers in limits for n in numbers] +
            ["command:%d" % n for n in range(18)] + ["draw:%d:%d" % d for d in DRAWS])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--out", default=os.path.join(unset_check.ROOT, "build", "port", "orders"))
    ap.add_argument("orders", nargs="*", metavar="ORDER")
    args = ap.parse_args()
    args.disc, args.out = os.path.abspath(args.disc), os.path.abspath(args.out)
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for order, result in pool.map(lambda order: check(args, order), args.orders or everything()):
            bad += not result.startswith("SAME")
            print("%s: %s" % (order, result), flush=True)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
