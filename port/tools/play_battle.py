#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Battles by touch, for play.py's "battle" line: gives the party's orders with the stylus, and checks each.

It asks the port what can be touched (port/runtime/remote.c), and the game's memory what came of it: whose turn it is,
the queue of orders, HP and stocks.
"""
import random

NOTHING, COMMANDS, CASTS, LIST, SPELLS, STOCK, SLOTS, TARGETS, NOTICE = range(9)  # port/include/port_touch_battle.h
ROW, LIMIT, PAGE_LEFT, PAGE_RIGHT, MEMBER = range(5)
KINDS = ["nothing", "commands", "casts", "list", "spells", "stock", "slots", "targets", "notice"]
STEADY = 12
BACK, NEXT, LEFT, RIGHT, ESCAPE = (50, 228), (180, 228), (130, 228), (182, 228), (234, 228)
LIST_PAGES = 0x801032C1  # how many pages of four a list has, in D_801032A0
CHARS, CHAR_SIZE = 0x80078720, 464  # g_battleChars, one member of the party
STOCK_COMMAND = 10
MENU = 0x80103308  # D_80103308, the commands' window
# Where the hand is, for each kind of window: D_80103308, and D_801032A0 as a list's and as Draw's
CURSORS = {COMMANDS: MENU + 0x13, LIST: 0x801032BC, SPELLS: 0x801032A8, STOCK: 0x801032A9}
BERSERK, CONFUSED = 0x20, 0x4000  # in a member's persistentStatus and battleStatus: then the game gives the orders
GAME_OVER, ESCAPED = 1, 2  # g_battleConfig.result
GF_ARRIVES = 254  # what the game itself orders when a Guardian Force's countdown is over
BATTLE, RESULTS, RENDER_RESULTS = 3, 5, 4  # g_gameMode and g_renderMode
ENTITIES = 0x800ED158  # D_800ED148.entities
ORDERS = 0x800EE38C  # D_800ED148.unk1244, three of 8 bytes for each member
ITEM_LIST = 0x800EE9E8  # D_800EE9E8, the items as arguments of a command
MAGIC, GF, ITEM, DRAW, NO_SUB_MENU = 0, 1, 2, 3, 0x20  # enum SubMenu and SUB_MENU_NONE (include/kernel.h)


class Sight:
    def __init__(self, words):
        self.kind, self.steady = words[0], words[1]
        self.areas = [tuple(words[i:i + 6]) for i in range(2, len(words), 6)]

    def rows(self, what=ROW):
        return [a for a in self.areas if a[0] == what]


class Closed(Exception):
    """The game has closed the window, as when nobody can be a target just then, or the battle is over."""


class Battle:
    def __init__(self, game, stop, photos=True):
        self.game, self.stop = game, stop
        self.pick = random.Random(game.vblank)
        self.taps = 0
        self.given, self.pictures, self.photos = {}, set(), photos
        self.mixed, self.pressed, self.ignored = False, 0, 0
        self.flee = False

    # What there is

    def sight(self):
        self.game.order("sight")
        return Sight(list(map(int, self.game.answer().split()[1:])))

    def fighting(self):
        return self.game.mode() == BATTLE

    def who(self):
        """The member whose commands show, or -1, and which command the hand is at."""
        return self.game.read(MENU + 0x14, "b")[0]

    def wide(self):
        """Whether the windows fill the lower screen, as battle_layout=0 turns off."""
        return self.game.layout != 0

    # The stylus, in the lower screen's own pixels

    def put(self, x, y):
        self.game.order("touch %d %d" % (x, y))

    def lift(self):
        self.game.order("touch -1 -1")

    def tap(self, x, y, vblanks=4):
        self.put(x, y)
        self.game.hold(0, vblanks)
        self.lift()
        self.game.hold(0, 2)
        self.taps += 1

    def step(self):
        self.game.hold(0, 1)

    def middle(self, area):
        _, _, x, y, w, h = area
        return x + min(w // 2, 30), y + h // 2

    def await_(self, *kinds, vblanks=600):
        """Wait for one of these windows, and until a touch on it counts."""
        empty = 0
        for _ in range(vblanks):
            s = self.sight()
            empty = empty + 1 if s.kind == NOTHING else 0
            if s.kind in kinds and (s.steady >= STEADY or empty > 30):
                return s
            if not self.fighting() or s.kind == COMMANDS and s.steady > 40:
                raise Closed
            if self.flee and self.game.can_flee():
                raise Closed
            if kinds == (COMMANDS,) and s.kind != NOTHING and s.steady > 40:
                self.tap(*BACK)  # an order that was given up has left a list open
            self.step()
        raise self.stop("no %s, but %s" % (" or ".join(KINDS[k] for k in kinds), KINDS[s.kind]))

    def row(self, sight, which=None, what=ROW):
        rows = [a for a in sight.rows(what) if which is None or a[1] == which]
        if not rows:
            raise self.stop("no row %s in %s: %s" % (which, KINDS[sight.kind], sight.areas))
        return rows[0]

    def choose(self, sight, which=None, what=ROW):
        area = self.row(sight, which, what)
        if self.mixed and what == ROW and sight.kind in CURSORS and self.pick.random() < 0.5:
            self.press(area[1], CURSORS[sight.kind])
        else:
            self.tap(*self.middle(area))

    def press(self, which, cursor):
        """The same with the d-pad and Cross."""
        for _ in range(8):
            if self.game.read(cursor, "B")[0] == which:
                break
            self.button(0x4000)
        else:
            raise self.stop("the d-pad doesn't get to row %d" % which)
        self.button(0x40)

    def button(self, button):
        self.game.hold(button, 2)
        self.game.hold(0, 2)
        self.pressed += 1

    # What the game's memory says

    def commands(self, who):
        """The member's commands as they show: id, sub-menu's flags, target and flags of each."""
        got = self.game.read(CHARS + who * CHAR_SIZE + 0x1E, "20B")
        return [got[i:i + 4] for i in range(0, 20, 4)]  # the last is the limit break

    def arguments(self, who, offset, count):
        got = self.game.read(CHARS + who * CHAR_SIZE + offset, "%dB" % (count * 5))
        return [got[i:i + 5] for i in range(0, count * 5, 5)]

    def order(self, who):
        """The last order that a member was given: targets, command and argument."""
        targets, _, command, argument = self.game.read(ORDERS + who * 24, "H3B")
        return targets & 0x7F, command, argument

    # The orders

    def give(self, order):
        """Give the member whose turn it is that order, or an attack if they can't."""
        for order in (order, "attack"):
            try:
                if self.try_to_give(order):
                    return
            except Closed:
                pass
            if not self.fighting():
                return

    def try_to_give(self, order):
        s = self.await_(COMMANDS, vblanks=12000)
        who = self.who()
        commands = self.commands(who)
        rows = {a[1] for a in s.rows()}
        subs = {commands[i][1] & 0x1F: i for i in rows if not commands[i][1] & NO_SUB_MENU and not commands[i][3] & 2}
        wanted = {"magic": MAGIC, "gf": GF, "item": ITEM, "draw": DRAW, "cast": DRAW}.get(order)
        if order == "limit" and s.rows(LIMIT):
            what = self.limit(s, who)
        elif wanted in subs:
            what = getattr(self, {"cast": "draw"}.get(order, order))(s, who, subs[wanted], order == "cast")
        else:
            order = "attack"
            self.choose(s, 0)
            what = self.target(), commands[0][0], None
        if what is None:
            return True
        targets, command, argument = what
        for _ in range(60):
            given = self.order(who)
            if given[1] == command and argument in (None, given[2]) and (targets is None or given[0] >> targets & 1):
                break
            self.game.hold(0, 1)
        else:
            if self.game.read(ENTITIES + who * 0xD0 + 0x80, "H")[0] & 1:
                return False  # knocked out in that moment
            if self.sight().kind == TARGETS and self.ignored <= sum(self.given.values()) // 10:
                self.ignored += 1  # who can be a target had just changed, and then a touch does nothing
                self.tap(*BACK)
                return False
            for _ in range(120):  # the last enemy may have fallen just before
                if not self.fighting():
                    return False
                self.step()
            raise self.stop("%s for member %d gave %s, not %s" % (order, who, given, what))
        print("  %s of member %d: %s" % (order, who, given), flush=True)
        self.given[order] = self.given.get(order, 0) + 1
        return True

    def target(self, party=None):
        """Tap a name: one of the enemies', or with party that member's. Returns the target's number."""
        s = self.await_(TARGETS)
        rows = [a for a in s.rows() if (a[1] < 3 if party is not None else a[1] >= 3)]
        if not rows:  # the last enemy has just been beaten
            self.tap(*BACK)
            raise Closed
        if party is not None:
            rows = [a for a in rows if a[1] == party] or rows
        area = self.pick.choice(rows)
        self.picture("targets")
        self.tap(*self.middle(area))
        return area[1]

    def page(self, s):
        """Turn a list's page, by an arrow or a swipe, there or back. The arrows are the window's, or below it when it has
        two of the game's pages side by side."""
        arrows = [self.middle(a) for a in s.rows(PAGE_LEFT) + s.rows(PAGE_RIGHT)]
        if not arrows and self.wide() and self.game.read(LIST_PAGES, "B")[0] > 2:
            arrows = [LEFT, RIGHT]
        if not arrows:
            return s
        if self.pick.random() < 0.5:
            self.tap(*self.pick.choice(arrows))
        else:
            x = self.pick.choice([40, 140])
            self.drag((x, 175), (90, 178), (180 - x, 180))
        now = self.await_(LIST)
        if {a[1] for a in now.rows()} == {a[1] for a in s.rows()}:
            raise self.stop("the page didn't turn")
        return now

    def drag(self, *places):
        for x, y in places:
            self.put(x, y)
            self.game.hold(0, 2)
        self.lift()
        self.game.hold(0, 2)

    def from_list(self, arguments, usable=lambda a: True):
        """Tap one of a list's rows that can be used. Returns its argument's id."""
        s = self.await_(LIST)
        self.picture("list")
        for _ in range(self.pick.randrange(3)):
            s = self.page(s)
        for _ in range(9):
            rows = [a for a in s.rows() if not arguments[a[1]][4] & 2 and usable(arguments[a[1]])]
            if rows:
                area = self.pick.choice(rows)
                self.choose(s, area[1])
                return arguments[area[1]][0]
            s = self.page(s)
        self.tap(*BACK)  # as with a Guardian Force that is knocked out
        raise Closed

    def magic(self, s, who, row, _):
        self.choose(s, row)
        spell = self.from_list(self.arguments(who, 0x82, 32))
        return self.target(), 2, spell

    def item(self, s, who, row, _):
        self.choose(s, row)
        stock = self.game.read(ITEM_LIST, "160B")
        item = self.from_list([stock[i:i + 5] for i in range(0, 160, 5)])
        return self.target(who), 4, item

    def gf(self, s, who, row, _):
        self.choose(s, row)
        gf = self.from_list(self.arguments(who, 0x122, 16))
        return self.target(), 3, gf

    def draw(self, s, who, row, cast):
        self.choose(s, row)
        target = self.target()
        s = self.await_(SPELLS, NOTICE)
        if s.kind == NOTICE:  # the enemy has nothing
            self.tap(160, 100)
            self.await_(TARGETS)
            self.tap(*BACK)
            return None
        self.picture("spells")
        self.choose(s, self.pick.choice(s.rows())[1])
        s = self.await_(STOCK)
        self.picture("stock")
        what = self.game.read(CHARS + who * CHAR_SIZE, "8B")
        rows = [a[1] for a in s.rows() if not what[a[1] * 4 + 3] & 2]
        self.choose(s, rows[-1 if cast else 0])
        if what[rows[-1 if cast else 0] * 4] != STOCK_COMMAND:
            target = self.target()
        return target, 6, None  # both are Draw by then

    def limit(self, s, who):
        """Push the limit break into the window, and choose it there."""
        arrow = s.rows(LIMIT)[0]
        self.tap(*self.middle(arrow))
        s = self.await_(COMMANDS)
        self.picture("limit")
        self.choose(s, arrow[1])
        s = self.await_(TARGETS, LIST, SLOTS, NOTHING)
        if s.kind == LIST:
            self.picture("limits")
            if not s.rows():  # Shot without ammunition
                self.tap(*BACK)
                return None
            self.choose(s, self.pick.choice(s.rows())[1])
            s = self.await_(TARGETS, NOTHING)
        if s.kind == SLOTS:
            self.picture("slots")
            for _ in range(self.pick.randrange(3)):
                self.choose(s, 0)
                s = self.await_(SLOTS)
            self.choose(s, 1)
        target = self.target() if s.kind == TARGETS else None
        return None, self.commands(who)[4][0], None

    def picture(self, name):
        if name not in self.pictures and self.photos:
            self.pictures.add(name)
            self.game.lower("battle-" + name)

    def fight(self, orders, flee=False):
        """Give these orders in turn until the battle and its results are over, or escape when the battle lets the party.
        Returns the battle's result."""
        i, self.flee, result = 0, flee, 0
        while self.fighting():
            if flee and self.game.can_flee():
                if self.sight().kind != -1:
                    self.put(*ESCAPE)
                self.game.hold(0, 20)
                self.lift()
            else:
                self.give(orders[i % len(orders)])
                i += 1
            result = self.game.read(self.game.at["g_battleConfig"] + 7, "B")[0]
            if result == GAME_OVER and self.game.mode() not in (BATTLE, RESULTS):
                return result
        if result == ESCAPED and self.game.mode() not in (BATTLE, RESULTS):
            self.done()  # at once, since whoever is behind the party doesn't wait
            return result
        self.results()
        return self.game.read(self.game.at["g_battleConfig"] + 7, "B")[0]

    def done(self):
        print("  %d taps, %d of them for nothing, and %d buttons: %s" % (self.taps, self.ignored, self.pressed, self.given),
              flush=True)

    def results(self):
        for _ in range(600):
            if self.game.mode() not in (BATTLE, RESULTS) and self.game.value("g_renderMode", "H") != RENDER_RESULTS:
                self.done()
                return
            self.tap(160, 100)
            self.game.hold(0, 6)
        raise self.stop("the results aren't over")


class Watch(Battle):
    """Steps through a battle vblank by vblank, and fails on an order that no touch asked for: each must come right after
    the stylus was lifted from a row, with the same window of the same member there since STEADY vblanks before it came
    down."""
    def __init__(self, game, stop):
        super().__init__(game, stop, photos=False)
        self.seen, self.orders, self.down, self.lifted, self.buttons = [], self.pending(), None, None, 0
        self.pen, self.known, self.given = None, None, 0

    def pending(self):
        return [self.game.read(ORDERS + who * 24, "8B") for who in range(3)]

    def step(self, held=0):
        """One vblank."""
        s = self.sight()
        self.seen = self.seen[-400:] + [(s.kind, self.who(), tuple(s.areas))]
        self.known = self.pen or self.known  # where the port has seen the stylus
        self.game.hold(held, 1)
        if held:
            self.buttons = self.game.vblank
        if not self.fighting():
            return
        now = self.pending()
        for who in range(3):
            if now[who] != self.orders[who] and now[who][7] and now[who][3] != GF_ARRIVES:
                self.check(who, now[who])
        self.orders = now

    def check(self, who, order):
        self.given += 1
        battle, = self.game.read(CHARS + who * CHAR_SIZE + 0x188, "I")
        always, = self.game.read(CHARS + who * CHAR_SIZE + 0x1B2, "H")
        if self.game.vblank - self.buttons < 400 or always & BERSERK or battle & CONFUSED:
            return  # a button may have given it, or the game
        came, lifted, x, y = self.lifted or (0, -99, 0, 0)
        ago = self.game.vblank - lifted
        stood = self.seen[-(self.game.vblank - came + STEADY - 1):-ago or None]
        on = [a for a in stood[-1][2] if a[2] <= x < a[2] + a[4] and a[3] <= y < a[3] + a[5]] if stood else []
        if ago > 6 or len(set(stood)) != 1 or stood[0][1] != who or not on or on[0][0] != ROW:
            raise self.stop("an order nobody gave: member %d, %s, %d vblanks after a touch at %d,%d of %d vblanks on %s" % (
                who, order, ago, x, y, lifted - came, sorted(set((k, w) for k, w, _ in stood))))

    def touch(self, x, y):
        if self.pen is None:
            self.down = self.game.vblank
        self.pen = x, y
        self.put(x, y)

    def leave(self):
        if self.pen:
            self.lifted = (self.down, self.game.vblank) + self.known
            self.pen = None
            self.taps += 1
        self.lift()

    def tap(self, x, y, vblanks=4):
        self.touch(x, y)
        for _ in range(vblanks):
            self.step()
        self.leave()
        for _ in range(2):
            self.step()

    def at_random(self, times):
        """Taps and strokes, most of them where something is, short and long, and now and then a button."""
        pick = self.pick
        for _ in range(times):
            if not self.fighting():
                break
            s, what = self.sight(), pick.random()
            place = pick.randrange(320), pick.randrange(216)
            if s.areas and what < 0.8:
                a = pick.choice(s.areas)
                place = a[2] + pick.randrange(a[4]), a[3] + pick.randrange(a[5])
            elif what > 0.96:
                button = pick.choice([0x40, 0x10, 0x20, 0x1000, 0x4000, 0x8000, 0x2000])
                for _ in range(3):
                    self.step(button)
                continue
            elif what > 0.88:
                place = pick.choice([BACK, NEXT, LEFT, RIGHT])
            self.touch(*place)
            for _ in range(pick.choice([1, 2, 4, 4, 8, 20, 60])):
                self.step()
                if pick.random() < 0.05:
                    self.touch(min(319, max(0, place[0] + pick.randrange(-60, 60))), min(215, max(0, place[1] + pick.randrange(-30, 30))))
            self.leave()
            for _ in range(pick.choice([1, 2, 5, 12, 30, 30])):
                self.step()


class Late(Watch):
    """Touches meant for a window that is no longer there, or for another member's."""

    def ready(self):
        """Until two members can be given orders and the commands of one show."""
        for _ in range(3000):
            s = self.sight()
            if s.kind == COMMANDS and s.steady >= STEADY and s.rows(MEMBER):
                return s
            if s.kind not in (COMMANDS, NOTHING) and s.steady >= STEADY:
                self.tap(*BACK)
            self.step()
            if not self.fighting():
                return None
        raise self.stop("no two members were ready")

    def after(self, wait, held=2):
        """The window turns to the next member as the stylus comes down, wait vblanks later (or, below 0, before).
        Returns whether the tap has done something there."""
        s = self.ready()
        first, x, y = self.who(), *self.middle(self.row(s, 0))
        if wait < 0:
            self.touch(x, y)
            for _ in range(-wait):
                self.step()
        self.step(0x20)
        for _ in range(wait - 1):
            self.step()
        self.touch(x, y)
        for _ in range(held):
            self.step()
        self.leave()
        opened = False
        for _ in range(40):
            self.step()
            opened |= self.sight().kind == TARGETS
        if self.who() == first:
            raise self.stop("the window didn't turn")
        if opened:
            self.tap(*BACK)
            for _ in range(40):
                self.step()
        return opened

    def closing(self):
        """Give an attack, and go on tapping the same place where the list of targets was: only the first tap may do
        something, whoever's window comes next."""
        s = self.ready()
        if s is None:
            return
        try:
            self.choose(s, 0)
            s = self.await_(TARGETS)
        except Closed:
            return
        enemies = [a for a in s.rows() if a[1] >= 3]
        if not enemies:
            return
        given, (x, y) = self.given, self.middle(enemies[0])
        for i in range(12):
            self.touch(x, y)
            self.step()
            self.step()
            self.leave()
            for _ in range(2):
                self.step()
        for _ in range(20):
            self.step()
        if self.given - given > 1:
            raise self.stop("quick taps gave %d orders" % (self.given - given))

    def all(self):
        done = {wait: self.after(wait) for wait in (-20, -3, -1, 1, 4, 8, 12, 16, 20, 24, 28, 32, 40, 60)}
        print("  a tap N vblanks after the window has turned: %s" % ", ".join(
            "%d %s" % (w, "counts" if d else "does nothing") for w, d in done.items()), flush=True)
        if any(d for w, d in done.items() if w <= 16) or not done[60]:
            raise self.stop("a late tap counts too early, or never")
        for _ in range(4):
            self.closing()
        print("  %d orders in all" % self.given, flush=True)


def play(game, words, stop):
    """The line's words: orders, or random N [SEED], or late."""
    if words[0] == "late":
        return Late(game, stop).all()
    if words[0] == "random":
        watch = Watch(game, stop)
        watch.pick = random.Random(int(words[2]) if len(words) > 2 else 1)
        watch.at_random(int(words[1]))
        print("  %d touches and %d orders, and the mode is %d" % (watch.taps, watch.given, game.mode()), flush=True)
        if not watch.fighting():
            watch.results()
        return
    battle = Battle(game, stop)
    battle.mixed = "mixed" in words
    battle.fight([w for w in words if w not in ("flee", "mixed")] or ["attack"], "flee" in words)
