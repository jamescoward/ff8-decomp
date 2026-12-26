#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Triple Triad for play.py's "cards" line: plays a game by touch, by dragging or with the buttons.

It reads what the game waits for from its memory, and checks that each touch did what it was for. While the game
waits for nothing, it taps the picture, which must do nothing.
"""
import random

ACTIVE, CONFIRM = 1, 2  # g_substatePhase (include/tripletriad/be_object2.h)
HAND, BOARD, PRIZE = 2, 3, 4  # g_activeSubstate
INPUT_DISABLED, HAND_BUILD = 4, 8  # g_tripleTriadInputFlags
CARD_GAME = 8  # g_gameMode
RESULTS = ["won", "lost", "drawn", "left"]  # D_80082C9C
LINES = 11  # of the list of cards
AHEAD = 8  # the first lines of the picture aren't on the lower screen
DIALOG, FOCUSED = 60, 480 + 12  # g_dialogs (include/ui/dialog.h)


def touch_at_random(game, times, seed):
    """Taps, quick double taps, strokes and the buttons below. The end of the game ends it too."""
    pick = random.Random(seed)
    place = lambda: (pick.randrange(384), pick.randrange(216))
    for i in range(times):
        if game.mode() != CARD_GAME:
            break
        what = pick.random()
        if what < 0.45:
            game.touch(place())
        elif what < 0.6:
            where = place()
            for _ in range(2):
                game.order("touch %d %d" % (where[0] * 5 // 6, where[1]))
                game.hold(0, 1)
                game.order("touch -1 -1")
                game.hold(0, 1)
        elif what < 0.85:
            game.touch(*[place() for _ in range(pick.randrange(2, 5))])
        elif what < 0.97:
            game.touch(pick.choice([(50, 228), (187, 228)]))
        else:
            game.hold(pick.choice([0x40, 0x10, 0x20, 0x1000, 0x4000, 0x8000, 0x2000]), 3)
        game.hold(0, pick.choice([0, 1, 5, 20, 40]) + 1)
    print("  %d touches, and the mode is %d" % (i + 1, game.mode()), flush=True)


class Cards:
    def __init__(self, game, how, aim, stop):
        self.game, self.how, self.aim, self.stop = game, how, aim, stop
        self.pick = random.Random(game.vblank)
        self.turns = 0

    def at(self, name):
        return self.game.at[name] if name in self.game.at else int(name[2:], 16)

    def get(self, name, fmt, offset=0):
        got = self.game.read(self.at(name) + offset, fmt)
        return got[0] if len(got) == 1 else got

    # How it plays

    def by(self):
        """How to do the next thing: touch, drag or buttons."""
        return self.pick.choice(["touch", "drag", "buttons"]) if self.how == "mixed" else self.how

    def tap(self, x, y):
        self.game.touch((x, y - AHEAD))

    def press(self, button, times=1):
        for _ in range(times):
            self.game.hold(button, 2)
            self.game.hold(0, 2)

    # What the game waits for

    def question(self):
        """The first answer's place, the number of answers and the line the hand is on, when there is a question."""
        focused = self.get("g_dialogs", "b", FOCUSED)
        if focused < 0:
            return None
        x, y = self.game.read(self.at("g_dialogs") + focused * DIALOG, "2h")
        base = self.at("g_dialogs") + focused * DIALOG
        state, made = self.game.read(base + 22, "B")[0], self.game.read(base + 25, "b")[0]
        done, first, last, cursor = self.game.read(base + 40, "4B")
        scale = self.game.read(base + 28, "h")[0]
        text = self.game.read(base + 50, "B")[0]
        if not state or made or not done or first == 0xFF or scale < 0x1000:
            return None
        return x + 60, y + 16 + text + first * 16, last - first + 1, cursor - first

    def cursor(self):
        if self.get("g_substatePhase", "B") != ACTIVE or self.get("g_tripleTriadInputFlags", "i") & INPUT_DISABLED:
            return 0
        return self.get("g_activeSubstate", "B")

    def hands(self):
        """For each card: id, whose it is now, where it is, and its column and row there."""
        out = []
        for i in range(10):
            card, _, _, _, _, flags, group, column, row = self.game.read(self.at("g_tripleTriadCardHands") + i * 36, "BBhHhi3B")
            out.append((card, flags & 1, group, column, row))
        return out

    # What it does

    def answer(self, which):
        x, y, count, at = self.question()
        self.game.hold(0, 6)
        if self.by() == "buttons":
            self.press(0x4000, (which - at) % count)
            self.press(0x40)
        else:
            self.tap(x, y + which * 16)
        self.game.hold(0, 10)
        if self.question():
            raise self.stop("the question wasn't answered")

    def build(self):
        """Take a card from the list: a strong one to win, and a weak one to lose."""
        built, count = self.get("g_handBuildCount", "i"), self.get("D_801D4AF6", "B")
        view, page = self.game.read(self.at("D_801D49C8"), "4h"), self.get("D_801D49C8", "B", 0x16)
        pages = (count + LINES - 1) // LINES
        want = {"lost": 0, "drawn": pages // 2}.get(self.aim, pages - 1)
        by = self.by()
        if page != want:
            back = page > want if abs(page - want) * 2 <= pages else page < want
            if by == "buttons":
                self.press(0x8000 if back else 0x2000)
            elif self.pick.random() < 0.5:
                x = view[0] + 80
                self.game.touch(*[(x + (dx if back else -dx), 80) for dx in (0, 30, 70)])
            else:
                self.tap(view[0] + 10 if back else view[0] + view[2] - 8, view[1] + view[3] - 4)
            self.game.hold(0, 16)
            now = self.get("D_801D49C8", "B", 0x16)
            if now == page:
                raise self.stop("the list's page didn't turn")
            return
        rows = min(LINES, count - page * LINES)
        row = self.pick.randrange(rows)
        card = self.game.read(self.at("D_801D4A88") + page * LINES + row, "B")[0]
        if by == "buttons":
            self.press(0x4000, (row - self.get("D_801D49C8", "h", 0x1E)) % LINES)
            self.press(0x40)
        else:
            self.tap(view[0] + self.pick.randrange(20, 140), view[1] + 14 + row * 13)
        self.game.hold(0, 24)
        hand = self.game.read(self.at("D_801A2C48") + 5, "5B")
        if self.get("g_handBuildCount", "i") != built + 1 and self.get("g_handBuildCount", "i") != built:
            raise self.stop("the list did something else")
        if self.get("g_handBuildCount", "i") == built + 1 and hand[built] != card:
            raise self.stop("card %d was taken, not %d" % (hand[built], card))
        if built == 2 and not getattr(self, "undone", False):  # once, the last one goes back
            self.undone = True
            now = self.get("g_handBuildCount", "i")
            if by == "buttons":
                self.press(0x10)
            else:
                self.tap(330, 60 + 32 * (now - 1))
            self.game.hold(0, 24)
            if self.get("g_handBuildCount", "i") != now - 1:
                raise self.stop("the last card didn't go back")

    def sides(self, card):
        return self.game.read(self.at("g_tripleTriadCardStats") + card * 8, "4B")

    def choose(self):
        """A card's row in the hand and a square, by what they capture and what they leave open."""
        cards = self.hands()
        board = {(c, r): (self.sides(card), owner) for card, owner, group, c, r in cards if group == 2}
        hand = [(r, self.sides(card)) for card, _, group, _, r in cards if group == 1]
        mine = sum(owner for _, owner, _, _, _ in cards)
        best = []
        for row, sides in hand:
            for square in range(9):
                place = square % 3, square // 3
                if place in board:
                    continue
                got, open_ = 0, 0
                for side, (dx, dy) in enumerate(((0, -1), (0, 1), (-1, 0), (1, 0))):
                    near = place[0] + dx, place[1] + dy
                    if near in board:
                        got += board[near][1] == 0 and sides[side] > board[near][0][side ^ 1]
                    elif 0 <= near[0] < 3 and 0 <= near[1] < 3:
                        open_ += 10 - sides[side]
                if self.aim == "lost":
                    score = -got * 40 + open_
                elif self.aim == "drawn":
                    score = -abs(mine + got - 5) * 40 - open_
                else:
                    score = got * 40 - open_
                best.append((score, row, square))
        return max(best)[1:]

    def on_board(self, card):
        return any(c == card and group == 2 for c, _, group, _, _ in self.hands())

    def turn_in_two_steps(self):
        """With card_confirm=1: move the card about, swap it, take it back, and place it by a tap, Place or A."""
        row, square = self.choose()
        self.turns += 1
        card = [c for c in self.hands() if c[2] == 1 and c[4] == row][0][0]
        taken = [c[3] + 3 * c[4] for c in self.hands() if c[2] == 2]
        free = [s for s in range(9) if s not in taken]
        middle = lambda s: (128 + s % 3 * 64, 48 + s // 3 * 64)
        count = len(taken)

        def still():
            if self.cursor() != BOARD or len([c for c in self.hands() if c[2] == 2]) != count:
                raise self.stop("a card was placed without a confirm")

        others = [c[4] for c in self.hands() if c[2] == 1 and c[4] != row]
        if others:  # another card first, on a few squares, and swapped for the right one
            self.tap(332, 26 + 32 * others[0])
            for s in free[:3]:
                self.tap(*middle(s))
                self.tap(*middle(s))  # a quick second tap is no confirm
                still()
        x, y = 332, 26 + 32 * row
        self.tap(x, y)
        self.game.hold(0, 12)
        if self.turns % 2:
            self.tap(*middle(free[0]))
            self.game.touch((128, 224 + 8))
            still()
        else:
            to = middle(free[0])
            self.game.touch((x, y - AHEAD), (290, y - AHEAD), (to[0], to[1] - AHEAD))
            still()
            self.game.touch((to[0], to[1] - AHEAD), (to[0] + 20, to[1] - AHEAD), (30, 100))  # off the board, back to the hand
            self.game.hold(0, 12)
            if self.cursor() != HAND:
                raise self.stop("the card isn't back in the hand")
            self.tap(x, y)
        if self.turns == 1:
            self.game.frame("cards-lying")
            self.game.touch((50, 228))  # Back
            self.game.hold(0, 12)
            if self.cursor() != HAND:
                raise self.stop("Back didn't take the card back")
            self.tap(x, y)
        self.tap(*middle(square))
        still()
        how = self.turns % 3
        if how == 0:
            self.press(0x40)
        elif how == 1:
            self.game.touch((281, 228))  # Place
        else:
            self.game.hold(0, 40)
            self.tap(*middle(square))
        self.game.hold(0, 12)
        if not any(c == card and group == 2 and column + 3 * r == square for c, _, group, column, r in self.hands()):
            raise self.stop("card %d isn't at square %d" % (card, square))

    def early(self):
        """A touch that begins before the turn and ends in it does nothing. It is on a card that the hand isn't at."""
        pointed = lambda: self.game.read(self.at("D_801D3340") + 2 * 4 + 2, "h")[0]
        row = 3 if pointed() == 4 else 4
        for _ in range(200):
            if self.cursor() == HAND or self.question() or self.game.mode() != CARD_GAME:
                break
            self.game.order("touch %d %d" % (332 * 5 // 6, 26 + 32 * row - AHEAD))
            self.game.hold(0, 4)
        self.game.hold(0, 10)
        moved = pointed() == row
        self.game.order("touch -1 -1")
        self.game.hold(0, 6)
        if self.cursor() == BOARD or moved or pointed() == row:
            raise self.stop("a touch from before the turn counted")

    def turn(self):
        if self.how == "confirm":
            self.turn_in_two_steps()
            return
        row, square = self.choose()
        by = self.by()
        self.turns += 1
        card = [c for c in self.hands() if c[2] == 1 and c[4] == row][0][0]
        x, y = 332, 26 + 32 * row
        to = 128 + square % 3 * 64, 48 + square // 3 * 64
        if by == "buttons":
            for _ in range(5):
                now = self.game.read(self.at("D_801D3340") + 2 * 4 + 2, "h")[0]
                if now == row:
                    break
                self.press(0x1000 if now > row else 0x4000)
            self.press(0x40)
            self.game.hold(0, 2)
            self.press(0x8000 if square % 3 == 0 else 0x2000, square % 3 != 1)
            self.press(0x1000 if square // 3 == 0 else 0x4000, square // 3 != 1)
            self.press(0x40)
        elif by == "drag":
            if self.turns == 1:  # dropped outside the board, the card goes back
                self.game.touch((x, y - AHEAD), (240, y - AHEAD), (30, 100))
                self.game.hold(0, 10)
                if self.cursor() != HAND:
                    raise self.stop("the dropped card isn't back in the hand")
            self.game.touch((x, y - AHEAD), (290, y - AHEAD), ((290 + to[0]) // 2, (y + to[1]) // 2 - AHEAD), (to[0], to[1] - AHEAD))
        else:
            if self.turns == 1:  # another card first, a square that is taken or nothing, and then this one
                self.tap(332, 26 + 32 * ((row + 1) % 5))
                self.tap(20, 210)
            self.tap(x, y)
            if self.cursor() != BOARD:
                raise self.stop("no square is asked for")
            self.tap(*to)
        self.game.hold(0, 6)
        for c, _, group, column, r in self.hands():
            if c == card and (group == 2 or self.cursor() == 0):
                break
        else:
            raise self.stop("the card wasn't played")
        for _ in range(20):
            if any(c == card and group == 2 and (column, r) == (square % 3, square // 3) for c, _, group, column, r in self.hands()):
                return
            self.game.hold(0, 6)
        raise self.stop("card %d isn't at square %d" % (card, square))

    def prize(self):
        before = self.get("g_capturedCount", "i")
        at = self.pick.randrange(5)
        if self.by() == "buttons":
            self.press(0x2000, at)
            self.press(0x40)
        else:
            self.tap(96 + at * 64, 72)
        self.game.hold(0, 40)
        if self.get("g_capturedCount", "i") == before:
            raise self.stop("no card was picked")

    def idle(self):
        """The game waits for any button, or for nothing: then a touch must do nothing."""
        if self.how == "buttons":
            self.press(0x40)
        else:
            self.tap(self.pick.randrange(384), self.pick.randrange(AHEAD, 224))
        self.game.hold(0, 12)

    def play(self):
        """The whole game, until the mode changes. Returns how it ended."""
        seen = set()

        def picture(name):
            if name not in seen:
                self.game.frame("cards-" + name)
            seen.add(name)

        for _ in range(3000):
            if self.game.mode() != CARD_GAME:
                return RESULTS[self.get("D_80082C9C", "B")]
            cursor = self.cursor()
            if self.question():
                picture("question%d" % len([s for s in seen if s.startswith("question")]))
                self.answer(1 if self.aim == "left" else 0)
            elif self.get("g_tripleTriadInputFlags", "i") & HAND_BUILD:
                if self.get("D_801D49C8", "h", 0x18) == 0x1000 and self.get("D_801D49C8", "h", 0x14) == 0:
                    picture("list")
                    self.build()
                else:
                    self.game.hold(0, 4)
            elif cursor == HAND:
                picture("turn")
                self.turn()
            elif cursor == PRIZE:
                picture("prize")
                self.prize()
            elif self.how == "touch" and 1 <= self.turns < 3 and self.get("g_cardFlipPhase", "i") == 0:
                self.early()
            else:
                self.idle()
        raise self.stop("the game of cards isn't over")
