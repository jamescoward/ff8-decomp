#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Play the game on the host program from a route: a list of things to do, each a line.

    play.py --disc DISC [--out DIR] [--card DIR] [--scenario FILE] [--states FILE] [--real-time] [--program FILE]
            [--psxrel FILE] [--battles-by-touch] [--autosave] [--autosave-from FILE] ROUTE...
    play.py --disc DISC [--out DIR] [--card DIR] [--scenario FILE] --azahar ROUTE...
    play.py --disc DISC.cue [--out DIR] [--card DIR] [--states FILE] --emulator ROUTE...

A route that is "-" is read from standard input, and goes on after a line that fails. Movies and loading take
a few vblanks more or less in each run, so buttons at fixed vblanks soon miss. A route says what to do instead,
and this program reads where the game is from its memory (port/runtime/remote.c) and presses the buttons for it.
The lines:

    wait N              let N vblanks pass
    hold BUTTONS N      hold them for N vblanks: up down left right cross circle square triangle start select
                        l1 l2 r1 r2, several joined by +
    tap BUTTONS [N]     press and let go, N times
    touch X Y [X Y]     tap the menu on the lower screen there, in the game's own pixels, 384 by 216. With a second
                        place, the stylus goes there before it is lifted
    touch back|l|r|rules|menu|log
                        tap that button below it
    hand [X Y]          fail unless the menu's hand points there, as func_801F0954 is told. Alone, print the place
    talk N [FIELD|NAME] tap Cross up to N times, but stop when the field or the mode changes, or only once that
                        field or mode is there
    scene N             tap Cross up to N times, until the player can move, a battle starts, or the field or the
                        mode changes. It tries a step now and then to find out
    hear N              the same for a talk with somebody who would start it again: stop as soon as the game gives
                        the player control back. If the talk hasn't begun, turn each way and try again first
    cards HOW [AIM]     play Triple Triad to its end, from the field with an opponent beside the player, or from where a
                        game is: HOW is touch, drag, buttons or mixed, or confirm with card_confirm=1. With an AIM (won, lost, drawn or left), play for
                        that, and fail when it ends differently. Frames of its main moments go to DIR
    cards random N [SEED]
                        touch at random N times in games of cards, as somebody would who doesn't know them
    battle ORDER...     from the start of a battle, win it with the stylus alone, as its windows on the lower screen allow:
                        these orders in turn, whoever is ready, and an attack from who can't: attack, magic, gf, item,
                        draw (to stock), cast (a drawn spell), limit. Fails when the game was given anything else. Its
                        windows go to DIR
    battle mixed ORDER...
                        the same with the d-pad and Cross for about half of it
    battle flee         escape by touch
    battle late         touch windows a little after they have closed or turned to another member, which must do nothing
    battle random N [SEED]
                        touch at random N times, and fail on an order that no touch was for
    choose ROW N        pick that row of a menu in the talk, counted from 0, and go through talk before and after it:
                        ROW times Down and then Cross, N times over, or until the field or the mode changes
    digits VARIABLE     answer three questions for a number's digits, the ones first, with a byte variable of the
                        field's script
    lock N GUARD GUARD  on the president's train, open a lock with N codes, and climb up when one of those two actors
                        is about to come by
    walk X Y            walk there, the way the field's walkmesh allows, and win the battles on the way
    to ACTOR            walk up to that actor of the field and tap Cross
    exit FIELD          walk out through the exit to that field, and win the battles on the way
    cross LINE          walk over that trigger line of the field's script, and win the battles on the way
    go X Y [N]          on the world map, walk there, for up to N vblanks (default 20000), and win the battles on the
                        way
    drive X Y [N]       the same in a car
    roam N              on the world map, walk about for up to N vblanks, until a battle starts
    wander N SEED       play at random for N vblanks: walk about, talk, open the menu, challenge to cards, fight
    fight N [BUTTON]    in a battle, tap Cross up to N times, until it is over and its result screens too. With a
                        button, tap that before every third Cross: "down" picks a character's second command
    flee N [BUTTON]     the same, but escape whenever the battle allows it
    battles BUTTON [flee]
                        from here on, win the battles met on the way with that button, as fight does, or escape
    heal                use G-Returners, Phoenix Downs and Potions from the menu until the GFs are awake and the
                        party's HP is full, or none is left
    saved               the game has just been saved: when the party loses a battle after this line, load that save
                        and go on from here, up to 5 times
    field ID [N]        wait up to N vblanks (default 600) for that field, and fail without it
    mode NAME [N]       the same for the game's mode: field, world, battle, results, menu, script-menu
    party ID...         fail unless these characters, by number, are the battle party
    extras WHICH        from here on, have the port add this to the game: original, enhanced, or some of the switches in
                        port/runtime/extras.c, such as map,exits. A route starts with original, as the PS1 is
    where               print the field, the player's place, the exits and lines, and the actors
    lower NAME          write the room's map on the 3DS's lower screen to DIR/NAME.lower.ppm, 8 vblanks later. With
                        --azahar the same as frame
    frame NAME          write the frame shown to DIR/NAME.ppm, and with --azahar both screens to DIR/NAME.window.png

The program's log goes to DIR/log, and its memory cards are DIR/bu00 and DIR/bu10. --card copies DIR's saves
into the first card before the start. Everything in --out comes from the game: keep it in build/. The game runs
as fast as it can without --real-time. --azahar plays the 3DS program instead, in the emulator
(port/tools/azahar.py): there everything is in DIR/user, and DIR/game.log is the program's log at the end.
--emulator plays the PS1 game itself, in PCSX-Redux (bash tools/emu/setup.sh), to see whether the port does the
same. Its memory card is DIR/card.mcd, with --card's saves on it, and its saves are in DIR/bu00 at the end.
--scenario FILE starts in that fixture (port/scenarios/) in place of the intro.
--battles-by-touch gives all orders in the routes' battles with the stylus, as the line "battle" does, and nothing else.
--autosave (also with --azahar) has the port write autosaves (port/runtime/autosave.c), and keeps each of them in DIR/autosaves with the game's
memory. DIR/autosaves/list says for each the room, and the route and the line to go on with after loading it. ROUTE@LINE
starts a route at that line, ROUTE@LINE-LAST also ends it after the other, and --autosave-from FILE gives the program that one to load, for load_autosave.route.
--states FILE writes down g_gameState after each line, for play_compare.py.
Exits with 1 when a line fails or the program stops.
"""
import argparse
import functools
import heapq
import math
import operator
import os
import random
import re
import select
import shutil
import signal
import socket
import struct
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
EMULATOR = os.path.join(ROOT, "emu", "squashfs-root", "usr", "bin", "pcsx-redux")
BUTTONS = {"l2": 0x1, "r2": 0x2, "l1": 0x4, "r1": 0x8, "triangle": 0x10, "circle": 0x20, "cross": 0x40,
           "square": 0x80, "select": 0x100, "start": 0x800, "up": 0x1000, "right": 0x2000, "down": 0x4000,
           "left": 0x8000, "none": 0}
WAYS = [("up", 90), ("up+right", 45), ("right", 0), ("down+right", -45), ("down", -90), ("down+left", -135),
        ("left", 180), ("up+left", 135)]
GF_FIRST = ["gf", "gf", "draw", "gf", "magic", "attack", "gf", "item"]  # orders for the battles of a route by touch
CODE_BUTTONS = [0x20, 0x40, 0x80, 0x10, 0x30, 0x50]  # for 1 to 6
MODES = {"field": 1, "world": 2, "battle": 3, "results": 5, "menu": 6, "script-menu": 10, "cards": 8}

# include/field.h and include/field/field_data.h
ACTOR_SIZE, ACTOR_POS, ACTOR_TRIANGLE = 0x264, 0x190, 0x1FA
LINE_SIZE, LINE_POINTS = 0x1A0, 0x188
CONTEXT_PARTY = CONTEXT_PLAYER = 0x12
CONTEXT_CONTROL_OFF = 0x15  # unk015. userControlOff can stay set when the player is free again
TITLE_FIELD = 75  # the intro and Game Over
PARTY, PARTY_LOCK, BATTLE_PARTY = 0xAF4, 0xD22, 0xD38  # in g_gameState (include/gamestate.h)
GAME_STATE_SIZE = 0x13A0  # of g_gameState
ITEMS = 0xB44  # in g_gameState, an item's number and how many, 198 times
CHARACTERS, CHARACTER_SIZE, CHARACTER_EXISTS = 0x490, 0x98, 0x94  # in g_gameState (include/character.h)
POTION, PHOENIX_DOWN, G_RETURNER = 1, 7, 39
GFS, GF_SIZE, GF_EXISTS, GF_HP = 0x50, 0x44, 0x11, 0x12  # in g_gameState
SCRIPT_VARIABLES = 0xD60  # in g_gameState, the field scripts' variables
LOCK_DIGIT, LOCK_PRESSED, LOCK_CODES, LOCK_DOWN = 1033, 1036, 1038, 1041  # those of the locks in fields 902 and 903
BATTLE_FLAGS, BATTLE_RESULT, GAME_OVER = 2, 7, 1  # in g_battleConfig (include/battle.h)
WORLD_PLACE = 0x800C9748  # D_800C9748, x, height and y (include/world/we_object1.h)
GATEWAYS, GATEWAY_SIZE, GATEWAY_COUNT, UNUSED = 0x64, 0x20, 12, (0x7FFF, 0xFFFF)


class Stop(Exception):
    pass


class Lost(Stop):
    pass


def symbols():
    out = {}
    for name in ("tripletriad", "main", "field"):
        with open(os.path.join(ROOT, "config", "symbols.%s.txt" % name)) as f:
            out.update((n, int(a, 16)) for n, a in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", f.read(), re.M))
    return out


def buttons(text):
    try:
        return sum(BUTTONS[b] for b in text.split("+"))
    except KeyError as e:
        raise Stop("no button %s" % e)


def holds(triangle, x, y):
    ends = zip(triangle, triangle[1:] + triangle[:1])
    sides = [(b[0] - a[0]) * (y - a[1]) - (b[1] - a[1]) * (x - a[0]) for a, b in ends]
    return min(sides) >= 0 or max(sides) <= 0


def ps1_card(folder):
    """A PS1 memory card's 128 KiB, with the saves of a folder, each a file with its name on the card."""
    def frame(data):
        data = data.ljust(127, b"\0")
        return data + bytes([functools.reduce(operator.xor, data)])

    header, directory, blocks = frame(b"MC"), [], []
    for name in sorted(os.listdir(folder)) if folder else []:
        with open(os.path.join(folder, name), "rb") as f:
            data = f.read()
        count = (len(data) + 0x1FFF) // 0x2000
        for i in range(count):
            here = len(blocks)
            directory.append(frame(struct.pack("<IIH", 0x51 if i == 0 else 0x53 if i == count - 1 else 0x52,
                                               count * 0x2000 if i == 0 else 0, here + 1 if i < count - 1 else 0xFFFF)
                                   + (name.encode() if i == 0 else b"")))
            blocks.append(data[i * 0x2000:(i + 1) * 0x2000].ljust(0x2000, b"\0"))
    if len(blocks) > 15:
        sys.exit("%s has more saves than fit on a card" % folder)
    directory += [frame(struct.pack("<IIH", 0xA0, 0, 0xFFFF))] * (15 - len(blocks))
    unused = frame(struct.pack("<IIH", 0xFFFFFFFF, 0, 0xFFFF))  # no sector of the card is broken
    first = header + b"".join(directory) + unused * 20 + bytes(128 * 27) + header
    return (first + b"".join(blocks)).ljust(0x20000, b"\0")


def saves_on(card):
    """The files of a PS1 memory card's 128 KiB: names and contents."""
    for i in range(1, 16):
        frame = card[i * 128:(i + 1) * 128]
        data = b""
        used, _, following = struct.unpack_from("<IIH", frame)
        if used != 0x51:
            continue
        block = i
        while True:
            data += card[block * 0x2000:(block + 1) * 0x2000]
            if following == 0xFFFF:
                break
            block = following + 1
            following = struct.unpack_from("<H", card, block * 128 + 8)[0]
        yield frame[10:30].split(b"\0")[0].decode(), data


class Game:
    def __init__(self, args):
        self.at = symbols()
        self.out = os.path.abspath(args.out)
        self.vblank = 0
        self.battles = "none"
        self.flee = False
        self.turn = {}  # for the field, the angle between the pad's directions and the field's axes
        self.ps1 = args.emulator
        self.window = None
        self.line_now, self.battles_line = ("", 0, ""), ""
        self.came, self.kept = None, {}
        self.autosave = args.autosave
        os.makedirs(self.out, exist_ok=True)
        if args.azahar:
            self.start_azahar(args)
        elif args.emulator:
            self.start_emulator(args)
        else:
            self.start_host(args)
        self.answer()
        if args.emulator:
            self.run(1200)  # the console's start takes that much longer than the port's
        self.by_touch = args.battles_by_touch
        self.layout = 1  # of a battle's windows on the lower screen
        if args.scenario:
            with open(args.scenario) as f:
                self.layout = 0 if "battle_layout=0" in f.read().split() else 1
        self.states = open(args.states, "w") if args.states else None

    def start_host(self, args):
        for card in ("bu00", "bu10"):
            shutil.rmtree(os.path.join(self.out, card), ignore_errors=True)
        if args.card:
            shutil.copytree(args.card, os.path.join(self.out, "bu00"))
        self.start_autosaves(args, self.out)
        orders, self.orders = os.pipe()
        self.answers, answers = os.pipe()
        command = [os.path.abspath(args.program), "--disc", os.path.abspath(args.disc), "--psxrel",
                   os.path.abspath(args.psxrel), "--software", "--remote", "%d:%d" % (orders, answers)]
        if args.scenario:
            command += ["--scenario", os.path.abspath(args.scenario)]
        if args.autosave:
            command += ["--autosave", "--autosave-ram", "autosaves"]
        with open(os.path.join(self.out, "log"), "w") as log:
            self.program = subprocess.Popen(command + ["--no-wait"] * (not args.real_time), cwd=self.out, stdout=log,
                                            stderr=subprocess.STDOUT, pass_fds=(orders, answers))
        os.close(orders)
        os.close(answers)
        self.orders, self.answers = os.fdopen(self.orders, "wb"), os.fdopen(self.answers, "rb")

        def end():
            self.program.kill()
            self.program.wait()

        self.end = end

    def start_autosaves(self, args, data):
        self.autosaves = os.path.join(data, "autosave")
        for folder in (self.autosaves, os.path.join(self.out, "autosaves")):
            shutil.rmtree(folder, ignore_errors=True)
            if args.autosave:
                os.mkdir(folder)
        if args.autosave_from:
            shutil.copy(args.autosave_from, os.path.join(self.autosaves, "1.sav"))

    def start_azahar(self, args):
        """The 3DS program connects to this one, which its remote.txt names."""
        import azahar
        server = socket.create_server(("127.0.0.1", 0))
        server.settimeout(120)
        options = argparse.Namespace(
            disc=[os.path.abspath(args.disc)], program=os.path.join(ROOT, "build", "port", "3ds", "ff8.3dsx"),
            out=self.out, data=[], scenario=args.scenario, replay=None, frames=0, renderer="vulkan", azahar=azahar.AZAHAR)
        user = os.path.join(self.out, "user")
        folder = azahar.make_sd_card(options, user)
        with open(os.path.join(folder, "remote.txt"), "w") as f:
            f.write("127.0.0.1:%d\n" % server.getsockname()[1])
        if args.card:
            shutil.copytree(args.card, os.path.join(folder, "bu00"))
        self.start_autosaves(args, folder)
        if args.autosave:
            with open(os.path.join(folder, "run.txt"), "w") as f:
                f.write("--autosave\n")
        processes, screen = azahar.start_emulator(options)
        self.window = lambda path: azahar.window_shot(screen, path)
        self.program = processes[0]
        self.end = lambda: azahar.stop_emulator(processes, options, user, folder)
        try:
            link, _ = server.accept()
        except (socket.timeout, SystemExit):
            self.end()
            sys.exit("the 3DS program didn't connect: see %s/game.log" % self.out)
        link.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        self.orders, self.answers = link.makefile("wb"), link.makefile("rb")

    def start_emulator(self, args):
        """The PS1 game answers the same orders, through play_emu.lua."""
        orders, answers = (os.path.join(self.out, name) for name in ("orders", "answers"))
        for pipe in (orders, answers):
            if os.path.lexists(pipe):
                os.remove(pipe)
            os.mkfifo(pipe)
        card = os.path.join(self.out, "card.mcd")
        with open(card, "wb") as f:
            f.write(ps1_card(args.card))
        with open(os.path.join(self.out, "log"), "w") as log:
            self.program = subprocess.Popen(
                [EMULATOR, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu", "-memcard1=" + card, "-iso",
                 os.path.abspath(args.disc), "-run", "-dofile", os.path.join(ROOT, "port", "tools", "play_emu.lua")],
                cwd=self.out, stdout=log, stderr=subprocess.STDOUT,
                env=dict(os.environ, PLAY_ORDERS=orders, PLAY_ANSWERS=answers))
        # An end of a pipe that is opened normally would wait for good for an emulator that didn't start.
        answers = os.open(answers, os.O_RDONLY | os.O_NONBLOCK)
        while True:
            try:
                orders = os.open(orders, os.O_WRONLY | os.O_NONBLOCK)
                break
            except OSError:
                if self.program.poll() is not None:
                    sys.exit("the emulator didn't start: see %s/log" % self.out)
                time.sleep(0.1)
        select.select([answers], [], [])
        for pipe in (orders, answers):
            os.set_blocking(pipe, True)
        self.orders, self.answers = os.fdopen(orders, "wb"), os.fdopen(answers, "rb")

        def end():
            self.program.kill()
            self.program.wait()
            saves = os.path.join(self.out, "bu00")
            shutil.rmtree(saves, ignore_errors=True)
            os.makedirs(saves)
            with open(card, "rb") as f:
                for name, data in saves_on(f.read()):
                    with open(os.path.join(saves, name), "wb") as g:
                        g.write(data)

        self.end = end

    def answer(self):
        try:
            line = self.answers.readline().decode()
        except ConnectionError:
            line = ""
        if not line:
            raise Stop("the program stopped at about vblank %d: see %s/log" % (self.vblank, self.out))
        return line.strip()

    def order(self, text):
        try:
            self.orders.write(text.encode() + b"\n")
            self.orders.flush()
        except ConnectionError:
            raise Stop("the program stopped at about vblank %d: see %s/log" % (self.vblank, self.out))

    def run(self, vblanks):
        """The port stops once for each picture of a field or the world map, which is two of the PS1's vblanks."""
        if self.ps1 and self.mode() in (MODES["field"], MODES["world"]):
            vblanks *= 2
        self.order("run %d" % vblanks)
        self.vblank = int(self.answer().split()[1])
        if self.autosave:
            self.keep_autosaves()

    def keep_autosaves(self):
        """Copy the new ones, and note where in the route the player came through the door."""
        now = self.mode(), self.field()
        if now != self.came:
            self.came, self.door = now, self.line_now
        for name in ("1.sav", "2.sav", "3.sav"):
            try:
                with open(os.path.join(self.autosaves, name), "rb") as f:
                    data = f.read()
            except FileNotFoundError:
                continue
            if len(data) < 20:
                continue  # it is being written
            sequence, room = struct.unpack("<I4xI", data[8:20])
            if self.kept.setdefault(name, 0) == sequence:
                continue
            self.kept[name] = sequence
            route, number, line = self.door
            # a talk or a scene can go on in the new room, and a door is the end of the others
            again = self.door == self.line_now and line.split()[:1] and line.split()[0] in ("talk", "scene", "hold", "tap", "wait")
            copy = "%03d-%d.sav" % (sequence, room)
            with open(os.path.join(self.out, "autosaves", copy), "wb") as f:
                f.write(data)
            with open(os.path.join(self.out, "autosaves", "list"), "a") as f:
                f.write("\t".join([copy, str(room), "%s@%d" % (route, number + (not again)), self.battles_line]) + "\n")

    def hold(self, held, vblanks):
        self.order("pad %x" % held)
        self.run(vblanks)

    def touch(self, *places):
        """Hold the stylus at the first place, move it to the others, and lift it."""
        for x, y in places:
            self.order("touch %d %d" % (x * 5 // 6, y))
            self.hold(0, 4)
        self.order("touch -1 -1")
        self.hold(0, 4)

    def hand(self):
        """Where the menu's hand points."""
        self.order("hand")
        return tuple(map(int, self.answer().split()[1:]))

    def read(self, addr, fmt):
        self.order("read %x %d" % (addr, struct.calcsize("<" + fmt)))
        return struct.unpack("<" + fmt, bytes.fromhex(self.answer()))

    def value(self, name, fmt):
        return self.read(self.at[name], fmt)[0]

    def frame(self, name):
        self.save_picture("frame", name)
        if self.window:
            self.window(os.path.join(self.out, name + ".window.png"))

    def lower(self, name):
        if self.window:
            return self.frame(name)
        self.order("lower")  # which has it drawn from here on
        self.answers.read(3 * operator.mul(*map(int, self.answer().split()[1:3])))
        self.run(8)
        self.save_picture("lower", name + ".lower")

    def save_picture(self, order, name):
        self.order(order)
        width, height, size = map(int, (self.answer().split()[1:] + ["3"])[:3])
        pixels = self.answers.read(width * height * size)
        if size == 2:
            colours = struct.unpack("<%dH" % (width * height), pixels)
            pixels = bytes((c >> shift & 31) << 3 for c in colours for shift in (0, 5, 10))
        with open(os.path.join(self.out, name + ".ppm"), "wb") as f:
            f.write(b"P6\n%d %d\n255\n" % (width, height) + pixels)

    def write_state(self, place, line):
        if self.states:
            state = self.value("g_gameState", "%ds" % GAME_STATE_SIZE).hex()
            self.states.write("\t".join([place, line, str(self.mode()), str(self.field()), state]) + "\n")
            self.states.flush()

    def field(self):
        return self.value("g_curFieldId", "H")

    def mode(self):
        return self.value("g_gameMode", "H")

    # The player and the field

    def player(self):
        index = self.read(self.at["g_fieldContext"] + CONTEXT_PLAYER, "B")[0]
        return self.value("g_fieldActors", "I") + index * ACTOR_SIZE

    def place(self, actor=None):
        x, y = self.read((actor or self.player()) + ACTOR_POS, "2i")
        return x / 4096, y / 4096

    def others(self):
        """Where the field's actors stand who aren't in the party, whose members follow the player."""
        party = self.read(self.at["g_fieldContext"] + CONTEXT_PARTY, "3B")
        actors = self.value("g_fieldActors", "I")
        others = [i for i in range(self.value("g_fieldActorCount", "B")) if i not in party]
        return [self.place(actors + i * ACTOR_SIZE) for i in others]

    def exits(self):
        info, out = self.value("g_curFieldInfo", "I"), []
        for i in range(GATEWAY_COUNT):
            x0, y0, _, x1, y1, _, _, _, triangle, field = self.read(info + GATEWAYS + i * GATEWAY_SIZE, "6h2h2H")
            if field not in UNUSED and triangle != 0xFFFF:
                out.append((field, (x0, y0, x1, y1)))
        return out

    def line(self, i):
        if i >= self.value("g_fieldLineCount", "B"):
            raise Stop("field %d has no line %d" % (self.field(), i))
        x0, y0, _, x1, y1, _ = self.read(self.value("g_fieldLines", "I") + i * LINE_SIZE + LINE_POINTS, "6h")
        return x0, y0, x1, y1

    def mesh(self):
        """The corners of the walkmesh's triangles, and the triangle on each side of them."""
        corners, links = self.value("g_fieldWalkmeshVerts", "I"), self.value("g_fieldWalkmeshAdjacency", "I")
        count = self.triangles()
        if not count:
            raise Stop("no walkmesh")
        flat, near = self.read(corners, "%dh" % (count * 12)), self.read(links, "%dh" % (count * 3))
        return [[flat[i * 12 + c * 4:i * 12 + c * 4 + 2] for c in range(3)] for i in range(count)], near

    def path(self, x, y):
        """Points on the way to the place, or to the nearest one that can be reached."""
        triangles, near = self.mesh()
        count = len(triangles)
        middle = [(sum(p[0] for p in t) / 3, sum(p[1] for p in t) / 3) for t in triangles]

        start = self.read(self.player() + ACTOR_TRIANGLE, "H")[0]
        if start >= count:
            raise Stop("the player isn't on the walkmesh")
        others = self.others()
        queue, seen, best = [(0, start, self.place(), ())], set(), (math.inf, ())
        while queue:
            so_far, i, at, way = heapq.heappop(queue)
            if i in seen:
                continue
            seen.add(i)
            if holds(triangles[i], x, y):
                return way + ((x, y),)
            best = min(best, (math.dist(middle[i], (x, y)), way + (middle[i],)))
            for side in range(3):
                j = near[i * 3 + side]
                if 0 <= j < count and j not in seen:
                    a, b = triangles[i][side], triangles[i][(side + 1) % 3]
                    door = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2
                    cost = 200 if math.dist(a, b) < 60 else 0
                    cost += 600 if any(math.dist(door, other) < 110 for other in others) else 0
                    heapq.heappush(queue, (so_far + math.dist(at, door) + cost, j, door, way + (door,)))
        return best[1]

    def way(self, dx, dy):
        """The buttons for a direction in the field's axes."""
        field = self.field()
        if field not in self.turn:
            self.turn.clear()  # a field can turn its camera, so it's found again each time one is entered
            for name, angle in WAYS[::2] * 10:  # a scene can take a while to let go of the player
                x, y = self.place()
                self.hold(BUTTONS[name] | BUTTONS["triangle"], 8)  # walking, as the door may be just behind
                self.hold(0, 4)
                u, v = self.place()
                if self.field() != field or self.fighting():
                    return 0
                if math.dist((x, y), (u, v)) > 8:
                    self.turn[field] = round((math.degrees(math.atan2(v - y, u - x)) - angle) / 5) * 5
                    break
            else:
                raise Stop("the player can't move in field %d" % field)
        want = math.degrees(math.atan2(dy, dx)) - self.turn[field]
        return buttons(min(WAYS, key=lambda w: abs((w[1] - want + 180) % 360 - 180))[0])

    def free(self):
        """Whether the player can move: tries a small step each way, walking, as an exit may be near. A
        scene can walk the player about too, which shows with no button held."""
        field, at = self.field(), self.place()
        self.hold(0, 10)
        if math.dist(at, self.place()) > 1:
            return False
        for name in ("down", "up", "left", "right"):
            at = self.place()
            self.hold(BUTTONS[name] | BUTTONS["triangle"], 4)
            self.hold(0, 4)
            if self.field() != field or self.mode() != MODES["field"] or math.dist(at, self.place()) > 2:
                return True
        return False

    def straight(self, x, y, near):
        """Walk in a straight line until within near of the place, or stuck, or in another field. Returns False
        when a scene holds the player."""
        field, best, stuck = self.field(), math.inf, 0
        while stuck < 30 and self.field() == field and not self.fighting():
            u, v = self.place()
            left = math.dist((x, y), (u, v))
            if left < near:
                break
            stuck = 0 if left < best - 2 else stuck + 1
            best = min(best, left)
            if stuck == 15:  # a scene may have moved the player when the pad's directions were worked out
                turn = self.turn.pop(field, None)
                try:
                    self.way(1, 0)
                except Stop:
                    self.turn[field] = turn
                    return False
            self.hold(self.way(x - u, y - v) | (BUTTONS["triangle"] if left < 150 else 0), 2)
        self.hold(0, 1)
        return True

    def walk(self, x, y):
        field = self.field()
        self.way(1, 0)
        way = self.path(x, y) if self.field() == field and not self.fighting() else ()
        for i, point in enumerate(way):
            free = self.straight(*point, 35 if i == len(way) - 1 else 70)
            if not free or self.field() != field or self.fighting():
                break

    def side(self, line):
        """Which side of a line the player is on."""
        x0, y0, x1, y1 = line
        u, v = self.place()
        return (x1 - x0) * (v - y0) - (y1 - y0) * (u - x0) > 0

    def gap(self, line):
        """A place on a line where nobody stands: its middle, or else to one side of that."""
        x0, y0, x1, y1 = line
        others = self.others()
        for share in (0.5, 0.35, 0.65, 0.2, 0.8):
            at = x0 + (x1 - x0) * share, y0 + (y1 - y0) * share
            if all(math.dist(at, other) > 120 for other in others):
                if share == 0.5 or any(holds(t, *at) for t in self.mesh()[0]):
                    return at
        return (x0 + x1) / 2, (y0 + y1) / 2

    def over(self, line):
        """Walk up to a line and over it, to the side the player isn't on."""
        x0, y0, x1, y1 = line
        (x, y), field = self.gap(line), self.field()
        u, v = self.place()
        nx, ny = y0 - y1, x1 - x0
        length = math.hypot(nx, ny) or 1
        if (u - x) * nx + (v - y) * ny > 0:
            nx, ny = -nx, -ny
        self.walk(x - nx / length * 90, y - ny / length * 90)
        for _ in range(45):
            if self.field() != field or self.fighting():
                break
            self.hold(self.way(nx, ny), 2)
        self.hold(0, 1)

    def world_place(self):
        x, _, y = self.read(WORLD_PLACE, "3i")
        return x, y

    def fighting(self):
        return self.mode() in (MODES["battle"], MODES["results"])

    def can_flee(self):
        """Whether the battle lets the party escape, which a script of the monsters' can change."""
        return not self.read(self.at["g_battleConfig"] + BATTLE_FLAGS, "H")[0] & 1

    def variable(self, number):
        """A byte variable of the field's script."""
        return self.read(self.at["g_gameState"] + SCRIPT_VARIABLES + number, "B")[0]

    def lock(self, codes, guards):
        """The script asks for one digit after the other, 5 and 6 with two buttons. Nobody can climb up while a code
        is entered. A guard looks at the end of his walk whether somebody hangs there."""
        def distances():
            actors = self.value("g_fieldActors", "I")
            return [math.dist(self.place(), self.place(actors + g * ACTOR_SIZE)) for g in guards]

        field, last, idle = self.field(), distances(), 0
        for _ in range(3000):
            if self.field() != field or self.variable(LOCK_CODES) >= codes:
                return
            digit = self.variable(LOCK_DIGIT)
            if not self.variable(LOCK_PRESSED) and 1 <= digit <= 6:
                self.hold(CODE_BUTTONS[digit - 1], 2)
                self.hold(0, 2)
                last = distances()
                continue
            self.hold(0, 4)
            now = distances()
            near = any(0 < was - left and left / (was - left) * 4 < 260 for was, left in zip(last, now))
            idle += 1
            if self.variable(LOCK_DOWN) and near:
                self.hold(BUTTONS["up"], 4)
            elif not self.variable(LOCK_DOWN) and not near:
                self.hold(BUTTONS["cross" if idle % 8 == 0 else "down"], 4)
            last = distances()
        raise Stop("the lock isn't open")

    def health(self, character):
        return self.read(self.at["g_gameState"] + CHARACTERS + character * CHARACTER_SIZE, "H")[0]

    def item_row(self, item):
        """The row of an item in the menu's list, or None when there is none or it isn't on the first page."""
        stock = self.read(self.at["g_gameState"] + ITEMS, "396B")
        rows = [i for i in range(198) if stock[i * 2] == item and stock[i * 2 + 1]]
        return rows[0] if rows and rows[0] <= 10 else None

    def knocked_out_gfs(self):
        gfs = [self.read(self.at["g_gameState"] + GFS + i * GF_SIZE, "%dB" % GF_SIZE) for i in range(16)]
        return sum(1 for gf in gfs if gf[GF_EXISTS] & 1 and not gf[GF_HP] | gf[GF_HP + 1] << 8)

    def heal(self):
        """In the menu, wake the GFs with G-Returners, which a Tent doesn't do, then use Phoenix Downs and Potions on
        the party until everyone's HP is full or none is left."""
        mode, state = self.mode(), self.at["g_gameState"]
        exists = state + CHARACTERS + CHARACTER_EXISTS
        present = [c for c in range(8) if self.read(exists + c * CHARACTER_SIZE, "H")[0] & 1]
        party = [c for c in self.read(state + PARTY, "3B") if c in present]  # Laguna's take the places of others
        if self.read(state + PARTY_LOCK, "B")[0] & 1:
            present = sorted(party)
        tap(self, BUTTONS["circle"], 1)
        self.await_("the mode", self.mode, MODES["menu"], 300)
        self.hold(0, 150)
        tap(self, BUTTONS["down"], 1)
        tap(self, BUTTONS["cross"], 1)
        self.hold(0, 100)
        for _ in range(self.knocked_out_gfs()):
            row = self.item_row(G_RETURNER)
            if row is None:
                break
            tap(self, BUTTONS["down"], row)
            tap(self, BUTTONS["cross"], 1)  # the cursor starts on a GF who is knocked out
            self.hold(0, 30)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 40)
            tap(self, BUTTONS["triangle"], 1)
            self.hold(0, 30)
            tap(self, BUTTONS["up"], row)
        for item, wanted in ((PHOENIX_DOWN, lambda c: not self.health(c)), (POTION, self.health)):
            for character in filter(wanted, party):
                row = self.item_row(item)
                if row is None:
                    continue
                tap(self, BUTTONS["down"], row)
                tap(self, BUTTONS["cross"], 1)
                self.hold(0, 30)
                if item == POTION:  # the cursor starts on somebody who is knocked out for the other
                    tap(self, BUTTONS["down"], present.index(character))
                before = -1
                while self.health(character) != before:
                    before = self.health(character)
                    tap(self, BUTTONS["cross"], 1)
                    self.hold(0, 40)
                    if item == PHOENIX_DOWN:
                        break
                tap(self, BUTTONS["triangle"], 1)
                self.hold(0, 30)
                tap(self, BUTTONS["up"], row)
        for _ in range(4):
            if self.mode() != MODES["menu"]:
                break
            tap(self, BUTTONS["triangle"], 1)
            self.hold(0, 60)
        self.await_("the mode", self.mode, mode, 300)
        self.hold(0, 20)

    def loaded(self):
        """Whether the field's or the world map's data is there. The battle results use the same memory."""
        if self.mode() == MODES["world"]:
            return max(map(abs, self.world_place())) < 0x100000
        return self.mode() == MODES["field"] and self.triangles() > 0

    def triangles(self):
        """How many triangles the field's walkmesh has, or 0."""
        count = (self.value("g_fieldWalkmeshAdjacency", "I") - self.value("g_fieldWalkmeshVerts", "I")) // 24
        return count if 0 < count < 4096 else 0

    def win(self):
        """If a battle has started, win it, and go through its results, which show in the next mode."""
        if not self.fighting():
            return False
        fight(self, 900, self.battles, self.flee)
        if not tap(self, BUTTONS["cross"], 100, self.loaded):
            raise Stop("the results don't end")
        self.hold(0, 20 if self.flee else 150)  # what the party got away from comes after it
        return True

    def go(self, x, y, vblanks):
        """Walk on the world map until within 200 of the place, or into a field. The camera turns with the player,
        so each step works out again which way the pad's directions point. When it gets no nearer, it walks to one
        side, then to the other, further each time."""
        end, turn, best, stuck, aside, tries = self.vblank + vblanks, 0, math.inf, 0, 0, 0
        while self.vblank < end:
            before = self.vblank
            if self.win():
                end += self.vblank - before  # a battle doesn't count
                continue
            if self.mode() != MODES["world"]:
                if self.loaded():
                    return
                self.hold(0, 4)  # a battle is about to begin, or a field to load
                continue
            u, v = self.world_place()
            left = math.dist((x, y), (u, v))
            if left < 200:
                return
            stuck = 0 if left < best - 50 else stuck + 1
            best = min(best, left)
            if aside:
                aside -= 1
                if not aside:
                    best = left
            elif stuck > 8:
                tries += 1
                stuck, aside = 0, tries * 8
            want = math.degrees(math.atan2(y - v, x - u)) - turn + (0 if not aside else 100 if tries % 2 else -100)
            name, angle = min(WAYS, key=lambda w: abs((w[1] - want + 180) % 360 - 180))
            self.hold(buttons(name), 10)
            if self.mode() != MODES["world"]:
                continue
            a, b = self.world_place()
            if math.dist((a, b), (u, v)) > 20:
                turn = math.degrees(math.atan2(b - v, a - u)) - angle
        raise Stop("still at %d %d" % self.world_place())

    def drive(self, x, y, vblanks):
        """Drive on the world map until within 300 of the place, or into a field."""
        end, still = self.vblank + vblanks, 0
        steer = "square"
        while self.vblank < end:
            u, v = self.world_place()
            if math.dist((x, y), (u, v)) < 300:
                self.hold(0, 60)
                return
            self.hold(buttons(steer), 6)
            if self.mode() != MODES["world"]:
                return
            a, b = self.world_place()
            if math.dist((a, b), (u, v)) < 20:
                still += 1
                if still > 10:  # against something: back off, turning
                    self.hold(buttons("triangle+left"), 50)
                    still = 0
                continue
            still = 0
            off = math.degrees(math.atan2(y - b, x - a) - math.atan2(b - v, a - u))
            off = (off + 180) % 360 - 180
            steer = "square" if abs(off) < 12 else "square+left" if off > 0 else "square+right"
        raise Stop("still at %d %d" % self.world_place())

    def await_(self, what, now, want, vblanks):
        for _ in range(0, vblanks * (4 if self.ps1 else 1), 4):  # its movies and loading take their real time
            if now() == want:
                break
            self.run(4)
        else:
            raise Stop("%s is %d, not %d" % (what, now(), want))
        loading = 150 if self.ps1 else 30 if self.flee else 100
        self.hold(0, loading if what == "field" else 1)  # the field's data comes after its number


def tap(game, held, times, until=lambda: False):
    for _ in range(times):
        game.hold(held, 6)
        game.hold(0, 14)
        if until():
            return True
    return until()


def challenge(game):
    """Wait until somebody stands or comes by beside the player, and challenge them to a game of cards."""
    there = lambda: game.mode() == MODES["cards"]
    for _ in range(600):
        if there():
            return
        x, y = game.place()
        near = [1 for a, b in game.others() if (a, b) != (x, y) and math.dist((a, b), (x, y)) < 250]
        if near:
            tap(game, BUTTONS["square"], 2, there)
            tap(game, BUTTONS["cross"], 10, there)
        else:
            game.hold(0, 5)
    raise Stop("nobody plays cards here")


def wander(game, vblanks, seed):
    pick, end = random.Random(seed), game.vblank + vblanks
    ways = [buttons(name) for name, _ in WAYS]
    presses = ["cross"] * 12 + ["down", "up", "left", "right"] * 2 + ["triangle"] * 3 + ["square", "circle"]
    while game.vblank < end:
        what = pick.random()
        try:
            if game.mode() == MODES["field"] and what < 0.3 and game.loaded():
                exits, others = [line for _, line in game.exits()], game.others()
                lines = [game.line(i) for i in range(game.value("g_fieldLineCount", "B"))]
                if what < 0.15 and others:
                    game.walk(*pick.choice(others))
                    tap(game, BUTTONS[pick.choice(["cross", "square"])], 1)
                elif exits + lines:
                    game.over(pick.choice(exits + lines))
            elif game.mode() in (MODES["field"], MODES["world"]) and what < 0.6:
                game.hold(pick.choice(ways), pick.randrange(10, 120))
            else:
                tap(game, buttons(pick.choice(presses)), pick.randrange(1, 5))
        except Stop:
            if game.program.poll() is not None:
                raise  # otherwise a scene holds the player


def fight(game, times, other="none", flee=False):
    if game.by_touch:
        import play_battle
        by = play_battle.Battle(game, Stop, photos=False)
        if by.fight(["attack"] if other == "none" else ["gf"] if flee else GF_FIRST, flee) == GAME_OVER:
            raise Lost("the party lost the battle")
        return
    begun = False  # until then, the last battle's result is still there
    for i in range(times):
        over = game.read(game.at["g_battleConfig"] + BATTLE_RESULT, "B")[0] == GAME_OVER
        if begun and over:
            raise Lost("the party lost the battle")
        if not game.fighting():
            return
        begun = begun or not over
        while flee and game.mode() == MODES["battle"] and game.can_flee():
            game.hold(BUTTONS["l2"] | BUTTONS["r2"], 20)
        if other != "none" and i % 3 == 0:
            game.hold(0, 60)  # so that a command window is usually open already
            tap(game, BUTTONS["triangle"], 2)  # out of a list left open, where Down would go to an empty row
            tap(game, buttons(other), 1)
        tap(game, BUTTONS["cross"], 1)
    raise Stop("the battle isn't over")


def where(game):
    print("  vblank %d, mode %d, field %d" % (game.vblank, game.mode(), game.field()))
    if game.mode() == MODES["world"]:
        print("  player at %d %d" % game.world_place())
    if game.mode() != MODES["field"]:
        return
    print("  player at %d %d" % game.place())
    print("  exits: %s" % ", ".join("%d at %d %d" % (f, (p[0] + p[2]) / 2, (p[1] + p[3]) / 2) for f, p in game.exits()))
    for i in range(game.value("g_fieldLineCount", "B")):
        print("  line %d: %d %d to %d %d" % ((i,) + game.line(i)))
    for i in range(game.value("g_fieldActorCount", "B")):
        x, y = game.place(game.value("g_fieldActors", "I") + i * ACTOR_SIZE)
        if x or y:
            print("  actor %d at %d %d" % (i, x, y))


def do(game, line):
    name, *words = line.split()
    n = [int(w) for w in words if re.fullmatch(r"-?\d+", w)]
    field = game.field()
    if name in ("walk", "exit", "cross"):
        game.win()  # a fight that a scene has just started
    if name == "wait":
        game.hold(0, n[0])
    elif name == "hold":
        game.hold(buttons(words[0]), n[0])
        game.hold(0, 2)
    elif name == "tap":
        tap(game, buttons(words[0]), n[0] if n else 1)
    elif name == "talk":
        before = game.mode(), field
        there = lambda: (game.mode(), game.field()) != before
        if len(n) > 1:
            there = lambda: game.field() == n[1]
        elif len(words) > 1:
            there = lambda: game.mode() == MODES[words[1]]
        tap(game, BUTTONS["cross"], n[0], there)
    elif name == "scene":
        before = game.mode(), field
        for i in range(0, n[0], 8):
            if tap(game, BUTTONS["cross"], 8, lambda: (game.mode(), game.field()) != before) or game.free():
                break
        else:
            raise Stop("the scene isn't over")
    elif name == "hear":
        off = game.at["g_fieldContext"] + CONTEXT_CONTROL_OFF
        before = game.mode(), field
        game.hold(0, 30)
        for way in ("left", "up", "right", "down"):
            if game.read(off, "B")[0]:
                break
            game.hold(BUTTONS[way], 3)
            tap(game, BUTTONS["cross"], 1)
            game.hold(0, 30)
        for _ in range(n[0]):
            game.hold(0, 30)
            if (game.mode(), game.field()) != before or not game.read(off, "B")[0]:
                break
            tap(game, BUTTONS["cross"], 1)
        else:
            raise Stop("the talk isn't over")
    elif name == "cards":
        import play_cards
        aim = words[1] if len(words) > 1 else None
        challenge(game)
        if words[0] == "random":
            play_cards.touch_at_random(game, n[0], n[1] if len(n) > 1 else 1)
            return
        end = play_cards.Cards(game, words[0], aim, Stop).play()
        print("  %s" % end, flush=True)
        game.await_("the mode", game.mode, MODES["field"], 600)
        if aim not in (None, end):
            raise Stop("the game was %s, not %s" % (end, aim))
    elif name == "battle":
        import play_battle
        play_battle.play(game, words, Stop)
    elif name == "choose":
        before = game.mode(), field
        for _ in range(n[1]):
            tap(game, BUTTONS["down"], n[0])
            tap(game, BUTTONS["cross"], 1)
            game.hold(0, 40)
            if (game.mode(), game.field()) != before:
                break
    elif name == "digits":
        for place in range(3):
            tap(game, BUTTONS["down"], game.variable(n[0]) // 10 ** place % 10)
            tap(game, BUTTONS["cross"], 1)
            game.hold(0, 80)
    elif name == "lock":
        game.lock(n[0], n[1:])
    elif name == "walk":
        game.walk(*n)
        while game.win():
            game.walk(*n)
    elif name == "to":
        actor = game.value("g_fieldActors", "I") + n[0] * ACTOR_SIZE
        game.walk(*game.place(actor))
        game.straight(*game.place(actor), 5)
        tap(game, BUTTONS["cross"], 1)
    elif name == "exit":
        lines = [p for f, p in game.exits() if f == n[0]]
        if not lines:
            raise Stop("field %d has no exit to %d" % (field, n[0]))
        for tries in range(3):
            game.over(lines[0])
            while game.win():
                game.over(lines[0])
            try:
                game.await_("field", game.field, n[0], 120)
                break
            except Stop:
                game.turn.pop(field, None)
                if tries == 2 or game.field() != field:
                    raise
    elif name == "cross":
        line = game.line(n[0])
        start = game.side(line)
        game.over(line)
        while game.win():
            if game.field() == field and game.side(line) == start:
                game.over(line)
    elif name == "go":
        game.go(n[0], n[1], n[2] if len(n) > 2 else 20000)
    elif name == "drive":
        game.drive(n[0], n[1], n[2] if len(n) > 2 else 6000)
    elif name == "roam":
        for i in range(0, n[0], 100):
            game.hold(BUTTONS["left" if i % 200 else "right"], 100)
            if game.mode() != MODES["world"]:
                break
        else:
            raise Stop("no battle in %d vblanks" % n[0])
        game.hold(0, 1)
    elif name == "wander":
        wander(game, *n)
    elif name == "fight":
        fight(game, n[0], *words[1:])
    elif name == "flee":
        fight(game, n[0], *(words[1:] or ["none"]), flee=True)
    elif name == "heal":
        game.heal()
    elif name == "battles":
        buttons(words[0])
        game.battles, game.flee = words[0], "flee" in words
        game.battles_line = line
    elif name == "field":
        game.await_("field", game.field, n[0], n[1] if len(n) > 1 else 600)
    elif name == "mode":
        game.await_("the mode", game.mode, MODES[words[0]], n[0] if n else 600)
    elif name == "party":
        party = [c for c in game.read(game.at["g_gameState"] + BATTLE_PARTY, "3B") if c != 0xFF]
        if sorted(party) != sorted(n):
            raise Stop("the party is %s" % " ".join(str(c) for c in party))
    elif name == "where":
        where(game)
    elif name == "touch":
        game.touch(*({"back": [(50, 228)], "menu": [(50, 228)], "log": [(322, 228)], "l": [(156, 228)], "r": [(219, 228)],
                      "rules": [(187, 228)]}.get(words[0]) or zip(n[::2], n[1::2])))
    elif name == "hand":
        place = game.hand()
        if not n:
            print("  the hand is at %d %d" % place)
        elif place != tuple(n):
            raise Stop("the hand is at %d %d" % place)
    elif name == "extras":
        if not game.ps1:
            game.order("extras " + words[0])
    elif name == "frame":
        game.frame(words[0])
    elif name == "lower":
        game.lower(words[0])
    else:
        raise Stop("no such thing to do")


def load_again(game):
    """From a lost battle to the title, and load the save the hand is on, which is the last one made."""
    game.await_("field", game.field, TITLE_FIELD, 6000)
    game.hold(0, 400)
    tap(game, BUTTONS["cross"], 1)
    with open(os.path.join(ROOT, "port", "scenarios", "load.route")) as f:
        for line in f:
            if line.split("#")[0].strip():
                do(game, line)


def play(game, route, lines, first=1, last=None):
    """Do a route's lines. "saved" marks where to go on from after a lost battle, with the save made before it."""
    read, number, saved, tries = [], 0, 0, 0
    while True:
        if number == last:
            return
        if number == len(read):
            line = lines.readline()
            if not line:
                return
            read.append(line.split("#")[0].strip() if len(read) + 1 >= first else "")
        line = read[number]
        number += 1
        if not line:
            continue
        print("%6d %s" % (game.vblank, line), flush=True)
        game.line_now = route, number, line
        try:
            if line == "saved":
                saved, tries = number, 5
            else:
                do(game, line)
                game.write_state("%s:%d" % (os.path.basename(route), number), line)
        except Stop as e:
            print("play: %s:%d: %s: %s" % (route, number, line, e), flush=True)
            if isinstance(e, Lost) and tries:
                tries -= 1
                load_again(game)
                number = saved
            elif route != "-" or game.program.poll() is not None:
                if game.program.poll() is None:
                    game.frame("stopped")
                    where(game)
                sys.exit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", required=True)
    ap.add_argument("--out", default="build/port/play")
    ap.add_argument("--card")
    ap.add_argument("--states")
    ap.add_argument("--scenario")
    ap.add_argument("--autosave", action="store_true")
    ap.add_argument("--autosave-from")
    ap.add_argument("--real-time", action="store_true")
    ap.add_argument("--battles-by-touch", action="store_true")
    ap.add_argument("--azahar", action="store_true")
    ap.add_argument("--emulator", action="store_true")
    ap.add_argument("--program", default="build/port/host/ff8")
    ap.add_argument("--psxrel", default="build/port/psxrel.bin")
    ap.add_argument("route", nargs="+")
    args = ap.parse_args()
    args.autosave |= args.autosave_from is not None
    # A run ended from outside (timeout) stops the program too.
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    game = Game(args)
    try:
        for route in args.route:
            route, _, first = route.partition("@")
            first, _, last = first.partition("-")
            with sys.stdin if route == "-" else open(route) as f:
                play(game, route, f, int(first or 1), int(last) if last else None)
        print("play: reached the end at vblank %d" % game.vblank)
    finally:
        game.end()


if __name__ == "__main__":
    main()
