#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Play the game on the host program from a route: a list of things to do, each a line.

    play.py --disc DISC [--disc DISC]... [--out DIR] [--card DIR] [--scenario FILE] [--states FILE] [--real-time] [--program FILE]
            [--psxrel FILE] [--battles-by-touch] [--autosave] [--autosave-from FILE] ROUTE...
    play.py --disc DISC [--disc DISC]... [--out DIR] [--card DIR] [--scenario FILE] --azahar ROUTE...
    play.py --disc DISC.cue [--out DIR] [--card DIR] [--states FILE] --emulator ROUTE...

A route that is "-" is read from standard input, and goes on after a line that fails. Movies and loading take
a few vblanks more or less in each run, so buttons at fixed vblanks soon miss. A route says what to do instead,
and this program reads where the game is from its memory (port/runtime/remote.c) and presses the buttons for it.
The lines:

    wait N              let N vblanks pass
    clock N             wait until the countdown on the screen has N seconds left, or fewer
    hold BUTTONS N      hold them for N vblanks: up down left right cross circle square triangle start select
                        l1 l2 r1 r2, several joined by +
    tap BUTTONS [N]     press and let go, N times
    mash BUTTONS N      the same as fast as the game can see it
    touch X Y [X Y]     tap the menu on the lower screen there, in the game's own pixels, 384 by 216. With a second
                        place, the stylus goes there before it is lifted
    touch back|l|r|rules|close|remove|info
                        tap that button below it. The report on the SeeD exam is "report"
    hand [X Y]          fail unless the menu's hand points there, as func_801F0954 is told. Alone, print the place
    dragon              Laguna's fight with the dragon in his film (field 948): block when it strikes and hit it otherwise, and try
                        again until he wins
    rescue              Squall's flight to Rinoa in space (field 878): steer until he has her, and try again when he misses her
    talk N [FIELD|NAME] tap Cross up to N times, but stop when the field or the mode changes, or only once that
                        field or mode is there
    scene N             tap Cross up to N times, until the player can move, a battle starts, or the field or the
                        mode changes. It tries a step now and then to find out
    story N             tap Cross until the scripts' variable 256, which says how far the story is, gets to N
    hear N              the same as scene for a talk with somebody who would start it again: stop as soon as the game gives
                        the player control back. If the talk hasn't begun, turn each way and try again first
    through N           go on through a scene with up to N presses of Cross, until the game gives the player control. Nothing
                        when they have it already, so that it can stand behind any door
    cards HOW [AIM]     play Triple Triad to its end, from the field with an opponent beside the player, or from where a
                        game is: HOW is touch, drag, buttons or mixed, or confirm with card_confirm=1. With an AIM (won, lost, drawn or left), play for
                        that, and fail when it ends differently. Frames of its main moments go to DIR
    cards random N [SEED]
                        touch at random N times in games of cards, as somebody would who doesn't know them
    junction N [SEED]   in the junction menu, change N things at random by touch: spells, Guardian Forces, abilities, the automatic
                        choice, taking it all off, and the member. What the upper screen said it would become must be what it is then,
                        in every number, and after leaving the menu what the game has for the battle
    model [CHARACTER WEAPON]
                        fail unless the upper screen shows that character's battle model with that weapon, by the game's numbers,
                        drawn and moving. Alone, print which it is
    sets first|awkward|random N [SEED]
                        from the main menu, keep the junctions of a member and put them on another, in many cases, and do each by
                        hand in the game's own menus too: every byte of the characters must be the same (play_sets.py)
    gf all GF           fail unless the upper screen shows all Guardian Forces and the hand on that one, and what it says of them is in the
                        game's memory: what each has learned, what it learns and how far it is
    gf GF               the same for that one alone
    member CHARACTER    fail unless the upper screen shows that character's numbers beside the junction menu
    exam [none]         fail unless the lower screen shows the report on the SeeD exam, and it says what the game's own result
                        did: each mark, what it added, and the rank. In the room of the result the game still has all that.
                        none: fail when it is there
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
    ask ROW [N]         go on through a talk with up to N presses of Cross (100), until it asks something, and pick that row of the
                        answers, counted from 0. Surer than choose, as it reads the question's window
    digits VARIABLE     answer three questions for a number's digits, the ones first, with a byte variable of the
                        field's script
    lock N GUARD GUARD  on the president's train, open a lock with N codes, and climb up when one of those two actors
                        is about to come by
    walk X Y            walk there, the way the field's walkmesh allows, and win the battles on the way
    to ACTOR [VARIABLE BIT]
                        walk up to that actor of the field and tap Cross, and win the battles on the way. With a byte
                        variable of the scripts, try again until it has that bit
    duel                the duel in the air on disc 2 (field 152): answer how it starts, block, and strike when the game allows
                        it. When Squall loses, the game offers another try with 200 HP more, and that is taken until
                        he wins
    ladder LINE up|down FIELD
                        take hold of the ladder at that line of the scripts, and climb to that room
    use X Y             walk there and tap Cross, facing each way in turn, until something answers: a card reader, a switch or
                        a bed, which a line of the script stands for. "where" doesn't show those as actors
    exit FIELD [N]      walk out through the exit to that field, and win the battles on the way. When there are several, N
                        says which, from 0, in the order "where" lists them
    cross LINE [VARIABLE VALUE]
                        walk over that trigger line of the field's script, and win the battles on the way. With a byte
                        variable of the scripts, until it has that value, for stairs that lead into the same room
    go X Y [N]          on the world map, walk there, for up to N vblanks (default 20000), and win the battles on the
                        way
    drive X Y [N]       the same in a car
    board garden        walk up to the Garden, wherever it stands, and get in. "board ragnarok" does the same
    board X Y           walk up to a car that stands there, and get in
    fly X Y             the same in the Ragnarok, to within 150 of the place. Cross lands it there or enters the town below, and
                        at the Lunatic Pandora the game goes on by itself
    travel X Y [WITH]   on the world map, go there on foot, or WITH car or garden, by a way that the map's triangles allow. It
                        needs the disc's files as "make extract" unpacks them
    roam N              on the world map, walk about for up to N vblanks, until a battle starts
    train N [M [HP]]    on the world map, find and win N battles with the plan, drawing M times in each (0), and heal between them.
                        Escape from an enemy with more than HP
                        when somebody has less than half their HP
    wander N SEED       play at random for N vblanks: walk about, talk, open the menu, challenge to cards, fight
    fight N [BUTTON]    in a battle, tap Cross up to N times, until it is over and its result screens too. With a
                        button, tap that before every third Cross: "down" picks a character's second command
    boss [N]            the same with the d-pad and a plan (play_fight.py): revive and heal with items, draw magic to stock N times
                        (the one that is best for HP and Str, and the others leave one enemy alive for it), then Guardian Forces and
                        attacks. Members need the commands for it, which "equip" sets
    boss named          the same, and keep the name of the Guardian Force that joins the party afterwards
    boss without GF [first ENEMY]
                        the same without that Guardian Force, by number: Raijin takes Quezacotl's lightning for healing. Attacks go
                        to that enemy first, counted from 0
    boss N last         the same, but draw only once a single enemy is left, and don't kill it before
    boss spare ENEMY    the same with attacks and items only, and never on that enemy, counted from 0: Rinoa in the fight with Adel
    flee N [BUTTON]     the same, but escape whenever the battle allows it
    battles BUTTON [flee]
                        from here on, win the battles met on the way with that button, as fight does, or escape. "plan"
                        for a button does it as boss does
    heal                on the world map and at save points, a Tent when somebody has less than half their HP. Then use G-Returners, Phoenix Downs, Potions, Hi-Potions and Mega-Potions from the menu until the GFs are awake and the
                        party's HP is full, or none is left
    equip ROW GF...     in the main menu, with the hand on Junction, give the member in that row, counted from 0, those of these
                        Guardian Forces, by number and in order, that nobody has, the magic for attack, and the commands
                        GF, Draw and Item. Fails when it doesn't come to that
    defend WHO...       from here on, "outfit" and "equip" give these characters, by number, the magic for defence
    cast SPELL...       from here on, "boss" casts the first of these spells that somebody has in place of an attack
    want MONSTER SPELL...
                        from here on, draw from that monster where it is, by the number of its c0mNNN.dat, and those spells first
    item ID             use that item from the menu, by number: one that needs nobody to use it on, such as the Magical Lamp (168)
    commands [WHO] A B C
                        from here on, "outfit" and "equip" give everybody, or that character, these commands: three of magic, gf, draw
                        and item (gf draw item)
    outfit              in the field or on the world map, make the party ready to fight: whoever has no Guardian Force gets one that nobody
                        in the party has, everybody gets the magic for attack, the commands GF, Draw and Item, and the best abilities that theirs
                        know, and each Guardian Force learns the first it lacks of LEARN. Use it after a change of party, because the
                        story then takes them away
    refine ABILITY ITEM N WHO
                        in the field or on the world map, make magic of N of that item, by number, for that character, with an ability by
                        its name in include/ability.h: "refine i_mag_rf 111 20 0" is 20 Wizard Stones into 100 Blizzaga for Squall. Does
                        nothing when nobody can or there aren't so many
    strong              make everyone's own HP, strength, magic and defence high, without touching the story, the junctions or the
                        items, so that a route can look at the scenes behind the fights. Not on the emulator, and
                        no route that is kept has it
    buy ROW N [ROW N]   in a shop, with the hand on Buy, take N of what is in that row, counted from 0, and leave. Fails when
                        the party doesn't have that much more afterwards
    buy most ROW N PRICE [ROW N PRICE]
                        the same, but fewer when the party would keep less than KEPT_GIL, as long as it needs a car
    sell ITEM N [ITEM N]  in a shop, with the hand on Buy, sell N of that item, by number, or all when there are
                        fewer, and put the hand back for "buy", which has to come after it
    back                go back with Triangle until the menu is closed
    save [NAME]         save the game from the menu, at a save point or on the world map, over the save the hand is on, and take a
                        frame of it. "saved" is meant for the line after it
    saved               the game has just been saved: when the party loses a battle after this line, load that save
                        and go on from here, up to 5 times
    field ID [N]        wait up to N vblanks (default 600) for that field, and fail without it
    mode NAME [N]       the same for the game's mode: field, world, battle, results, menu, script-menu
    crew ID...          in the menu where the game asks for a party of three (Switch), pick these characters, by number, and leave
    party ID...         fail unless these characters, by number, are the battle party
    extras WHICH        from here on, have the port add this to the game: original, enhanced, or some of the switches in
                        port/runtime/extras.c, such as map,exits. A route starts with original, as the PS1 is
    var N [VALUE]       print a byte variable of the scripts, or fail unless it is at least VALUE
    where               print the field, the player's place, the exits and lines, and the actors
    lower NAME          write the room's map on the 3DS's lower screen to DIR/NAME.lower.ppm, 8 vblanks later. With
                        --azahar the same as frame
    upper NAME          the same for what a menu shows on the upper screen, to DIR/NAME.upper.ppm
    signs NAME...       fail unless the frame shown has the pictures of these buttons of the 3DS (A B X Y L R ZL ZR), in the menus'
                        normal colours, or if it has any of the PS1's symbols. Where the game draws those (--signs ps1, and the PS1
                        itself), it has to have them in the same places, and none of the 3DS's
    frame NAME          write the frame shown to DIR/NAME.ppm, and with --azahar both screens to DIR/NAME.window.png

The program's log goes to DIR/log, and its memory cards are DIR/bu00 and DIR/bu10. --card copies DIR's saves
into the first card before the start. Everything in --out comes from the game: keep it in build/. The game runs
as fast as it can without --real-time. With several discs, the port changes them when the game asks. --azahar plays the 3DS program instead, in the emulator
(port/tools/azahar.py): there everything is in DIR/user, and DIR/game.log is the program's log at the end.
--emulator plays the PS1 game itself, in PCSX-Redux (bash tools/emu/setup.sh), to see whether the port does the
same. It can't change discs, so give it the one that the route starts on. Its memory card is DIR/card.mcd, with --card's saves on it, and its saves are in DIR/bu00 at the end.
--scenario FILE starts in that fixture (port/scenarios/) in place of the intro.
--signs 3ds or ps1 says which pictures of buttons the game draws (port/runtime/signs.c). Without it the 3DS program has its own, and the
host program the PS1's.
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
ACTOR_SIZE, ACTOR_POS, ACTOR_TRIANGLE, ACTOR_ANIMATION = 0x264, 0x190, 0x1FA, 0x24E
LINE_SIZE, LINE_POINTS = 0x1A0, 0x188
CONTEXT_PARTY = CONTEXT_PLAYER = 0x12
CONTEXT_HEADING = 0x1A8  # unk1A8, how far the camera turns the pad's directions, 256 for a whole turn
CONTEXT_LOCKS = 0x1B8  # statusBits, a bit for each of the first 512 triangles that nobody can walk on
DIALOG_SIZE, DIALOG_FOCUS, NO_CHOICE = 0x3C, 8 * 0x3C + 0xC, 0xFF  # g_dialogs (include/ui/dialog.h)
CONTEXT_CONTROL_OFF = 0x15  # unk015. userControlOff can stay set when the player is free again
DUEL, DUEL_LOST = 152, 95
DUEL_BLOCKED = 340  # the scripts' variable with the blows that Squall has blocked in it
RESCUE_OFFSET = 1040  # the variables 1040 and 1044 of field 878, how far she is to the right and up
DRAGON, DRAGON_STRIKES = 2, 2  # the actor in field 948, and its animation
MENU_TASKS, MENU_TASK_SIZE, CREW = 0x801FA550, 0x78, 0x44  # D_801FA550, and unk44 and unk47 of the Switch menu's work
TITLE_FIELD = 75  # the intro and Game Over
PARTY, PARTY_LOCK, BATTLE_PARTY = 0xAF4, 0xD22, 0xD38  # in g_gameState (include/gamestate.h)
GAME_STATE_SIZE = 0x13A0  # of g_gameState
BATTLE_CHAR_SIZE = 0x1D0  # g_battleChars (include/battle.h)
ITEMS = 0xB44  # in g_gameState, an item's number and how many, 198 times
CHARACTERS, CHARACTER_SIZE, CHARACTER_EXISTS = 0x490, 0x98, 0x94  # in g_gameState (include/character.h)
MAGIC, COMMANDS, ABILITIES, JUNCTIONED_GFS = 0x10, 0x50, 0x54, 0x58  # in a character
REFINED = {("f_mag_rf", 111): 3, ("i_mag_rf", 111): 6, ("t_mag_rf", 110): 8}  # the magic that comes of an item: Firaga, Blizzaga, Thundara
GF_ID = 64  # of the first Guardian Force, among the spells
HP_J, STR_J = 1, 2
EXP = 4  # in a character's data
LEARN = "hp_j str_j f_mag_rf t_mag_rf str_20 str_40 str_60 hp_20 hp_40 hp_80 vit_j str_bonus hp_bonus spd_j mag_j vit_20 vit_40 spr_j mag_20 mag_40".split()
ABILITIES_WANTED = "str_60 str_40 str_20 hp_80 hp_40 hp_20 vit_60 vit_40 vit_20 mag_40 mag_20".split()
MENU_ABILITIES = range(92, 116)  # in the main menu's Ability line
MEMBER_ABILITIES = range(39, 78)  # Str+20% and the like, which take one of a member's slots, of all in include/ability.h
STAT_BONUSES, STRONG, STRONG_HP = 0x0A, (100, 120, 100, 120, 20), 4000  # there, Str, Vit, Mag, Spr and Spd, for "strong"
EQUIP = (21, 22, 23)  # GF, Draw and Item, as commands of a character. 20 is Magic
POTION, HI_POTION, MEGA_POTION, PHOENIX_DOWN, G_RETURNER = 1, 3, 6, 7, 39
STATUS, SILENCED = 0x96, 0x10  # in a character's data (include/status.h)
AILMENTS = {11: 0x02, 12: 0x04, 13: 0x08, 14: 0x10, 15: 0x40, 16: 0x5E}  # Antidote, Soft, Eye Drops, Echo Screen, Holy Water and Remedy
TENT, CURAGA = 33, 23  # an item and a spell
SHOP_PAGE = 8  # rows of the shop's list
MENU_ARGS, ALLOW_SAVE = 0xE31, 1  # g_gameState.fieldVars.menuArgs, and its bit for standing at a save point
ITEM_PAGE = 11  # rows of the menu's list of items
GFS, GF_SIZE, GF_EXISTS, GF_HP, GF_KNOWN, GF_LEARNING = 0x50, 0x44, 0x11, 0x12, 0x14, 0x40  # in g_gameState
BATTLE_CHAR_SIZE, BATTLE_CHAR_HP = 0x1D0, 0x172  # in g_battleChars
GF_LEVELS, GF_LEVELS_SIZE = 0x618 + 8, 12  # in g_battleChars
KERNEL_GFS, KERNEL_GF_SIZE, KERNEL_GF_ABILITIES = 0xF78, 132, 0x1C  # in g_kernel: what each can learn, 21 times a level, what comes first, and which
FIELD_SHIFTS = {b"cdrom:\\SLUS_009.08": 4200, b"cdrom:\\SLUS_009.09": 6896, b"cdrom:\\SLUS_009.10": -2688}  # discs 2 to 4, see shift_field
GIL = 0xB0C  # in g_gameState
KEPT_GIL, CAR_GONE = 4000, 3000  # by "buy most": the hired car in Esthar costs 3500, and from that point of the story on nobody needs it
COUNTDOWN = 0xCD4  # in g_gameState, in seconds
SCRIPT_VARIABLES = 0xD60  # in g_gameState, the field scripts' variables
LOCK_DIGIT, LOCK_PRESSED, LOCK_CODES, LOCK_DOWN = 1033, 1036, 1038, 1041  # those of the locks in fields 902 and 903
BATTLE_FLAGS, BATTLE_RESULT, GAME_OVER = 2, 7, 1  # in g_battleConfig (include/battle.h)
WORLD_VEHICLE, GARDEN = 0x800C4D38, 0x30  # what the party goes in: 0x30 to 0x32 the Garden, a chocobo and the Ragnarok, 0x20 to 0x28 a car
WORLD_SLOTS, WORLD_SLOT_SIZE, WORLD_SLOT_COUNT, MODELS = 0x800DBFB8, 40, 8, {"garden": 0x40, "ragnarok": 1}  # D_800DBFB8, SlotEntry, its marker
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


def ability_numbers():
    with open(os.path.join(ROOT, "include", "ability.h")) as f:
        return {n.lower(): int(i) for n, i in re.findall(r"ABILITY_(\w+)\s*= (\d+)", f.read())}


def buttons(text):
    try:
        return sum(BUTTONS[b] for b in text.split("+"))
    except KeyError as e:
        raise Stop("no button %s" % e)


def holds(triangle, x, y):
    ends = zip(triangle, triangle[1:] + triangle[:1])
    sides = [(b[0] - a[0]) * (y - a[1]) - (b[1] - a[1]) * (x - a[0]) for a, b in ends]
    return min(sides) >= 0 or max(sides) <= 0


def shift_field(at, cue):
    """The PS1's own field program on discs 2 to 4 has tables of rooms and movies of another size, so all that is behind them is
    somewhere else than on disc 1. The port runs disc 1's program with every disc."""
    with open(cue) as f:
        image = os.path.join(os.path.dirname(cue), re.search(r'FILE "(.+?)"', f.read())[1])
    with open(image, "rb") as f:
        head = f.read(200000)
    shift = next((by for name, by in FIELD_SHIFTS.items() if name in head), 0)
    with open(os.path.join(ROOT, "config", "symbols.field.txt")) as f:
        names = re.findall(r"^(\w+) = 0x", f.read(), re.M)
    end = at["g_movieTable"]
    for name in names:
        if at.get(name, 0) > end:
            at[name] += shift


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


def crosses(a, b, line):
    """Whether the way from a to b goes over a line, given as x0, y0, x1, y1."""
    c, d = line[:2], line[2:]

    def side(p, q, r):
        return (q[0] - p[0]) * (r[1] - p[1]) - (q[1] - p[1]) * (r[0] - p[0]) > 0

    return side(a, b, c) != side(a, b, d) and side(c, d, a) != side(c, d, b)


class WorldMap:
    """Where one can walk, drive or fly the Garden on the world map, from the triangles of wmx.obj (include/world.h): 32 by
    24 segments of 4 by 4 blocks, 2048 wide each. The sections behind those take their places later in the story and
    are not looked at."""
    FILE = os.path.join(ROOT, "rom", "SLUS-00892", "data", "eng", "world", "dat", "wmx.obj")
    FLAGS = {"foot": 0x80, "car": 0x40, "garden": 0x20}  # PolygonWalkabilityFlag
    BRIDGE = -24000, 3300, 50000, 5900  # the railway over the sea, which isn't in the map's triangles
    CELL = 256
    WIDTH, HEIGHT = 32 * 8192 // CELL, 24 * 8192 // CELL

    def __init__(self, way):
        self.flag, self.blocks, self.costs, self.land = self.FLAGS[way], {}, {}, set()
        try:
            self.file = open(self.FILE, "rb")
        except FileNotFoundError:
            raise Stop("no %s: make extract" % self.FILE)

    def cell(self, x, y):
        return int(x + 131072) // self.CELL % self.WIDTH, int(98304 - y) // self.CELL % self.HEIGHT

    def place(self, cell):
        return cell[0] * self.CELL + self.CELL / 2 - 131072, 98304 - cell[1] * self.CELL - self.CELL / 2

    def block(self, x, y):
        """The middles of a block's 8 by 8 cells that lie in a triangle one can go over."""
        segment = (y // 4 * 32 + x // 4) * 0x9000
        self.file.seek(segment)
        data = self.file.read(0x9000)
        at = struct.unpack_from("<I", data, 4 + (y % 4 * 4 + x % 4) * 4)[0] & ~3
        count, corners, free, cliffs = data[at], data[at + 1], set(), set()
        corner = [struct.unpack_from("<hhh", data, at + 4 + count * 16 + i * 8) for i in range(corners)]
        for i in range(count):
            triangle = data[at + 4 + i * 16:at + 20 + i * 16]
            if triangle[15] & self.flag:
                t = [(corner[c][0], -corner[c][2]) for c in triangle[:3]]
                inside = [c for c in ((u, v) for u in range(8) for v in range(8)) if holds(t, c[0] * 256 + 128, c[1] * 256 + 128)]
                free.update(inside)
                if triangle[15] & self.FLAGS["foot"]:
                    self.land.update((x * 8 + u, y * 8 + v) for u, v in inside)
            elif self.flag == self.FLAGS["garden"]:
                # A cliff can be narrower than a cell, and the Garden is wide.
                t = [(corner[c][0], -corner[c][2]) for c in triangle[:3]]
                for (u, v), (x1, y1) in zip(t, t[1:] + t[:1]):
                    steps = int(math.dist((u, v), (x1, y1)) // 128) + 1
                    cliffs.update((int((u + (x1 - u) * k / steps) // 256), int((v + (y1 - v) * k / steps) // 256)) for k in range(steps + 1))
        return free - cliffs

    def free(self, cell):
        x, y = cell[0] % self.WIDTH, cell[1] % self.HEIGHT
        if self.flag == self.FLAGS["garden"]:
            u, v = self.place((x, y))
            if self.BRIDGE[0] < u < self.BRIDGE[2] and self.BRIDGE[1] < v < self.BRIDGE[3]:
                return False
        key = x // 8, y // 8
        if key not in self.blocks:
            self.blocks[key] = self.block(*key)
        return (x % 8, y % 8) in self.blocks[key]

    def cost(self, cell):
        """Of a step onto the cell: more beside what is in the way."""
        side = (-3, 0, 3) if self.flag == self.FLAGS["garden"] else (-1, 0, 1)  # the Garden takes wide turns
        if cell not in self.costs:
            near = sum(1 for u in side for v in side if not self.free((cell[0] + u, cell[1] + v)))
            self.costs[cell] = 1 + near if self.free(cell) else 200
            if self.flag == self.FLAGS["garden"] and (cell[0] % self.WIDTH, cell[1] % self.HEIGHT) in self.land:
                self.costs[cell] += 15  # it can't get up every shore
        return self.costs[cell]

    def far(self, a, b):
        """In cells. The map has no edge."""
        return math.hypot(*(min(abs(u - v), size - abs(u - v)) for u, v, size in zip(a, b, (self.WIDTH, self.HEIGHT))))

    def path(self, a, b):
        """Places on the way, some 1500 apart and at its bends."""
        start, end = self.cell(*a), self.cell(*b)
        queue, came, done = [(0, 0, start, None)], {}, False
        while queue and not done:
            _, so_far, cell, last = heapq.heappop(queue)
            if cell in came:
                continue
            came[cell] = last
            done = cell == end
            for u, v in ((1, 0), (0, 1), (-1, 0), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
                near = (cell[0] + u) % self.WIDTH, (cell[1] + v) % self.HEIGHT
                if near not in came:
                    cost = so_far + self.cost(near) * math.hypot(u, v)
                    heapq.heappush(queue, (cost + 2 * self.far(near, end), cost, near, cell))
        cells = []
        while end:
            cells.append(end)
            end = came[end]
        cells.reverse()
        way, last = [], 0
        for i in range(1, len(cells) - 1):
            back, ahead = cells[max(i - 2, 0)], cells[min(i + 2, len(cells) - 1)]
            bend = (cells[i][0] - back[0], cells[i][1] - back[1]) != (ahead[0] - cells[i][0], ahead[1] - cells[i][1])
            if i - last >= 6 or bend and i - last >= 3:
                way.append(self.place(cells[i]))
                last = i
        return way + [b]


class Game:
    def __init__(self, args):
        self.at = symbols()
        self.out = os.path.abspath(args.out)
        self.vblank = 0
        self.battles, self.draws = "none", 0
        self.flee = False
        self.ps1 = args.emulator
        if self.ps1:
            shift_field(self.at, args.disc[0])
        self.window = None
        self.arrived = lambda: False
        self.line_now, self.battles_line = ("", 0, ""), ""
        self.came, self.kept = None, {}
        self.defenders = []  # characters who get the magic for defence
        self.spells = []  # to cast instead of an attack
        self.wanted = []  # a monster to draw from, and spells
        self.equipment = {None: EQUIP}  # by character, and for the others
        self.height = None  # of the exit that the player is on the way to: stairs can pass above and below it
        self.sold = 0  # in the shop, which writes it down only when one leaves
        self.autosave = args.autosave
        self.signs = args.signs or ("3ds" if args.azahar else "ps1")
        self.extras = False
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
        self.states = open(args.states, "w") if args.states else None

    def start_host(self, args):
        for card in ("bu00", "bu10"):
            shutil.rmtree(os.path.join(self.out, card), ignore_errors=True)
        for name in ("sets.txt", "sets.new"):
            if os.path.exists(os.path.join(self.out, name)):
                os.remove(os.path.join(self.out, name))
        if args.card:
            shutil.copytree(args.card, os.path.join(self.out, "bu00"))
        self.start_autosaves(args, self.out)
        orders, self.orders = os.pipe()
        self.answers, answers = os.pipe()
        command = [os.path.abspath(args.program), "--psxrel", os.path.abspath(args.psxrel), "--software", "--remote",
                   "%d:%d" % (orders, answers)]
        for disc in args.disc:
            command += ["--disc", os.path.abspath(disc)]
        if args.scenario:
            command += ["--scenario", os.path.abspath(args.scenario)]
        if args.signs:
            command += ["--signs", args.signs]
        if args.autosave:
            command += ["--autosave", "--autosave-ram", "autosaves"]
        if args.screens:
            command += ["--screens", args.screens]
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
            disc=[os.path.abspath(disc) for disc in args.disc], program=os.path.join(ROOT, "build", "port", "3ds", "ff8.3dsx"),
            out=self.out, data=[], scenario=args.scenario, replay=None, frames=0, renderer="vulkan", azahar=azahar.AZAHAR)
        user = os.path.join(self.out, "user")
        folder = azahar.make_sd_card(options, user)
        with open(os.path.join(folder, "remote.txt"), "w") as f:
            f.write("127.0.0.1:%d\n" % server.getsockname()[1])
        if args.card:
            shutil.copytree(args.card, os.path.join(folder, "bu00"))
        self.start_autosaves(args, folder)
        if args.autosave or args.signs:
            with open(os.path.join(folder, "run.txt"), "w") as f:
                f.write("--autosave\n" * args.autosave + "--signs %s\n" % args.signs * bool(args.signs))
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
                 os.path.abspath(args.disc[0]), "-run", "-dofile", os.path.join(ROOT, "port", "tools", "play_emu.lua")],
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

    def autosaved(self, route):
        """The lines done before the last autosave, which the hand is on after a lost battle. 0 without one."""
        listed = os.path.join(self.out, "autosaves", "list")
        if not self.autosave or not os.path.exists(listed):
            return 0
        with open(listed) as f:
            _, room, at, battles = f.read().splitlines()[-1].split("\t")
        name, line = at.rsplit("@", 1)
        if int(room) != self.field() or name != route:
            return 0
        if battles:
            do(self, battles)
        return int(line) - 1

    def keep_autosaves(self):
        """Copy the new ones, and note where in the route the player came through the door."""
        now = self.mode(), self.field()
        if now != self.came and (now[0] in (MODES["field"], MODES["world"]) or not self.came):  # coming back from a battle isn't a door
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

    def write(self, addr, data):
        self.order("write %x %s" % (addr, data.hex()))

    def value(self, name, fmt):
        return self.read(self.at[name], fmt)[0]

    def frame(self, name):
        self.save_picture("frame", name)
        if self.window:
            self.window(os.path.join(self.out, name + ".window.png"))

    def lower(self, name, which="lower"):
        if self.window:
            return self.frame(name)
        self.order(which)  # which has it drawn from here on
        self.answers.read(3 * operator.mul(*map(int, self.answer().split()[1:3])))
        self.run(8)
        self.save_picture(which, name + "." + which)

    def picture(self, order):
        """Its width and height, and 3 bytes for each pixel."""
        self.order(order)
        width, height, size = map(int, (self.answer().split()[1:] + ["3"])[:3])
        pixels = self.answers.read(width * height * size)
        if size == 2:
            colours = struct.unpack("<%dH" % (width * height), pixels)
            pixels = bytes((c >> shift & 31) << 3 for c in colours for shift in (0, 5, 10))
        return width, height, pixels

    def save_picture(self, order, name):
        width, height, pixels = self.picture(order)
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

    def exits(self, heights=False):
        info, out = self.value("g_curFieldInfo", "I"), []
        for i in range(GATEWAY_COUNT):
            x0, y0, z0, x1, y1, z1, _, _, triangle, field = self.read(info + GATEWAYS + i * GATEWAY_SIZE, "6h2h2H")
            if field not in UNUSED and triangle != 0xFFFF:
                out.append((field, (x0, y0, x1, y1)) + (((z0 + z1) / 2,) if heights else ()))
        return out

    def line(self, i):
        if i >= self.value("g_fieldLineCount", "B"):
            raise Stop("field %d has no line %d" % (self.field(), i))
        x0, y0, _, x1, y1, _ = self.read(self.value("g_fieldLines", "I") + i * LINE_SIZE + LINE_POINTS, "6h")
        return x0, y0, x1, y1

    def mesh(self):
        """The corners of the walkmesh's triangles, and the triangle on each side of them."""
        corners, links = self.value("g_fieldWalkmeshVerts", "I"), self.value("g_fieldWalkmeshAdjacency", "I")
        for _ in range(100):  # the room may only just have come
            count = self.triangles()
            if count or self.mode() != MODES["field"]:
                break
            self.hold(0, 2)
        if not count:
            raise Stop("no walkmesh")
        flat, near = self.read(corners, "%dh" % (count * 12)), self.read(links, "%dh" % (count * 3))
        heights = [sum(flat[i * 12 + 2:i * 12 + 12:4]) / 3 for i in range(count)]
        return [[flat[i * 12 + c * 4:i * 12 + c * 4 + 2] for c in range(3)] for i in range(count)], near, heights

    def path(self, x, y, avoid=()):
        """Points on the way to the place, or to the nearest one that can be reached. Not through an exit, over a line of the
        scripts, which can be a way out too, or by the places to avoid, if possible."""
        triangles, near, heights = self.mesh()
        count = len(triangles)
        middle = [(sum(p[0] for p in t) / 3, sum(p[1] for p in t) / 3) for t in triangles]

        start = self.read(self.player() + ACTOR_TRIANGLE, "H")[0]
        if start >= count:
            raise Stop("the player isn't on the walkmesh")
        others = self.others()
        bits = self.read(self.at["g_fieldContext"] + CONTEXT_LOCKS, "64B")
        locked = {i for i in range(min(count, 512)) if bits[i // 8] >> i % 8 & 1}
        exits = [line for _, line in self.exits()]
        lines = [self.line(i) for i in range(self.value("g_fieldLineCount", "B"))]
        queue, seen, best = [(0, start, self.place(), ())], set(), (math.inf, ())
        while queue:
            so_far, i, at, way = heapq.heappop(queue)
            if i in seen:
                continue
            seen.add(i)
            off = 0 if self.height is None else max(0, abs(heights[i] - self.height) - 300)
            if holds(triangles[i], x, y) and not off:
                return way + ((x, y),)
            best = min(best, (math.dist(middle[i], (x, y)) + off, way + (middle[i],)))
            for side in range(3):
                j = near[i * 3 + side]
                if 0 <= j < count and j not in seen:
                    a, b = triangles[i][side], triangles[i][(side + 1) % 3]
                    for share in (0.5, 0.15, 0.85, 0.5):
                        door = a[0] + (b[0] - a[0]) * share, a[1] + (b[1] - a[1]) * share
                        leaves = any(crosses(at, door, line) for line in exits)
                        if not leaves:
                            break
                    cost = 5000 if leaves else 0
                    cost += 1500 if any(crosses(at, door, line) for line in lines) else 0
                    cost += 200 if math.dist(a, b) < 60 else 0
                    cost += 20000 if j in locked else 0  # a script may open it as the player comes near
                    cost += 5000 if any(math.dist(door, spot) < 150 for spot in avoid) else 0
                    cost += 600 if any(math.dist(door, other) < 110 for other in others) else 0
                    heapq.heappush(queue, (so_far + math.dist(at, door) + cost, j, door, way + (door,)))
        return best[1]

    def way(self, dx, dy):
        """The buttons for a direction in the field's axes."""
        turn = self.read(self.at["g_fieldContext"] + CONTEXT_HEADING, "B")[0] * 360 / 256 + 180
        want = math.degrees(math.atan2(dy, dx)) - turn
        return buttons(min(WAYS, key=lambda w: abs((w[1] - want + 180) % 360 - 180))[0])

    def wait_free(self, x, y):
        """Wait until the player can move, which a scene can take a while to allow. Tries steps towards the place, as
        a door may be just behind, and later the other ways too."""
        field = self.field()
        for i in range(40):
            u, v = self.place()
            held = self.way(x - u, y - v) if i < 10 else buttons(WAYS[i % 4 * 2][0])
            self.hold(held | BUTTONS["triangle"], 8)
            self.hold(0, 4)
            if self.field() != field or self.fighting() or math.dist((u, v), self.place()) > 8:
                return
        raise Stop("the player can't move in field %d" % field)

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

    def held(self):
        """Whether a scene or a talk holds the player."""
        for _ in range(3):
            self.hold(0, 5)
            if self.read(self.at["g_fieldContext"] + CONTEXT_CONTROL_OFF, "B")[0]:
                return True
        return False

    def left(self, field):
        """Whether the way has ended, in another room, a battle, on the world map, or on another floor of the same room (arrived)."""
        return self.field() != field or self.mode() != MODES["field"] or self.arrived()

    def straight(self, x, y, near):
        """Walk in a straight line until within near of the place, or stuck, or in another field. Returns False
        when a scene holds the player."""
        field, best, stuck = self.field(), math.inf, 0
        while stuck < 30 and not self.left(field):
            u, v = self.place()
            left = math.dist((x, y), (u, v))
            if left < near:
                break
            stuck = 0 if left < best - 2 else stuck + 1
            best = min(best, left)
            if stuck == 15:
                try:
                    self.wait_free(x, y)
                except Stop:
                    return False
            self.hold(self.way(x - u, y - v) | (BUTTONS["triangle"] if left < 150 else 0), 2)
        self.hold(0, 1)
        return True

    def walk(self, x, y):
        field = self.field()
        for tries in range(240):  # until the player moves, the room may not be there yet, or a scene goes on
            u, v = self.place()
            try:
                a, b = self.path(x, y)[0]
                # Somebody may stand right in front of the player, so later the other ways too.
                self.hold(self.way(a - u, b - v) if tries < 60 else buttons(WAYS[tries // 10 % 4 * 2][0]), 2)
            except Stop:
                if tries == 239:
                    raise
                self.hold(0, 2)
                continue
            if self.left(field) or math.dist((u, v), self.place()) > 4:
                break
        else:
            raise Stop("the player can't move in field %d" % field)
        # First round the corners that the player gets caught on, then another way, as a car is wider than a person, and
        # at last straight on past somebody.
        avoid = []
        for near, skip in ((70, False), (20, False), (70, False), (70, False), (70, True)):
            if self.left(field):
                return
            way = self.path(x, y, avoid)
            for i, point in enumerate(way):
                free = self.straight(*point, 35 if i == len(way) - 1 else near)
                if not free or self.left(field):
                    return
                if not skip and math.dist(self.place(), point) > 100:
                    if near == 20 or avoid:
                        avoid.append(point)
                    break
            else:
                break
        u, v = self.place()
        for _ in range(45 if any(crosses((u, v), (x, y), line) for _, line in self.exits()) else 0):
            if self.left(field):
                break
            self.hold(self.way(x - u, y - v), 2)  # the place is behind an exit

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
        self.stepped = False
        try:
            self.walk(x - nx / length * 90, y - ny / length * 90)
        except Stop:
            if not self.left(field):
                raise  # otherwise a battle has just taken the room's place in memory
        for _ in range(45):
            if self.left(field):
                break
            self.stepped = True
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

    def story(self):
        return self.read(self.at["g_gameState"] + SCRIPT_VARIABLES + 256, "H")[0]

    def question(self):
        """The first answer's line and the hand's of the question that waits for an answer, or None."""
        dialogs = self.at["g_dialogs"]
        focus = self.read(dialogs + DIALOG_FOCUS, "b")[0]
        if not 0 <= focus < 8:
            return None
        window = bytes(self.read(dialogs + focus * DIALOG_SIZE, "%dB" % DIALOG_SIZE))
        opened, done, first, hand = struct.unpack_from("<h", window, 0x1C)[0], window[0x28], window[0x29], window[0x2B]
        return (first, hand) if first != NO_CHOICE and done and opened == 0x1000 and not window[0x19] else None

    def ask(self, row, times):
        for _ in range(times):
            asked = self.question()
            if asked:
                break
            tap(self, BUTTONS["cross"], 1, self.question)
        else:
            raise Stop("there is no question")
        for _ in range(20):
            asked = self.question()
            if not asked:
                raise Stop("the question is gone")
            if asked[1] - asked[0] == row:
                tap(self, BUTTONS["cross"], 1)
                self.hold(0, 20)
                return
            tap(self, BUTTONS["down" if asked[1] - asked[0] < row else "up"], 1)
        raise Stop("the hand doesn't get to row %d" % row)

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

    def ails(self, character, what):
        return self.read(self.at["g_gameState"] + CHARACTERS + character * CHARACTER_SIZE + STATUS, "H")[0] & what

    def party_hurt(self):
        """Whether somebody of the party has less than half their HP."""
        got = [self.read(self.at["g_battleChars"] + i * BATTLE_CHAR_SIZE + BATTLE_CHAR_HP, "2h") for i in range(3)]
        return any(now * 2 < most for now, most in got if 0 < most < 10000)

    def item_row(self, item):
        """The row of an item in the menu's list, or None when there is none."""
        stock = self.read(self.at["g_gameState"] + ITEMS, "396B")
        rows = [i for i in range(198) if stock[i * 2] == item and stock[i * 2 + 1]]
        return rows[0] if rows else None

    def item_hand(self, row, back=False):
        """Move the hand from the list's first row to that one, or back."""
        for _ in range(row // ITEM_PAGE):
            tap(self, BUTTONS["left" if back else "right"], 1)
            self.hold(0, 30)
        tap(self, BUTTONS["up" if back else "down"], row % ITEM_PAGE)

    def item_done(self, item, row):
        """Back from choosing whom to use it on to the list's first row. After the last one of them the menu goes to the list by itself."""
        if self.item_row(item) == row:
            tap(self, BUTTONS["triangle"], 1)
            self.hold(0, 30)
        self.item_hand(row, back=True)

    def use_item(self, item):
        """From the menu, one that needs nobody to use it on, such as the Magical Lamp."""
        row = self.item_row(item)
        if row is None:
            raise Stop("no item %d" % item)
        self.open_menu()
        for button, wait in (("down", 20), ("cross", 100)):
            tap(self, BUTTONS[button], 1)
            self.hold(0, wait)
        self.item_hand(row)
        for wait in (60, 60):
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, wait)
        self.frame("item-%d" % item)

    def knocked_out_gfs(self):
        gfs = [self.read(self.at["g_gameState"] + GFS + i * GF_SIZE, "%dB" % GF_SIZE) for i in range(16)]
        return sum(1 for gf in gfs if gf[GF_EXISTS] & 1 and not gf[GF_HP] | gf[GF_HP + 1] << 8)

    def heal(self):
        """In the menu, wake the GFs with G-Returners, which a Tent doesn't do, then use Phoenix Downs, Potions, Hi-Potions
        and Mega-Potions on the party until everyone's HP is full or none is left."""
        mode, state = self.mode(), self.at["g_gameState"]
        save_point = self.read(state + MENU_ARGS, "B")[0] & ALLOW_SAVE
        exists = state + CHARACTERS + CHARACTER_EXISTS
        present = [c for c in range(8) if self.read(exists + c * CHARACTER_SIZE, "H")[0] & 1]
        party = [c for c in self.read(state + PARTY, "3B") if c in present]  # Laguna's take the places of others
        if self.read(state + PARTY_LOCK, "B")[0] & 1:
            present = sorted(party)
        for _ in range(8):  # a room may not let the menu open yet
            tap(self, BUTTONS["circle"], 1)
            self.hold(0, 60)
            if self.mode() == MODES["menu"]:
                break
        self.await_("the mode", self.mode, MODES["menu"], 300)
        self.hold(0, 150)
        tap(self, BUTTONS["down"], 1)
        tap(self, BUTTONS["cross"], 1)
        self.hold(0, 100)
        row = self.item_row(TENT)
        if row is not None and (mode == MODES["world"] or save_point) and self.party_hurt():
            self.item_hand(row)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 30)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 100)
            self.frame("tent")
            self.item_hand(self.item_row(TENT) or row, back=True)
        for _ in range(self.knocked_out_gfs()):
            row = self.item_row(G_RETURNER)
            if row is None:
                break
            self.item_hand(row)
            tap(self, BUTTONS["cross"], 1)  # the cursor starts on a GF who is knocked out
            self.hold(0, 30)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 40)
            self.item_done(G_RETURNER, row)
        healer = self.healer(party)
        for item, wanted in ((PHOENIX_DOWN, lambda c: not self.health(c)), *((i, lambda c, what=what: self.ails(c, what)) for i, what in AILMENTS.items()), (POTION, self.health), (HI_POTION, self.health)):
            if healer is not None and item in (POTION, HI_POTION):
                break
            for character in filter(wanted, party):
                row = self.item_row(item)
                if row is None:
                    continue
                self.item_hand(row)
                tap(self, BUTTONS["cross"], 1)
                self.hold(0, 30)
                if item != PHOENIX_DOWN:  # the cursor starts on somebody who is knocked out for the other
                    tap(self, BUTTONS["down"], present.index(character))
                before = -1
                while self.health(character) != before:
                    before = self.health(character)
                    tap(self, BUTTONS["cross"], 1)
                    self.hold(0, 40)
                    if item == PHOENIX_DOWN or item in AILMENTS or self.item_row(item) != row:
                        break
                self.item_done(item, row)
        row, before = self.item_row(MEGA_POTION), None
        if row is not None and healer is None:
            self.item_hand(row)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 30)
            while before != (before := [self.health(c) for c in party]):
                tap(self, BUTTONS["cross"], 1)
                self.hold(0, 40)
        for _ in range(4):
            if self.mode() != MODES["menu"]:
                break
            tap(self, BUTTONS["triangle"], 1)
            self.hold(0, 60)
        self.win()  # a battle can begin as soon as the menu is closed
        self.await_("the mode", self.mode, mode, 300)
        self.hold(0, 20)
        if healer is not None:
            self.cast_curaga(party, present)

    def magic_of(self, character):
        """Spells and how many of each, in the menu's order."""
        stock = self.read(self.at["g_gameState"] + CHARACTERS + character * CHARACTER_SIZE + MAGIC, "64B")
        return list(zip(stock[::2], stock[1::2]))

    def healer(self, party):
        """Who of the party has the most Curaga, or None."""
        return max((c for c in party if dict(self.magic_of(c)).get(CURAGA) and not self.ails(c, SILENCED | 0x04)), key=lambda c: dict(self.magic_of(c))[CURAGA], default=None)

    def cast_curaga(self, party, present):
        """From the menu, on each of the party until their HP doesn't rise any more. On full HP it takes no magic."""
        alive = [c for c in party if self.health(c) and not self.ails(c, 0x44)]  # it hurts a zombie
        healer = self.healer(alive)
        if healer is None:
            return
        slot = [spell for spell, _ in self.magic_of(healer)].index(CURAGA)
        row = [c for c in self.read(self.at["g_gameState"] + PARTY, "3B") if c in present].index(healer)
        self.open_menu()
        for button, times, wait in (("down", 2, 20), ("cross", 1, 60), ("down", row, 20), ("cross", 1, 100), ("cross", 1, 60),
                                    ("right", slot // 4, 40), ("down", slot % 4, 20), ("cross", 1, 60)):
            for _ in range(times):
                tap(self, BUTTONS[button], 1)
                self.hold(0, wait)
        at = 0
        for character in sorted(alive):
            tap(self, BUTTONS["down"], present.index(character) - at)
            at = present.index(character)
            before = -1
            while self.health(character) != before:
                before = self.health(character)
                tap(self, BUTTONS["cross"], 1)
                self.hold(0, 40)
        self.back()
        self.hold(0, 60)

    def saves(self):
        """What is on the host's memory card, to see whether it changes. The others write theirs elsewhere."""
        folder = os.path.join(self.out, "bu00")
        if self.ps1 or self.window or not os.path.isdir(folder):
            return None
        out = {}
        for name in os.listdir(folder):
            with open(os.path.join(folder, name), "rb") as f:
                out[name] = f.read()
        return out

    def save(self, name):
        mode, before = self.mode(), self.saves()
        tap(self, BUTTONS["circle"], 1)
        self.await_("the mode", self.mode, MODES["menu"], 300)
        self.hold(0, 150)
        tap(self, BUTTONS["up"], 1)  # to Save, the last one
        self.hold(0, 20)
        for wait in (200, 200, 60):  # the menu, the slot and the block
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, wait)
        tap(self, BUTTONS["up"], 1)
        self.hold(0, 20)
        tap(self, BUTTONS["cross"], 1)
        self.hold(0, 250)
        if name:
            self.frame(name)
        if before is not None and self.saves() == before:
            raise Stop("nothing has been saved")
        self.back()
        self.await_("the mode", self.mode, mode, 300)
        self.hold(0, 100)

    def learnable(self, gf):
        """What a Guardian Force knows, and the abilities in the menu's list to learn from, by number (func_800369CC)."""
        at = self.at["g_gameState"] + GFS + gf * GF_SIZE
        bits = self.read(at + GF_KNOWN, "16B")
        known = {i for i in range(128) if bits[i // 8] >> i % 8 & 1}
        level = self.read(self.at["g_battleChars"] + GF_LEVELS + gf * GF_LEVELS_SIZE, "B")[0]
        slots = self.read(self.at["g_kernel"] + KERNEL_GFS + gf * KERNEL_GF_SIZE + KERNEL_GF_ABILITIES, "84B")
        slots = [slots[i:i + 3] for i in range(0, 84, 4)]
        rows = set(known)
        for need, _, ability in slots:
            if need <= level or 101 <= need < 122 and slots[need - 101][2] in known:
                rows.add(ability)
        return known, sorted(rows)

    def open_menu(self):
        for _ in range(8):  # a room may not let it open yet
            tap(self, BUTTONS["circle"], 1)
            self.hold(0, 60)
            if self.mode() == MODES["menu"]:
                break
        self.await_("the mode", self.mode, MODES["menu"], 300)
        self.hold(0, 150)

    def held_forces(self):
        """The Guardian Forces of each character, a bit for each."""
        return [self.read(self.at["g_gameState"] + CHARACTERS + i * CHARACTER_SIZE + JUNCTIONED_GFS, "H")[0] for i in range(8)]

    def take_off(self, row, place):
        """The Guardian Force in that place of the list, from the member in that row."""
        self.open_menu()
        for button, times, wait in (("cross", 1, 60), ("down", row, 40), ("cross", 1, 100), ("cross", 2, 60), ("down", place, 40),
                                    ("cross", 1, 60)):
            tap(self, BUTTONS[button], times)
            self.hold(0, wait)
        self.back()
        self.hold(0, 60)

    def share(self, party, have, knows):
        """Who of the party should have which Guardian Forces. Squall gets the best for HP and Str, then the others one for HP,
        the least experienced first, and the rest go to whoever lacks what they have. Takes off those that are somewhere else."""
        state, inside = self.at["g_gameState"], [who for _, who in party]
        holds = self.held_forces()
        left = [gf for gf in have if not any(h >> gf & 1 for i, h in enumerate(holds) if i not in inside)]
        exp = lambda who: self.read(state + CHARACTERS + who * CHARACTER_SIZE + EXP, "I")[0]
        order, gets = sorted(inside, key=lambda who: (who != 0, exp(who))), {who: [] for who in inside}
        hp, strength = (lambda gf: HP_J in knows[gf]), (lambda gf: STR_J in knows[gf])
        for who in order[:len(left)]:
            best = max(left, key=(lambda gf: hp(gf) + strength(gf)) if who == 0 else (lambda gf: (hp(gf), strength(gf))))
            gets[who].append(best)
            left.remove(best)
        for gf in left:  # to the most experienced who lacks what it has, or else to whoever has fewest
            adds = lambda who: sum(does(gf) and not any(map(does, gets[who])) for does in (hp, strength))
            gets[max(inside, key=lambda who: (adds(who), -len(gets[who]), exp(who)))].append(gf)
        for row, who in party:
            for gf in have:
                if holds[who] >> gf & 1 and gf not in gets[who]:
                    self.take_off(row, have.index(gf))
        return gets

    def fetch(self, party, have):
        """Take the Guardian Forces from those who aren't in the party, by exchanging junctions with somebody who has none."""
        characters = self.at["g_gameState"] + CHARACTERS
        inside = [who for _, who in party]
        magic = lambda who: sum(self.read(characters + who * CHARACTER_SIZE + MAGIC, "64B")[1::2])
        for other in sorted((i for i, h in enumerate(self.held_forces()) if h and i not in inside), key=magic):
            holds = self.held_forces()
            row, who = min(party, key=lambda m: bin(holds[m[1]]).count("1"))
            if holds[who] and len(party) > 1 and min(holds[i] for i in inside if i != who) == 0:
                return
            for gf in [gf for gf in have if holds[who] >> gf & 1]:  # the magic goes too, and what is taken off stays here
                self.take_off(row, have.index(gf))
            present = [c for c in range(8) if self.read(characters + c * CHARACTER_SIZE + CHARACTER_EXISTS, "H")[0] & 1]
            place = [c for c in present if c not in inside].index(other)
            for ways in ((), ("right", "cross")):  # where the party can be changed, the hand starts on that
                self.open_menu()
                for button, times, wait in (("down", 6, 40), ("cross", 1, 100), *((b, 1, 60) for b in ways), ("down", row, 40),
                                            ("cross", 1, 60), ("right", 1 + place % 4, 40), ("down", place // 4, 40), ("cross", 1, 80)):
                    tap(self, BUTTONS[button], times)
                    self.hold(0, wait)
                if self.held_forces()[other]:  # it asks, because HP change with the junctions
                    tap(self, BUTTONS["up"], 1)
                    self.hold(0, 40)
                    tap(self, BUTTONS["cross"], 1)
                    self.hold(0, 80)
                self.back()
                self.hold(0, 60)
                if not self.held_forces()[other]:
                    break
            else:
                return  # it isn't allowed here

    def outfit(self):
        state = self.at["g_gameState"]
        party = [(row, who) for row, who in enumerate(self.read(state + PARTY, "3B")) if who < 8]
        have = [i for i in range(16) if self.read(state + GFS + i * GF_SIZE + GF_EXISTS, "B")[0] & 1]
        self.fetch(party, have)
        knows = {gf: self.learnable(gf)[0] for gf in have}
        wanted = self.share(party, have, knows)
        holds = self.held_forces()
        gets = {row: [gf for gf in wanted[who] if not holds[who] >> gf & 1] for row, who in party}
        for row, who in party:
            if not holds[who] and not gets[row]:
                continue
            for gfs in gets[row], []:  # now and then the menu misses a button in the list of commands
                self.open_menu()
                try:
                    self.equip(row, gfs)
                    break
                except Stop:
                    if gfs is not gets[row]:
                        raise
                finally:
                    self.back()
                    self.hold(0, 60)
            self.hold(0, 60)
            self.abilities(row, ABILITIES_WANTED)
        for gf in have:
            self.learn(gf, LEARN)

    def refine(self, name, item, count, who):
        ability, state = ability_numbers()[name], self.at["g_gameState"]
        have = [i for i in range(16) if self.read(state + GFS + i * GF_SIZE + GF_EXISTS, "B")[0] & 1]
        rows = sorted(set().union(*(self.learnable(gf)[0] for gf in have)) & set(MENU_ABILITIES))
        row = self.item_row(item)
        if ability not in rows or row is None or self.read(state + ITEMS + row * 2 + 1, "B")[0] < count:
            return
        present = [c for c in range(8) if self.read(state + CHARACTERS + c * CHARACTER_SIZE + CHARACTER_EXISTS, "H")[0] & 1]
        slots = lambda: self.read(state + CHARACTERS + who * CHARACTER_SIZE + MAGIC, "64B")
        magic = lambda: sum(slots()[1::2])
        made = REFINED.get((name, item))
        if made and (made, 100) in zip(slots()[::2], slots()[1::2]):
            return  # nobody can hold more than 100 of one
        before = magic()

        def press(button, times=1, wait=60):
            tap(self, BUTTONS[button], times)
            self.hold(0, wait)

        self.open_menu()
        press("down", 5)
        press("cross", wait=100)
        press("down", rows.index(ability))
        press("cross", wait=100)
        self.item_hand(row)
        press("cross")
        press("down", present.index(who))
        press("cross")
        press("right", count - 1)
        press("cross", wait=100)
        self.back()
        self.hold(0, 60)
        if magic() == before:
            raise Stop("no magic came of it")

    def abilities(self, row, names):
        def press(button, times=1, wait=40):
            for _ in range(times):
                tap(self, BUTTONS[button], 1)
                self.hold(0, wait)

        numbers, state = ability_numbers(), self.at["g_gameState"]
        who = self.read(state + PARTY, "3B")[row]
        at = state + CHARACTERS + who * CHARACTER_SIZE
        forces, = self.read(at + JUNCTIONED_GFS, "H")
        known = set().union(*(self.learnable(gf)[0] for gf in range(16) if forces >> gf & 1))
        rows = sorted(i for i in known if i in MEMBER_ABILITIES)
        wanted = [numbers[name] for name in names if numbers[name] in rows][:2]
        for _ in range(3):  # now and then the menu misses a button
            now = self.read(at + ABILITIES, "2B")
            if tuple(wanted) == now[:len(wanted)]:
                return
            self.open_menu()
            press("cross", wait=60)
            press("down", row, 20)
            press("cross", wait=100)
            press("left")
            press("cross", wait=60)
            press("down", 3)
            for slot, ability in enumerate(wanted):
                if slot:
                    press("down")
                if ability == now[slot]:
                    continue
                press("cross")
                to = rows.index(ability)
                press("right", to // ITEM_PAGE)
                press("down", to % ITEM_PAGE)
                self.frame("ability-%d-%d" % (row, slot))
                press("cross")
            self.back()
            self.hold(0, 60)
        now = self.read(at + ABILITIES, "2B")
        if tuple(wanted) != now[:len(wanted)]:
            raise Stop("the abilities of member %d are %s, not %s" % (who, now, wanted))

    def learn(self, gf, names):
        numbers = ability_numbers()
        known, rows = self.learnable(gf)
        wanted = [numbers[name] for name in names if numbers[name] in rows and numbers[name] not in known]
        at = self.at["g_gameState"] + GFS + gf * GF_SIZE + GF_LEARNING
        before = self.read(at, "B")[0]
        if not wanted or wanted[0] == before:
            return
        self.open_menu()
        for button, times, wait in (("down", 4, 20), ("cross", 1, 100), ("right", gf % 8, 40), ("down", gf // 8, 40), ("cross", 1, 80), ("cross", 1, 60)):
            tap(self, BUTTONS[button], times)
            self.hold(0, wait)
        now, to = (rows.index(before) if before in rows else 0), rows.index(wanted[0])  # the hand starts on what it is learning
        tap(self, BUTTONS["right" if to // ITEM_PAGE > now // ITEM_PAGE else "left"], abs(to // ITEM_PAGE - now // ITEM_PAGE))
        self.hold(0, 40)
        off = to % ITEM_PAGE - now % ITEM_PAGE
        tap(self, BUTTONS["down" if off > 0 else "up"], abs(off))
        self.hold(0, 20)
        self.frame("learn-%d" % gf)
        tap(self, BUTTONS["cross"], 1)
        self.hold(0, 60)
        self.back()
        self.hold(0, 60)
        if self.read(at, "B")[0] != wanted[0]:
            raise Stop("Guardian Force %d learns %d, not %d" % (gf, self.read(at, "B")[0], wanted[0]))

    def equip(self, row, gfs):
        def press(button, times=1, wait=60):
            for _ in range(times):
                tap(self, BUTTONS[button], 1)
                self.hold(0, wait)

        def member(gf):
            """Who has a Guardian Force, or None."""
            has = [i for i in range(8) if self.read(characters + i * CHARACTER_SIZE + JUNCTIONED_GFS, "H")[0] >> gf & 1]
            return has[0] if has else None

        state = self.at["g_gameState"]
        characters = state + CHARACTERS
        have = [i for i in range(16) if self.read(state + GFS + i * GF_SIZE + GF_EXISTS, "B")[0] & 1]
        free = [gf for gf in gfs if gf in have and member(gf) is None]
        who = self.read(state + PARTY, "3B")[row]
        equipment = self.equipment.get(who, self.equipment[None])
        now, magic = (0, 0, 0), ()
        if who < 8:
            now = self.read(characters + who * CHARACTER_SIZE + COMMANDS, "3B")
            magic = self.read(characters + who * CHARACTER_SIZE + MAGIC, "64B")[1::2]
        press("cross")
        press("down", row, 20)
        press("cross", wait=100)
        if free:
            press("cross", 2)
            at = 0
            for gf in free:
                press("down", have.index(gf) - at, 20)
                press("cross")
                at = have.index(gf)
            press("triangle", 2)
        if any(magic):
            press("right", 2, 20)
            press("cross")  # Auto, and there for attack, magic or defence
            press("right", 2 if who in self.defenders else 0, 20)
            press("cross")
            press("right", 1, 20)
            press("cross")
        elif not free:
            press("left", 1, 20)  # Auto can't be chosen then
            press("cross")
        # The menu goes to the commands by itself after a Guardian Force for somebody without magic.
        at = 0  # in the list of commands, where the hand stays from one slot to the next
        for slot, command in enumerate(equipment):
            if slot:
                press("down", 1, 20)
            if now[slot] != command:
                press("cross")
                to = command - EQUIP[0] + 1  # Magic is the first
                press("down" if to > at else "up", abs(to - at), 20)
                press("cross")
                at = to
        self.frame("equip-%d" % row)
        press("triangle", 2)  # and only now the game writes it down
        for gf in free:
            who = member(gf)
        if who is None or who > 7:
            raise Stop("nobody has the Guardian Forces")
        now = self.read(characters + who * CHARACTER_SIZE + COMMANDS, "3B")
        if now != equipment:
            raise Stop("the commands of member %d are %s" % (who, now))

    def crew(self, wanted):
        def look():
            """Who is in the three places of the party, and in those of the others."""
            for i in range(10):
                them = self.read(MENU_TASKS + i * MENU_TASK_SIZE + CREW, "11B")
                ids = [who for who in them if who != 0xFF]
                if len(ids) > 2 and len(set(ids)) == len(ids) and max(ids) < 8:
                    return them[:3], them[3:]
            raise Stop("the game doesn't ask for a party")

        def point(column, row):
            """Columns 1 to 4 are the others'."""
            for _ in range(12):
                x, y = self.hand()
                at = (0 if x < 200 else 1 + round((x - 208) / 38), round((y - 76) / (50 if x < 200 else 55)))
                if at == (column, row):
                    return
                if (column == 0) != (at[0] == 0) or at[1] == row:
                    tap(self, BUTTONS["left" if column < at[0] else "right"], 1)
                else:
                    tap(self, BUTTONS["up" if row < at[1] else "down"], 1)
                self.hold(0, 20)
            raise Stop("the hand is at %d %d" % self.hand())

        self.hold(0, 100)
        for who in wanted:
            slots, others = look()
            if who in slots:
                continue
            if who not in others:
                raise Stop("character %d isn't there" % who)
            point(0, min(range(3), key=lambda i: (slots[i] != 0xFF, slots[i] in wanted)))
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 30)
            point(1 + others.index(who) % 4, others.index(who) // 4)
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 60)
        if sorted(look()[0]) != sorted(wanted):
            raise Stop("the party is %s" % (look()[0],))
        self.back()

    def strong(self):
        characters = self.at["g_gameState"] + CHARACTERS
        for at in range(characters, characters + 8 * CHARACTER_SIZE, CHARACTER_SIZE):
            if self.read(at + CHARACTER_EXISTS, "H")[0] & 1:
                self.write(at, struct.pack("<2H", STRONG_HP, STRONG_HP))  # now, and what was added to the most
                self.write(at + STAT_BONUSES, bytes(STRONG))

    def buy(self, orders, most=False):
        def press(button, times=1, wait=40):
            for _ in range(times):
                tap(self, BUTTONS[button], 1)
                self.hold(0, wait)

        def stock():
            return sum(self.read(self.at["g_gameState"] + ITEMS, "396B")[1::2])

        def take(count):
            press("cross", wait=60)
            press("up", (count - 1) // 10, 20)
            press("right", (count - 1) % 10, 20)
            press("cross", wait=60)

        if most:
            left, wanted, orders = self.read(self.at["g_gameState"] + GIL, "I")[0] - (KEPT_GIL if self.story() < CAR_GONE else 0), orders, []
            for row, count, price in zip(wanted[::3], wanted[1::3], wanted[2::3]):
                count = max(0, min(count, left // price))
                left -= count * price
                orders += [row, count] if count else []
        before, at = stock(), 0
        press("cross", wait=60)
        for row, count in zip(orders[::2], orders[1::2]):
            pages, rows = row // SHOP_PAGE - at // SHOP_PAGE, row % SHOP_PAGE - at % SHOP_PAGE
            press("right" if pages > 0 else "left", abs(pages))
            press("down" if rows > 0 else "up", abs(rows), 20)
            at = row
            take(count)
        self.back()  # and only now the game writes it down
        self.hold(0, 60)
        more, self.sold = sum(orders[1::2]) - self.sold, 0
        if stock() != before + more:
            raise Stop("%d things more, not %d" % (stock() - before, more))

    def sell(self, orders):
        def press(button, times=1, wait=40):
            for _ in range(times):
                tap(self, BUTTONS[button], 1)
                self.hold(0, wait)

        items, at, self.sold = self.read(self.at["g_gameState"] + ITEMS, "396B"), 0, 0
        rows = list(items[::2])
        press("right")
        press("cross", wait=60)
        for item, count in zip(orders[::2], orders[1::2]):
            if item not in rows:
                continue
            to = rows.index(item)  # eight on each page, and what is sold leaves its row empty
            count = min(count, items[to * 2 + 1])
            self.sold += count
            press("right" if to // 8 > at // 8 else "left", abs(to // 8 - at // 8))
            press("down" if to % 8 > at % 8 else "up", abs(to % 8 - at % 8), 20)
            press("cross", wait=60)
            press("up", (count - 1) // 10, 20)
            press("right", (count - 1) % 10, 20)
            press("cross", wait=60)
            at = to
        press("triangle", wait=60)
        press("left")

    def back(self):
        for tries in range(12):
            if self.mode() not in (MODES["menu"], MODES["script-menu"]):
                return
            if tries == 5 and self.mode() == MODES["menu"]:  # it asks whether to keep junctions that lower somebody's HP
                for button, wait in (("up", 40), ("cross", 80)):
                    tap(self, BUTTONS[button], 1)
                    self.hold(0, wait)
            tap(self, BUTTONS["triangle"], 1)
            self.hold(0, 60)
        raise Stop("the menu doesn't close")

    def loaded(self):
        """Whether the field's or the world map's data is there. The battle results use the same memory."""
        if self.mode() == MODES["world"]:
            return max(map(abs, self.world_place())) < 0x100000
        return self.mode() == MODES["field"] and self.triangles() > 0

    def triangles(self):
        """How many triangles the field's walkmesh has, or 0. Right after a change of rooms the new walkmesh can be there while
        the game still looks for its neighbours where the old room's were."""
        corners = self.value("g_fieldWalkmeshVerts", "I")
        count = (self.value("g_fieldWalkmeshAdjacency", "I") - corners) // 24
        return count if 0 < count < 4096 and self.read(corners - 4, "H")[0] == count else 0

    def win(self):
        """If a battle has started, win it, and go through its results, which show in the next mode."""
        if not self.fighting():
            return False
        if self.battles == "plan":
            fight_by_plan(self, self.draws)
        else:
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

    def back_to(self, x, y):
        """Walk back on the world map, but stop when a battle begins, which is for others to fight."""
        for _ in range(60):
            u, v = self.world_place()
            if math.dist((x, y), (u, v)) < 200:
                return
            for name, _ in WAYS[::2]:  # the camera turns with the player: try which way is nearer
                self.hold(BUTTONS[name], 10)
                if self.mode() != MODES["world"]:
                    return
                if math.dist((x, y), self.world_place()) < math.dist((x, y), (u, v)) - 20:
                    self.hold(BUTTONS[name], 20)
                    break
            if self.mode() != MODES["world"]:
                return

    def drive(self, x, y, vblanks, near=300):
        """Drive on the world map until so near to the place, or into a field."""
        end, still, off, best, round_it = self.vblank + vblanks, 0, 0, math.inf, 0
        steer = "square"
        while self.vblank < end:
            u, v = self.world_place()
            x, y = u + (x - u + 131072) % 262144 - 131072, v + (y - v + 98304) % 196608 - 98304  # over the map's edge
            if math.dist((x, y), (u, v)) < near:
                if near == 300:
                    self.hold(0, 60)
                return
            left = math.dist((x, y), (u, v))
            round_it = 0 if left < best - 50 else round_it + 1
            best = min(best, left)
            if round_it > 100 and left < 3500 and self.read(WORLD_VEHICLE, "I")[0] == GARDEN:
                self.fly(x, y, end - self.vblank, 300)  # it goes round the place, and would for ever
                return
            self.hold(buttons(steer), 6)
            if self.mode() != MODES["world"]:
                return
            a, b = self.world_place()
            if math.dist((a, b), (u, v)) > 100000:
                continue  # just gone over it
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

    def board(self, x, y):
        """Walk up to the vehicle that stands there, and get in."""
        for tries in range(16):
            try:
                self.go(x, y, 60 + 20 * tries)
            except Stop:
                pass  # it is in the way itself
            self.hold(0, 10)
            if self.win():
                continue
            tap(self, BUTTONS["cross"], 1)
            self.hold(0, 150)
            if self.read(WORLD_VEHICLE, "I")[0] in range(0x20, 0x33):
                return
            self.hold(BUTTONS[("left", "up", "right", "down")[tries % 4]], 30)
        raise Stop("no way into it from %d %d" % self.world_place())

    def fly(self, x, y, vblanks, near=150):
        """Fly the Ragnarok, or steer the Garden, until so near to the place. Esthar's landing pad is twice 150 wide."""
        end, still = self.vblank + vblanks, 0
        while self.vblank < end:
            u, v = self.world_place()
            x, y = u + (x - u + 131072) % 262144 - 131072, v + (y - v + 98304) % 196608 - 98304  # over the map's edge
            left = math.dist((x, y), (u, v))
            if left < near:
                return
            self.hold(BUTTONS["square"], 6 if left > 3000 else 2)
            if left < 3000:
                self.hold(0, 20)  # it glides on
            if self.mode() != MODES["world"]:
                return
            a, b = self.world_place()
            still = still + 1 if math.dist((a, b), (u, v)) < 5 else 0
            if still > 6:  # aground: straight back, which also shows which way it looks
                self.hold(BUTTONS["triangle"], 60)
                self.hold(0, 20)
                a, b, u, v = u, v, *self.world_place()
                still = 0
            if not 0 < math.dist((a, b), (u, v)) < 100000:
                continue
            off = math.degrees(math.atan2(y - b, x - a) - math.atan2(b - v, a - u))
            off = (off + 180) % 360 - 180
            if abs(off) > 10:
                way = BUTTONS["left" if off > 0 else "right"]
                self.hold(way | (BUTTONS["square"] if left > 8000 else 0), 4 if abs(off) < 30 else 12)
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


RESULT_ROOM = 223
# The scripts' variables of that room: the points of each mark, and what it adds to the rank, a signed byte.
EXAM_POINTS, EXAM_WORTH, SEED_RANK = (1025, 1033, 1027, 1029, 1031), (1024, 1032, 1026, 1028, 1030), 16


def exam_of_game(game):
    """What the game's own result says, while it is on the screen."""
    said = []
    for points, worth in zip(EXAM_POINTS, EXAM_WORTH):
        said += [game.variable(points), (game.variable(worth) + 128) % 256 - 128]
    bonus = 150 if game.variable(530) & 64 and not game.variable(530) & 128 else 0
    return said + [bonus, -100 if game.variable(460) & 64 else 0, game.variable(SEED_RANK) + 256 * game.variable(SEED_RANK + 1)]


def check_exam(game, words):
    if game.field() == RESULT_ROOM and game.mode() == MODES["field"]:
        game.exam = exam_of_game(game)
        print("  the game's result: %s" % " ".join(str(n) for n in game.exam))
    if game.ps1:
        return
    game.order("exam")
    said = [int(n) for n in game.answer().split()[1:]]
    if bool(said) == (words == ["none"]):
        raise Stop("the report is %s" % ("there" if said else "not there"))
    if said and said != game.exam:
        raise Stop("the report says %s, and the game %s" % (said, game.exam))


def model_told(game):
    """What the upper screen shows of a battle model: PortModelShown in port/include/port_model.h and what follows it."""
    game.order("told")
    w = list(map(int, game.answer().split()[1:]))
    if len(w) != 6:
        raise Stop("no model on the upper screen")
    return w


def show_model(game, words):
    if not game.window:
        game.lower("model", "upper")  # which has it drawn from here on
    _, character, _, weapon, ready, step = model_told(game)
    if not words:
        print("  character %d with weapon %d" % (character, weapon))
    elif [character, weapon] != [int(w) for w in words]:
        raise Stop("the model is of character %d with weapon %d" % (character, weapon))
    if ready != 1:
        raise Stop("the model isn't there: %d" % ready)
    game.run(8)
    if model_told(game)[5] == step:
        raise Stop("the model stands still")


def check_gfs(game, words):
    """What the upper screen shows in the Guardian Forces' menu (PortGfShown in port/include/port_gf.h)."""
    game.lower("gf", "upper")  # which has it drawn from here on
    game.order("told")
    told = list(map(int, game.answer().split()[1:]))
    if len(told) != 3 + 16 * 2 + 1 + 16 * 4 + 4:
        raise Stop("no Guardian Forces on the upper screen")
    at = [-1, int(words[1])] if words[0] == "all" else [int(words[0]), -1]
    if told[1:3] != at:
        raise Stop("it shows %d, and the hand on %d" % tuple(told[1:3]))
    for i in range(16):
        save = game.read(game.at["g_gameState"] + 0x50 + i * 68, "17xB2x4i24B4xB3x")
        if (save[0] & 1, save[1:5], save[29]) != (told[35] >> i & 1, tuple(told[36 + i * 4:40 + i * 4]), told[3 + i]):
            raise Stop("what it says of Guardian Force %d isn't what the game has" % i)
        slots = game.read(game.at["g_kernel"] + 0xF78 + i * 0x84 + 0x1C, "84B")[2::4]
        if save[29] and told[19 + i] != (save[5 + slots.index(save[29])] if save[29] in slots else 0):
            raise Stop("the AP of Guardian Force %d" % i)


def check_member(game, words):
    if not game.window:
        game.lower("member", "upper")
    game.order("told")
    told = list(map(int, game.answer().split()[1:]))
    if len(told) < 100 or told[1] != int(words[0]):
        raise Stop("the junction menu isn't about character %s, but %s" % (words[0], told[1:2]))


def fight_by_plan(game, draws=0, spare=None, most=None, last=False, without=None, first=None):
    import play_fight
    if game.mode() == MODES["battle"]:
        fighter = play_fight.Fighter(game, Stop, draws, spare, last, without, first)
        if most and max(fighter.enemies_at_first(), default=0) > most:
            fight(game, 900, flee=True)
            return
    if game.mode() == MODES["battle"] and not fighter.fight():
        raise Lost("the party lost the battle")
    fight(game, 900)  # its results


STATS, SLOTS, KINDS = 9, 10, 21  # port_junction.h
JUNCTION_WORDS = 4 + 4 * (STATS + SLOTS) + 2 * STATS + 4 * KINDS


class Junction:
    """What the upper screen shows beside the junction menu (PortJunctionShown in port/include/port_junction.h)."""

    def __init__(self, game):
        game.order("told")
        w = list(map(int, game.answer().split()[1:]))
        if not w:
            raise Stop("nothing on the upper screen")
        self.character, self.level, self.hp = w[1:4]
        self.spells = [tuple(w[4 + 4 * i:8 + 4 * i]) for i in range(STATS + SLOTS)]  # open, now, then, how many
        pairs = w[4 + 4 * (STATS + SLOTS):JUNCTION_WORDS]
        self.now, self.then = pairs[::2], pairs[1::2]
        self.state, self.stat, self.spell, self.gf, self.page = w[JUNCTION_WORDS:JUNCTION_WORDS + 5]
        self.order = w[JUNCTION_WORDS + 5:]

    def became(self, before):
        """Fail unless this has all that the one before said would come, and says nothing more."""
        ways = [("shown before", before.then, self.now), ("shown now", self.now, self.then),
                ("a spell before", [s[2] for s in before.spells], [s[1] for s in self.spells])]
        for what, want, got in ways:
            if want != got:
                raise Stop("the numbers differ from what was %s: %s" % (what, [(i, a, b) for i, (a, b) in enumerate(zip(want, got)) if a != b]))


class JunctionPlayer:
    TOP = [(75, 19), (118, 19), (155, 19), (205, 19)]  # Junction, Off, Auto, Ability

    def __init__(self, game, seed):
        self.game, self.rng, self.counts, self.changed = game, random.Random(seed), {}, 0
        game.lower("junction", "upper")  # which has it drawn from here on

    def now(self):
        return Junction(self.game)

    def tap(self, x, y, wait=24):
        self.game.touch((x, y))
        self.game.run(wait)

    def until(self, states, vblanks=200):
        for _ in range(vblanks // 4):
            now = self.now()
            if now.state in states:
                return now
            if now.state == 0x2C:  # leaving with less HP than the character had: keep the changes, or undo them
                x, y = self.game.hand()
                yes = self.rng.randrange(2)
                self.tap(x + 10, y + 6 - (13 if yes else 0), 60)
                self.counts["kept with less HP" if yes else "undone"] = self.counts.get("kept with less HP" if yes else "undone", 0) + 1
            self.game.run(4)
        raise Stop("the junction menu is in state %#x, not in %s" % (now.state, [hex(s) for s in states]))

    def top(self):
        """Back to the first line, which may lead through what the game wants to be asked next."""
        for _ in range(12):
            now = self.until((0x3, 0xB, 0xF, 0x18, 0x1C, 0x26, 0x29, 0x34, 0x3B))
            if now.state == 3:
                return now
            self.game.touch((50, 228))
            self.game.run(30)
        raise Stop("Back doesn't lead to the first line")

    def stock(self, who):
        raw = self.game.read(self.game.at["g_gameState"] + CHARACTERS + CHARACTER_SIZE * who + 0x10, "64B")
        return [raw[i] if raw[i + 1] else 0 for i in range(0, 64, 2)]

    def pointed(self, x, y):
        """What is shown with the stylus held there."""
        self.game.order("touch %d %d" % (x * 5 // 6, y))
        self.game.hold(0, 16)
        return self.now()

    def lift(self, wait=30):
        self.game.order("touch -1 -1")
        self.game.hold(0, wait)

    def check(self, kind, before, after):
        after.became(before)
        self.changed += before.now != after.now
        self.counts[kind] = self.counts.get(kind, 0) + 1

    def member(self):
        before = self.top()
        self.game.touch((self.rng.choice((156, 219)), 228))
        self.game.run(60)
        after = self.until((3,))
        if self.game.members > 1 and after.character == before.character:
            raise Stop("the arrow doesn't lead to another member")
        if after.now != after.then:
            raise Stop("a change is shown for another member before anything is pointed at")
        self.counts["member"] = self.counts.get("member", 0) + 1

    def force(self):
        if self.top().state != 3:
            return
        self.tap(*self.TOP[0])
        self.until((0x26,))
        self.tap(155, 19)
        self.until((0x29,))
        for _ in range(self.rng.randrange(4)):
            self.game.touch((366 - 14, 118))  # the arrow
            self.game.run(30)
        for _ in range(self.rng.randrange(1, 4)):
            row = self.rng.randrange(4)
            before = self.pointed(250, 70 + 13 * row)
            self.lift(6)
            now = self.now()
            if now.state == 0x44:  # it is somebody else's
                self.tap(250, 70)
                now = self.until((0x29,))
                if now.now != before.now:
                    raise Stop("a Guardian Force of somebody else's changed something")
            else:
                self.game.run(24)
                off = self.pointed(20, 40)  # nowhere: the hand stays, and points at taking it off, or on again
                self.lift()
                self.changed += before.now != off.now
                for want, got in ((before.then, off.now), ([s[2] for s in before.spells], [s[1] for s in off.spells])):
                    if want != got:
                        raise Stop("a Guardian Force does something else than was shown: %s" % [(i, a, b) for i, (a, b) in enumerate(zip(want, got)) if a != b])
                self.counts["force"] = self.counts.get("force", 0) + 1

    def magic(self):
        self.top()
        self.tap(*self.TOP[0])
        self.until((0x26,))
        self.tap(192, 19)
        if self.now().state == 0x26:
            return  # nothing has been opened
        for _ in range(self.rng.randrange(1, 5)):
            self.until((0x34,))
            column = self.rng.choice((0, 1, 2, 2, 3, 3))
            if column < 2:
                now = self.now()
                page = min(now.stat // 5, 2)
                if page != column:  # by the names above, or by the icons beside the stats
                    if page == 2 and self.rng.randrange(2):
                        self.tap((294, 330)[column], 152, 90)
                    else:
                        self.tap((50, 120)[[c for c in (0, 1, 2) if c != page].index(column)], 132, 90)
                    if self.now().stat // 5 != column:
                        raise Stop("column %d doesn't come" % column)
                row, x = self.rng.randrange(5), 80
            else:
                now = self.now()
                if now.stat // 5 < 2:
                    self.tap(120, 132, 90)
                row, x = self.rng.randrange(1 if column == 3 else 0, 5), 80 if column == 2 else 230
            before = self.pointed(x, 155 + 13 * row)
            if before.now != before.then:
                raise Stop("a change is shown before a spell is pointed at")
            self.lift()
            now = self.now()
            if now.state == 0x34:
                continue  # it isn't open
            if column < 4 and now.stat != column * 5 + row:
                raise Stop("the hand is at slot %d, not %d" % (now.stat, column * 5 + row))
            if self.rng.randrange(6) == 0:
                self.game.touch((50, 228))
                self.game.run(24)
                if self.rng.randrange(2) and self.until((0x34,)).now != before.now:
                    raise Stop("going back changed something")
                continue
            for _ in range(self.rng.randrange(8)):
                self.game.touch((186, 116) if self.rng.randrange(3) else (86, 116))
                self.game.run(24)
            self.until((0x3B,))
            row = self.rng.randrange(4)
            before = self.pointed(120, 70 + 13 * row)
            place = before.order[before.spell]
            if before.spell % 4 != row:
                raise Stop("the hand is at spell %d, not %d" % (before.spell, row))
            spell = self.stock(before.character)[place]
            same = any(s[1] == spell and s[2] == 0 for s in before.spells)
            self.lift()
            after = self.now()
            if after.state == 0x3B:
                if after.now != before.now:
                    raise Stop("a spell that doesn't go there changed something")
                self.game.touch((50, 228))
                self.game.run(30)
                continue
            # the spell that is there already comes off, though the menu shows what it does while it is there
            if [s[1] for s in before.spells] == [s[2] for s in before.spells]:
                self.counts["off again"] = self.counts.get("off again", 0) + 1
                if spell in [s[1] for s in after.spells]:
                    raise Stop("the spell is still there")
                continue
            self.check("moved" if same else "spell", before, after)
            if self.rng.randrange(5) == 0:
                self.game.touch((187, 228))  # Remove
                self.game.run(24)
                after = self.now()
                if spell in [s[1] for s in after.spells]:
                    raise Stop("Remove left the spell there")
                self.counts["remove"] = self.counts.get("remove", 0) + 1

    def auto(self):
        self.top()
        self.tap(*self.TOP[2])
        if self.now().state == 3:
            return
        self.until((0xB,))
        self.tap(self.rng.choice((136, 170, 203)), 19, 60)
        now = self.until((3, 0xB, 0x18))
        if now.now != now.then:
            raise Stop("the automatic choice is shown as a change")
        self.counts["auto"] = self.counts.get("auto", 0) + 1

    def off(self):
        self.top()
        self.tap(*self.TOP[1])
        now = self.now()
        if now.state == 3:
            return
        everything = self.rng.randrange(3) == 0
        self.until((0xF,))
        self.tap(158 if everything else 128, 19, 50)
        if self.now().state != 0x12:
            self.tap(158 if everything else 128, 19, 50)
        self.until((0x12,))
        x, y = self.game.hand()
        yes = self.rng.randrange(3) > 0
        self.tap(x + 10, y + 6 - (13 if yes else 0), 60)
        now = self.top()
        left = [s[1] for s in now.spells if s[1]]
        if yes and left:
            raise Stop("spells are left: %s" % left)
        self.counts["off" if yes else "kept"] = self.counts.get("off" if yes else "kept", 0) + 1

    def ability(self):
        self.top()
        self.tap(*self.TOP[3], 60)
        if self.now().state == 3:
            return
        self.until((0x18,))
        for _ in range(self.rng.randrange(1, 4)):
            row = self.rng.randrange(5)
            self.tap(90, 100 + 13 * row if row < 3 else 159 + 13 * (row - 3))
            now = self.now()
            if now.state == 0x18:
                raise Stop("the slot for an ability doesn't answer")
            characters = lambda: self.game.read(self.game.at["g_gameState"] + CHARACTERS, "%dB" % (8 * CHARACTER_SIZE))
            memory = characters()
            where = 270, 72 + 13 * self.rng.randrange(4)
            before = self.pointed(*where)
            if characters() != memory:
                raise Stop("pointing at an ability changed the game's memory")
            self.lift()
            now = self.now()
            if now.state != 0x1C and self.game.extras:  # without what the port adds the menu doesn't say what one would do
                self.check("ability tried", before, now)
                self.counts["ability that changes a number"] = self.counts.get("ability that changes a number", 0) + (before.now != before.then)
            if now.state == 0x1C:
                self.game.touch((50, 228))
                self.game.run(24)
            elif self.rng.randrange(3) == 0:
                self.game.touch((187, 228))  # Remove
                self.game.run(24)
                self.counts["ability off"] = self.counts.get("ability off", 0) + 1
            now = self.until((0x18,))
            if now.now != now.then:
                raise Stop("an ability is shown as a change")
            self.counts["ability"] = self.counts.get("ability", 0) + 1

    def leave(self):
        """Go out of the menu, and compare what it showed for each member with what the game then has for the battle."""
        shown = {}
        for _ in range(3):
            now = self.top()
            shown[now.character] = now.now
            self.game.touch((219, 228))
            self.game.run(60)
        self.top()
        self.game.touch((50, 228))
        self.game.run(150)
        party = self.game.read(self.game.at["g_gameState"] + BATTLE_PARTY, "3B")
        for place, who in enumerate(party):
            if who not in shown:
                continue
            raw = self.game.read(self.game.at["g_battleChars"] + BATTLE_CHAR_SIZE * place, "%dB" % BATTLE_CHAR_SIZE)
            half = lambda at: raw[at] | raw[at + 1] << 8
            want = [half(0x174)] + [raw[at] for at in (0x1BB, 0x1BC, 0x1BD, 0x1BE, 0x1BF, 0x1C1, 0x1C2, 0x1C0)]
            want[6] = want[6] * 100 // 255  # evasion
            states, more = half(0x1B4) & 0x7F, half(0x18C)
            for bit, to in ((0x1, 7), (0x4, 8), (0x8, 9), (0x200, 10), (0x4000, 11), (0x8000, 12)):
                states |= 1 << to if more & bit else 0
            want += [raw[0x1C5] if raw[0x1C4] >> i & 1 else 0 for i in range(8)]
            want += [half(0x1B6) - 100 if states >> i & 1 and i != 10 else 0 for i in range(13)]
            want += [half(0x194 + 2 * i) for i in range(8)] + [raw[0x1A4 + i] - 100 for i in range(13)]
            if want != shown[who]:
                raise Stop("character %d has something else than was shown: %s" % (who, [(i, a, b) for i, (a, b) in enumerate(zip(want, shown[who])) if a != b]))
            self.counts["member as in battle"] = self.counts.get("member as in battle", 0) + 1

    def play(self, times):
        jobs = [self.magic] * 6 + [self.force] * 4 + [self.member] * 2 + [self.auto, self.off, self.ability]
        jobs += [self.ability] * 3
        try:
            for _ in range(times):
                self.rng.choice(jobs)()
            self.leave()
        except Stop:
            self.game.frame("junction-stopped")
            self.game.lower("junction-stopped", "upper")
            raise
        print("  junctions: %s; %d changes showed" % (", ".join("%d %s" % (n, k) for k, n in sorted(self.counts.items())), self.changed))


def go_to(game, actor):
    field = game.field()
    while True:
        try:
            game.walk(*game.place(actor))
        except Stop:
            pass  # somebody is talking already, and Cross goes on with that
        if not game.win():
            break
        if game.field() != field:  # the last press of the battle's results was enough
            return
    game.straight(*game.place(actor), 5)
    left, still = math.inf, 0
    while game.field() == field and still < 3:  # small steps, to end up close by and facing them
        (x, y), (u, v) = game.place(actor), game.place()
        still = 0 if math.dist((x, y), (u, v)) < left - 0.5 else still + 1
        left = min(left, math.dist((x, y), (u, v)))
        game.hold(game.way(x - u, y - v) | BUTTONS["triangle"], 2)
    tap(game, BUTTONS["cross"], 1)


def where(game):
    print("  vblank %d, mode %d, field %d" % (game.vblank, game.mode(), game.field()))
    if game.mode() == MODES["world"]:
        print("  player at %d %d" % game.world_place())
    if game.mode() != MODES["field"]:
        return
    print("  player at %d %d, variable 256 is %d" % (
        game.place() + (game.story(),)))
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
    if name in ("walk", "exit", "cross", "to"):
        game.win()  # a fight that a scene has just started
    if name == "wait":
        game.hold(0, n[0])
    elif name == "clock":
        left = lambda: game.read(game.at["g_gameState"] + COUNTDOWN, "I")[0]
        if not left():
            raise Stop("no clock runs")
        while left() > n[0]:
            game.hold(0, 30)
    elif name == "hold":
        game.hold(buttons(words[0]), n[0])
        game.hold(0, 2)
    elif name == "dragon":
        beast = game.value("g_fieldActors", "I") + DRAGON * ACTOR_SIZE + ACTOR_ANIMATION
        for _ in range(4000):
            if game.field() != field:
                break
            if game.question():
                game.ask(0, 20)
            elif game.read(beast, "B")[0] == DRAGON_STRIKES:
                game.hold(BUTTONS["square"], 4)
            else:
                for button in ("triangle", "cross"):  # Cross for what he says when he has won
                    game.hold(BUTTONS[button], 2)
                    game.hold(0, 2)
        else:
            raise Stop("the dragon always wins")
        game.hold(0, 1)
    elif name == "rescue":
        offset = game.at["g_gameState"] + SCRIPT_VARIABLES + RESCUE_OFFSET
        for _ in range(4000):
            if game.field() != field:
                break
            if game.question():
                game.ask(0, 20)
            x, _, y = game.read(offset, "3h")
            held = BUTTONS["triangle"]
            held |= 0 if abs(x) < 60 else BUTTONS["right" if x > 0 else "left"]
            held |= 0 if abs(y) < 60 else BUTTONS["up" if y > 0 else "down"]
            game.hold(held, 4)
        else:
            raise Stop("she is always out of reach")
        game.hold(0, 1)
    elif name == "mash":
        for _ in range(n[0]):
            game.hold(buttons(words[0]), 1)
            game.hold(0, 1)
    elif name == "tap":
        tap(game, buttons(words[0]), n[0] if n else 1)
    elif name == "talk":
        before = game.mode(), field
        there = lambda: (game.mode(), game.field()) != before
        if len(n) > 1:
            there = lambda: game.field() == n[1]
        elif len(words) > 1:
            there = lambda: game.mode() == MODES[words[1]]
        if len(words) > 1 and words[1] == "script-menu":
            # Only while a window or a battle's results wait for it: one press more would choose something in the menu.
            for _ in range(n[0]):
                if there():
                    break
                waits = game.read(game.at["g_dialogs"] + DIALOG_FOCUS, "b")[0] >= 0 or not game.loaded()
                game.hold(BUTTONS["cross"] if waits else 0, 6)
                game.hold(0, 14)
        else:
            tap(game, BUTTONS["cross"], n[0], there)
    elif name == "scene":
        before = game.mode(), field
        for i in range(0, n[0], 8):
            if tap(game, BUTTONS["cross"], 8, lambda: (game.mode(), game.field()) != before) or game.free():
                break
        else:
            raise Stop("the scene isn't over")
    elif name == "story":
        if not tap(game, BUTTONS["cross"], 1500, lambda: game.story() >= n[0]):
            raise Stop("the story is at %d" % game.story())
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
    elif name == "through":
        off = game.at["g_fieldContext"] + CONTEXT_CONTROL_OFF
        before = game.mode(), field
        free = 0
        for _ in range(n[0] * 3):
            if (game.mode(), game.field()) != before or game.mode() != MODES["field"]:
                break
            free = 0 if game.read(off, "B")[0] else free + 1
            if free == 3:  # some scenes let go for a moment
                break
            if free:
                game.hold(0, 10)
            else:
                tap(game, BUTTONS["cross"], 1)
        else:
            raise Stop("the scene isn't over")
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
    elif name == "ask":
        game.ask(n[0], n[1] if len(n) > 1 else 100)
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
    elif name == "use":
        off = game.at["g_fieldContext"] + CONTEXT_CONTROL_OFF
        answered = lambda: game.field() != field or game.mode() != MODES["field"] or game.read(off, "B")[0]
        for way, _ in WAYS:
            game.walk(*n)
            while game.win():
                game.walk(*n)
            game.hold(BUTTONS["triangle"] | buttons(way), 3)
            tap(game, BUTTONS["cross"], 1)
            game.hold(0, 10)
            if answered():
                break
        else:
            raise Stop("nothing answers")
    elif name == "to":
        for _ in range(8):
            if game.held():
                tap(game, BUTTONS["cross"], 3, lambda: not game.held())
            go_to(game, game.value("g_fieldActors", "I") + n[0] * ACTOR_SIZE)
            if len(n) < 3:
                break
            game.hold(0, 60)
            if game.variable(n[1]) & n[2]:
                break
        else:
            raise Stop("nothing came of it")
    elif name == "exit":
        lines = [e[1:] for e in game.exits(heights=True) if e[0] == n[0]]
        if not lines:
            raise Stop("field %d has no exit to %d" % (field, n[0]))
        way, height = lines[n[1] if len(n) > 1 else 0]
        for tries in range(3):
            game.height = height
            try:
                game.over(way)
                while game.win():
                    if game.field() == field:
                        game.over(way)
            except Stop:
                if tries == 2 or game.field() != field or not game.held():
                    raise
                tap(game, BUTTONS["cross"], 60, lambda: not game.held())  # a line on the way has something to say
                continue
            finally:
                game.height = None
            try:
                if n[0] < 72:  # one of the ways out to the world map
                    game.await_("the mode", game.mode, MODES["world"], 300)
                else:
                    game.await_("field", game.field, n[0], 120)
                break
            except Stop:
                if tries == 2 or game.field() != field:
                    raise
    elif name == "cross":
        if len(n) > 1:
            game.arrived = lambda: game.variable(n[1]) == n[2]
            try:
                for _ in range(12):
                    game.over(game.line(n[0]))
                    game.win()
                    if game.arrived() or game.field() != field:
                        break
                else:
                    raise Stop("variable %d is %d" % (n[1], game.variable(n[1])))
            finally:
                game.arrived = lambda: False
            return
        line = game.line(n[0])
        start, half = game.side(line), math.dist(line[:2], line[2:]) / 2
        middle = (line[0] + line[2]) / 2, (line[1] + line[3]) / 2
        # A battle can stop the player far off to one side of the line, behind it but without having gone over it. One that
        # the line itself starts may put the player anywhere.
        near = lambda: game.stepped or math.dist(game.place(), middle) < half + 400
        for _ in range(4):  # a door in the way may only open when somebody comes near
            game.over(line)
            fought = False
            while game.win():
                fought = True
                if game.field() == field and (game.side(line) == start or not near()):
                    game.over(line)
            if game.left(field) or game.side(line) != start and (near() or not fought):
                break
            if game.held() and fought:
                game.hold(0, 100)  # the room may only just be back
            if game.held():
                break
    elif name == "duel":
        for _ in range(12):
            for row in (2, 1):  # look around for another option, and press the button of the emergency exit
                game.ask(row, 100)
                game.hold(0, 60)
            if not tap(game, BUTTONS["cross"], 300, lambda: game.field() == DUEL):
                raise Stop("there is no duel")
            while game.field() == DUEL:  # three blocked blows allow the deathblow
                game.hold(BUTTONS["circle" if game.variable(DUEL_BLOCKED) >= 3 else "square"], 4)
            if game.field() != DUEL_LOST:
                return
            game.hold(0, 100)
            game.ask(1, 60)  # once more, with 200 HP more
        raise Stop("the soldier always wins")
    elif name == "ladder":
        for _ in range(6):
            game.over(game.line(n[0]))
            if game.win():
                continue
            tap(game, BUTTONS["cross"], 1)
            game.hold(0, 40)
            for _ in range(60):
                if game.field() == n[1]:
                    return
                if game.fighting():
                    break
                game.hold(BUTTONS[words[1]], 10)
            game.win()
        raise Stop("still in field %d" % game.field())
    elif name == "go":
        game.go(n[0], n[1], n[2] if len(n) > 2 else 20000)
    elif name == "drive":
        game.drive(n[0], n[1], n[2] if len(n) > 2 else 6000)
    elif name == "board":
        if words[0] in MODELS:
            for i in range(WORLD_SLOT_COUNT):
                x, _, y, _, model = game.read(WORLD_SLOTS + i * WORLD_SLOT_SIZE, "4iB")
                if model == MODELS[words[0]]:
                    break
            else:
                raise Stop("no %s on the map" % words[0])
            game.board(x, y)
        else:
            game.board(n[0], n[1])
    elif name == "fly":
        game.fly(n[0], n[1], n[2] if len(n) > 2 else 6000)
    elif name == "travel":
        by = words[2] if len(words) > 2 else "foot"
        world = WorldMap(by)
        tries, least = 0, math.inf
        while True:
            place = game.world_place()
            try:
                path = world.path(place, n[:2])
                tries, least = (0, len(path)) if len(path) < least - 2 else (tries + 1, least)
                for x, y in path:
                    if game.mode() == MODES["field"]:
                        return
                    if by == "foot":
                        game.go(int(x), int(y), 1500)
                    else:  # the Garden is too heavy to turn round for every place on the way
                        game.drive(int(x), int(y), 900, 900 if by == "garden" and (x, y) != path[-1] else 300)
                game.hold(0, 60)  # the last step can bring a battle
                if not game.win():
                    return
            except Stop as e:
                if game.program.poll() is not None or tries == 7 or isinstance(e, Lost):
                    raise
    elif name == "roam":
        start = game.world_place()
        for i in range(0, n[0], 30):
            game.hold(BUTTONS["left" if i % 60 else "right"], 30)
            if game.mode() != MODES["world"]:
                break
            if math.dist(start, game.world_place()) > 600:  # it drifts, and there may be a door
                game.back_to(*start)
                if game.mode() != MODES["world"]:
                    break
        else:
            raise Stop("no battle in %d vblanks" % n[0])
        game.hold(0, 1)
    elif name == "train":
        x, y = game.world_place()
        for _ in range(n[0]):
            if math.dist((x, y), game.world_place()) > 600:
                game.go(x, y, 3000)
            if game.mode() == MODES["world"]:
                do(game, "roam 20000")
            fight_by_plan(game, *n[1:2], most=n[2] if len(n) > 2 else None)
            do(game, "boss")  # what comes after it
            game.await_("the mode", game.mode, MODES["world"], 1500)
            game.hold(0, 100)
            if game.party_hurt():
                game.heal()
    elif name == "wander":
        wander(game, *n)
    elif name == "fight":
        fight(game, n[0], *words[1:])
    elif name == "boss":
        if "spare" in words:
            fight_by_plan(game, 0, n[0])
        elif "without" in words:
            fight_by_plan(game, without=GF_ID + n[0], first=n[1] if "first" in words else None)
        else:
            fight_by_plan(game, n[0] if n else 0, last="last" in words)
        for _ in range(40 if "named" in words else 0):  # Start goes to Confirm, as soon as the name is there
            for button in ("start", "cross"):
                tap(game, BUTTONS[button], 1)
                game.hold(0, 30)
            if game.loaded():
                break
        if game.mode() in (MODES["world"], MODES["field"]) and not tap(game, BUTTONS["cross"], 100, game.loaded):
            raise Stop("the results don't end")
    elif name == "flee":
        fight(game, n[0], *(words[1:] or ["none"]), flee=True)
    elif name == "heal":
        game.heal()
    elif name == "defend":
        game.defenders = n
    elif name == "cast":
        game.spells = n
    elif name == "want":
        game.wanted = n
    elif name == "item":
        game.use_item(n[0])
    elif name == "commands":
        who = int(words.pop(0)) if words[0].isdigit() else None
        game.equipment[who] = tuple({"magic": 20, "gf": 21, "draw": 22, "item": 23}[word] for word in words)
    elif name == "outfit":
        game.outfit()
    elif name == "refine":
        game.refine(words[0], *map(int, words[1:]))
    elif name == "equip":
        game.equip(n[0], n[1:])
    elif name == "strong":
        game.strong()
    elif name == "buy":
        game.buy(n, "most" in words)
    elif name == "sell":
        game.sell(n)
    elif name == "back":
        game.back()
        game.sold = 0
    elif name == "save":
        game.save(words[0] if words else None)
    elif name == "battles":
        if words[0] != "plan":
            buttons(words[0])
        game.battles, game.flee, game.draws = words[0], "flee" in words, n[0] if n else 0
        game.battles_line = line
    elif name == "field":
        game.await_("field", game.field, n[0], n[1] if len(n) > 1 else 600)
    elif name == "mode":
        game.await_("the mode", game.mode, MODES[words[0]], n[0] if n else 600)
    elif name == "crew":
        game.crew(n)
    elif name == "party":
        party = [c for c in game.read(game.at["g_gameState"] + BATTLE_PARTY, "3B") if c != 0xFF]
        if sorted(party) != sorted(n):
            raise Stop("the party is %s" % " ".join(str(c) for c in party))
    elif name == "var":
        if len(n) < 2:
            print("  variable %d is %d" % (n[0], game.variable(n[0])))
        elif game.variable(n[0]) < n[1]:
            raise Stop("variable %d is %d" % (n[0], game.variable(n[0])))
    elif name == "where":
        where(game)
    elif name == "touch":
        game.touch(*({"back": [(50, 228)], "close": [(348, 228)], "l": [(156, 228)], "r": [(219, 228)],
                      "rules": [(187, 228)], "remove": [(187, 228)], "info": [(187, 228)],
                      "report": [(187, 228)], "sets": [(280, 228)], "extras": [(280, 228)]}.get(words[0]) or zip(n[::2], n[1::2])))
    elif name == "junction":
        game.members = 3
        JunctionPlayer(game, n[1] if len(n) > 1 else 1).play(n[0])
    elif name == "sets":
        import play_sets
        play_sets.play(game, words, Stop)
    elif name == "exam":
        check_exam(game, words)
    elif name == "gf":
        check_gfs(game, words)
    elif name == "member":
        check_member(game, words)
    elif name == "model":
        show_model(game, words)
    elif name == "hand":
        place = game.hand()
        if not n:
            print("  the hand is at %d %d" % place)
        elif place != tuple(n):
            raise Stop("the hand is at %d %d" % place)
    elif name == "extras":
        if not game.ps1:
            game.order("extras " + words[0])
            game.extras = True
    elif name == "frame":
        game.frame(words[0])
    elif name == "signs":
        import play_signs
        try:
            play_signs.check(game, words)
        except ValueError as e:
            raise Stop(e)
    elif name in ("lower", "upper"):
        game.lower(words[0], name)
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
    read, number, saved, tries, lost = [], 0, 0, 0, 0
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
                tries, lost = (5, number) if number > lost else (tries - 1, lost)  # five more at each hard fight
                load_again(game)
                number = game.autosaved(route) or saved
            elif route != "-" or game.program.poll() is not None:
                if game.program.poll() is None:
                    game.frame("stopped")
                    where(game)
                sys.exit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc", action="append", required=True)
    ap.add_argument("--out", default="build/port/play")
    ap.add_argument("--card")
    ap.add_argument("--states")
    ap.add_argument("--scenario")
    ap.add_argument("--autosave", action="store_true")
    ap.add_argument("--autosave-from")
    ap.add_argument("--screens", metavar="FROM-TO:FILE", help="write the 3DS's upper screen at these vblanks, as the host program does (port/runtime/host/sides.c)")
    ap.add_argument("--signs", choices=("3ds", "ps1"))
    ap.add_argument("--real-time", action="store_true")
    ap.add_argument("--battles-by-touch", action="store_true")
    ap.add_argument("--azahar", action="store_true")
    ap.add_argument("--emulator", action="store_true")
    ap.add_argument("--program", default="build/port/host/ff8")
    ap.add_argument("--psxrel", default="build/port/psxrel.bin")
    ap.add_argument("route", nargs="+")
    args = ap.parse_args()
    if args.emulator and len(args.disc) > 1:
        ap.error("the emulator can't change discs: give it one")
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
