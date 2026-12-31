# Touch menus on the 3DS: what the FF9 port does, and what FF8 needs

Research from 24 December 2026. No port code was written.

Read: [ff9-3ds](https://github.com/maurizi/ff9-3ds) at commit `c38de6b` (13 December 2026), its documents, its
code and its commit messages, and this repository at `7c6e4e2` with PSY-Z at `60f4fa2`. Nothing was built or run.
ff9-3ds's issue list was not read, only the commits that mention issues. "Inferred" marks what the code suggests
but nobody has tried. Paths that start with `ff9-3ds:` are in that repository.

## Summary

**How FF9 does it.** Most of what you saw at the bottom is the original game's own menu, drawn as it always was
and sent to the lower screen. The author built new screens only where the PS1 had nothing suitable: the title
buttons, the room map with the party, the dialogue log, the battle buttons and the extra information on the top
screen. Even those are drawn with the game's own letters and window frames, which is why they look original.

**How touch works.** A tap isn't turned into a string of button presses. The port puts the game's own cursor on
what you touched and lets the game confirm it, so the game's rules and sounds stay as they were. Buttons work
all the time beside touch. The price is a small piece of code for nearly every screen.

**What this means for FF8.** The approach fits. FF8's menus are even easier to send to the bottom,
because the game stops everything else while a menu is open and draws nothing but the menu. All of its menu
screens also share one pad reading and one pointing hand. We can copy ideas everywhere, but not much code: most
FF9 files are about FF9's own screens.

**The main problem.** FF9's menus are 320 pixels wide, as is the bottom screen. FF8's are 384 wide, so they have to be
squeezed to five sixths of their width. Nobody has seen yet how readable that is. The lines are also only 13 or 14
pixels high, about 4 mm on your New 2DS XL: fine for the stylus, small for a finger.

**What to try first.** The main menu: opened with the button, shown at the bottom, with the room dimmed on top and
its lines and party members answering to touch. It is small, and it tells us whether the squeezed text is good enough
before anything bigger is built on it.

**The biggest piece** is battle, as it was for FF9. The timed buttons (Squall's trigger, Renzokuken, boosting a
Guardian Force, Zell's combinations) should stay on real buttons.

## How FF9 is built

### 1. Getting a screen to the bottom

There are three ways, all ending in `ff9-3ds:port/3ds/render.c`:

- **The whole picture is a menu.** `port_menu_state()` in `ff9-3ds:port/game/ui_split.c` tells the renderer when a menu is
  open. Then every draw call goes to a "UI layer", a transparent picture that `present_bottom()` puts on the
  lower screen. This covers the main menu, shops, saving and name entry.
- **Only some draw calls are windows.** The game's window function `win_drawAll` is wrapped. The wrapper notes where
  the game's packet memory started and ended, and `port_ui_packets()` gives that range to the renderer, which sends every
  primitive inside it to the layer. Speech in fields and on the world map stays on top on purpose. In battle, the
  separate list that the game draws at each vblank goes to the layer.
- **The port draws a screen of its own.** `port_bottom_hud()` in `ff9-3ds:port/game/field_hud.c` points the game's
  drawing functions at the port's own packet buffer for a moment, calls them, and draws the result into the layer.
  `top_hud()` does the same for the top screen.

**The top under a menu:** when a menu opens, the renderer copies the current scene to a texture (`freeze_tex`) and
shows it at half brightness. When the menu closes, the scene brightens again over 12 pictures. The copy waits while
a speech window is still opening or closing (`port_window_closing`, and `ff9-3ds:port/game/menu_defer.c`).

| Seen in the video | Whose screen it is |
|---|---|
| Main menu, shop list, name entry, reward windows | The game's own, unchanged |
| World map picture | The game's own full map, now drawn all the time (`ff9-3ds:port/game/world_navi.c`) |
| Title buttons | New (`title_ui.c`, `field_hud.c`) |
| Place, time, gil, room map, party, log, options | New (`field_hud.c`, `field_map.c`) |
| Battle commands, party cards, targets | New (`battle_ui.c`) |
| Shop details on top | New (`menu_top.c`) |

The video is older than the code. Since then the chocobo's small picture has moved to the top screen because it hid the
map (`5d1fe05`), and the title has both "Continue" (an automatic save) and "Load game".

### 2. How touch reaches the game

`ff9-3ds:port/3ds/touch.c` reads the stylus. A tap counts when the stylus is lifted. `port_hud_tap()` in `field_hud.c`
then asks each screen in turn whether the tap is for it. The answers are of three kinds:

1. **Set the cursor, then add one confirm press.** Used for lists, saving, equipment and party choice. Example:
   `port_list_tap()` in `list_touch.c`.
2. **Set the cursor and call the game's confirm function.** Used for the main menu (`menu_touch.c`), name entry (`name_touch.c`) and
   battle (`battle_ui.c`). The tap waits until the game reaches its own input step, so nothing changes at a moment
   the game doesn't expect.
3. **Walk the hand there with the D-pad.** The renderer records where the hand is drawn, and the driver presses
   directions until it points at the tap. This is the older way, kept as a fallback for screens with no code of
   their own. It holds each press 2 frames and waits 5, so a far entry takes a visible moment.

**Finding the touch areas:** `win_drawListBox` is wrapped, so each list reports its rectangle and state whenever it is drawn.
One function therefore serves nearly every list. Other screens compute their rows from the same numbers the game
draws them with.

**Scrolling and gestures:** a vertical swipe steps the cursor once for each 24 pixels, a swipe to the left is "back",
and the log and the sliders follow the stylus. Holding a finger on a list does not repeat. Only "Hold to run" acts while
held.

**Buttons and touch together:** both end in the same pad word (`ff9-3ds:port/3ds/platform.c`), and a tap moves the same
cursor the buttons move, so they can't disagree.

### 3. How the new screens are made

- **Letters, frames and icons** are the game's own functions (`text_drawBlock`, `win_drawBox`, `ui_drawLabel`,
  `ui_drawSprite`).
- **Portraits** are read from the game's menu file on the disc by the port, and kept as small textures (`port_portrait()`,
  `ctr_hud_image()`).
- **Layout** is fixed rectangles in the code, with a target of at least 40 by 32 pixels for a button.
- **Party, gil, time and place** come straight from the game's state.
- **Shop and item details** use the game's own calculation (`chr_calcEquipStats`) for each party member.
- **The room map** is the walkable floor seen from above (`field_map.c`). It fills the triangles, outlines the edges
  and shades exits. A PC tool can prepare all maps ahead of time (`ff9-3ds:tools/bake_maps.py`); without that file the game
  builds each one when a room loads.
- **Redraw:** the packets are built at every vblank, but drawn only when they differ from the last time. If only
  a few digits changed, only that rectangle is drawn again.

### 4. Hooks, switching off, testing and cost

**Hooks.** The decompiled source stays as it is. `ff9-3ds:config/renames.txt` renames a game function while linking, for
example `win_drawAll` to `win_drawAll_game`, and the port supplies a new `win_drawAll` that calls the old one. The file is 109
lines with comments, and not all of them are for menus. A few exact-text patches do the rest.

**Switching off.** There is no setting that brings back the PS1's single screen. The options have switches for single
features only. The PC build ignores the split. Buttons always work, so touch never has to be used.

**Testing.**

- Scripted taps and drags at given frames (`AUTOTOUCH`, and `--touch` in `ff9-3ds:docs/hardware-harness.md`), in the Azahar emulator and on a
  console.
- Fixtures that start in a chosen place, such as a certain shop (`ff9-3ds:tests/scenarios/`).
- A person playing. Many of the fixes in the commit messages start with something a player saw.

**Time per picture**, from the commit messages. These are for an Old 3DS, much slower than yours:

| What | Before | After |
|---|---|---|
| Field screen, drawn at each vblank | 7 to 8 ms | near nothing while unchanged |
| Battle time bars, a full redraw for each step | 2 to 4 ms | drawn as plain bars on top |
| Rewards | 17 ms at each vblank | each table drawn once |
| Item list's top screen | 2.6 ms | replayed from a copy |

**Memory**, from the sizes in the code: two UI layers of 512 KB and one frozen scene of 256 KB (two in 3D) in video
memory, and in main memory about 48 KB of packets for the bottom, two copies of those for comparing, and 128 KB for the top.

### 5. What was hard, changed or left out

- **Moments between screens caused most of the visible bugs:** old party cards after a battle, half-closed speech boxes in the frozen
  scene, the bottom staying lit while the top faded, a game over sent to the wrong screen.
- **Packet memory is reused.** A range remembered too long took parts of the scene to the bottom screen.
- **Some game data isn't ready yet.** A real 3DS crashes on a bad pointer that an emulator forgives, so the port checks pointers
  before it reads them (`ram_ok()`).
- **The top-screen buffer was too small** for one shop, and the check came too late.
- **Taken out after play tests:** the Mognet button, time bars on the top screen, reward text over certain scenes, and some
  minigame windows at the bottom.
- **Still open in its design document** (`ff9-3ds:docs/ui-design.md`): chocograph hints, shopkeepers in some rooms, and doors that change
  the room map with the story.
- **Left out on purpose:** touch controls for timed minigames, and any on-screen D-pad.

## FF8 compared with that

### What is easier

- **A menu is a world of its own.** `RunMenu` (`0x8003646C`) runs until the menu closes. The field or world map doesn't draw
  meanwhile, so no draw calls have to be sorted. The renderer only needs to know "show this picture at the bottom".
- **One pad reading.** `func_801F1584` in `src/menu/menumain/menumain2.c` reads the pad once per frame into
  `g_menuDisplayCfg`, and then runs the open screens. Nearly all of them take their input from there.
  A tap can set the cursor and add one confirm press there, as in FF9's first kind. `menucfg.c` also reads new presses
  itself, for choosing buttons.
- **One pointing hand.** Every menu screen's hand goes through `func_801F0954`, with its position, and is drawn by `func_801F0AC8`.
  The fallback that walks the hand could work for all menus after one hook, with no change to the renderer.
- **Nearly all of it is C.** Under `src/menu/` one function is left, in `menugf.c`, and it has portable C.
  `src/ui/` and `src/tripletriad/` are complete. The battle menus are C too, much of it in the NON_MATCHING form that the port builds.
- **Hooks exist.** `port/config/patches.txt` already patches `menumain2.c` just before `func_801F1584`.
  `port/config/overrides.txt` replaces whole functions. Calling the original from the replacement, as FF9 does, would
  need a small addition to our link step.

### What is harder

- **Width.** Menus are 384 by 216 (`func_801F010C`), and so are the pictures of Triple Triad and the battle results in width, at 224
  lines. Fields and battles are 320 wide. Showing 384 at 320 is five sixths, which is also the shape a television gave them. The
  12-pixel letters become 10 wide. If filtering makes them too soft, the letters can be drawn unsqueezed at squeezed
  positions, but then long lines may collide.
- **Small rows.** The main menu's lines are 14 pixels apart and many lists 13. FF9's own lists have 15.
- **No common list function.** FF9 has one for nearly all lists. FF8's `func_801EFBB4` draws paged lists for several screens, but each
  screen keeps its cursor in its own state. Expect code for each screen.
- **Lists turn sideways.** FF8 changes pages with left and right. FF9's "swipe left is back" would clash with that.
- **Another renderer.** See the next section.

### Our renderer against FF9's

Read in `port/psyz/psyz/src/3ds/3ds_gpu.c`:

| | ff9-3ds | Our PSY-Z |
|---|---|---|
| Bottom screen | A drawing target | A text console for the log and statistics |
| Showing a picture | Scene, layers and top list put together | `Present()` copies the PS1 picture to the top only |
| Drawing outside the PS1's memory picture | UI layers | None |
| Origin of a primitive | Knows its packet's address | `Draw_PushPrim()` gets a pointer; whether it always points into the game's packets is to be checked |
| Frozen scene | Yes | None |

So we need, in this order: a bottom target with the log moved elsewhere, "show this picture at the bottom", a frozen
and dimmed copy for the top, and later UI layers for battle and our own screens. The PSY-Z files are under MPL 2.0 and ff9-3ds is
GPL, so FF9's code can't be pasted into them. Either write those parts new, or keep copied code in `port/` outside `port/psyz/`.

The frozen copy must be taken at the start of `RunMenu`, before `saveAndClearFramebuffer` (`0x80036254`) clears the picture. The
field has already gone dark by then if it fades out first, which the prototype has to check.

### Screen by screen

Sizes are guesses: small is a pull request, medium a few, large many. They assume the renderer work above is done.

| Screen | How FF9 does it | What we can reuse | What FF8 needs instead | Size |
|---|---|---|---|---|
| Title | New large buttons | The idea; the layout | Title menu is in `menusav.c`; set `titleCursor`, add confirm | Small |
| Main menu | The game's, with taps | Approach of `menu_touch.c` | `func_801F2458`: `field40` is the line, `field43` the member. Squeezed picture | Small, plus the renderer |
| Other game menus: items, magic, status, abilities, config, save | The game's, one tap function each | Approach of `list_touch.c` | A tap function for each file in `src/menu/`, and paging | Large in all, small each |
| Field: place, time, gil, party | New | Layout and redraw ideas; parts of `field_hud.c` as a pattern | `DrawPortrait`, the game's text and windows; portraits and place names must be loaded outside the menu | Medium |
| Field: room map | New | Much of the map drawing in `field_map.c`, adapted | `g_fieldWalkmeshVerts`, `g_fieldWalkmeshAdjacency`, and 12 exits ready in `FieldInfo.gateways`. Scripts can also change rooms, so some exits would be missing | Medium |
| Dialogue log | New | Log storage and dragging, adapted | Record at `setDialogMessage` (`0x8002D6AC`); decode FF8's text codes | Small to medium |
| Questions in dialogue | Large buttons | The idea | `Dialog` has `firstChoice`, `lastChoice`, `choiceCursor`; confirm through `updateDialog` (`0x8002D040`) | Small |
| Shops | The game's, details on top | The idea of the top panel | FF8 shops sell no armour, so show the item's text, how many you own, and later what it refines into. The junk shop can show a weapon's change | Medium |
| Name entry | The game's, letters touched | Approach of `name_touch.c` | `func_801E9F94`: a grid 14 wide and 6 options | Small |
| Battle commands, party, targets | New large buttons | Layout and structure of `battle_ui.c` | See below | Large |
| Battle rewards | The game's at the bottom, the victory still running on top | The idea of the split | `updateResults` (`0x8003283C`) is its own 384 by 224 screen. Show it at the bottom over a frozen battle; the running victory pose is extra | Small, or medium with the pose |
| World map (built) | The game's full map, always on | The idea; zoom and names | The game has a small globe, a see-through map and a full map (`src/world/we_object0.c`, `D_800C4D28`). Draw the full one (`func_8009B954`, `func_8009C8E0`) for the bottom each time | Medium |
| Triple Triad | The game's board at the bottom, the card large on top | Approach of `tm_ui.c` | See below | Medium |

### What FF9 doesn't have

**Junctioning magic to stats.** `junctionMenuUpdate` (`0x801E7BA4`) is one large function with more than 70 states, each with its own
cursor. The first step is the game's own screen at the bottom with taps on characters, commands, stats and spells. The
top screen can then show every stat before and after for the spell being pointed at. The game already computes this
in `previewJunctionChange`. Dragging a spell onto a stat is possible later. Medium for taps, large with the top panel.

**Guardian Force menus.** `menugf.c` and `menuabl.c` are the same kind of work as the other lists: tap a Guardian Force, tap what it should
learn. The top could show all it can learn with progress. Medium.

**Drawing magic in battle.** `func_800D72C8` runs it: a target, one of up to four spells, then stock or cast. These become three sets of large
buttons, and suit touch well. The state is in `D_801032A0`. Medium, as a part of battle.

**Battle menus in general.** Nine window slots at `D_80102E78` each have an update and a draw function. `func_800D5E48` updates them, and
`func_800D60F4` and `func_800D6294` draw them in two places. That makes a clean cut: note the packet range around those two
calls, as FF9 does with `win_drawAll`. The commands are in `func_800D475C`, item and magic lists in
`func_800D90B4`, and target choice in `func_800DB280`. Names of attacks, damage numbers and the target hand should stay on top. Which slot draws
which of these was not traced.

**Triple Triad.** This is the best fit for dragging. `updateCardSelectCursor` (`0x8009BDC0`) already has the steps "pick a card" and "pick a
square", and it checks for itself whether a square is free. A tap or drop sets the hand or board cursor in `D_801D3340` and
adds confirm. Places come from `layoutCardSlot` (`0x8009A6EC`), as positions in 3D, so the touch areas need the same projection. A card that
follows the stylus is extra drawing. Start with tap a card, tap a square, and add dragging after that.

**Timed input that stays on buttons:**

| What | Where | Button read |
|---|---|---|
| The timed gauge (Renzokuken, by its links to the settings in `menusts.c`; inferred) | `func_800DD28C` | R1, in a window of a few frames |
| Boosting a Guardian Force (inferred from its counting to 250) | `func_800DF9A4` | Square, pressed again and again |
| Button combinations (Zell, inferred) | `func_800DDF98`, `func_800DE004` | Eight buttons and the D-pad |

Squall's trigger on a normal attack was not found in the time available. These windows are drawn in slot 6 and should
stay on the top screen, where the player is looking. A touch copy would add delay, because a tap only counts when
the stylus is lifted. FF9's author made the same choice for its timed games.

## Suggested order

1. **Prototype: the main menu.** The bottom target, the menu shown there at five sixths, the room frozen and dimmed on
   top, taps on lines and members, and scripted taps for the tests. Try it on the console before going on.
2. **The other menus with the walking hand**, so that every screen answers to touch at once, if slowly.
3. **Direct taps, most used first:** items, magic, junction, Guardian Forces, saving, shops, name entry. Title too.
4. **Triple Triad**, by tapping, then dragging. It needs no UI layers.
5. **UI layers, then the field screen:** party, place, Menu button, dialogue choices, log, then the room map.
6. **Battle:** first the game's own windows at the bottom, then the large buttons, then Draw.
7. **Top-screen details** for junction and shops, and the world map.

Steps 1 to 4 need only "whole picture to the bottom". UI layers come at step 5. If playing battles with touch matters more to you
than the field screen, 5 and 6 can change places.

Test each step with a switch that turns the second screen off and gives the original single picture. FF9 lacks
one. It would help here, because our comparisons with the PS1 use that picture.

## Decisions

Decided by the owner on 24 December 2026:

1. **The stylus for menus.** The game's own menus stay as they are, with their small rows.
2. **All the menus first, then play.** That is steps 1 to 3 above.
3. **Battle starts with the game's own windows** at the bottom, and a layout made for that screen follows as a second step (below). The party's names, HP and ATB
   gauges go there with the commands, so that the upper screen shows only the fight. What belongs to a place in the
   scene stays on top: damage numbers, the pointer over a target and the names of attacks. The timed moves (Squall's trigger,
   Renzokuken, boosting a Guardian Force) stay on the buttons and the upper screen. Battles come straight after the
   room map, whose UI layers they need (decided by the owner on 26 December 2026).
   - *First step:* the windows move as they are, and everything in them answers to touch, so that a whole battle can be played by
     touch. It is merged before the second begins, and is enough for the demo if the second takes too long.
   - *Second step:* the same windows, font, colours and words, laid out to fill the lower screen. The party is across the top, a
     row each with name, HP and ATB bar, and whoever's turn it is stands out as in the original. The commands are below, large enough for a
     thumb. Magic, items and Draw open as a list over the whole space. When a target is chosen, the enemies' names are buttons,
     and the pointer still shows on the upper screen.
   - The commands, their order and what the buttons do stay as in the original in both steps.
4. **Going back** is a Back button on the screen, and B. This needs a change of buttons: PSY-Z's `3ds_input.c` maps them by
   position, so B is Cross, which confirms in FF8's menus, and X is Triangle, which goes back. In the menus A
   confirms and B goes back (decided by the owner on 24 December 2026). The prototype has to make sure
   that the change doesn't upset the field and battle.
5. **The room map shows exits**, with an option to hide them.
6. **The log and statistics** go behind a button, and are still saved to the SD card. Since 31 December 2026 the button is gone (decided by the
   owner), and L, R and SELECT held together open them.
7. **L and R** are two small arrows beside the Back button, shown only on screens where they do something (decided by the
   owner on 25 December 2026, as a simple solution for now).
8. **Our own buttons** look like the game's windows, with its letters and colours. (Decided by the
   owner on 25 December 2026.)
9. **Placing a card in Triple Triad** takes no extra confirm: a tap on a card and a tap on a free square plays it. A dragged
   card is played where it is let go over a free square, and goes back to the hand anywhere else. So a player who wants to think
   holds the card over the board, or taps another one first. A second tap on the card, or a touch that began before the player's
   turn, plays nothing. The buttons stay exactly as in the original (decided by the owner on 26 December 2026).
   For comparison there is a second way behind a switch, off by default (L in the start menu): the card only lies on the square, a
   little larger, and can be moved, swapped or taken back, until it is tapped again or Place is touched. A places it too,
   B takes it back, and the d-pad goes on with the game's own pointer from there. It doesn't show which cards would turn.
10. **The world map on the lower screen** is the game's own full map, with where the player is and looks, and beside it what the room's
    map has: the party, time and gil. Neither has a button for the menu, which X opens (decided by the owner on 31 December 2026). The upper screen shows only the world, without the globe in its corner. It marks only
    what the original's map marks. Zooming and dragging come later (decided by the owner on 26 December 2026).

## What is built

Step 1 of the suggested order is built (24 December 2026): see "The menu on the lower screen" in
[port/README.md](../port/README.md). The field and the world map do fade out before `RunMenu`, so the picture for the upper
screen is kept from where they decide to leave for the menu.

Steps 2 and 3 (25 December 2026): the rows, entries at the top, pages, pictures and columns of all menus answer to the
stylus. It turned out simpler than expected above. Nearly all the screens move their cursors with three shared
functions (`func_801F6768`, `func_801F6800`, `func_801F76E0`), so a tap can put the cursor on its row at once, and
walking the hand with the d-pad is left to the few that don't. One file serves them all (`port/runtime/touch_menu.c`),
and a screen only has to say what is unusual about it.

| Screen | Touch |
|---|---|
| Items, magic, junction, Guardian Forces, abilities, status, switch, config, saving, cards, tutorial | Everything |
| Shops, the junk shop, naming, save points, the party and its junctions, the title, lessons | Everything; they are on the lower screen too |
| Exchanging magic, making things, shops | Choosing a number is dragging across or up and down it, and a tap confirms |
| Where L and R do something | Two arrows beside Back press them (decision 7), and a swipe to the side does the same for the next member or Guardian Force |
| Triple Triad | Everything; cards can be dragged too. Rules is beside Back |
| Battles | Everything but the timed moves; Escape is beside Back |

Step 4 (26 December 2026): Triple Triad, by tapping and by dragging, from the first question to the card won. The board is on
the lower screen as the game draws it, and the chosen card is large on the upper one, over the dimmed room. It went as
"What FF9 doesn't have" expected: a tap sets the game's own cursor and confirms. Nothing of ff9-3ds's `tm_ui.c` was needed. The
layout of `layoutCardSlot` is flat, so the touch areas need no projection after all.

Step 5 (26 December 2026), but for the dialogue: UI layers and the field screen. While the player walks, the lower
screen shows the room's floor from above with its exits and the player's arrow, the place, the party with its HP, the
time and the gil ("The room's map" in [port/README.md](../port/README.md)). What came out otherwise
than expected above:

- The place names didn't have to be loaded like in a menu: the port reads them from the menus' overlay on the disc once.
  Portraits are left out. In a room, their place in the video memory has the characters' textures, and their palette
  would lie in the second picture.
- Some exits that scripts make are there after all, as dots, because the scripts tell the game where they are. Of the
  131 rooms of Balamb, its Garden, the Fire Cavern, the trains and Dollet, 82 have exits of their own, and 44 have some
  of these dots. In 76 a script can also lead somewhere that neither shows. That counts scenes that only the story
  starts, so fewer doors are missing than that.
- Rooms often have parts of the floor that aren't connected, so the map shows the player's part only.
- While a scene plays the map stays. It goes dark only in rooms that have nowhere to walk.
- Drawing and comparing cost 0.1 ms a picture in Azahar. ff9-3ds's `field_map.c` gave the turn of the map and the arrow.

Step 6 (26 December 2026), its first half: the battle's own windows are on the lower screen as they are, and a whole battle can be
played with the stylus ("Battles" in [port/README.md](../port/README.md)): commands, magic with its pages, items, Guardian Forces,
Draw with stock and cast, limit breaks and their lists, targets by name, the next member, Back, and escaping. So are the
screens with what a battle has brought, over the fight's last picture. What came out otherwise than expected above:

- The hand in the windows goes to the lower screen too. Only when it points at somebody in the fight does it stay above.
- The names of the targets show below even when the player hasn't switched them on with L1, since they are what is touched. The
  d-pad still moves the pointer in the fight as before.
- Everything timed is in slot 6, which stays above and on the buttons. A normal attack's trigger seems to be the same function as
  Renzokuken's gauge without its window (`func_800DDD70` with 0 as its argument; inferred).
- The game's names for what a command does show only in the pause, so there is no help line to move.
- See-through gauges got a dark grey behind them. Over black they would be much darker than in a fight.
- A tap that comes as a window closes, or turns to another member, does nothing. After such a turn a new touch counts from half a
  second on. This was tested on purpose, with the ATB on Active and on Wait.
- It made pictures cheaper, not dearer: 16.6 ms in place of 17.3 in Azahar, over a small battle with three Guardian Forces, since a
  window that hasn't changed isn't drawn again.

Its second half (the same day) is the layout of decision 3, in the game's own windows, letters and colours. The owner has played
with it on the console and kept it (28 December 2026), so step 1's way, which the start menu could put back until then, is gone. What the drawings above didn't say:

- The screen has room for three rows of 22 lines for the party, and four of 37 below. A list shows two of the game's pages of four
  entries side by side, so that no page of the game's is cut in two and the d-pad finds everything where the game thinks it is.
- A tap on a ready member's row takes the place of Next, and the arrows for pages are where Next was.
- The spells to draw stay on the left while Stock or Cast is chosen on the right.
- It costs no more than step 1: 16.4 ms a picture in Azahar in the same battle, against 16.6 with the windows as they are and 17.3 before.

The world map (the same day), decision 10: the game's own full map is on the lower screen, with the region's name above it and the party, the
time, the gil and Menu where they are in a room ("The world's map" in [port/README.md](../port/README.md)). What came out
otherwise than expected above, or needed deciding:

- The map's picture is in the video memory all the time there, since the small see-through map uses it too. Nothing had to be loaded or
  kept.
- `D_800C4D28` has four values, not three: none, globe, small map, full map. SELECT goes through them. While the lower screen has the
  map the first three would look the same, so SELECT opens and closes the full one. That one still has the pointer, the places' names
  and the Ragnarok's autopilot.
- The full map's places are asked of the world's script, which is only safe because everything that it changes is put back.
- The map is 200 by 150 in place of 256 by 192, so that the party keeps its place beside it. The arrows keep their size.
- It goes while the Ragnarok or the Garden takes off or lands. The player's position isn't the player's then.
- Over the sea the game's name for the region is "???", so the line above the map stays empty there.
- In sixteen places, four of them just after flying over an edge of the world, the arrow is where the original's full map
  has it, and points the same way.
- It costs 0.1 to 0.3 ms a picture in Azahar, walking, turning and standing, over a picture without the globe (17.1 for 16.8, 19.2 for 19.1, 20.2 for
  20.0). Coming out of a room takes no longer than before. Only the first time that the program uses the lower screen's layers takes 20 ms
  more, for one picture that is still black, when a saved game starts on the world map.

The title (26 December 2026), as the owner found it wrong to see the same picture twice: the picture is above, and the lines are below
in large windows over black. Loading is below alone, with the picture dimmed above, as the room is behind a menu. Nothing else
showed the same on both screens: the logos, Game Over and the question for a disc are above only, and naming already keeps the room there.

The junction menu (26 December 2026), the first of step 7: all the character's numbers are on the upper screen, now and with what the hand points
at ("The junction menu" in [port/README.md](../port/README.md)). What came out otherwise than expected above, or needed deciding:

- There is nothing to compute. The game has both sets of numbers in memory in every picture of that menu, for its own arrows.
- Everything fits at once, at the size of the game's own letters: 9 stats, 10 more spells, and 41 percentages. The percentages have room for one number,
  so they show what they would become, coloured, as the game's own windows do. The stats show both.
- Three things didn't answer to the stylus: the slots for elements and statuses, whose columns scroll, those for abilities, and what is on Square. The first
  two do now, and Square has a button that is called for what it does, Remove or Info.
- A tap on the list of spells while the hand is still at the stats goes to that spell. The original needs A first.
- The menu had to be asked for all 32 spells to sort them. That is only done when the stat changes, and has a switch, since the list looks different.
- The lesson about junctions plays recorded buttons, so its list is never sorted.

Junction sets (28 December 2026) came to that menu: a set of a character's junctions is kept, and put on anyone, after a page with all that would change ("Junction sets" in
[port/README.md](../port/README.md)). Its button is beside the arrows, and Y does the same.

Still to come from step 5: the choices in a talk as buttons, and the log of what was said.

Still open: **is the squeezed menu text good enough?** Only the prototype on the owner's console can answer this.
