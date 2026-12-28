#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Junction sets (port/include/port_junction_sets.h), for play.py's "sets" line: keeps the junctions of one member, puts them on another, and
checks the game's memory.

For each case it works out here, from the rules alone, who has to end up with what. Then it does the same by hand, with the buttons and the
game's own junction and magic menus, from the same start, and every byte of all eight characters has to be the same in the end. No spell
may be lost or doubled on the way, and no Guardian Force either.
"""
import random

STATE, CHARACTERS, SIZE = 0x80077378, 0x490, 0x98  # g_gameState
GFS, GF_SIZE, GF_EXISTS, GF_LEARNED = 0x50, 0x44, 0x11, 0x14
HP, MAGIC, COMMANDS, ABILITIES, JUNCTED, JUNCTIONS, EXISTS = 0x00, 0x10, 0x50, 0x54, 0x58, 0x5C, 0x94
PARTY, PARTY_LOCK, LOCKED = 0xAF4, 0xD22, 1  # also in g_gameState
SLOTS = 19
ENTRIES, FORCES = 0x801EEDF0, 0x801EED10  # g_junctionChars and g_junctionGfTable, of the junction menu's overlay
TASKS = 0x801FA450  # the menu's list of screens: the first is the one on top
UP, RIGHT, DOWN, LEFT, CROSS, TRIANGLE, SQUARE, L1, R1 = 0x1000, 0x2000, 0x4000, 0x8000, 0x40, 0x10, 0x80, 0x4, 0x8
CLOSED, LIST, ONE, ASK = range(4)
UNUSED, ANY, OWN, KEEP, CLEAR = range(5)
WAYS = {"unused": UNUSED, "any": ANY, "own": OWN}
# The junction menu's slots for spells: five for each column, the statuses, the elements, and the stats in two
SLOT_OF = {10: 0, 15: 1, 16: 2, 17: 3, 18: 4, 9: 5, 11: 6, 12: 7, 13: 8, 14: 9, 0: 10, 1: 11, 2: 12, 3: 13, 4: 14, 5: 16, 6: 17, 7: 18, 8: 19}
MAGICS = range(1, 57)
STAT_JUNCTION, ELEMENT_ATTACK, ELEMENT_DEFENCE, STATUS_ATTACK, STATUS_DEFENCE = 0x17, (0x20, 1), (0x22, 1), (0x26, 2), (0x28, 2)  # MagicEntry


class Member:
    def __init__(self, raw):
        self.raw = bytes(raw)
        self.hp = raw[HP] | raw[HP + 1] << 8
        self.magic = [(raw[MAGIC + 2 * i], raw[MAGIC + 2 * i + 1]) for i in range(32)]
        self.commands, self.abilities = list(raw[COMMANDS:COMMANDS + 3]), list(raw[ABILITIES:ABILITIES + 4])
        self.gfs = raw[JUNCTED] | raw[JUNCTED + 1] << 8
        self.junctions = list(raw[JUNCTIONS:JUNCTIONS + SLOTS])
        self.there = raw[EXISTS] & 1

    def stock(self, spell):
        return sum(n for s, n in self.magic if s == spell)


class Player:
    def __init__(self, game, stop):
        self.game, self.stop, self.done, self.spells = game, stop, 0, None
        game.lower("sets", "upper")  # which has it drawn from here on

    # The game's memory

    def characters(self):
        return self.game.read(STATE + CHARACTERS, "%dB" % (8 * SIZE))

    def members(self, raw=None):
        raw = raw or self.characters()
        return [Member(raw[i * SIZE:(i + 1) * SIZE]) for i in range(8)]

    def menu(self):
        """That, and what the junction menu keeps beside it and only puts into the game when it goes to another member."""
        return self.characters() + self.game.read(ENTRIES, "224B") + self.game.read(FORCES, "192B")

    def learned(self):
        """What each Guardian Force has learned, a bit for each, or None for one that the player hasn't got."""
        out = []
        for i in range(16):
            at = STATE + GFS + i * GF_SIZE
            words = self.game.read(at + GF_LEARNED, "4I")
            out.append(sum(w << 32 * j for j, w in enumerate(words)) if self.game.read(at + GF_EXISTS, "B")[0] & 1 else None)
        return out

    def write(self, at, data):
        for i in range(0, len(data), 20):
            self.game.order("write %x %s" % (at + i, bytes(data[i:i + 20]).hex()))

    def put_back(self, raw):
        self.write(STATE + CHARACTERS, raw)

    def alter(self, who, **what):
        """Give a member other junctions or magic, for a case that no fixture has."""
        at = STATE + CHARACTERS + who * SIZE
        for name, value in what.items():
            if name == "magic":
                value = list(value) + [(0, 0)] * (32 - len(value))
                self.write(at + MAGIC, bytes(x for pair in value for x in pair))
            elif name in ("gfs", "hp"):
                self.write(at + (JUNCTED if name == "gfs" else HP), bytes((value & 0xFF, value >> 8)))
            elif name == "junctions":
                self.write(at + JUNCTIONS, bytes(value))
            elif name == "commands":
                self.write(at + COMMANDS, bytes(value))
            elif name == "abilities":
                self.write(at + ABILITIES, bytes(value))

    # The buttons

    def tap(self, button, wait=6):
        self.game.hold(button, 3)
        self.game.hold(0, wait)

    def task(self, offset, fmt="B"):
        """A field of the screen on top."""
        at = self.game.read(TASKS, "I")[0] & 0x1FFFFF | 0x80000000
        return self.game.read(at + offset, fmt)[0]

    def signed(self, offset):
        return self.task(offset, "b")

    def state(self):
        return self.task(0x10, "H")

    def until(self, states, vblanks=400):
        for _ in range(vblanks // 2):
            now = self.state()
            if now in states:
                return now
            self.game.run(2)
        raise self.stop("the menu is in state %#x, not in %s" % (now, [hex(s) for s in states]))

    def steer(self, wanted, now, forward, back=None, tries=80):
        """Press a button until something in the game's memory is as wanted."""
        for i in range(tries):
            if now() == wanted:
                return
            self.tap(back if back and now() > wanted else forward)
        raise self.stop("%s doesn't become %s" % (now(), wanted))

    # The junction menu by hand: junctionMenuUpdate's states and its context's fields

    def open_junction(self, who):
        self.game.touch((300, 18))
        self.game.run(60)
        self.game.touch((100, 50))
        self.game.run(60)
        self.until((3,))
        self.go_to(who)

    def go_to(self, who):
        self.top()
        for _ in range(8):
            if self.task(0x43) == who:
                return
            self.tap(R1, 50)
            self.until((3,))
        raise self.stop("member %d isn't in the junction menu" % who)

    def top(self):
        for _ in range(40):
            now = self.until((0x3, 0xB, 0xF, 0x18, 0x1C, 0x26, 0x29, 0x34, 0x3B, 0x2C))
            if now == 3:
                return
            if now == 0x2C:  # less HP than before: yes
                self.steer(0, lambda: self.signed(0x5C), UP)
                self.tap(CROSS, 20)
                continue
            self.tap(TRIANGLE, 20)
        raise self.stop("Back doesn't lead to the first line")

    def close(self):
        """Out of a menu's screen, to the main menu."""
        self.top()
        self.tap(TRIANGLE, 60)

    def reopen(self):
        """The main menu again, which looks at who is there when it opens."""
        self.tap(TRIANGLE, 120)
        self.tap(0x20, 150)

    def choose(self, line):
        self.top()
        self.steer(line, lambda: self.signed(0x4E), RIGHT, LEFT)
        self.tap(CROSS, 20)

    def toggle_gfs(self, gfs):
        if not gfs:
            return
        self.choose(0)
        self.until((0x26,))
        self.steer(0, lambda: self.signed(0x4A), LEFT)
        self.tap(CROSS, 20)
        self.until((0x29,))
        known = [i for i, l in enumerate(self.learned()) if l is not None]
        for gf in gfs:
            place = known.index(gf)
            self.steer(place // 4, lambda: self.signed(0x4F) // 4, RIGHT, LEFT)
            self.until((0x29,))
            self.steer(place, lambda: self.signed(0x4F), DOWN, UP)
            self.tap(CROSS, 10)
            if self.state() != 0x29:
                raise self.stop("Guardian Force %d is somebody else's" % gf)

    def junction(self, who, wanted):
        """The spells of the stats: take off what isn't wanted, then put on the rest."""
        slots = [s for s in range(SLOTS) if self.members()[who].junctions[s] != wanted[s]]
        if not slots:
            return
        self.choose(0)
        self.until((0x26,))
        self.steer(1, lambda: self.signed(0x4A), RIGHT)
        self.tap(CROSS, 20)
        for remove in (True, False):
            for slot in slots:
                now = self.members()[who]
                if now.junctions[slot] == wanted[slot] or remove and not now.junctions[slot]:
                    continue
                at = SLOT_OF[slot]
                self.until((0x34,))
                self.steer(at // 5, lambda: self.task(0x58) // 5, RIGHT, LEFT)
                self.until((0x34,))
                self.steer(at, lambda: self.task(0x58), DOWN, UP)
                if remove:
                    self.tap(SQUARE, 10)
                    continue
                self.tap(CROSS, 20)
                self.until((0x3B,))
                place = [s for s, _ in now.magic].index(wanted[slot])
                self.steer(place // 4, lambda: self.signed(0x50) // 4, RIGHT)
                self.until((0x3B,))
                self.steer(place, lambda: self.signed(0x50), DOWN, UP)
                self.tap(CROSS, 20)

    def equip(self, who, commands, abilities):
        """The commands and the abilities."""
        now = self.members()[who]
        if now.commands == commands and now.abilities == abilities:
            return
        self.choose(3)
        self.until((0x18,))
        learned = 0
        for gf, l in enumerate(self.learned()):
            learned |= l if l is not None and now.gfs >> gf & 1 else 0
        lists = [[i for i in range(20, 39) if learned >> i & 1], [i for i in range(39, 83) if learned >> i & 1]]
        rows = [(i, 0, v) for i, v in enumerate(commands)] + [(3 + i, 1, v) for i, v in enumerate(abilities)]
        for remove in (True, False):
            for row, kind, value in rows:
                now = self.members()[who]
                there = (now.commands + now.abilities)[row]
                if there == value or remove and not there or not remove and not value:
                    continue
                self.until((0x18,))
                self.steer(row, lambda: self.signed(0x5E), DOWN, UP)
                if remove:
                    self.tap(SQUARE, 10)
                    continue
                self.tap(CROSS, 20)
                self.until((0x1C,))
                place = lists[kind].index(value)
                self.steer(place // 11, lambda: self.signed(0x53 + kind) // 11, RIGHT, LEFT)
                self.until((0x1C,))
                self.steer(place, lambda: self.signed(0x53 + kind), DOWN, UP)
                self.tap(CROSS, 20)

    # The magic menu by hand: magicMenuUpdate's

    def page(self, wanted, offset, state):
        """Turn a list of the magic menu to a page."""
        while self.task(offset) != wanted:
            self.tap(RIGHT, 20)
            self.until((state,))

    def give(self, giver, taker, spell, what):
        """So much of a spell, which is below 0, or a whole place of it for that of another spell."""
        other, amount = max(what, 0), -what
        self.game.touch((300, 46))
        self.game.run(60)
        self.game.touch((100, 50))
        self.game.run(60)
        self.until((3,))
        self.steer(giver, lambda: self.task(0x64), R1)
        self.until((3,))
        self.steer(1, lambda: self.task(0x61), RIGHT, LEFT)
        self.tap(CROSS, 20)
        self.until((0x1A,))
        place = [s for s, _ in self.members()[giver].magic].index(spell)
        self.page(place // 4, 0x42, 0x1A)
        self.until((0x1A,))
        self.steer(place, lambda: self.task(0x38 + giver), DOWN, UP)
        self.tap(CROSS, 20)
        self.until((0x1C,))
        self.steer(taker, lambda: self.task(0x62), RIGHT)
        self.until((0x1C,))
        self.tap(CROSS, 20)
        if self.until((0x2C, 0x37)) == 0x37:  # they have some: all there, all here, or a number
            self.steer(2, lambda: self.task(0x5F), DOWN)
        else:
            place = [s for s, _ in self.members()[taker].magic].index(other)
            self.page(place // 4, 0x46, 0x2C)
            self.steer(place, lambda: self.task(0x38 + taker), DOWN, UP)
            if not other:
                self.tap(CROSS, 20)
                self.until((0x34,))
                self.steer(1, lambda: self.task(0x5F), DOWN)
        self.tap(CROSS, 20)
        if not other:
            self.until((0x3F,))
            goal = self.task(0x59) + amount
            for _ in range(60):
                lacks = goal - self.task(0x59)
                if lacks == 0:
                    break
                self.tap(DOWN if lacks >= 10 else RIGHT)
            self.tap(CROSS, 20)
        if self.until((0x1A, 0x6B)) == 0x6B:  # less HP: yes
            self.steer(0, lambda: self.task(0x70), UP)
            self.tap(CROSS, 20)
            self.until((0x1A,))
        self.tap(TRIANGLE, 30)
        self.until((3,))
        self.tap(TRIANGLE, 60)

    # The rules

    def plan(self, members, kept, who, way, mask):
        """Which Guardian Forces come from whom, and who gives which spell: how much of it, below 0, or for which other one."""
        learned = self.learned()
        there = [i for i, m in enumerate(members) if m.there]
        gfs, coming = members[who].gfs & kept.gfs, []
        for gf in range(16):
            owner = [i for i in there if members[i].gfs >> gf & 1]
            if kept.gfs >> gf & 1 and learned[gf] is not None and owner != [who] and (not owner or owner[0] in mask):
                gfs |= 1 << gf
                coming.append((gf, owner[0] if owner else None))
        after = [m.gfs & ~sum(1 << gf for gf, _ in coming) for m in members]
        after[who] = gfs
        opened = [self.open_slots(learned, g) for g in after]
        magic = [[list(place) for place in m.magic] for m in members]
        on = [[j if k in opened[i] else 0 for k, j in enumerate(m.junctions)] for i, m in enumerate(members)]
        gives, wanted = [], [0] * SLOTS

        def stock(i, spell):
            return sum(n for s, n in magic[i] if s == spell)

        for slot, spell in enumerate(kept.junctions):
            if not spell or slot not in opened[who] or not self.goes(spell, slot):
                continue
            for used in ((False, True) if way == ANY else (False,) if way == UNUSED else ()):
                for giver in mask:
                    n = min(kept.stock(spell) - stock(who, spell), stock(giver, spell))
                    if giver == who or (spell in on[giver]) != used or n <= 0:
                        continue
                    theirs = next(place for place in magic[giver] if place[0] == spell)
                    if not stock(who, spell) and all(s for s, _ in magic[who]):  # no room: a place for a place
                        others = [place for place in magic[who] if place[0] not in kept.junctions and not stock(giver, place[0])]
                        if others:
                            mine = min(others, key=lambda place: place[1])
                            gives.append((giver, spell, mine[0]))
                            stats = [k for k in range(SLOTS) if on[giver][k] == spell]
                            on[giver] = [0 if j == spell else j for j in on[giver]]
                            if stats and self.goes(mine[0], stats[0]):
                                on[giver][stats[0]] = mine[0]
                            theirs[:], mine[:] = list(mine), list(theirs)
                        continue
                    gives.append((giver, spell, -n))
                    place = next((p for p in magic[who] if p[0] == spell), None) or next(p for p in magic[who] if not p[0])
                    place[:] = [spell, place[1] + n]
                    theirs[1] -= n
                    if not theirs[1]:
                        theirs[0] = 0
                        on[giver] = [0 if j == spell else j for j in on[giver]]
            if stock(who, spell):
                wanted[slot] = spell
        knows = 0
        for gf in range(16):
            knows |= learned[gf] if gfs >> gf & 1 else 0
        commands = [c if knows >> c & 1 else 0 for c in kept.commands]
        slots = 0
        for gf in range(16):
            slots |= self.opens(learned[gf]) if gfs >> gf & 1 else 0
        rows = 4 if slots >> 19 & 1 else 3 if slots >> 18 & 1 else 2
        abilities = [a for a in kept.abilities if a and knows >> a & 1][:rows]
        return coming, gfs, gives, wanted, commands, abilities + [0] * (4 - len(abilities))

    def goes(self, spell, slot):
        """Whether the game lets the spell go on that slot: func_801F776C."""
        entry = self.kernel_magic(spell)
        if slot < 9:
            return entry[STAT_JUNCTION + slot] != 0
        at, size = ELEMENT_ATTACK if slot == 9 else STATUS_ATTACK if slot == 10 else ELEMENT_DEFENCE if slot < 15 else STATUS_DEFENCE
        return any(entry[at:at + size])

    def kernel_magic(self, spell):
        if not self.spells:
            self.spells = [self.game.read(self.game.at["g_kernel"] + 0x21C + i * 60, "60B") for i in range(57)]
        return self.spells[spell]

    @staticmethod
    def closed_up(junctions):
        """The slots against elements and statuses with the empty ones last."""
        out = list(junctions[:11])
        for first in (11, 15):
            some = [j for j in junctions[first:first + 4] if j]
            out += some + [0] * (4 - len(some))
        return out

    @staticmethod
    def opens(learned):
        """The junction menu only counts the first 22 abilities that a Guardian Force has learned, which is as many as one can."""
        return sum([1 << i for i in range(128) if (learned or 0) >> i & 1][:22])

    def open_slots(self, learned, gfs):
        """Which slots for spells the abilities open: 1 to 11 one each, then those against elements and statuses."""
        knows = 0
        for gf in range(16):
            knows |= self.opens(learned[gf]) if gfs >> gf & 1 else 0
        slots = {i - 1 for i in range(1, 12) if knows >> i & 1}
        elements = 4 if knows >> 15 & 1 else 2 if knows >> 14 & 1 else 1 if knows >> 12 & 1 else 0
        statuses = 4 if knows >> 17 & 1 else 2 if knows >> 16 & 1 else 1 if knows >> 13 & 1 else 0
        return slots | {11 + i for i in range(elements)} | {15 + i for i in range(statuses)}

    # The sets

    def told(self):
        self.game.order("told")
        return list(map(int, self.game.answer().split()[1:]))

    def where(self):
        return self.told()[-12:]

    def await_sets(self, state, vblanks=300):
        for _ in range(vblanks // 2):
            now = self.where()
            if now[0] == state and (state != ONE or now[3]):
                return now
            self.game.run(2)
        raise self.stop("the sets are in state %d, not %d" % (now[0], state))

    def open_sets(self, touch=False):
        self.until((3,))
        if touch:
            self.game.touch((280, 228))
        else:
            self.tap(SQUARE)
        return self.await_sets(LIST)

    def row(self, number):
        self.steer(number, lambda: self.where()[1], DOWN, UP)

    def line(self, what):
        now = self.await_sets(ONE)
        ways = [w for w in now[7:12] if w >= 0]
        if what not in ways and what < KEEP:  # it would do the same as the first
            what = UNUSED
        self.steer(ways.index(what), lambda: self.where()[2], DOWN, UP)
        self.game.run(6)

    def answer(self, yes):
        self.tap(CROSS)
        self.await_sets(ASK)
        if yes:
            self.steer(0, lambda: self.hand_at(), UP)
        self.tap(CROSS)

    def hand_at(self):
        """0 with the hand at Yes, which is 13 lines above No."""
        first = self.game.hand()[1]
        return 0 if first < 90 else 1

    def keep(self, number):
        """The junctions of the member that the menu is about, over whatever is there."""
        self.open_sets()
        self.row(number)
        before = self.menu()
        self.tap(CROSS)
        if self.where()[0] == ONE:
            self.line(KEEP)
            self.answer(True)
        self.await_sets(LIST)
        self.tap(TRIANGLE)
        self.same("keeping a set", before, self.menu())

    def put_on(self, number, way, yes=True, pending=False):
        before = self.menu()
        self.open_sets(touch=self.done % 2)
        self.row(number)
        self.tap(CROSS)
        self.line(way)
        shown = self.told()
        if not pending:  # the menu's own changes are in the game while the sets are open, and out of it again after Back
            self.same("looking at a set", before, self.menu())
        self.answer(yes)
        if not yes:
            self.await_sets(ONE)
            self.tap(TRIANGLE)
            self.await_sets(LIST)
            self.tap(TRIANGLE)
        self.await_sets(CLOSED)
        self.until((3,))
        self.game.run(8)
        now = self.told()
        if yes:  # what was shown for later is what there is now
            pairs = slice(4 + 4 * 19, 4 + 4 * 19 + 2 * 9 + 4 * 21)
            if shown[pairs][1::2] != now[pairs][::2]:
                raise self.stop("the numbers aren't what was shown: %s, and %s" % (shown[pairs][1::2], now[pairs][::2]))
            for i in range(19):
                if shown[4 + 4 * i + 2:4 + 4 * i + 4] != [now[4 + 4 * i + 1], now[4 + 4 * i + 3]]:
                    raise self.stop("slot %d isn't what was shown: %s, and %s" % (i, shown[4 + 4 * i:8 + 4 * i], now[4 + 4 * i:8 + 4 * i]))
        else:
            self.same("saying no", before, self.menu())

    # The checks

    def same(self, what, a, b):
        if a != b:
            raise self.stop("%s changed %s" % (what, self.differ(a, b)))

    @staticmethod
    def differ(a, b):
        return ["%d+%#x: %d, %d" % (i // SIZE, i % SIZE, x, y) for i, (x, y) in enumerate(zip(a, b)) if x != y][:24]

    def nothing_lost(self, before, after):
        for spell in MAGICS:
            a, b = (sum(m.stock(spell) for m in ms) for ms in (before, after))
            if a != b:
                raise self.stop("there were %d of spell %d, and now %d" % (a, spell, b))
        for m in after:
            spells = [s for s, _ in m.magic if s]
            if len(spells) != len(set(spells)) or any(n > 100 or bool(s) != bool(n) for s, n in m.magic):
                raise self.stop("somebody's magic isn't as the game keeps it: %s" % m.magic)
            if any(j and not m.stock(j) for j in m.junctions) or len([j for j in m.junctions if j]) != len({j for j in m.junctions if j}):
                raise self.stop("somebody has a spell on a stat that they don't have: %s" % m.junctions)
        for gf in range(16):
            if sum(m.gfs >> gf & 1 for m in after if m.there) > 1:
                raise self.stop("Guardian Force %d is with two members" % gf)

    def case(self, name, number, who, way, kept, by_hand=True):
        """From the main menu: put set number, kept from a member like this, on who, and do the same by hand from the same start."""
        start = self.characters()
        members = self.members(start)
        party = self.game.read(STATE + PARTY, "3B")
        locked = self.game.read(STATE + PARTY_LOCK, "B")[0] & LOCKED
        mask = [i for i, m in enumerate(members) if m.there and (i in party or not locked)]
        coming, gfs, gives, wanted, commands, abilities = self.plan(members, kept, who, WAYS[way], mask)
        self.open_junction(who)
        opened = self.characters()  # entering the menu already tidies up
        self.put_on(number, WAYS[way], yes=False)
        self.put_on(number, WAYS[way])
        self.close()
        ended = self.characters()
        after = self.members(ended)
        self.nothing_lost(self.members(opened), after)
        is_now = after[who]
        want = gfs, wanted, commands, abilities
        got = is_now.gfs, is_now.junctions, is_now.commands, is_now.abilities
        if want != got:
            raise self.stop("%s: member %d should have %s, and has %s, of %s, %s, %s" % (
                name, who, want, got, kept.junctions, members[who].magic, gives))
        if by_hand:
            self.put_back(start)
            self.open_junction(who)
            for gf, owner in coming:
                if owner is not None:
                    self.go_to(owner)
                    self.toggle_gfs([gf])
            self.go_to(who)
            self.toggle_gfs([gf for gf in range(16) if (self.members()[who].gfs ^ gfs) >> gf & 1])
            self.top()
            self.close()
            for giver, spell, n in gives:
                self.give(giver, who, spell, n)
            self.open_junction(who)
            self.junction(who, wanted)
            self.equip(who, commands, abilities)
            self.close()
            hand = self.characters()
            if hand != ended:
                raise self.stop("%s: by hand it comes out otherwise: %s" % (name, self.differ(hand, ended)))
        self.done += 1
        print("  %s: on member %d with spells of %s: %d Guardian Forces, %d from others; %d spells on stats, %d handed over%s" % (
            name, who, way, bin(gfs).count("1"), sum(o is not None for _, o in coming), sum(map(bool, wanted)), len(gives),
            "; the same by hand" if by_hand else ""), flush=True)

    def keep_from(self, who, number):
        self.open_junction(who)
        kept = self.members()[who]
        self.keep(number)
        self.close()
        return kept


def play(game, words, stop):
    p = Player(game, stop)
    party = [c for c in game.read(STATE + PARTY, "3B") if c != 0xFF]
    globals()["case_" + words[0]](p, party, [int(w) for w in words[1:]])


def lay_out(p, who, gfs, magic, junctions, commands=(20, 21, 22), abilities=(), hp=100):
    junctions = [j if j and p.goes(j, i) else 0 for i, j in enumerate(junctions)]
    p.alter(who, gfs=gfs, magic=magic, junctions=junctions + [0] * (20 - len(junctions)), commands=list(commands) + [0] * (4 - len(commands)),
            abilities=list(abilities) + [0] * (4 - len(abilities)), hp=hp)


def case_first(p, party, _):
    """One member's set on another who has other magic, and back, in each of the ways."""
    a, b, c = party
    lay_out(p, a, 0x000F, [(1, 100), (4, 90), (7, 80), (21, 100), (23, 60), (29, 30), (10, 100)], [21, 1, 23, 4, 0, 29, 0, 0, 7, 10])
    lay_out(p, b, 0x00F0, [(2, 50), (4, 20), (22, 100), (21, 10)], [22, 4, 0, 2], (20, 23, 0))
    lay_out(p, c, 0x0F00, [(1, 40), (13, 100), (10, 70), (23, 100)], [13, 23, 0, 1, 0, 0, 0, 0, 0, 10], (22, 20, 25))
    start = p.characters()
    for source, target in ((a, b), (b, c), (c, a)):
        for way in ("unused", "any", "own"):
            p.put_back(start)
            kept = p.keep_from(source, 0)
            p.case("from %d" % source, 0, target, way, kept)


def case_awkward(p, party, _):
    a, b, c = party
    magic = [(1, 100), (4, 90), (7, 80), (21, 100), (23, 60), (29, 30), (10, 100)]
    spells = [21, 1, 23, 4, 0, 29, 0, 0, 7, 10]
    lay_out(p, a, 0x000F, magic, spells, abilities=(39, 45, 60, 0))
    lay_out(p, b, 0, [], [], ())
    lay_out(p, c, 0x0F00, [(1, 40), (13, 100)], [13, 0, 0, 1])
    start = p.characters()
    kept = p.keep_from(a, 1)
    p.case("onto nobody's junctions and magic", 1, b, "unused", kept)
    p.case("back again", 1, a, "unused", kept)
    p.put_back(start)
    p.case("onto the same member", 1, a, "any", kept)
    p.put_back(start)
    p.open_junction(c)
    p.toggle_gfs([8, 14])  # which the menu hasn't put into the game yet when the sets open
    p.top()
    p.put_on(1, UNUSED, yes=False, pending=True)
    p.close()
    if p.members()[c].gfs != 0x4E00:
        raise p.stop("a change of the menu's own is gone: %#x" % p.members()[c].gfs)

    others = [s for s in MAGICS if s not in {m[0] for m in magic} and s < 50]
    lay_out(p, b, 0x00F0, [(s, 100) for s in others[:32]], [others[0]])
    p.case("32 other spells", 1, b, "any", kept)
    p.put_back(start)
    lay_out(p, b, 0x00F0, [(s, 101 - s) for s in others[:32]], [others[0]])
    lay_out(p, a, 0, [(s, n) for s, n in magic] + [(s, 9) for s in others[:31:2]], [])
    lay_out(p, c, 0x0F00, [(1, 100), (21, 100), (4, 50)], [1, 21, 4])
    p.case("32 other spells, and some in use", 1, b, "any", kept)
    p.put_back(start)
    lay_out(p, b, 0x00F0, [(s, 100) for s in others[:31]], [others[0]])
    p.case("room for one", 1, b, "any", kept)
    p.put_back(start)
    lay_out(p, b, 0x00F0, [(1, 95), (21, 100), (4, 90), (7, 1)], [1])
    p.case("some of them", 1, b, "any", kept)

    # Guardian Forces that this save hasn't got, or that have learned less
    p.put_back(start)
    lay_out(p, a, 0x000C, magic, spells)
    exists = [STATE + GFS + i * GF_SIZE + GF_EXISTS for i in range(2)]
    was = [p.game.read(at, "B")[0] for at in exists]
    learned = [STATE + GFS + i * GF_SIZE + GF_LEARNED for i in (2, 3)]
    knew = [p.game.read(at, "16B") for at in learned]
    for at in exists:
        p.write(at, b"\0")
    p.case("without two of the Guardian Forces", 1, b, "unused", kept)
    for at in learned:
        p.write(at, bytes([0x16, 0, 0x10, 0]) + b"\0" * 12)  # HP, strength, magic and one command
    p.put_back(start)
    lay_out(p, a, 0x000C, magic, spells)
    p.case("Guardian Forces that know little", 1, b, "unused", kept)
    for at, v in list(zip(exists, was)):
        p.write(at, bytes([v]))
    for at, v in zip(learned, knew):
        p.write(at, bytes(v))

    # Guardian Forces with somebody who is knocked out, and with somebody whom the party is locked without
    p.put_back(start)
    lay_out(p, c, 0x0003, [(1, 40), (13, 100)], [13, 0, 0, 1], hp=0)
    lay_out(p, a, 0x000C, magic, spells)
    p.case("two Guardian Forces with somebody knocked out", 1, b, "any", kept)
    p.put_back(start)
    lay_out(p, a, 0x000C, magic, spells)
    lay_out(p, 1, 0x0003, [(1, 40), (13, 100)], [13, 0, 0, 1])
    p.write(STATE + CHARACTERS + SIZE + EXISTS, b"\1")
    lock = p.game.read(STATE + PARTY_LOCK, "B")[0]
    p.write(STATE + PARTY_LOCK, bytes([lock | LOCKED]))
    p.reopen()
    p.case("two with somebody who can't be asked", 1, b, "any", kept)
    p.write(STATE + PARTY_LOCK, bytes([lock]))
    p.put_back(start)
    p.reopen()

    # HP is only lost when there can't be as much any more
    p.put_back(start)
    lay_out(p, a, 0x000F, magic, spells, hp=2600)
    lay_out(p, b, 0x00F0, [(2, 1)], [2], hp=1500)
    p.case("with full HP", 1, b, "unused", kept, by_hand=False)
    for who, had in ((a, 2600), (b, 1500)):
        p.open_junction(who)
        most = p.told()[4 + 4 * 19]
        p.close()
        if p.members()[who].hp != min(had, most):
            raise p.stop("member %d had %d HP of %d now, and has %d" % (who, had, most, p.members()[who].hp))

    # Another save: none of the spells is anywhere
    p.put_back(start)
    for who in party:
        lay_out(p, who, 0, [(30 + who, 5)], [])
    p.case("spells that nobody has", 1, c, "any", kept)


def case_random(p, party, numbers):
    """As many cases as asked for, each from junctions and magic at random."""
    count, seed = numbers[0], numbers[1] if len(numbers) > 1 else 1
    pick = random.Random(seed)
    learned = p.learned()
    for i in range(count):
        gfs = list(range(16))
        pick.shuffle(gfs)
        cut = sorted(pick.sample(range(17), 3))
        for j, who in enumerate(party):
            own = gfs[cut[j - 1] if j else 0:cut[j]]
            mask = sum(1 << g for g in own)
            magic = [(s, pick.choice((1, 9, 50, 77, 100, 100))) for s in pick.sample(range(1, 50), pick.choice((0, 3, 12, 25, 32)))]
            opened = p.open_slots(learned, mask)
            spells, junctions = [s for s, _ in magic], [0] * SLOTS
            for slot in opened:
                if spells and pick.random() < 0.6:
                    spell = pick.choice(spells)
                    if p.goes(spell, slot):
                        spells.remove(spell)
                        junctions[slot] = spell
            junctions = p.closed_up(junctions)
            commands = [c if own else 0 for c in pick.sample(range(20, 39), 3)]
            abilities = pick.sample(range(39, 83), pick.randrange(5)) if own else []
            lay_out(p, who, mask, magic, junctions, commands, abilities)
        source, target = pick.sample(party, 2) if pick.random() < 0.9 else [pick.choice(party)] * 2
        source_has = p.members()[source]
        if not source_has.gfs:
            continue
        kept = p.keep_from(source, i % 8)
        p.case("%d" % i, i % 8, target, pick.choice(("unused", "any", "own")), kept, by_hand=i % 2 == 0)
