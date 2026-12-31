#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Battles for play.py's "boss" line: with the d-pad and Cross, and with a plan.

Whoever is ready draws magic to stock when asked to, calls the Guardian Force, revives the others with items, takes a limit break
when there is one, softens and heals, and attacks when there is nothing better. It reads whose turn it is, the lists and HP as
play_battle.py does.
"""
import random

import play_battle as by_touch

DOWN, LEFT, RIGHT, UP, CROSS, TRIANGLE, CIRCLE = 0x4000, 0x8000, 0x2000, 0x1000, 0x40, 0x10, 0x20
LIST_KIND = 0x801032C6  # D_801032A0.unk26: magic, Guardian Forces or items, each with a place of its own for the hand
CHOSEN = 0x80103254  # D_80103248[0].unk0C, a bit for each target the hand is on
PHOENIX_DOWN = 7
STONE, SOFTENERS = 4, (12, 16, 17)  # in the status, and Soft, Remedy and Remedy+
CURES = [(1, 200), (2, 400), (3, 1000), (4, 2000), (5, 9999), (9, 9999)]  # Potion to X-Potion and Elixir, by number, and HP
JUNCTION = 0x8007901C + 0x17  # g_magicJunctionData[].statJunction, 60 bytes for each spell: what it does for HP, in hundreds, and Str
CRISIS = 0.25  # of all HP, below which the game gives limit breaks
WEAK = 0.55  # of all HP, below which somebody is healed
HURT = 0.45  # below which that comes before a Guardian Force, which only shields who calls it
DUEL = 11  # Zell's limit break, as a command
MOVES = [(CIRCLE, CROSS), (UP, DOWN), (RIGHT, LEFT)]  # its first ones: Punch Rush, Heel Drop and Booya
CURAGA, CAST, CAST_EARLY = 23, 0.6, 0.85  # the spell, and of all HP, below which somebody gets it. It costs nothing that runs out
SHIELDS, HARD = ((30, 0x40), (29, 0x20)), 12000  # Shell and Protect, and their bits in BattleEntity.flags. For enemies with more HP
ALONE = 0.5  # of all HP, below which the last one standing heals before anything else
AURA = 32  # a spell, with which somebody has limit breaks whatever their HP are
THRIFTY = 11000  # HP of the weakest, below which no Guardian Force is called while the last one has to live
SPARE = 5000  # HP, below which the enemy who has to live gets Curaga too
UNUSABLE = 2  # in the last byte of an argument


class Fighter(by_touch.Battle):
    def __init__(self, game, stop, draws=0, spare=None, last=False, without=None, first=None):
        super().__init__(game, stop, photos=False)
        self.spare = spare
        self.first, self.giving = first, None  # the enemy whom attacks go to while that one lives, and the order at hand
        self.without = without  # a Guardian Force that would heal an enemy
        self.last = last  # draw only from the last enemy, and keep that one alive until then
        self.draws, self.drawn, self.wish = draws, 0, None
        self.rolls = 0  # for a limit break
        self.spells, self.row_drawn = {}, None  # the spell in each row of the enemy's, as far as drawn
        self.shielded = {}  # when Shell and Protect were last cast on each member
        self.aura = set()  # who has had Aura
        self.healed = [-900] * 3  # when somebody last ordered Curaga for each member, for it takes a while
        self.shares = [0, 0, 0]  # how often each member has drawn
        self.dueling = False  # between that order and its end
        self.unseen = 0  # for how many vblanks there has been nothing to see of the windows
        self.full = set()  # who holds 100 of the spell in which row, and can only cast it

    # The windows are the same, but the hand goes there

    def choose(self, s, which=None, what=by_touch.ROW):
        area = self.row(s, which, what)
        self.press(area[1], by_touch.CURSORS[s.kind])

    def press(self, which, cursor):
        if cursor == by_touch.CURSORS[by_touch.LIST]:
            cursor += self.game.read(LIST_KIND, "B")[0]
            for _ in range(16):  # the lower screen shows two pages, and the hand is on one
                if self.game.read(cursor, "B")[0] // 4 == which // 4:
                    break
                self.button(RIGHT)
                self.game.hold(0, 8)
        for _ in range(8):
            if self.game.read(cursor, "B")[0] == which:
                break
            self.button(DOWN)
            self.game.hold(0, 4)
        else:  # the window has just changed: somebody was knocked out
            raise by_touch.Closed
        self.button(CROSS)

    def duel(self):
        """While no window is open, give Zell's moves. Their time runs out in the end."""
        start = self.game.vblank
        while self.fighting() and self.sight().kind == by_touch.NOTHING and self.game.vblank < start + 1200:
            for move in MOVES:
                for button in move:
                    self.button(button)
        if self.game.vblank > start + 300:
            self.dueling = False

    def await_(self, *kinds, vblanks=600):
        if self.dueling and kinds == (by_touch.COMMANDS,):
            self.duel()
        try:
            return super().await_(*kinds, vblanks=vblanks)
        except self.stop:
            if self.fighting() and self.sight().kind in (by_touch.COMMANDS, by_touch.NOTHING):
                raise by_touch.Closed  # the press came while the window changed, or a limit break closed them all
            raise

    def tap(self, x, y, vblanks=4):
        self.button(TRIANGLE if (x, y) == by_touch.BACK else CROSS)

    def step(self):
        self.unseen = self.unseen + 1 if self.sight().kind < 0 else 0
        if self.unseen >= 120:  # without the battle's windows: what Scan shows stays until then
            self.game.hold(TRIANGLE, 20)
            self.unseen = 0
        self.game.hold(0, 1)

    def target(self, member=None):
        """Take the target the hand starts on, or that member of the party."""
        self.await_(by_touch.TARGETS)
        if member is None and self.giving == "attack" and self.first is not None and self.enemies()[self.first] > 0:
            member = 3 + self.first
        if member is not None:
            # Which way leads there depends on where everybody stands, and a fixed order can go round between two of them.
            ways = random.Random(member)
            for button in (ways.choice((DOWN, UP, LEFT, RIGHT)) for _ in range(40)):
                if self.game.read(CHOSEN, "H")[0] == 1 << member:
                    break
                self.button(button)
                self.game.hold(0, 6)
            else:
                self.tap(*by_touch.BACK)
                raise by_touch.Closed
        self.button(CROSS)
        return member

    def from_list(self, arguments, usable=lambda a: True):
        s = self.await_(by_touch.LIST)
        for _ in range(9):
            rows = [a for a in s.rows() if not arguments[a[1]][4] & UNUSABLE and usable(arguments[a[1]])]
            if rows:
                self.choose(s, rows[0][1])
                return arguments[rows[0][1]][0]
            self.button(RIGHT)
            s = self.await_(by_touch.LIST)
        self.tap(*by_touch.BACK)
        raise by_touch.Closed

    def item(self, s, who, row, _):
        self.choose(s, row)
        stock = self.game.read(by_touch.ITEM_LIST, "160B")
        item, member = self.wish
        self.from_list([stock[i:i + 5] for i in range(0, 160, 5)], lambda a: a[0] == item)
        return self.target(member), 4, item

    def magic(self, s, who, row, _):
        """The spell that the wish says, on whom it says."""
        self.choose(s, row)
        spell = self.from_list(self.arguments(who, 0x82, 32), lambda a: a[0] == self.wish[0])
        return self.target(self.wish[1]), 2, spell

    def gf(self, s, who, row, _):
        self.choose(s, row)
        gf = self.from_list(self.arguments(who, 0x122, 16), lambda a: a[0] != self.without)
        return self.target(), 3, gf

    def calls(self, who):
        return self.can(who, by_touch.GF) and any(a[0] and a[0] != self.without and not a[4] & UNUSABLE for a in self.arguments(who, 0x122, 16))

    def draw(self, s, who, row, _):
        self.choose(s, row)
        kinds = self.monsters()
        there = [i for i, left in enumerate(self.enemies()) if left > 0 and self.game.wanted and kinds[i] == self.game.wanted[0]]
        self.target(3 + there[0] if there else None)
        s = self.await_(by_touch.SPELLS, by_touch.NOTICE)
        if s.kind == by_touch.NOTICE:  # the enemy has nothing
            self.draws = 0
            self.button(CROSS)
            self.await_(by_touch.TARGETS)
            self.tap(*by_touch.BACK)
            return None
        # Each once, and then Aura, or the one that is best for HP and Str
        rows = [a[1] for a in s.rows()]
        self.row_drawn = min(rows, key=lambda r: ((who, r) in self.full, r in self.spells, -self.worth(self.spells.get(r, 0))))
        self.choose(s, self.row_drawn)
        s = self.await_(by_touch.STOCK)
        self.drawn += 1
        self.shares[who] += 1
        if self.game.read(by_touch.CHARS + who * by_touch.CHAR_SIZE, "8B")[3] & UNUSABLE:
            self.full.add((who, self.row_drawn))
            self.row_drawn = None
            return None
        self.choose(s, 0)
        return None, 6, None

    def limit(self, s, who):
        """The limit break shows in place of the first command while the d-pad is held to the right."""
        self.game.hold(RIGHT, 16)
        self.game.hold(RIGHT | CROSS, 4)
        self.game.hold(0, 4)
        s = self.await_(by_touch.TARGETS, by_touch.LIST, by_touch.SLOTS, by_touch.NOTHING)
        if s.kind == by_touch.LIST:
            if not s.rows():
                self.button(TRIANGLE)
                return None
            self.choose(s, s.rows()[0][1])
            s = self.await_(by_touch.TARGETS, by_touch.NOTHING)
        if s.kind == by_touch.SLOTS:  # the second row casts what came up
            self.button(DOWN)
            self.game.hold(0, 8)
            self.button(CROSS)
        if s.kind == by_touch.TARGETS:
            self.target()
        command = self.commands(who)[4]
        self.dueling |= command[0] == DUEL
        return None, command[0], None

    def worth(self, spell):
        hp, strength = self.game.read(JUNCTION + spell * 60, "2B")
        if spell in self.game.wanted[1:]:
            return 2000 - self.game.wanted.index(spell)
        return 1000 if spell == AURA else hp * 2 + strength

    def give(self, order):
        for tries in range(5):
            try:
                return super().give(order)
            except self.stop as e:  # now and then the game doesn't take one, as when somebody was knocked out in between
                if " gave " not in str(e) or tries == 4:
                    raise
                print("  %s" % e, flush=True)

    def try_to_give(self, order):
        self.row_drawn, who, self.giving = None, self.who(), order
        done = super().try_to_give(order)
        if done and self.row_drawn is not None and self.order(who)[1] == 6:
            self.spells[self.row_drawn] = self.order(who)[2]
            print("  spell %d" % self.spells[self.row_drawn])
        return done

    # The plan

    def can(self, who, command):
        return any(c[0] and not c[1] & by_touch.NO_SUB_MENU and c[1] & 0x1F == command and not c[3] & 2 for c in self.commands(who)[:4])

    def hp(self):
        """Of the members, now and at most, or None for a place that is empty."""
        got = [self.game.read(by_touch.CHARS + i * by_touch.CHAR_SIZE + 0x172, "2h") for i in range(3)]
        return [(now, most) if 0 < most < 10000 and now <= most else None for now, most in got]

    def enemies(self):
        got = [self.game.read(by_touch.ENTITIES + i * 0xD0 + 0x18, "2i") for i in range(3, 7)]
        return [now for now, most in got if most > 0]

    def monsters(self):
        """The numbers of their c0mNNN.dat."""
        return [self.game.read(by_touch.ENTITIES + i * 0xD0 + 0xBB, "B")[0] - 16 for i in range(3, 7)]

    def enemies_at_first(self):
        """The same, once the battle has begun."""
        try:
            self.await_(by_touch.COMMANDS, vblanks=3000)
        except (by_touch.Closed, self.stop):
            pass
        return self.enemies()

    def items(self):
        stock = self.game.read(by_touch.ITEM_LIST, "160B")
        return {stock[i] for i in range(0, 160, 5) if stock[i] and not stock[i + 4] & UNUSABLE}

    def casts(self, who, spell=CURAGA):
        return self.can(who, by_touch.MAGIC) and any(a[0] == spell and not a[4] & UNUSABLE for a in self.arguments(who, 0x82, 32))

    def cure(self, cures, hp):
        """The smallest that gives back most of what somebody lacks, or the best there is."""
        enough = [c for c in cures if c[1] >= (hp[1] - hp[0]) * 0.6] or cures[-1:]
        return enough[0][0]

    def plan(self, limit):
        hp, who = self.hp(), self.who()
        items = self.items() if self.can(who, by_touch.ITEM) else set()
        there = [i for i in range(3) if hp[i]]
        down = [i for i in there if hp[i][0] <= 0]
        # A Guardian Force hurts all enemies, and takes the blows for who calls it. So it comes first, but not for the last one standing.
        summons = self.calls(who) and (self.drawn >= self.draws or not self.can(who, by_touch.DRAW)) and self.spare is None
        if down and PHOENIX_DOWN in items and (len(down) > 1 or not summons or self.casts(who)):
            self.wish = PHOENIX_DOWN, down[0]
            return "item"
        alive = [left for left in self.enemies() if left > 0]
        drawing = self.drawn < self.draws
        if self.last and drawing:
            summons = self.calls(who) and len(alive) > 1 and min(alive) > THRIFTY
        keeps = self.last and drawing and len(alive) == 1  # nothing may kill it yet
        alone = len(there) - len(down) == 1 or self.spare is not None and hp[who] and hp[who][0] < ALONE / 2 * hp[who][1]
        if alone and hp[who] and 0 < hp[who][0] < ALONE * hp[who][1] and self.casts(who):  # nobody else will
            self.wish = CURAGA, who
            return "magic"
        if limit and (not summons or who in self.aura) and not keeps:
            self.rolls = 0
            return "limit"
        stone = [i for i in there if self.game.read(by_touch.ENTITIES + i * 0xD0 + 0x80, "H")[0] & STONE]
        softeners = [item for item in SOFTENERS if item in items]
        if stone and softeners:
            self.wish = softeners[0], stone[0]
            return "item"
        if self.spare is not None and self.casts(who) and 0 < self.enemies()[self.spare] < SPARE:
            self.wish = CURAGA, 3 + self.spare
            return "magic"
        if self.casts(who):
            # First whoever has Aura, and with it does most of the damage
            hit = sorted((hp[i][0] / hp[i][1] - (0.2 if i in self.aura else 0), i) for i in there
                         if hp[i][0] > 0 and i not in stone and self.game.vblank > self.healed[i] + 900)
            # Whoever has no Aura does more by healing than with an attack, where no Guardian Force may be called
            if hit and hit[0][0] < (CAST_EARLY if self.spare is not None and not self.casts(who, AURA) else CAST if self.spare is not None or not self.casts(who, AURA) else 0):
                self.wish = CURAGA, hit[0][1]
                self.healed[hit[0][1]] = self.game.vblank
                return "magic"
        # Whoever has Aura does most by using it, and leaves the shields to the others
        for spell, flag in SHIELDS if self.spare is not None or not self.casts(who, AURA) else ():
            bare = [i for i in there if hp[i][0] > 0 and i not in stone and self.game.vblank > self.shielded.get((spell, i), -9999) + 1500
                    and not self.game.read(by_touch.ENTITIES + i * 0xD0 + 8, "I")[0] & flag]
            if bare and self.drawn >= self.draws and max(self.enemies(), default=0) > HARD and self.casts(who, spell):
                self.wish = spell, bare[0]
                self.shielded[self.wish] = self.game.vblank
                return "magic"
        if (self.drawn >= self.draws or self.shares[who] * 3 >= self.draws) and (who in self.aura and self.rolls < 8 or self.casts(who, AURA)):
            if who in self.aura and self.rolls < 8:
                self.rolls += 1
                return "wait"
            self.rolls, self.wish = 0, (AURA, who)
            self.aura.add(who)
            return "magic"
        cures = [(item, much) for item, much in CURES if item in items]
        hurt = sorted((hp[i][0] / hp[i][1], i) for i in there if 0 < hp[i][0] < HURT * hp[i][1] and i not in stone)
        if summons and hurt and cures:
            self.wish = self.cure(cures, hp[hurt[0][1]]), hurt[0][1]
            return "item"
        if summons:
            return "gf"
        # Who is hurt this much can have a limit break, worth many attacks. Each time the turn goes round the game rolls for it again.
        if hp[who] and hp[who][0] < CRISIS * hp[who][1] and self.rolls < 12 and self.spare is None and not keeps:
            self.rolls += 1
            return "wait"
        self.rolls = 0
        weak = sorted((hp[i][0] / hp[i][1], i) for i in there if hp[i][0] >= CRISIS * hp[i][1] and i not in stone)
        if weak and weak[0][0] < WEAK and cures:
            self.wish = self.cure(cures, hp[weak[0][1]]), weak[0][1]
            return "item"
        if drawing and (len(alive) == 1 or not self.last) and any(self.can(i, by_touch.DRAW) for i in there if i not in down + stone):
            if self.can(who, by_touch.DRAW):
                return "draw"
            if len(alive) == 1:
                return "wait"  # or there would be nobody left to draw from
        if self.calls(who) and self.spare is None and not (self.last and drawing):
            return "gf"
        spell = next((spell for spell in self.game.spells if self.casts(who, spell)), None)
        if spell is not None:
            self.wish = spell, None
            return "magic"
        return "attack"

    def fight(self):
        """Until the results. Whether the party has won."""
        self.flee, seen = False, None
        self.enemies_at_first()
        if self.game.wanted and self.game.wanted[0] not in self.monsters():
            self.draws = 0
        print("  monsters %s" % " ".join(str(kind) for kind in self.monsters() if kind < 200), flush=True)
        while self.game.mode() == by_touch.BATTLE:
            try:
                s = self.await_(by_touch.COMMANDS, vblanks=12000)
            except by_touch.Closed:
                continue
            if self.hp() != seen:
                seen = self.hp()
                print("  HP %s against %s at vblank %d" % (" ".join("%d/%d" % h if h else "-" for h in seen), self.enemies(),
                                                          self.game.vblank), flush=True)
            order = self.plan(s.rows(by_touch.LIMIT))
            if order == "wait":
                self.button(CIRCLE)
                self.game.hold(0, 16)
            else:
                self.give(order)
        return self.game.read(self.game.at["g_battleConfig"] + 7, "B")[0] != by_touch.GAME_OVER
