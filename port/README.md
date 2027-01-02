# Native port

This directory holds the native port of the game (New 3DS first). It builds the C under `src/`
for another CPU and replaces the Psy-Q SDK. The work order is in
[docs/port-plan.md](../docs/port-plan.md), and the SDK choice is explained in
[docs/sdk-replacement.md](../docs/sdk-replacement.md).

## Building

`make -j8 port-host` builds the decompilation's C for 32-bit Linux (`gcc -m32`, from
`gcc-multilib`), and `make -j8 port-3ds` builds it with devkitPro's `3ds-dev` (devkitARM, libctru,
citro3d; set `DEVKITPRO` if it isn't in `/opt/devkitpro`, or use the `devkitpro/devkitarm` image, as
CI does). `make -j8 port` does both. Neither needs the disc. Both need `cmake` and PSY-Z checked
out: `git submodule update --init --checkout port/psyz`. The host build also needs `g++-multilib`
and PSY-Z's SDL: `git -C port/psyz submodule update --init external/SDL`. Everything goes to
`build/port/`:

- `port/tools/portify.py` copies each C file and header there and adapts the copy. `src/` and
  `include/` are never changed.
- Every copy is compiled with `port/include/port_prelude.h` force-included and `NON_MATCHING`
  defined. The prelude turns `INCLUDE_ASM` into nothing and replaces the PS1-only macros: the
  GTE macros (`port_gte.h`), and common.h's OT link, `$gp` and address macros
  (`port_common.h`, `port_mem.h`).
  It is compiled with `-fno-aggressive-loop-optimizations`: the decompilation declares arrays
  it indexes past as `[1]`, and gcc would otherwise stop a loop over one at its first element.
- `port/config/patches.txt` holds exact-text replacements for the few spots nothing else can
  reach, each with the number of times its text must occur, so a patch that stops applying
  fails the build. `port/config/addr_plain.txt` lists literals that look like main RAM
  addresses but are numbers. `port/config/overrides.txt` lists game functions the port
  replaces; they are weakened in the object that defines them, and the port's definitions are
  in `port/runtime/kernel.c` (the game's writes to the BIOS's kernel tables, which the host
  doesn't have). `port/config/psx_data.txt` lists data objects the C defines that still go at
  their PS1 address in `psx_ram`, because something reaches them through it (an OT that PSY-Z
  follows by its 24-bit links).
- A handwritten asm file (an `hasm` subsegment) is built from the C file of the same name
  beside it, when there is one: `src/lzs.c` for `src/lzs.s`. The PS1 build never compiles
  those.
- Each binary's objects are linked into `build/port/<target>/bin/<binary>.o`.
  `port/tools/link_report.py` then lists what each binary needs from outside itself and the
  binaries loaded under it. `build/port/<target>/missing.txt` holds the functions that have no
  C yet; the other kinds are in the files beside it.
- `build/port/addresses.txt` lists the main RAM addresses `portify.py` wrapped in `PSX_ADDR`
  because the decompilation doesn't mark them yet.
- `port/tools/gen_link.py` writes the link data into `build/port/<target>/gen/`, from the
  objects and the committed configs (docs/port-design.md sections 4 to 6): the name prefix maps
  for each binary, `psx_syms.ld` with every data symbol's place in `psx_ram`, the trampolines
  for calls into whichever overlay is loaded, the overlay table, the native function index, and
  `linkinfo.json`. `report.txt` lists what needed a guess. Each binary's object is renamed with
  its map, and all of them are linked together with the target's runtime into
  `build/port/<target>/program.elf`, without a C library: `program.txt` lists what that link
  still needs.
- `port/tools/gen_relocs.py` makes `psxrel.bin`, the relocation tables, from the disc's
  binaries and the decompilation's split of them (`make extract` and `make split` first):
  `python3 port/tools/gen_relocs.py build/port/host/gen/linkinfo.json build/port/psxrel.bin
  build/port/relocs.txt`. It holds no game bytes but is derived from them, so it is made on
  the player's machine and never committed or shared. `port/config/trampolines.txt` lists
  extra addresses that need a trampoline, when it asks for one. `port/config/pointers.txt` says of each word
  whose value alone makes it look like a pointer whether it is one. CI runs it with `--strict`, which fails
  on such a word the file doesn't have.
- `port/install/` makes the same `psxrel.bin` in a browser, for players who have no split: `psxrel.js` follows the rules of
  `gen_relocs.py`, and `disc.js` reads the disc image and says in plain words what is wrong with one. `port/tools/gen_recipe.py
  build/port/3ds/gen/linkinfo.json build/port/3ds/recipe.json` writes what it has to know, from committed files and never from the disc.
  `port/config/listed_pointers.txt` has the hundred pointers that only the split knows, and `--strict` compares it with the split.
  `node port/install/test.js DISC1.bin build/port/3ds/recipe.json build/port/3ds/psxrel.bin` checks that both ways give the same file.
- `python3 port/tools/build_page.py`, after `make port-3ds`, writes the install page for players, `build/port/install.html`: one file with the program and
  all it needs in it, for one build. It works from any web server and as a file on the computer, loads nothing and sends nothing. In Chrome
  and Edge it writes to the SD card itself; elsewhere it gives a zip. `node port/install/page_test.js build/port/install.html
  build/port/3ds/psxrel.bin OUT DISC1.bin DISC2.bin DISC3.bin DISC4.bin` plays it in Chromium with real discs, and compares every file that comes out.
- The host build also links the program you can run, `build/port/host/ff8`: the game's code,
  the runtime in `port/runtime/` and the C library. Every function still listed in `program.txt`
  is a stub (`port/tools/gen_stubs.py`) that stops the program and names the function the game
  called, and so is every function of the native index that has no C, for a data word that
  points to it. The runtime maps `psx_ram` at `0x02000000` with the scratchpad's page below it, reads
  `psxrel.bin` and checks its link id, loads main's data from the disc and relocates it, and
  then calls the game's `main`, which the link renames `ff8main`:

  ```
  build/port/host/ff8 --disc "rom/<disc 1>.cue" [--disc "<disc 2>.cue"]... [--overlay menumain] [--no-game] [--continue-missing]
                      [--software] [--scenario FILE] [--frames N] [--pad VBLANK:BUTTONS]... [--frame VBLANK:FILE]...
                      [--scenario-pokes FILE] [--ram-at FRAME:FILE]... [--watch-kernel] [--wav FILE]
  ```

  The disc may be a `.cue`, a raw `.bin` or an `.iso`. PSY-Z's libcd reads it through the
  runtime (`Psyz_CdSetReadCB`, with a Mode 2 header made up for an `.iso`'s sectors), so the game's
  own reads work on all three; CD audio is PSY-Z's own, from a `.cue`'s tracks only. With several discs of
  the game, it changes them by itself ("Several discs", below). Overlays land
  through the game's loader (task C5, `port/runtime/load.c`): the runtime follows the sectors
  libcd reads, and when the loader finishes a read (`port_cd_read_done`, from a patch to
  `src/cdread.c`, after an LZS-packed file is unpacked and before the read's callback runs) that
  covered an overlay's file and went to its load address, the overlay is relocated and made
  resident for the trampolines. Each overlay's place in `FF8DISC1.IMG` comes from
  `config/SLUS_008.92_FF8DISC1.IMG.lock.yaml`, through `gen_link.py`'s overlay table; on another disc, from
  the disc's own tables. `--overlay`
  loads an overlay before the game starts by calling the same loader (`cdReadSync`, or
  `cdReadAsyncSync` for a packed file), by its file's name: `menumain`, `field`, `mag001` (the
  link's `effect_001`). `--continue-missing` logs each missing function once and returns 0 from
  it, to see what a path needs next. `--no-game --ram-dump FILE` writes `psx_ram` after loading,
  and `port/tools/check_load.py` checks it against the disc's binaries: `python3
  port/tools/check_load.py [--no-main] build/port/host/gen/linkinfo.json build/port/psxrel.bin
  FILE menumain`. The loader keeps its state and its staging buffer for packed files in main's
  data, so `--no-main` leaves main out after `--overlay`. `--pad 300:0x08F0` holds Start and
  the four face buttons on pad 1 from the 300th vblank of the game (libetc's `PAD*` bits, until
  the next `--pad`), for runs with nobody at the controls: the boot's intro loops until a button
  is pressed. `--pad 1000:0x1000 --pad 1010:0 --pad 1100:0x0040 --pad 1110:0` then presses Up and
  Cross on the title menu, which starts a new game (agent/orchestrator.md step 2). `--frame VBLANK:FILE` writes the frame shown at that vblank as a binary PPM.
  `--wav FILE` writes the sound to a WAV file, from the sound driver's start on.
  `--watch-kernel` makes the kernel area of `psx_ram` (`0x80000000` to `0x80007FFF`) read-only
  once the game starts, and logs each instruction that writes there, with the function it is in,
  before letting the write through (`port/runtime/host/watch.c`). Nothing should write there
  (docs/port-design.md section 8); reads through NULL land there and are expected.
  `port/tools/host_trace.py --disc DISC [--out FILE] [-- ARGS]` runs the program with `--continue-missing`
  and the program arguments after `--`, and writes the functions it reached that have no C, in
  order, to `agent/traces/host_boot.txt`, where the agent loop takes them first; with `--out` and
  `-- --scenario FIXTURE`, to a fixture's trace (`host_world.txt`, `host_battle.txt`). It leaves out SDK
  functions that `port/sdk/` doesn't do yet, and writes a trace with no functions when the run
  reached none and didn't stop on an error. The runtime never calls a C library function whose name the game's SDK also has
  (`memcpy`, `strcmp`, `open`, ...), since the game's link defines those; `gen_stubs.py` fails
  the build if it does.
- `--scenario FILE` starts the program in a field, on the world map or in a battle (task C7), from
  a fixture: a few `key=value` lines, described in `port/runtime/scenario.c`, with three in
  `port/scenarios/`. Nothing of the game's is in a fixture. The program boots as usual and presses
  Cross through the intro and the title menu, whose hand starts on NEW GAME for it (a patch to
  `src/menu/menusav/menusav.c`), so the game sets up a new game's state itself. Where `main` would
  then go to the first field (a patch to `src/main.c`), `port/include/port_scenario_main.h` sets
  the variables the game itself sets to go somewhere else: the field's id and where the player
  stands, the way out of a field onto the world map, or an encounter met on the world map. From
  there on pad 1 is a digital pad with nothing pressed until `--pad` says otherwise, and `--pad`,
  `--frame` and `--frames` count vblanks from the scenario's start. `seed=` in a fixture is what
  the game's `rand` starts from, and the random sequences the battle and the world map start from
  the vblank count. `--frames N` ends the program with status 0 at vblank N.
  `python3 port/tools/scenario_check.py --disc DISC [--allow-missing] FIXTURE...` runs fixtures
  for 300 frames each and fails unless each one starts, runs them and ends on a frame that isn't
  one colour; with `--allow-missing` a fixture may also stop at a function with no C yet, which it
  names. CI's disc job runs it on `field.txt`, `world.txt` and `battle.txt`. `pad=` in a fixture
  holds buttons from a frame on, on both sides of the comparison below. A fixture has a new game's
  party and story state, which not every field can start from, and most field numbers have no room on
  disc 1: those crash while loading, as on the PS1. Phase E of `docs/port-plan.md` lists the fields
  that are on the disc and the ten of them that don't start this way.
- `python3 port/tools/soak.py --disc DISC.cue --party 1,5` plays every field of the disc for 2000
  vblanks with random buttons and three characters in the party, and lists what stopped the program, with
  the stack where it crashed. It takes about an hour on four cores. `--kind battle` and `--kind world` do
  the same for encounters and world map entrances. `--kind battle --fight 50` plays each battle to its end, with a
  party of level 50 that has every GF, item and limit break, and random choices in the menus. `--kind effect` with
  `--fight` plays a battle for each battle effect, which it shows for every action. It runs on `--pad-random SEED` (random buttons),
  `--no-wait` (no waiting for vblanks) and a fixture's `party1=`, `party2=` and `var256=`. Two
  runs with the same seed do the same, to the last line of the log: a fixture's clock counts vblanks, whatever
  else the machine is doing (`port/runtime/host/main.c`). Before calling a
  crash the port's, see whether the PS1 gets through the same place (`ram_compare.py`).
- `python3 port/tools/play.py --disc DISC.cue port/scenarios/newgame.route` plays the real start of the game,
  with no fixture: NEW GAME, the infirmary, the class, Squall's desk, Selphie, the first save, Quistis at the
  front gate, the world map and a won battle. It takes five to ten minutes. Buttons at fixed vblanks can't do
  this, because movies and loading take a few vblanks more or less each time. So a route says what to do ("exit
  163", "talk 40"), and the tool asks the program where the game is (`--remote`, `port/runtime/remote.c`) and
  presses the buttons. A route `-` is read from standard input, to play on from there by hand.
  `port/scenarios/firecavern.route` after it goes on to the Fire Cavern, beats Ifrit, comes back out and saves. It
  can also start from a save on the world map: `--card DIR port/scenarios/load.route port/scenarios/firecavern.route`.
  `exam.route`, `dollet.route`, `tower.route`, `seed.route`, `training.route`, `timber.route`, `dream.route`,
  `president.route`, `broadcast.route`, `mine.route`, `galbadia.route`, `deling.route`, `caraway.route` and
  `parade.route` follow, to the end of disc 1 (`docs/port-plan.md`, Phase E item 5), and `winhill.route`,
  `prison.route`, `escape.route`, `missile.route`, `garden.route`, `horizon.route`, `concert.route`, `balamb.route`,
  `trabia.route`, `gardens.route` and `edea.route` go on through disc 2. They need both discs: `--disc DISC1.cue --disc DISC2.cue`. From `tower.route` on, each
  starts from the save that the one before it ends with, so it can also start with `--card` and `load.route`. `orphanage.route`,
  `train.route` (levels, magic and junctions; the story doesn't need it), `whiteseed.route`, `saltlake.route`, `lunargate.route`, `contactpoint.route` with `lunarbase.route`, `ragnarok.route`, `memorial.route`,
  `retrain.route`, `curaga.route`, `tornado.route`, `diablos.route`, `shell.route` (training, magic and a Guardian Force) and `pandora.route` are disc 3, and `adel.route` and `castle.route` go on to Ultimecia on disc 4. The first line of each says which discs it needs.
  `python3 port/tools/field_script.py 726` prints a room's script, with its exits and texts: which doors and people a route has
  to use, and what the story waits for. With `--disc DISC2.cue` before the number, a room of another disc.
  `--azahar` plays the 3DS program in the emulator instead (`port/tools/setup_3ds.sh` installs it), at about
  the console's speed on four cores. The program connects to the tool because its data folder has a
  `remote.txt` with the tool's address. That would work on a console too, but nobody has tried it.
  `--emulator` plays the PS1 game itself, in PCSX-Redux (`bash tools/emu/setup.sh`), faster than the port on the host.
  It takes the disc that the route starts on, any of the four, but `boss`, `strong` and `battles plan` work in the port only.
  The same routes work there, and a save goes from one to the other: `--card` takes the `bu00` of either. With
  `--states FILE` the tool writes down what the game would save after each line, and
  `python3 port/tools/play_compare.py PORT_FILE PS1_FILE` prints where the port and the PS1 went apart for good. The `frame`
  lines give a picture of both at the same place.
- `python3 port/tools/ram_compare.py --disc DISC.cue port/scenarios/field.txt` compares the
  program's `psx_ram` with a PS1's main RAM at the same frame of a fixture (task C8), which shows
  where the port behaves differently from the game. It needs the emulator (`bash
  tools/emu/setup.sh`). The program writes `psx_ram` at the start of the mode's frame 300
  (`--ram-at FRAME:FILE`; the patched top of the field's frame loop counts them) and the variables
  the fixture set (`--scenario-pokes FILE`). `tools/emu/scenario.lua` then starts a new game in the
  emulator the same way, with Cross and the title menu's hand moved to NEW GAME, sets the same
  variables and seed where `main` is about to enter its first mode, and writes its RAM when the
  field's frame function is entered for the 300th time. Frames are the game's, not vblanks: the
  PS1 spends more vblanks loading from the CD. `port/tools/ram_diff.py` compares the two a word at
  a time, taking a pointer into `psx_ram` or the scratchpad, a native function's address and a
  link to the end of an ordering table as equal to their PS1 values, and fails on any byte that
  differs outside the ranges listed, each with its reason, in `port/config/ram_diff.txt` (any
  scenario: what the port doesn't keep in `psx_ram`, and clocks) and
  `port/scenarios/NAME.ram_diff.txt` (this one). CI's disc job and the nightly
  check run it on all three. Every difference is explained in each: `field.txt` at frame 300,
  `world.txt` at frame 200, with the blocks around the player loaded and the player's model drawn,
  and `battle.txt` at frame 80, with the stage and the monsters loaded and drawn. `MARKS` in
  `ram_compare.py` has each mode's frame, and `SEEDS` the functions that take a random sequence's
  start from the vblank count, which get the fixture's seed on both sides. The battle reads its
  files over many frames on the PS1, and the port has them at once, so `buffer=` and `reads=` in the
  fixture hold each read until the frame the PS1 had it. The two also match through a whole fight,
  which `pad=` can play, but for clocks and one frame of phase. What the comparison found is in
  `docs/port-requests.md` (R15, R20 to R22, R24, R28 to R33). A fixture can also open the menu or
  end a battle with `pad=`: `OTHER_MARKS` has the function each of those calls once a frame. In the
  menu, `--frame` past the point where it opens compares any of its screens. They are not in CI,
  because which of the two display buffers is in use there changes from run to run.
  `port/scenarios/cards.txt` plays a whole game of Triple Triad: `--frame 1800` compares it in the middle of the game,
  with every difference explained. Triple Triad runs at 60 frames a second and sees a button a frame later on the PS1 than
  in the port, so the emulator holds each button a frame earlier there (`PAD_LEAD`). It isn't in CI either.
- `python3 port/tools/ram_sweep.py --disc DISC.cue --kind field --walk 102-129 165` does the same for many rooms, and
  `--kind battle 0-6 58-62` for battles, in some 10 to 40 seconds each: one emulator boots once and starts every fixture from a
  saved state (`port/tools/ram_sweep.lua`). With `--walk` the player comes in through a real entrance and walks, talks and
  opens the menu at random. Battles are fought with random commands, and the port gets the frames in which the PS1 had
  its files, as in `reads=`. It prints what differs for each data symbol, without what is known to be harmless, and how to read that is at the
  top of the script.
- `python3 port/tools/effect_compare.py --disc DISC.cue 276` plays a battle effect in the port and in the PS1 emulator, in
  place of the monsters' own (`effect=` in a fixture, which the emulator follows too), and puts their pictures from the
  effect's start on in one image, the port's above the PS1's. It takes a minute or two for each effect. With `--natural` and a
  `--fixture` it compares an effect where the fight itself shows it.
  `--film` compares every picture from the effect's start to its end, to find what flickers: 16 pictures miss it. It lines the
  two up by the battle's frames, says where the port's picture changes in another way than the PS1's, and makes a film of both side by side.
  `--film --summon 116 185` does it for Guardian Forces, `--azahar` with the 3DS program in place of the host's, and `--smooth` also looks at the
  pictures that smoother battles put between.
- `python3 port/tools/unset_check.py --disc DISC.cue 1-20 251` finds what depends on a local variable that the game never sets. The
  original gets what is left on the PS1's stack there, and the port gets something else in each build, so a picture or a pointer can be right
  on the host and wrong on the 3DS. It builds the host program twice, with such locals filled with zeros and with a pattern (`make -f port/Makefile
  port-host UNSET=zero PORT_OUT=build/port-zero`), plays each effect or fixture with both and compares every picture. Run it on each
  effect that gains its last C. `--frames 20000 battle:9 field:180 world:3` plays a whole fight or a walk with random buttons, as `soak.py`
  does, and `--pad-random` does the same in fixtures such as `port/scenarios/menus.txt`. It compares while both play, and stops at the
  first difference. For a room of another disc, give that disc's image and `--disc-number`.
- `python3 port/tools/unset_orders.py --disc DISC.cue` looks for the same in what random buttons seldom choose. It gives each order that
  a battle allows once, with both programs side by side: every item, spell and Guardian Force, all of Quistis's, Irvine's, Zell's and the
  guests' limit breaks, several of the others', the commands, and the spells of 17 battles to draw. All of it takes some 40 minutes.
  `limit:1:8` is one of them.
- The host program's SDK is PSY-Z (`port/psyz`, task C5), built by its own CMake project into
  `build/port/host/psyz/` for 32-bit Linux, with the 24-bit primitive tag relative to `psx_ram`
  (`PSYZ_ARENA_TAG`). The program calls `Psyz_ArenaInit(psx_ram, 0x200000)` first and lets PSY-Z
  allocate its own buffers only in `[0x80008000, 0x80010000)` (docs/port-design.md section 8).
  PSY-Z's platform layer is SDL3's, built static with no X11 or Wayland: the program is headless
  and SDL uses its offscreen driver, with PSY-Z's own frame limiter for the vblank, since that driver
  has no display to wait for. Its renderer is SDL_GPU, which needs a Vulkan driver even
  then: a machine with no GPU uses Mesa's software one, lavapipe, 32-bit for this program
  (`mesa-vulkan-drivers:i386`, which `tools/agent/setup-cloud.sh` installs). That keeps PSY-Z's own platform code, which task C6 needs
  for its software renderer, instead of a second, null platform to maintain. The program must
  hold none of the game's bytes, and the SDK's tables are the game's too: PSY-Z makes libgte's
  tables from their formulas, and is built without libspu's reverb presets
  (`PSYZ_SDK_REVERB_PRESETS=OFF`), which the program passes it from main's own copy once main is
  loaded (`port/runtime/host/main.c`). `port/sdk/` holds the glue:
  - `gte.c`: the `port_gte_*` calls of `port/include/port_gte.h` on PSY-Z's GTE, one register
    move or command at a time, as the PS1 macros do.
  - `libc.c`: the C library names the SDK defines (`port/config/sdk_libc.txt`). The build
    renames the game's references to `psyq_<name>`, so none reaches the host's C library by
    accident, and each is defined from a chosen source: the host's C library where it does the
    same (`memcpy`, `strlen`, `sprintf`, ...), PSY-Z's file functions for `open`, `read`,
    `write`, `lseek` and `close` (the BIOS's flags and memory card paths), and the BIOS's
    15-bit `rand`.
  - `psyq.c`: what PSY-Z lacks (below).
  - `press.c`: libpress, for the movies, in place of PSY-Z's (below).
  - `layout.h`: the PS1 sizes and offsets of the structs the game passes to the SDK, checked
    at compile time against both the decompilation's `include/psxsdk/` (`layout_game.c`) and
    PSY-Z's headers (`layout_psyz.c`).
- `port/tools/check_nodata.py [--linkinfo LINKINFO] FILE...` fails if a built file holds any of
  the disc binaries' data, other than what the C itself defines (with `--linkinfo`, the data
  objects in `gen_link.py`'s "defined in C" list). CI runs it on the host program.

### Several discs

All four discs have the same main program and the same overlays, but for tables of what is on each disc. So
the program is built for disc 1, `psxrel.bin` is made from disc 1, and both run any disc. A few leftover bytes
between strings and tables differ too, which nothing reads. `port/runtime/load.c` finds the rest when the
disc is in the drive:

- where the overlays are: from the disc's table of contents and the tables in the battle's and the field's
  overlay. `psxrel.bin` says which entry is each overlay's;
- the field overlay's tables of the disc's fields and movies. They have another size on each disc and move the
  data behind them, by 4200 bytes on disc 2, 6896 on disc 3 and -2688 on disc 4, and the addresses in the
  overlay's code with it. The runtime reads the new addresses from that code, keeps the tables in memory of
  its own, and moves the rest back to where disc 1 has it.

When the game asks for another disc, its screen calls `port_disc_insert` first (`port/config/patches.txt`).
If the user has that disc's image, it is in the drive at once, and the screen doesn't show. Without it, the game
asks, as on the PS1. `disc=2` in a fixture starts on disc 2:

```
build/port/host/ff8 --disc "rom/<disc 1>.cue" --disc "<disc 2>.cue" --scenario FIXTURE
```

A fixture for the world map with `disc=` needs that disc's image first, or alone: it starts as if from a field,
and the change of discs has replaced the field's overlay. `ram_compare.py` runs a fixture with `disc=` on
the PS1 emulator too, but the data after the field's tables has another address there, so its list of
differences is long.

### Sound

The game's sound driver writes the SPU's registers itself, so the port emulates the SPU at register
level (task D3), with ff9-3ds's SPU in `port/spu/`: 24 voices with noise, pitch modulation and volume
sweeps, envelopes and the reverb. PSY-Z has a register-level SPU too, but it lacks those three and the
SPU interrupt, which the game's streamed music and movies need, and ff9-3ds's was written for the
3DS's second core. `port/sdk/spu.c` stands in front of it and defines PSY-Z's `Psyz_Spu*` functions, so
libspu and the game's own writes both reach it and PSY-Z's SPU isn't linked. The game's stores go to
plain memory (`port_hw_addr`), and what they changed goes on to the SPU when the game next asks for
that register, calls libspu, or at the end of a tick of the driver's timer. The SPU makes 183.75 samples
a tick (240 ticks a second), so the sound follows the driver's time and not the host's. The
game plays no CD audio (it never sends the drive a play command), so none is mixed in.

Music and voices too long for SPU RAM, and the movies' sound, are streams: two voices loop over a buffer
of two halves, the SPU interrupts as they enter one, and the game's callback refills the other. The
interrupt runs on PSY-Z's interrupt thread, once the tick that raised it is mixed. The opening movie's
first 20 seconds on the host are the disc's own samples, decoded separately, from end to end
(correlation 0.97 to 1 at one offset).

On the 3DS the SPU runs on the New 3DS's second application core (`port/runtime/3ds/spu_client.c`, from
ff9-3ds): the register writes, the ticks and the SPU RAM transfers go to it through a ring, and the
envelope levels come back a tick late. `audio.c` queues what it mixes on one NDSP channel, about 46 ms of
it, and changes the channel's rate by up to half a percent to keep that length. It takes the place of
PSY-Z's own 3DS output, which mixes whole buffers under a lock the game's writes would wait for, and
places a write to the nearest 11.6 ms.

The intro's music (`--frames 1800 --wav FILE`, no buttons pressed) matches PCSX-Redux's: aligned
at its first sound, the levels are within 0.3 dB, every band of the spectrum up to 20 kHz within
0.4 dB, and the waveforms correlate at 0.76 to 0.98 over each two seconds. What the 3DS program
gives NDSP in Azahar matches as closely.
PCSX-Redux's reverb rings longer than the port's (about 23 dB a second against 30, with the settings the
game starts with). The port's decays exactly as PSY-Z's SPU does, whose tests hold a console's output.

`python3 port/tools/audio_compare.py --disc DISC.cue`
records both and compares them, in under a minute (it needs numpy and `bash tools/emu/setup.sh`), and
CI's disc job runs it; with `--port` and `--emu` it compares two recordings made some other way.

### The 3DS program

`make port-3ds` also links `build/port/3ds/ff8.3dsx` (task D1), for the Homebrew Launcher on a New
3DS or for Azahar. It is the host program's start-up on PSY-Z's 3DS platform layer
(`port/psyz/psyz/src/3ds/`, built by PSY-Z's own `3ds.cmake`), which sets up the screens, the 804 MHz
clock, the pads, HOME and sleep, and the data folder before `main` runs:

- `port/runtime/3ds/main.c` takes the place of `host/main.c`. `psx_ram` is at `0x08000000`, the
  start of the application heap, which PSY-Z's start-up keeps for its arena before malloc sees it
  (the link wraps `__system_allocateHeaps`, docs/port-design.md section 9); the program checks
  that the arena is `psx_ram` and stops if not. The scratchpad is a plain array. The rest
  is as on the host: `psxrel.bin`, the disc, main's data, the reverb presets, then `ff8main`.
  It logs each change of pad 1's buttons, as the game reads them.
- `ctr.c` is its libctru side, apart from PSY-Z's headers (both define `s32` and `u32`, as
  different types): everything written to stderr also goes to `ff8.log` in the data folder and
  to the debug log (Azahar's, or gdb's). A thread on core 2 writes the file and flushes it to the card, so that
  a line costs the game no wait and isn't lost when the console is switched off. A CPU exception on any of the
  program's threads is logged with its registers and the calls on its stack, and the bottom screen says so until
  START ends it. After a fatal stop the bottom screen keeps the log until START.
- `perf.c` tells how long things take: once a second at the foot of the bottom screen, and in the log every 5
  seconds, a `perf` line. It has the pictures shown a second (a field shows 30, a battle 15), and the time the
  game's core was busy for each, average and worst, split into the game's own code, its drawing calls, showing
  the picture and waiting for the GPU; how long the GPU drew; how much of core 2 the SPU and the movies took;
  the sound buffers that came late; and the disc's reads. Free memory is logged at the start and
  every minute. A picture that took longer than the game gives it (34 ms in a field, 67 in a battle or a movie) gets
  a `long picture` line of its own, so that the log says in which room it was. Where the picture doesn't change for a quarter of
  a second, as in most loads, a `long wait` line has the longest time between two VSyncs instead. Both say how much of it was
  waiting for the disc. The waits for `play.py` count nowhere.
- `bottom.c` draws the lower screen while the game runs ("The menu on the lower screen", below). Without that, the
  log and the statistics have the lower screen to themselves.
- When a person plays, `main.c` raises the vblank's interrupt for the vblanks that pass while the game works
  too. PSY-Z raises it from `VSync` only, so a battle, which counts them, showed each picture for five vblanks
  and not the PS1's four. A scripted run goes without, to be the same each time.
- `include/ucontext.h` and `context.c` give `port/sdk/psyq.c`'s threads the part of
  `ucontext.h` they use, since the 3DS's C library has none.
- The stubs are ARM code (`gen_stubs.py --arch arm`). `port/tools/check_3dsx.py` fails the
  build if the `.3dsx` holds a relocation the 3DS's loader refuses: one that points below the
  program, which gcc makes by folding a subtraction into a symbol's address
  (`array + (addr - 0x1F800000)`). `PSX_HW` and `port_hw_addr` take the address's low bits
  instead for that reason. The data symbols' places in `psx_ram`, above the program, are stored
  as offsets past its end, which the loader turns back into the same addresses.

The data folder is the `.3dsx`'s folder on the SD card: put `ff8.3dsx` in `sdmc:/3ds/ff8/`. A
`.3dsx` sent with `3dslink` uses `sdmc:/psyz/`. A program with no path at all, as an installed title or in an
emulator, uses `sdmc:/3ds/ff8/` too (`port/runtime/3ds/title.c`), so a title and the `.3dsx` share their saves. The
folder holds disc 1 and any others of the game (each a `.cue` with its `.bin`, a `.bin` or an `.iso`; what they are
called doesn't matter, and an argument, `3dslink ff8.3dsx -a DISC`, is used alone), and
`psxrel.bin` made for the 3DS's link: `python3 port/tools/gen_relocs.py
build/port/3ds/gen/linkinfo.json build/port/3ds/psxrel.bin build/port/3ds/relocs.txt`. The host's
`psxrel.bin` is refused, since the two links differ. PSY-Z keeps the memory cards there (`bu00/`,
`bu10/`), the autosaves are in `autosave/` ("Autosaves", below), and the program writes `ff8.log` at each start. Sound needs the DSP's firmware in
`sdmc:/3ds/dspfirm.cdc`, which the DSP1 homebrew dumps from the console; without it the game runs silent.
With a `tests` folder of fixtures there, and none of the files below, a menu on the bottom screen asks what to
start, and each start's log goes to `logs/` instead.
A fixture copied there as `scenario.txt` starts the program in it, as `--scenario` does on the host,
and a `run.txt` with `--pad`, `--frame`, `--frames`, `--wav` and `--continue-missing`, one on each line,
does what they do there (`port/runtime/script.c`).

The buttons, from the table in `ctr_set_buttons` (`port/runtime/3ds/ctr.c`), which PSY-Z takes in place of its own:

| 3DS | PS1 | In the game, with its standard controls |
|---|---|---|
| A | Cross | confirm, talk |
| B | Triangle | go back; in a field, walk while it is held |
| X | Circle | open the menu; in a battle, the next character |
| Y | Square | challenge to cards |
| L, R, ZL, ZR | L1, R1, L2, R2 | |

START, SELECT and the d-pad are the same. `--pad`, `run.txt`, fixtures and
routes name the PS1's buttons and go round the table.

**The pictures of the buttons** are the 3DS's too (`port/runtime/signs.c`): A, B, X, Y, L, R, ZL and ZR, in every text and menu that had a symbol of the PS1's.
They are our own drawings in the size and colours of the symbols. START, SELECT and the d-pad keep the game's. Right after the game sends its sheet
of icons to the video memory, which it does once, at its start, ours go over the symbols there. The three pages of the tutorial about the controls are finished
pictures, and get the letters alone when one is loaded; their drawing of a DualShock stays, and they don't follow Config, as on the PS1. Only the video memory changes, not the game's own.

- When a player changes the buttons in Config ("Controller", Customize), the pictures follow without help: the game looks up which button of the pad has
  the function, and the picture stands for that button. Duel takes the buttons of the pad as they are, whatever Config says, and shows them so.
- The host program draws the PS1's symbols, since it is compared with the PS1. `--signs 3ds` or `--signs ps1` changes it in either program, and
  `render_compare.py` gives the 3DS's `ps1`.
- `signs A B` in a route of `play.py` fails unless the picture shown has these buttons, and none of the PS1's symbols. `extras_touch.route` does it,
  and `signs_touch.route` goes through Config, the tutorial, and Zell's Duel in the status menu:

```
python3 port/tools/play.py --disc DISC.cue --signs 3ds --scenario port/scenarios/menus_zell.txt port/scenarios/signs_touch.route
```

**The Circle Pad** is the left stick of a DualShock (`port/runtime/stick.c`), as the PS1 game has it: it walks in any direction in fields, on the world map and in
vehicles, slowly when it is pushed a little and running from about three quarters on. It has no switch, since that is the original. In windows, menus, battles, cards and small games
it goes on being the d-pad too: the original takes the stick for the d-pad in most of these, but some of a battle's code looks at the buttons alone. The Config menu has the
game's "ANALOG input" now, which it greys out for a pad without sticks. "Vibration function" stays grey, as the 3DS has no motors. The C-stick does nothing.

A scripted run has a digital pad as before, so that recorded routes play the same. A fixture can ask for a stick with `stick=` (`port/runtime/scenario.c`), and
these two walk and run at odd angles, in a field and on the world map. After 200 frames the player stands on exactly the same spot as on the PS1 and looks the same way:

```
python3 port/tools/ram_compare.py --disc DISC.cue --frame 200 --player port/scenarios/stick.txt
python3 port/tools/ram_compare.py --disc DISC.cue --frame 200 --player port/scenarios/stick_world.txt
```

**What a player is told.** When something is missing, the lower screen says what it is and what to do, before the game
starts: no disc image, no `psxrel.bin`, one that was cut short or one for another build, an old 3DS, or no DSP firmware (then A plays on without sound). Scripted
runs and a card with a `tests` folder skip the pages about files. `python3 port/tools/start_check.py --disc DISC.cue` leaves each out in Azahar
and checks that its page comes up.

In Azahar 2127.1 the program boots to the title menu as the host does (`field_init`, `intro`,
then `menumain` and `menusav` once a button is pressed), on PSY-Z's citro3d renderer, and the
d-pad moves the hand. The intro's music plays, with the SPU on core 2. How much of that core it takes
hasn't been measured on a console yet, and Azahar's clock doesn't tell (it counts up to 1 ms of each
4.2 ms tick with no voice playing).

### The title for the HOME Menu

```
bash port/tools/setup_makerom.sh
make -f port/Makefile port-cia
```

This packs the same program as `build/port/3ds/ff8.cia`, which FBI installs. It needs Pillow, and makerom, which the first line builds from its source
at a pinned commit into `build/makerom/`. It holds none of the game's data, and reads the discs and `psxrel.bin` from `sdmc:/3ds/ff8/` as the
`.3dsx` does. Both come from one link, so one `psxrel.bin` fits both.

- `port/title/title.rsf` says what the title is and may do: 124 MB, 804 MHz with the L2 cache and core 2 on a New 3DS, and 64 MB on an old one, which only
  shows that it can't run the game. A `.3dsx` has the Homebrew Launcher's rights; a title has just these. `port/tools/check_title.py` fails
  `make port-3ds` when the program makes a system call that isn't in the list. The services in it were found by reading the code.
- **The title id** (`UniqueId`) is `0xF8F08`. On 31 December 2026 it was in neither Universal-DB's whole list nor GBAtemp's "Homebrew CIAs UniqueID
  Collection". 3dbrew wasn't checked. It never changes, since a console would keep both titles.
- `port/title/draw.py` draws the icon and the banner. They are our own, and nothing of Square's may go in. `port/tools/make_banner.py` makes the
  HOME Menu's model of the banner.
- `start_check.py` installs the title in Azahar too, when it is there. Azahar has no HOME Menu and doesn't hold a title to its settings, so the
  banner, and whether the settings are enough, are for a console to show.
- It can't restart into a new build, so "Update from a phone" and `hwrun.py`'s runs one after another stay with the `.3dsx`.

### Sleep and the HOME Menu

With the lid shut the console sleeps, wherever the player is, and the game goes on where it was when it opens. The same goes for the
HOME Menu. `port/runtime/3ds/rest.c` stops everything the program has going meanwhile, so that nothing keeps the console busy: the game's
clock, its sound driver, the sound's thread, the reads from the disc and the watchdog of `hwrun.py`. An autosave that is being written gets to its end first, and the log is on
the card. The buttons and the stylus that are down when the player comes back count once they have been let go.

- **What the system does for the program** stops as well (`power.c`): the infrared chip isn't asked for ZL, ZR and the C-stick every 10 ms, and the processor goes back to its
  ordinary clock without its second cache. Both come back at waking. `sleep_keep=1` in a fixture leaves them on, to compare.
- **The log** says `system: the console goes to sleep, battery 84.3%`, and at waking how long it was, what the battery lost in an hour, whether
  something ran meanwhile, whether the wireless is on (the system's own number for it), and whether the disc is still read. With the lid shut for 10 seconds and no sleep, it says so.
- **Whether the program stood still.** The processor's clock counted 20% to 51% of the time in the first sleeps on a console, but that isn't time in which the program ran. In the first test of an
  hour (31 December 2026) it counted 1156 s of 47 minutes, while a wait of one second on core 2 lasted until the lid was opened, and the system asked the program to sleep just once. So a thread on
  each of the program's cores now looks at the clock chip, every second in the first minute and then every 10. `core 2: the program ran there for 0 s, in 2 looks` is one that stood still. What the
  processor's clock counts meanwhile (`seconds counted+missed: 1156+1692`, in an order that isn't known) could be the system at work for the wireless, or only the clock: a program can't see that.
- **What the console loses by itself** is needed beside that. When the program ends, it writes the battery to `battery.txt`, and the start menu then says what was lost since. So: end ff8
  with START in the start menu, shut the lid on the HOME Menu, and start ff8 again after an hour or a night. The battery comes from the console's power chip in tenths of a percent, so an hour is enough.
- **A night on the owner's New 2DS XL** (30 December 2026), before any of this: 7 h 34 min, from 93% to 54%, 5.2% an hour, though nothing of the program's ran. The test of an
  hour after it (test 20): 47.8% to 45.4% in 67 minutes, 2.1% an hour. Then the same console with ff8 closed, the lid shut on the HOME Menu: 43.5% to 36.2% in 1 h 10 min,
  6.2% an hour. So the console loses at least as much without ff8, and what drains it isn't the program. Single hours are rough, since the battery's reading moves in steps, so the
  three numbers don't say that ff8 saves anything.
- **Two screens used to stay awake for good.** "Update from a phone" has the Wi-Fi on, with which a console can't sleep. It now switches it off when no phone has
  asked for anything for four minutes, or one minute after the logs were sent, never in the middle of a transfer, and A switches it on again with the same code. And the screen
  after a crash didn't answer the lid or HOME.
- `agent.txt` keeps the console awake on purpose, between runs too. Delete it when the runs are done.

Azahar has neither the HOME Menu nor sleep. `--away VBLANK:sleep:SECONDS` and `--away VBLANK:home:SECONDS` do what libctru does for the program, without
the system's part. `away_check.py` plays eight scenes with and without it, and compares the pictures, the sound, the saves and what ran meanwhile: a room, the world map, a
battle in the middle of a spell, a movie, a load, a save, the menus and a dialogue with music.

```
python3 port/tools/away_check.py --disc DISC.cue
```

What only a console shows: whether it goes to sleep and wakes up, what the battery loses, and whether the screens, the sound chip, the Wi-Fi, ZL and ZR and
the card are as before. The start menu has two tests for that (13 and 14).

### The menu on the lower screen

The game's menus show on the lower screen as the game draws them: 384 pixels squeezed into 320, line for line. The
upper screen keeps what it showed before, at half brightness: for most, the room the menu was opened from. Besides the
main menu and the screens opened from it, these are naming, shops, a save point and lessons.

The title has only its picture on the upper screen, and only its lines on the lower one, each in a window that is large enough to tap
(`port/include/port_title.h`). The lists of saves behind them are on the lower screen, and the upper one keeps the picture,
dimmed. The logos, Game Over and the screen that asks for a disc are on the upper screen alone.

- In the main menu the stylus moves the game's hand to a line, or to a member of the party where the game asks for one.
  Lifted there, it confirms, as A does.
- The screens behind it do the same with their rows, entries at the top, pictures and columns. A tap on an entry that a
  blinking hand was left at goes back first. The arrows of a list with pages turn them, and so does a swipe to the
  side, 48 pixels or more. The bars and choices in Config, and ON and OFF in Status, are set by touching or dragging
  along them.
- Where a number is chosen (how much to buy, make or exchange), dragging to the side changes it by 1 for each 6
  pixels, as left and right do, and dragging up or down by 10 for each 24. A tap on its window confirms.
- Letters are touched in the screen for names, and Back takes one away, as B does. A tap turns a page or a lesson on.
- Two arrows beside Back press L and R. They show only where the game uses those: for the next member or Guardian Force,
  the pages of a lesson, and the other letters for a name.
- A swipe to the side brings the next member or Guardian Force too, or the one before, wherever L and R do that: to the left for the next.
  Over a list that the hand is in, it turns the pages as before.
- Triple Triad is on the lower screen too, and the chosen card is large on the upper one ("Triple Triad", below).
- Back, at the foot of the screen, goes back in all of them, as B does. The buttons work as before.
- L, R and SELECT, held together for half a second, show the log and the statistics, and hide them again. So does Close, beside them. There is no button for it, since it's for tests. The log goes
  to the SD card all the time, and shows by itself when the game stops with an error. Nothing else uses these three together: the PS1's reset needs L2, R2 and START too, and
  Luma3DS opens its own menu with L, down and SELECT.
- While the player walks in a room, its map has the whole screen, without buttons ("The room's map", below). X opens the menu.
- In a battle the game's own windows are there, and all orders can be given with the stylus ("Battles", below).
- After the SeeD exam, a report on it is there, and later in the main menu ("The report on the SeeD exam", below).
- Beside the junction menu, the upper screen shows all the character's numbers ("The junction menu", below).
- Beside the status menu, it shows the character with their weapon, as in a battle, and at the junk shop with the weapon that the hand is
  at ("The battle model", below).
- Y in the start menu, or `--one-screen` in `run.txt`, turns all of this off: the menu is then on the upper screen,
  and the log on the lower one.

`port/runtime/touch.c` follows the stylus, `port/include/port_touch_menu.h` moves the main menu's cursor,
`port/include/port_touch_naming.h` that of the letters, `port/include/port_touch_cards.h` those of Triple Triad,
`port/runtime/touch_menu.c` that of all the other screens, and
`port/runtime/3ds/bottom.c` draws the buttons. PSY-Z puts the picture there (`Psyz_3dsSetLowerScreen` and
`Psyz_3dsHoldUpperScreen`), and the patches at the end of `port/config/patches.txt` connect the game. `--touch
VBLANK:X,Y` holds the stylus in a scripted run and `--touch VBLANK:off` lifts it, also on the host, whose menus answer
the same.

`touch_menu.c` has no list of screens. The patches report the hands, the windows and the calls of the few functions that
move a cursor, for one picture at a time. When the hand isn't at the stylus, the next call returns the row where it
should be, or the d-pad is pressed for the screens that move the hand themselves. Once it is there, Cross is pressed.
Places come from where the game puts the hand and its windows. A screen with something else than rows, such as
columns or a bar, says so in a patch of its own.

`play.py` has `touch` and `hand` lines for this. Nine routes go through the screens and fail when the hand isn't where it
should be, on the host and with `--azahar`. Run them after changing anything here:

```
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/menu_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/junction_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/status_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/swipe_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus_world.txt port/scenarios/save_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menu_shop.txt port/scenarios/shop_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menu_junk.txt port/scenarios/junk_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menu_name.txt port/scenarios/name_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menu_lessons.txt port/scenarios/lessons_touch.route
```

`menu=` in a fixture opens any other menu in their place, by its number in `include/menu.h`.

The buttons look like the game's windows because the game draws them: when the first menu opens and nothing is shown yet,
`port/include/port_touch_strip.h` has its window and letter functions draw them where the picture was, and the runtime
keeps the pixels. Nothing of that is in the repository. Before the first menu, and if the game never gets that far, they
are plain. The game has no setting for the colour of its windows, so there is none to follow.

The arrows for L and R need no list of screens either: a patch marks each place where the game asks whether L is pressed.

**The junction menu.** It is on the lower screen as the game draws it, and the upper one has every number of the character beside it, over
the dimmed room: the stats with the spell on each and how many there are of it, the spells for and against elements and statuses, and
what each element and status gets from them. While the hand points at a spell or a Guardian Force, what it would change is
beside the stat of now, yellow with an arrow up or red with one down, as the game colours it. So is a spell that comes or goes, also one that
is taken from another stat. The percentages show what they would become, as in the game's own windows for them. A stat that no Guardian Force has opened is grey.
An ability such as HP+20% shows what it would change in the same way, and so does one that is taken off or changed for another. The original shows
nothing there.

- The numbers are the game's. It keeps two sets for its own arrows, `g_junctionPreview` for now and `g_battleChars` for what
  `previewJunctionChange` has just tried, and `port/include/port_junction.h` only reads those. It draws them with the game's windows, letters and
  icons, in the third layer (below), and only again when one has changed.
- For an ability, `port/include/port_junction_ability.h` puts it in its slot, has the game work out the numbers, and puts everything back as it was
  before the game goes on. It is one of the extras, so a scripted run has it only with an `extras` line.
- The slots for the stats, elements and statuses are tapped, and so are the names above them and the icons beside the stats, which bring the
  others in. A tap on the list beside them goes straight to that spell or ability. Tapping the spell that a stat has already takes it off, as
  A does.
- Remove, beside Back, takes away the spell or the ability that the hand is at, as Square does, and Info shows what the Guardian Force
  has learned. They show only where they do something.
- With "Sorted spells" on the Extras page the best for the stat come first in the list, by what the game says each would do.
  For elements and statuses that is the sum of all of them. The spells that don't go there are last. The recorded lesson about junctions always has the original's order.
- With the buttons it plays as in the original, and the game's memory is the same with and without the numbers above.

`junction N SEED` in a route changes N things at random by touch, and fails unless every number is what the upper screen said before, and in the end
what the game has for the next battle. While it points at an ability, no byte of the characters may change.

**Junction sets.** A set is what a member has junctioned: the Guardian Forces, the spell on each stat with how many there were of it, the
commands and the abilities. There is room for eight, which any member can take later. Sets, beside Back at the top of the junction menu, or Y, which is
Square and does nothing there in the original, opens the list. A on an empty place keeps the junctions of the member that the menu is about. A on a set
opens its page:

- **Put it on** has a line for each way that makes a difference: with spells that nobody else has on a stat, with all the spells the set needs, whoever uses
  them, or with the member's own spells only. They bring each spell up to as many as there were when the set was kept. When the member has 32 other
  spells already, the two change a whole place for another, as the magic menu does: what goes is the spell of which there are fewest among those that aren't in the set and that
  the other hasn't got.
- While the hand is at one of them, the upper screen has the member's numbers and spells now and then, in the menu's colours, and the page lists all else: who gives
  which Guardian Force and how many of which spell, what the others lose by it, in junctions, abilities and numbers, and under "Not as it was kept" what is left
  out and why. With one screen the member's nine stats are in that list too. Left and right, the arrows or a swipe turn its pages.
- A asks once more, with the hand on No, and only Yes changes anything. Back always leaves everything as it was, to the last byte.
- The other two lines keep the member's junctions in the place of the set, and clear it. Both ask first.

What it does is done by the junction menu's and the magic menu's own functions, in an order in which a player could do it by hand, so it can't come to anything that
the game itself wouldn't allow: no more than 100 of a spell and 32 kinds, only what the Guardian Forces have learned, and only members who are there. To show
what would happen it does it, compares, and puts everything back.

- **Left out, and said so:** a Guardian Force that this save hasn't got, or that is with a member who can't be asked now; a spell that nobody has, or that others use, or for
  which there is no room among the member's 32 and nothing to change it for; a stat, a command or an ability that no Guardian Force of the set has learned in this save.
- The sets are in `sets.txt` in the data folder (`port/runtime/junction_sets.c`), and never in a save. So saves still load on a PS1, and loading another save, or
  starting a new game, changes nothing in the sets: all saves share the same eight.
- "Junction sets" on the Extras page switches them off. The lesson about junctions doesn't have them.

`port/include/port_junction_sets.h` does all this. `sets_touch.route` goes through the pages. `sets_hand.route` puts sets on in many cases, awkward ones and random ones, then goes back to the same
start and does the same with the buttons in the game's own menus, and every byte of all eight characters has to be the same (`port/tools/play_sets.py`).

```
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/sets_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/sets_hand.route
```

**The Guardian Forces.** While their menu is on the lower screen, the upper one shows more about them (`port/include/port_gf.h`), with the game's windows, letters and icons:

- On the page with all of them: for each, which junctions it has, and the ability it is learning. The one that the hand points at is yellow, and only it also has in grey what it can learn now, without what the game's own list still hides.
- For a single one: the painting from its card of Triple Triad, its level, its HP and who has it junctioned; the ability it is learning with its AP; its junctions, and everything else it has learned.

It is part of the two screens and has no switch, and only reads the game's data. The painting comes from the player's disc, out of the menus' archive, read aside while the menu goes on
(`port/runtime/painting.c`). Cactuar and Tonberry have the cards of Jumbo Cactuar and Tonberry King, and Brothers that of Sacred.

`gf all GF` and `gf GF` in a route of `play.py` fail unless it shows that one and says what the game's memory has. `gf_touch.route` goes through it:

```
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/gf_touch.route
```

**The battle model.** While the status menu is on the lower screen, the upper one has the character as a battle draws them, with the
weapon and the clothes they have now, waiting as they do between two orders. Their name and the weapon's are above. At the junk shop it is the
character that the hand is at, and then the same with each weapon in the list, before it is bought.

- It stands at one angle, where the person and every weapon show well, and the camera doesn't move while it is there. Before it is shown it
  goes through its animation once, unseen, and the camera takes the place from which all of that is in the picture.
- All eleven characters and their weapons work. Zell's and Kiros's are on their own bodies, and Edea has none.
- It is part of the two screens and has no switch. With one screen it isn't there.
- With the model shown or not, the game's memory is the same as without this, from a room and from the world map.

`port/runtime/model.c` does this with memory of its own, since neither the battle's code nor its files are in memory in a menu, and the video
memory has no room for the textures. It reads the body and the weapon from the disc: which files these are is in the battle's overlay. The disc's worker brings them,
64 KB at a time, so that the menu goes on meanwhile. The last 14 files are kept. Then it goes through the animation's steps, 15 a second, puts the bones and the polygons where
the battle's own functions would, in the same order, and draws them into a picture of 192 by 191 pixels, without the GPU. PSY-Z shows
that over the third layer (`Psyz_3dsDrawAbove`), which has the window and the names (`port/include/port_model.h`).

What is see-through, which is only Edea's veil, is mixed with the grey that the window has there, not with its real pixels.

`upper NAME` in a route of `play.py` writes a picture of it, and `model CHARACTER WEAPON` fails when it isn't that one, or doesn't move.
`status_touch.route` and `junk_touch.route` go through it.

| Function | What it does |
|---|---|
| `func_801E62A8` (menusts) | Updates the status menu: `unk39` is the page, 3 the one with the limit breaks |
| `func_801E9684` (menushop) | Draws the junk shop: `menuPhase` is 0 for choosing a character, and 1 for the weapon |
| `func_800BAAC8` (battle) | Has the files for a character or a monster read, by one of the functions after it |
| `func_800B9BF8` and `func_800B9F34` (battle) | Read a body: the skeleton, the polygons, the animations and the textures. The second is Edea's |
| `func_800BA2D0` and `func_800BA640` (battle) | Read a weapon with a skeleton of its own, and one that is a second part of the body, for Zell and Kiros |
| `func_800BCA3C` (battle) | Goes one step on in an animation, which is packed as the differences to the step before |
| `func_800BC420` (battle) | Works out where each bone is |
| `func_800BB1B4` and `func_800BB3F8` (battle) | Put a mesh's points and polygons on the screen |

**Triple Triad.** The game's picture has 224 lines there, and the first 8, which are empty, are left out. Everything in it
is touched as in the menus:

- An answer is tapped. In the list of cards a tap takes one, the arrows in the lower corners or a swipe turn the pages, and a
  tap on the last card taken, or Back, gives it back.
- In a turn, a tap on a card chooses it and a tap on a square puts it there. Back, or a tap on another card, chooses again.
  Rules, beside Back, shows the game's own window with them, as X does. It is there only when the game would show it.
- A card can also be dragged from the hand to its square. Dropped anywhere else, or on a card, it goes back. A dropped card
  is put down where it is, without its flight to the board. The rules, the opponent and the random numbers don't depend on that.
- L in the start menu, or `card_confirm=1` in a fixture, has a card that is put on a square only lie there, a little larger. It
  can be moved, swapped or taken back, until it is tapped again or Place, beside Rules, is touched. A second tap within half a
  second doesn't count. A places it as well, and the d-pad goes on with the game's own pointer.
- After the game a tap goes on, and picks the card to win or gives it back.
- A touch on anything else does nothing, nor does one that begins while the opponent plays or cards move.

`port_touch_cards` works with the game's own cursors (`D_801D3340`), and presses a button only when the game waits for it in that
very picture. The places come from `layoutCardSlot`, whose depth is the projection's distance, so one of its units is one pixel. The
large card is drawn by `drawTriadCard`, where the next picture's background is about to cover it, and read back. That takes two
pictures of up to 12 ms when another card is chosen, and nothing otherwise.

`play.py` has a line for this, `cards`, which plays a game against what the game's memory says and checks each touch:

```
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menu_cards.txt port/scenarios/cards_touch.route
```

`cards_drag.route`, `cards_mixed.route` and `cards_ends.route` drag, mix all three ways and lose, and end in a draw. A route with
`cards random 900 SEED` touches the game at random.

**The room's map.** While the player walks in a room, the lower screen shows its floor from above, and the player's
arrow on it. The place's name is above the map, and beside it are the party's names and HP, the time played and the gil.
There is no button on it: X opens the menu.

- Up on the map is away from the camera, or up in the picture. The room's camera gives the turn, not the one of a movie.
- The map shows the part of the floor that the player can walk on, as large as fits. A gallery or a storey that isn't
  connected to it comes when the player gets there. Higher parts are lighter and lie over lower ones.
- A yellow bar is an exit of the room's own. A yellow dot is one that a script makes and tells the game about, so that
  it can read the next room ahead (`opHandler_PREMAPJUMP`). An exit that only a script knows of isn't there. The map and its
  exits each have a switch on the Extras page (below).
- The map comes when the player has been free to walk in a room for half a second. It stays while a scene plays there,
  and through a door. A room that is only there for a scene has none. It goes for a movie, a battle, the world map, the
  title and Game Over, and a menu or a game of cards takes its place.

`port/include/port_field_map.h` draws it, with the game's own windows, letters and icons, and only reads the game's
memory. It makes two layers (below): the one with the map again when a number, the place, an exit or the part of the
floor changes, and the one with the arrow when that moves. The names of the places are in the menus' overlay, so
`port/runtime/places.c` keeps a copy of them from the disc. The portraits are left out: they are only in the video
memory in a menu, and the rooms use their place.

`lower NAME` in a route of `play.py` writes a picture of it, after a line `extras map,exits`, also on the host, which has no such screen and draws it for
that only. `upper NAME` is the same for the third layer. `--lower` has the host draw them all the time, to compare the game's memory with a run without it.

**The report on the SeeD exam.** When the game shows the result of the exam in Dollet, the lower screen has a report in the game's own windows and
letters: for each of the five marks the points, what the player did, and what it added to the rank or took from it, then the bonus and the
penalty where there are any, and the rank. The game's own page has only the points and the rank, and it leaves the penalty out.
[docs/seed-exam.md](../docs/seed-exam.md) has all the rules, from the rooms' scripts.

- It comes half a second after the game's result and not before, stays while that is read and through the scene after it, and goes when that scene ends and
  the room changes, or with Back. The buttons are the game's meanwhile.
- In the scenes before the result, in which nobody can walk, the map of the last room stays on the lower screen until the report comes.
- Later it is in the main menu: Report, beside Back, or Y, which is Square and does nothing there in the original. Back, a tap, or any of A, B, X
  and Y closes it. The button isn't there before the result.
- Later rooms use the exam's variables for something else, from Timber on. So the port keeps the marks of the last eight exams
  in `exam.txt` in the data folder, never in a save. A save finds its own by the Fire Cavern's time and the exam's flags, which stay in
  the save, and by the play time and the steps. A save from before Timber still has its marks, and needs no file. A later one from another
  console, or from before this was built, has no report.
- "Exam report" on the Extras page switches it off. With one screen it isn't there.

`port/runtime/exam.c` works out the marks and keeps them, and `port/include/port_exam.h` reads the game's variables and draws, in four steps, one a
picture. The line `exam` in a
route compares the report with what the game's own result has in memory. Three fixtures begin at the result, after a good exam, a bad one and one
without much regard for orders, and `seed_report.route` goes there from the save at the end of `tower.route`:

```
for f in good bad orders; do
    python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/exam_$f.txt port/scenarios/exam_report.route
done
python3 port/tools/play.py --disc DISC.cue --card DIR port/scenarios/load.route port/scenarios/seed_report.route
```

**The world's map.** On the world map the lower screen has the game's own full map, the one that SELECT opens in the original, with
the name of the region above it, and the party, the time and the gil where they are in a room.

- It marks what the original's full map marks: the places the player knows (yellow), the vehicles (red, blinking), where the
  player is and looks, and where the camera looks. The arrows are as large as in the original, on a map 25/32 as large.
- The upper screen has neither the globe nor the small see-through map meanwhile. SELECT opens the full map there at once, with
  its pointer and the places' names, and closes it again. In the original it goes from no map to the globe, the small map
  and the full one. In flight the full map is also where the Ragnarok's autopilot gets its goal.
- It is there on foot, on a chocobo, in cars, trains and ships, and in flight, and while a train or a ship goes by itself. It goes while the
  Ragnarok or the Garden takes off or lands, since the camera leaves the player then, and for battles.
- With the lower screen off (Y in the start menu), or while the log is open, all maps are as in the original.

`port/include/port_world_map.h` draws it, and `port/runtime/touch_world.c` decides when it is there. The map's picture and the arrows are in the
video memory all the time on the world map, for the small maps. Whether the player knows a place is up to the world's script, so
the port asks it as the game does, for four places a picture. The first layer has the windows, the map and the places, the
second the arrows and the vehicles, over a piece of the map of its own, since the arrow is see-through. When the world comes up, the first
is drawn in three steps, one a picture, so that no picture has to decode all the textures. `port/include/port_map_side.h` has
what this map and the room's have in common.

`port/scenarios/world_map.route` goes through it, from the world into the menu, the full map and a room, and back:

```
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus_world.txt port/scenarios/world_map.route
```

**Layers.** A layer is a picture over the lower screen that takes a part of what the game draws, while the rest goes to
the upper screen as always (`port_layer_begin` in `port/include/port_mem.h`, `Psyz_3dsBeginLayer` in PSY-Z). It is only
drawn again when that part has changed. There are two, for what stays and what moves, and
a third that is over the dimmed picture on the upper screen while a menu is open (`port_upper_show`), 400 by 224.

A layer only sees that its packets have changed, not a texture or a palette under them. Call `port_layer_again` when one of
those is new. The map does so whenever it comes back. What is see-through mixes with black in a layer.

**Battles.** The windows that the game draws over a fight are on the lower screen: the commands, the lists of magic,
items and Guardian Forces, Draw, the party's names, HP and gauges, and the hand. They are laid out to fill it, in the game's own
windows, letters and colours. The owner has played with this on the console and kept it (28 December 2026).
With one screen they are where the original has them, as in every comparison with the PS1. The upper screen shows the fight, with the
pointer over a target, the damage and the names of attacks. The timed moves stay up there, and on the buttons: Renzokuken,
Squall's trigger, boosting a Guardian Force, Duel and Shot. So does the pause. The buttons do what they always did.

- The stylus moves the hand to a line, and lifting it there confirms. A swipe to the side turns
  a list's page, and so do the arrows below the windows. A tap ends a notice.
- The party has a row each at the top, and the one whose turn it is a brighter one. Below are four lines: the
  commands, or a list with eight entries, which are two of the game's pages side by side. The d-pad goes from one to the other. The
  spells to draw stay in view while Stock or Cast is chosen. Where the original covers the gauges with a small window, as when a
  target is chosen, its highest HP or states are in the gauge's place in each row.
- The blinking arrow at the end of a command's line brings the limit break in, as right on the d-pad does, but it stays there. A tap
  on the line then chooses it, and Back or the arrow puts it away.
- A target is chosen by its name. Without the names (L1 in the original switches them on) the lower screen shows their windows
  all the same, and the d-pad still moves the pointer in the fight. A member of the party can also be touched by the HP.
- Back goes back, and holding Escape is holding L2 and R2. A tap on the row of another member who is ready goes to their commands. A button
  shows only where it does something.
- What the battle has brought is on the lower screen too, over the fight's last picture, and a tap goes on.
- Behind each gauge is a dark grey, since a see-through gauge over black would be much darker than in a fight.

A fight doesn't wait for the stylus, so a touch must not reach a window that it wasn't meant for. `port_battle_follow` looks at what
can be chosen just before the one function runs that would do it, and only that function gets the button. A touch counts only
when the same things could be chosen for 12 vblanks before it began, and until it ends. After the window has turned to another
member, that makes half a second. Whatever else changes under the stylus ends the touch: a target that is gone, a spell that is used up.

`port/include/port_touch_battle.h` does all this. It takes what the nine slots at `D_80102E78` and the two hands have drawn out of the
picture of the fight. `port/include/port_battle_layout.h` draws the windows from the game's memory instead: what stays in the first layer,
and the gauges and the hand in the second, each only when something in it is new. With the stylus away, nothing in the
game's memory differs from a run without the lower screen, also
while `--lower` has the host draw it.

`play.py` has the line `battle` for this, with the orders to give, and checks in the game's memory that each came out as meant.
`--battles-by-touch` does the same with the battles of any other route. `battle late` and `battle random` look for orders that
nobody gave:

```
for r in "battle_touch battle_touch" "battle_limit battle_limit" \
         "battle_active battle_late" "battle_wait battle_late" \
         "battle_active battle_random" "battle_wait battle_random" "battle_active battle_flee"; do set -- $r
    python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/$1.txt port/scenarios/$2.route
done
```

What each function of the game that this hooks into does, from its code, to be checked in the running game:

| Function | What it does |
|---|---|
| `func_80099348` (field) | Runs the field, frame by frame, until something leaves it. It leaves for the main menu on Circle, or for the menu a script asks for |
| `getOpenDialogScale` | Tells how far one of the message windows is open: 0 when it is closed |
| `func_80099180` (field) | Reads the pad once for each picture of the field |
| `opHandler_PREMAPJUMP` (field) | Notes an exit that a script makes among the room's own, with a point and the room behind it |
| `func_801F6324` (menumain) | Finds the name of a place by its number, in the table at `D_801F8BB8` |
| `func_800D5E48` (battle) | Updates the battle's windows at each vblank: the nine slots at `D_80102E78`, one function each |
| `func_800D60F4` (battle) | Draws them: each slot has a function for that too |
| `func_800CF630` (battle) | Draws the list with the windows and the two hands over the picture of the fight |
| `func_800D0760` (battle) | Puts one of the two hands somewhere, or both away |
| `func_800D475C` (battle) | Slot 4: the commands of the member whose turn it is, whose state is at `D_80103308`. In state 7 it waits for a command, in 11 for how often to use it |
| `func_800D90B4` (battle) | Slot 2: a list of magic, items, Guardian Forces or a limit break's choices, from `D_801032A0`. State 4 is the list, 9 the target |
| `func_800D72C8` (battle) | Slot 2 for Draw: 3 is the target, 14 the spells, 23 whether to stock or cast, 28 the cast spell's target |
| `func_800D636C` (battle) | Slot 2 for a command that only needs a target |
| `func_800E0BB0` (battle) | Slot 2 for Slot: another spell, or cast this one |
| `func_800DB280` (battle) | Chooses a target, from the names in `D_801030F0`. Its state is at `D_80103248`: who it is, as a bit, at `0x0C` |
| `func_800CFFC4` (battle) | Reads the pad for the battle at each vblank, and then updates the windows |
| `func_800D0FB0` and `func_800D0B24` (battle) | Begin and end the battle's windows |
| `func_800B8F98` (battle) | Fades the fight's picture to black |
| `startBattleResults` and `updateResults` | Begin and run the screens with what a battle has brought. Cross goes on |
| `func_8009D3F4` (world map) | Leaves the world map for the main menu |
| `func_8009B954` (world map) | Runs the full map: moves its pointer, marks the places and the vehicles, and names the place at the pointer |
| `func_8009C8E0` (world map) | Draws the map's picture, for the full map and the small one |
| `func_800AB540` (world map) | Draws the player's arrows on a map: where the player looks, and where the camera does |
| `func_800A9F54` (world map) | Draws the globe |
| `func_8009DB88` (world map) | Reads the pad for the player's movement, and SELECT, which changes `D_800C4D28`: 0 is no map, 1 the globe, 2 the small map, 3 the full one |
| `func_800BEDF0` (world map) | Has the world's script say which place is at the full map's pointer |
| `func_800A5E40` (world map) | Tells the region of a point, whose name is by its number in `D_800D228C` |
| `RunMenu`, `0x8003646C` | Opens the menu with the number it is given, and returns once it is closed. 0 is the main menu |
| `func_801F1584` (menumain) | Reads the pad once for each picture, for all the menu's screens, then updates those that are open |
| `func_801F12FC` (menumain) | Plays a recorded lesson in the menu. Triangle ends it, and Cross turns its pages |
| `func_801F2458` (menumain) | Updates the main menu: its state is at `0x10`, the line the hand is on at `0x40`, the member at `0x43`, and the two members that change places at `0x30` and `0x31` |
| `tripleTriadMainLoop` (tripletriad) | Runs a game of cards, picture by picture, from the first question until it is over |
| `readPads`, `0x800A2BD8` (tripletriad) | Reads the pad once for each picture of it |
| `updateCardSelectCursor`, `0x8009BDC0` (tripletriad) | Asks for a card and then a square, and plays the card |
| `flipBuffers` (tripletriad) | Shows the picture that is done, and starts the next one with its background |
| `processBattleAnimFrames` | Reads the pad for the messages, those with a question among them |
| `saveAndClearFramebuffer`, `0x80036254` | Keeps the picture in memory and clears it, before a menu opens |
| `func_8002B898` and `func_8002B8BC` | Draw a window's frame, and what is in it |
| `drawDecodedText`, `getNibbleValue` and `setMenuBrightness` | Draw a text, tell a letter's width, and set how bright both are |
| `func_801F0954` (menumain) | Puts a hand in the list of those to draw, pointing at a place |
| `func_801F09C4` (menumain) | The same for a hand that blinks, where an earlier choice was made |
| `func_801F6768` (menumain) | Moves a cursor up and down among so many rows, and around at the ends |
| `func_801F6800` (menumain) | The same to the left and right |
| `func_801F76E0` (menumain) | Moves a cursor left and right among the entries whose bits are set |
| `func_801F5984` (menumain) | Works out how far to the right each entry of a line starts |
| `DrawMenuWindow`, `0x801EF9AC` (menumain) | Draws a window's frame |
| `func_801EFBB4` (menumain) | Draws the rows of a list with pages, also while they turn |
| `func_801E59D8` (menushop) | The same as `func_801F5984`, for the shop's three entries |
| `func_801E9F94` (menuitem) | Updates the screen for names: state 3 is the letters, 5 what to do with them |
| `func_801E9CD4` (menuitem) | Puts the hand at one of those |
| `func_801E6A9C` and `func_801E6AC4` (menumgc) | Put the hand at the upper and the lower member who exchange magic |
| `DrawTitleHandPointer`, `0x801E2D38` (menusav) | Puts the hand at one of the title's two lines |
| `func_801E582C` (menutest) | Puts the hand at one of the answers in the tutorial's test |
| `func_801E49FC` (menuitem) | Puts the hand at one of the Guardian Forces an item is for, in two columns |
| `func_801E592C` (menugf) | Puts the hand at one of the Guardian Forces' pictures, in two lines of eight |
| `func_801E5800` (menupty), `func_801E7854` and `func_801E78BC` (menupty2) | Put the hand at a member, among the three who fight or the others |
| `renderAbilityEntry`, `0x801E66F0` (menujnc2) | Puts the hand at a stat, on the left or the right |
| `junctionMenuUpdate`, `0x801E7BA4` (menujnc2) | Updates the junction menu: state `0x18` is the slots for abilities and `0x1C` their list, `0x29` the Guardian Forces, `0x34` the slots for spells and `0x3B` their list, `0x46` what a Guardian Force has learned |
| `previewJunctionChange` (menujnc2) | Works out the numbers with a change, puts the character back as they were, and leaves the numbers in `g_battleChars` |
| `snapshotJunctionPreview` (menujnc2) | Works them out as things are, and keeps them in `g_junctionPreview` too |
| `func_801E5D28` (menusts) | Moves the hand among the limit breaks, or the two rows with ON and OFF |
| `func_801E59F8` (menucfg) | Updates Config: state 3 is the list, 7 gives the buttons their meaning until START |
| `DrawHandPointer`, `0x801E2CE8`, and `DrawHandPointerAtMemoryCardBlock`, `0x801E2D78` (menusav) | Put the hand at a memory card, and at one of its blocks |
| `func_801E5E90` (menushop), `func_801E6748` (menuext) and `magicMenuUpdate`, `0x801E6FDC` (menumgc) | Update a shop, the making of things, and the magic screen. A number is chosen in state 12, 41 and `0x3F` |

### The Extras page

What the port adds to the game can be switched off, on a second page of the game's own Config menu. Extras, beside Back, goes there and back again. So do L and R and the two
arrows, and L1 and R1 at the end of the help line show that it's there. In its first line, Original switches everything off, and
Enhanced switches on what we suggest. Neither is lit when the switches below say something else. There is a switch each for
autosaves, the map of a room and of the world, a room's exits on it, sorted spells in the junction menu, the report on the SeeD exam, junction sets,
smooth battles, wide battles and soft sides. With Original the lower screen shows only the game's own menus and windows.

Touch itself, and which screen something is on, have no switch. What is only there so that the owner can choose between two ways
is in the start menu.

- The settings are in `extras.txt` in the data folder, and never in a save. A new file is written whole before it takes the place of the
  old one. When there is none, they are those of Enhanced.
- **NEW GAME asks first**: Original or Enhanced, in large windows on the lower screen, or below the title's picture with one screen
  (`port/include/port_title.h`). B or Back goes back to the title. The hand is on the last choice, and on Enhanced the first time. The answer does
  what the first line of the page does, but the same choice as before leaves the switches alone that the player has set by hand. Continue
  and Autosave don't ask, and neither does a scripted run, unless a line `extras player` in its route has it play as a person does.
- A new extra is one line in the list in `port/runtime/extras.c`, with the variable that it switches.
  `port/include/port_extras.h` draws the page and has its buttons.
- **Scripted runs and all comparisons with the PS1 have none of this**, not even the page, unless they ask: with `--extras original`,
  `enhanced`, or some of the switches, such as `--extras map,exits`, or with a line `extras map,exits` in a route of `play.py`. That is the program's own default, so
  nobody has to remember it. A fixture that a person starts from the start menu has that person's settings, but never writes autosaves.

`extras_touch.route` goes through the page, and `new_game_touch.route` through the question:

```
python3 port/tools/play.py --disc DISC.cue port/scenarios/new_game_touch.route
python3 port/tools/play.py --disc DISC.cue --scenario port/scenarios/menus.txt port/scenarios/extras_touch.route
```

### Smoother battles

A battle draws 15 pictures a second, as on the PS1. The port draws one more between each two of them, so that the camera and all
that is solid moves 30 times a second (`port/runtime/smooth.c`). The game itself keeps its pace, and doesn't know: its own pictures and its
memory are the same with and without this. It is an extra with a switch, which Enhanced has on (the owner, on 31 December 2026).
`smooth=1` or `0` in a fixture decides it for that fight.

- **Nothing is shown later.** The battle shows a picture only when the next one has been drawn. So both neighbours are there in time, and the
  picture between gets the last two of the four vblanks.
- **Each at its own vblank.** On the 3DS the game's picture goes to the screen as soon as it is its turn, not at the next VSync, which comes when the game
  has done its work for the one after. The picture between is drawn next, before the rest of that work, into a framebuffer of its own, and a thread
  shows it when it is time (`Psyz_3dsPresentNow` and `Psyz_3dsPresentLater` in PSY-Z). So both stay for two vblanks each as long as all the work for them
  fits in the four. With the hand at a target on the screen, which moves at each vblank, the picture between is drawn as late as possible instead. So it
  is in a scripted run, to be the same each time.
- **The stage, the fighters, their weapons and the models of effects** all go through the game's `func_800BB1B4`, which has a matrix for each
  joint. It is called a second time, with matrices half-way between the two pictures and seen by a camera half-way between, and its packets go to
  memory of the port's own (`port/include/port_smooth.h`).
- **The rest**, such as spells, puffs, numbers and shadows, comes out of the game's own list and still changes 15 times a second, but goes
  with the camera: the GTE tells how far away each point is that it puts on the screen, so the camera between can see it too. A shadow also goes
  with its fighter. Some effects fly along with the camera, like Ifrit's fire. The points of two pictures show which it is.
- **What isn't blended:** the picture before a cut of the camera, a fighter who jumps to another place, and one of many equal puffs that has no
  near neighbour in the last picture.
- **What has to stay in one piece:** the parts of a lightning bolt or a trail share their corners with the next part. A corner goes the same way in all of them, with the point
  that it is beside.
- **When there is no picture between,** the game's own stays for all four vblanks: at a cut, while a timed move or the pause is on the screen, when a
  picture uses itself as a texture (the mirror on stage 30) and when the game is behind. After a picture that came
  too late the next one goes without. When that happens again within a second, the next two seconds do: a steady 15 looks better than going back and forth.
- **The fade at a battle's start** also draws the picture onto itself, darker. The picture between has its own primitives' colors made darker by as much
  instead, half-way between its neighbours, so that the camera's opening sweep is smooth too.
- **The dither pattern** is the game's in every picture. Without it, as at first, every second picture was smoother than the ones beside it: a faint shimmer.
- It needs the windows on the lower screen. With `--one-screen` there is none of this.

The log says every 150 pictures whether it is on, how many there were between and why others had none, how many came too late (`late`: not at all, `slow`:
a vblank or more after their time), and what the second drawing took. `perf battle` has what a whole picture took, and still counts the game's 15. `smooth_check.py` plays fights with and without it. It
fails when one of the game's own pictures or its memory differs, and puts the oddest pictures between in one image, for a person to look at:

```
python3 port/tools/smooth_check.py --disc DISC.cue port/scenarios/battle_touch.txt
python3 port/tools/smooth_check.py --disc DISC.cue --effects 10,28,142-143
```

In Azahar a picture's work went from 27 to 51 of its 67 ms in the heaviest fight tried (the robot of Dollet, battle 9), and to 37 in an ordinary
one. The console took about half of what Azahar says for battles before. It hasn't been tried there yet.

What each function of the game that this hooks into does, from its code, to be checked in the running game:

| Function | What it does |
|---|---|
| `func_800BB1B4` (battle) | Draws a model: puts the points of each part on the screen with the matrix of their joint, and adds the polygons to the ordering table |
| `func_800BC060` (battle) | Draws a fighter's shadow |
| `func_800C675C` (battle) | Ends a picture: waits until the last one is shown, and has the GPU draw the new list |
| `func_800D0608` (battle) | At each vblank: shows the next picture when the one before has been there for long enough |

### Widescreen battles

A battle fills the upper screen: 400 by 240 pixels, one for one, with the PS1's picture of 320 by 216 in the middle. Nothing is stretched. What shows around it is
the scene itself, which the game always drew past its edges. It is an extra with a switch, `wide`, which Enhanced has on (the owner, on 31 December 2026), and
`wide=1` or `0` in a fixture decides it there. It needs the windows on the lower screen, as smoother battles do. Buttons and touch don't change.

- **The PS1's picture stays as it is** for everything that copies the screen. PSY-Z draws each of the battle's two pictures as the middle of a larger one
  (`Psyz_WideSetFrame`), and brings the middle to the video memory when something reads it there. On the 3DS everything is still drawn once.
- **What the game leaves out** because it is wholly outside of its picture is now left out further out. The effects have some four thousand such places in a handful
  of forms, which `portify.py` changes (`PORT_PAST`), and the battle's models one (`port_smooth.h`).
- **What ends at the old edge only because the picture did** goes on past it (`port/runtime/wide.c`, a primitive at a time): washes and flashes in one colour or shaded,
  and copies of the screen, also when they are zoomed or waved. A scene that an effect draws elsewhere in the video memory first gets the same treatment.
  The middle of the picture doesn't change by this.
- **Some effects need more**, each in a table or a function with its number in `wide.c`: a sky, clouds or a wind that end a little past the old edges are stretched
  from there on or drawn larger as a whole, flames are faded out, a frame around the picture is carried on, and a place that an effect copies the screen to keeps the sides too.
  Those that are stretched, faded or carried on also look a little different just inside of the old edges.
- **An effect that still has a seam** is in the table `narrow` in `wide.c`, with the reason. While it plays, the battle is as without this, with the soft sides.
- **Smoother battles** have their pictures between just as wide.
- **The world map** is as wide, under the same switch, with or without the lower screen: its land, sky and stars go on to the new edges (`patches.txt`, `WITHIN` in
  `portify.py`). Its windows stay where they were. The swirl from there into a battle, and the fade into a room, keep the whole width (`port_wide_swirl`,
  `port_wide_ends`). A room's picture is 320 wide, so the swirl from a room is too, with the soft sides.

On the console, compare the `perf` lines of tests 17 and 18 of the start menu with those of 10 and 11, the same fight without it, and test 19 with 3. The log has
`wide: on` when a wide picture begins and `wide: off` when it ends.

`wide_check.py` plays battle effects in widescreen on the host, scores their pictures for lines along the old edges, and puts the worst of each in one image for a person to look
at. It also counts where the middle isn't what the PS1's picture has in the same run, which has to be nowhere but in effects with a mend of their own
(65, 89, 99, 116, 140, 174, 191, 204, 206, 215, 216, 218, 285, 291, 306 and 325). One picture of 206, and a few pixels in three of 154 and 184, differ too, which nobody has looked into yet. The log says when a fighter stands where only
the wide picture shows them.

A round sky or clouds that end before the new edges leave ragged holes there, which make no line. The host's `--wide-gaps` finds them
(`port/runtime/host/wide_gaps.c`): what covers the whole of the old picture but not what is around it. `wide_check.py` lists them in `OUT/gaps.txt`, with
pictures in `OUT/NAME.gaps.png`. Not each is a fault, since there can be something else behind the holes, so look at the pictures too.

What an effect or a model leaves out beside the old picture makes neither. `--lost` plays everything twice more with the scene moved by as much as the
picture is wider (the host's `--wide-shift`), so that it lies within the old edges, and compares: `OUT/lost.txt` and `OUT/NAME.lost.png`. Quezacotl had 20.6
percent there while his wings were cut, and 0.9 without that. `portify.py` stops at a test for the old edges that it doesn't know, so that a new one can't slip by.


```
python3 port/tools/wide_check.py --disc DISC.cue --effects 1-345
python3 port/tools/wide_check.py --disc DISC.cue --lost --effects 116
python3 port/tools/wide_check.py --disc DISC.cue port/scenarios/battle_touch.txt
```

### Soft sides

The game's picture is 320 pixels wide and the 3DS's upper screen 400. What is left around it, 8 to 12 lines above and below included, shows the picture's
own edges, mirrored, a little darker, and so much blurred that nothing in them can be made out. The picture itself is neither stretched nor moved. It is an extra
with a switch, `sides`, and `sides=1` or `0` in a fixture decides it there. Without it the screen is what it was, pixel for pixel.

- **The GPU does it all** (`UpdateSides` in PSY-Z's `3ds_gpu.c`), at each vblank and from the picture that is about to be shown, one between two of a
  battle's included: it is shrunk to 64 by 32 pixels, each of the picture's pixels counted, blurred across and down, and drawn around the picture.
- **Smooth over time:** they follow the picture by 3 of 255 steps a vblank, so somebody who walks by an edge, or a lamp that flickers, doesn't show as such.
  But they are never further from it than a quarter of its brightness, so fades, washes and flashes come through at once. In another room, or another part of the
  game, they begin anew.
- **Where:** rooms, the world map, battles, the swirl before them, and Triple Triad (`port/runtime/sides.c`). Menus, titles and films have black sides, as before. While a
  menu is on the lower screen, the room above it is kept with its sides.
- **Films:** one that begins in the room, with people in front of it, keeps the sides to its end. Some of those fill the picture for a
  while and come back to the room, and the sides would come and go. A film that begins by itself has none, and they come back within 12 vblanks when it goes on in the room.
- **One place says which part of the screen the picture covers** (`plat_upper_area`, `PresentRect` in PSY-Z). A picture that covers it all has no sides.

The log has a `sides:` line every ten seconds: for how many vblanks they were there, how often they began anew, and the picture's size. What they cost is in
the `perf` lines, as `show` (the game's core) and `GPU draws`: compare tests 15 and 16 of the start menu, which are one room with and without them. In Azahar `show` went from 1.5
to 2.3 ms for a battle's picture, of its 67. What the GPU takes only a console tells: it fills some 110,000 pixels more a vblank, about as many as the screen has.

`--screens FROM-TO:FILE` has the host program write the whole upper screen at each of these vblanks. It works the sides out by itself (`port/runtime/host/sides.c`),
and `sides_check.py` compares the two, and the picture with and without them:

```
python3 port/tools/sides_check.py --disc DISC.cue --at 100 --at 300 port/scenarios/field.txt port/scenarios/world.txt port/scenarios/battle.txt
```

### Black pictures in a room

On 2 January 2027 a New 2DS XL showed the room with the stone bridge in Dollet (321) with every other picture black, after a won battle,
until the next door. That flashes 15 times a second, which can harm people with photosensitive epilepsy.

**The cause:** a room draws two pictures in turn, at x = 0 and x = 512 in the video memory, and adds how far the camera has scrolled to the GPU's drawing offset.
Where the camera is more than 351 pixels to the right, as on that bridge, the second offset is past 1023. The GPU's register has 11 bits, so 512 + 600 is -936 there.
The PS1 draws it all the same, because it keeps only 11 bits of each vertex plus the offset too. PSY-Z added the two without that, so all of the second picture landed
far outside of it. The battle had nothing to do with it but for where it was. PSY-Z now gives the renderers the offset that brings vertices to the drawing area (`UpdateOffset` in its `libgpu.c`).

`port/runtime/black.c` is a net under any other fault that looks like this:

- **What it looks for:** a room draws two pictures in turn, each at its own place in the video memory. After each vblank the program reads a few pixels of the
  upper screen's framebuffer, where every step is behind them. When one of the two places is black and the other is lit, six pictures in turn, the net acts.
- **What it does:** it leaves the good picture on the screen in place of each black one, so the room has 15 pictures a second instead of 30. The black ones are still drawn, unseen.
  When four in turn aren't black any more, or the good ones go black too, or the room is over, all is as before. Three or four black pictures show before it acts.
- **Where:** only in rooms, without films, the title and Game Over. Battles have flashes of their own.
- **The log** has lines that begin with `black pictures:`, when it starts and when it ends. They say whether the video memory has the picture (then it was lost on
  the way to the screen) or is black too (then it was lost while it was drawn), what both frames took, and how long ago the console slept, was in the HOME Menu, or
  had a wide or a smoother battle. If that is ever in a log, keep it: it is a fault that nobody knows of yet.

`black_check.py` loses every other picture of a room on purpose, in the last step and in the video memory (`lose=` in a fixture), and counts on the film of the screen how often it
goes black. On the host `--black-check` looks at every picture, battles included, and logs `would act` where the same pattern comes from the game itself.

```
python3 port/tools/black_check.py --disc DISC.cue
build/port/host/ff8 --disc DISC.cue --lower --extras enhanced --black-check --no-wait --pad-random 3 --frames 900 --scenario port/scenarios/field.txt
```

### Autosaves

When the player comes into a new room and has been free to walk there for half a second, the game is saved to `autosave/` in the
data folder. The last three are kept. The title menu lists them behind a third line, Autosave, with the newest at the top. The
memory cards are never touched.

**What is saved** is the game as it was at the room's door, before any script of the room ran. Loading it is walking through that
door again. So it is never the middle of a scene: one that plays when the player comes in plays again.

- A save of the game's own (`GameState`, 0x13A0 bytes) has the story and the scripts' variables, the party and all it owns, cards, the play
  time, a countdown that is running and where it shows, the world map's vehicles, and the room with the player's place in it.
- It doesn't have the music, the sounds and the piece of music that a script has loaded, or whether the player came from a room or
  the world map, which a script can ask for (`field57`). Most rooms rely on the music of the room before. The autosave
  has these beside the save, and `port_autosave_sound` brings them back before the room's scripts run.
- Where people stand, scripts and their temporary variables don't matter, because the room begins with them anew. The other two members
  stand on the player until the first steps, as after every load.

The PS1 can load in any room too, but only saves where a save point is. There the scripts begin a second time with what they have
changed already. Taking the state from the door avoids that everywhere.

**Where nothing is saved:**

- a room where the player is never free for half a second, which is only there for a scene;
- with less than two minutes left on a countdown (the Fire Cavern, Dollet), which would bring the player back too late for good;
- on the world map, which the player can save on, and in a fixture, whose saves would push the player's own out.

Two rooms within a minute of play share a place, so that going to and fro doesn't leave three that are the same.

**The files** (`port/runtime/autosave.c`): a thread writes `new.sav`, has it flushed to the card, and reads it back. Then it deletes
the oldest one, and renames the new one to its name. When the console goes off in between, the others are whole, and `new.sav` is loaded
too when it is. Each has a checksum, and a damaged one is passed over. When one can't be written, the game goes on, and the
lower screen says "Autosave failed" for ten seconds, once in a session. The log says why.

While one is written, "Saving..." is below the gil for a second, beside the map. It isn't there over a menu, a battle or the log.

**The title's hand** starts on Continue or on Autosave, whichever has the newer save. A save on a memory card has no date, only the play time, which doesn't
tell which of two games was played last, and the console's clock can be wrong. So whenever the game saves on a card, the port writes the number of the newest
autosave into `autosave/card.txt`. An autosave with a higher number is newer than the card. Without that file the port can't know: the hand is on Continue, as in the original,
and from then on it does know. When there is no save on a card, it is on Autosave. A card file that somebody copies to the SD card isn't noticed.

After Game Over the title comes at once, without the intro, and its hand is on Autosave.

It has a switch on the Extras page (above). `--autosave` switches it on in a scripted run, on the host and in a fixture too. `play.py --autosave` keeps each one it makes, with the game's memory
and the line of the route to go on with, and `autosave_check.py` loads them all, compares the memory, and goes on playing from each:

```
python3 port/tools/play.py --disc DISC.cue --autosave --out build/port/played port/scenarios/newgame.route port/scenarios/firecavern.route
python3 port/tools/autosave_check.py --disc DISC.cue build/port/played
python3 port/tools/autosave_plug.py
python3 port/tools/play.py --disc DISC.cue --autosave-from build/port/played/autosaves/NAME.sav port/scenarios/autosave_touch.route
```

`same_ram.py --other CHECKOUT` compares the memory of two builds in the same fixtures, such as `main`'s and a branch's.
`autosave_plug.py` ends the writing thousands of times at random moments, and fills the disk. The last loads one by touch.

### Running it in the emulator

`port/tools/azahar.py` (task D5) runs the 3DS program in Azahar on a machine with no display and
saves the frames it shows:

```
bash port/tools/setup_3ds.sh
python3 port/tools/azahar.py --build --disc "rom/<disc 1>.cue" --scenario port/scenarios/field.txt \
    --frame 100 --frame 300:field
```

`setup_3ds.sh` installs what it needs on Debian or Ubuntu, a cloud session included: Xvfb and Mesa's
software drivers, devkitPro in `/opt/devkitpro` when it isn't there (out of the `devkitpro/devkitarm`
image, without Docker, as devkitPro's own server isn't reachable from everywhere), and a pinned
Azahar in `emu/azahar/`. The disc has to be extracted and split (`make setup`), for `psxrel.bin`.

`--build` runs `make port-3ds` first. `--away` pretends that the lid was shut ("Sleep and the HOME Menu"). `--touch`, `--one-screen` and `--extras` are as above. The harness makes `psxrel.bin` when the link changed, puts the
program's data folder on an SD card of its own (the disc is a link, not a copy) and writes the
options as `run.txt`. `--frame VBLANK[:NAME]`, `--pad`, `--frames`, `--wav` and `--continue-missing`
mean the same as on the host, and vblanks count from the scenario's start. Everything lands in
`build/port/azahar/` (`--out` for another folder, which also lets several runs go at once):

- `NAME.ppm` and `NAME.png`: the PS1 frame at that vblank, which the program itself reads back from
  the GPU. It is the same picture `--frame` writes on the host, so the two can be compared.
- `NAME.window.png`: the emulator's window a moment later, both screens at 1:1. It shows what the
  player sees: the frame as scaled for the top screen, and the log and the renderer's numbers.
- `game.log` and `azahar.log`: the program's log and the emulator's.

The console's graphics chip drops a triangle that reaches x 1024 of the video memory, and Azahar draws it. PSY-Z compiled with `PSYZ_3DS_LIKE_CONSOLE` leaves such
triangles out here too, for finding what is missing on a console only. `--frame` reads the video memory back, which mends some of these faults: only the first
picture after a change of screen (a menu closed, a fight begun) is a strict test then, so use one `--frame` for each run.

It ends with status 0 when every frame was written, and with 1 when the program stopped on an error
or was still running after `--seconds` (default 300). The field above takes some 15 seconds on four
cores with no GPU, and four such runs at once some 20, as the emulator goes as fast as it can. The program sees
the emulated console's clock, however fast or slowly that is. Azahar doesn't model the GPU's speed or the CPU's caches, though, so frame
rates in the log are not the console's.

### Filming it

`port/tools/film.py` records the 3DS program in Azahar with both screens and its sound, and cuts recordings into an mp4 for a
phone. It plays a route of `play.py`, but from outside: Azahar's RPC server gives the program its buttons and stylus and
reads its memory, so the program runs from its start menu as it does for a person. With `play.py --azahar` a battle
shows 12 pictures a second and not 15, and the music goes on while the program waits for orders, so neither is
of use in a film.

```
python3 port/tools/film.py record --disc DISC.cue --out build/port/film/battle --scenario FIXTURE ROUTE
python3 port/tools/film.py sheet build/port/film/battle build/port/film/battle.png
python3 port/tools/film.py cut build/port/film/list.txt build/port/film/film.mp4
```

`sheet` shows which frame is where, for the pieces that `cut` joins (`DIR FROM TO CAPTION` on each line of the list). The film has a ring where
the stylus is, and captions above the upper screen. Its frames are the emulated console's own, so a slow
machine only makes the recording take longer. It needs the 3DS program built, numpy and Pillow. A film holds the game's pictures
and music: keep it in `build/`.

### Running it on a console

`port/tools/hwrun.py` does on a real 3DS what `azahar.py` does in the emulator (task D5), for what the
emulator doesn't show: the GPU's speed, the caches, the sound hardware. The console and the PC have to be
on the same network, and the PC's port 5008 (`--port`) reachable from the console:

1. Put `ff8.3dsx`, the disc and `psxrel.bin` in the console's data folder (above), and beside them an
   `agent.txt` with the PC's address, such as `192.168.1.24` (or `192.168.1.24:PORT`).
2. On the PC: `python3 port/tools/hwrun.py --scenario port/scenarios/field.txt --frame 300`.
3. Start the program from the Homebrew Launcher. It connects, takes the run, and sends back `game.log` and
   the frames, which land in a new folder for each run, `build/port/hw/001` and so on (`--out` for another).

Under Luma3DS the program then starts itself again and waits for the next `hwrun.py`, so the console needs
no more touching. `--update` sends a new build first (with `--build`, makes it too), `--quit` ends it, and
so does START while it waits. `--list FILE` does many runs one after another, and goes on after one that fails.
Without `agent.txt` none of this runs, and the network is off during a run.

A run that hangs or crashes ends by itself, and `hwrun.py` says which it was:

- **hang**: no frame for 30 seconds (`--hang`). A thread on core 2 watches for that. Time in the HOME Menu doesn't
  count, and a load that is still reading the disc gets up to four times as long. The log says where the game was, and
  comes back with the frames there are. The program then starts itself again. If it can't end within 20 seconds,
  it restarts the console, as after a crash.
- **crashed**: the exception handler saves the log and restarts the whole console, since nothing in a crashed
  program can be relied on. Luma3DS then starts `/boot.3dsx`. That is `port/boot/boot.c`, which starts `ff8.3dsx`
  again when a run was going on, and the Homebrew Launcher otherwise. The program finds `agent/running`, and sends the
  crashed run's log as that run's result.
- After three of these in a row without a run that reached its end, the program tells the PC and ends in the launcher.
  A run that stops on an error of its own counts as one that reached its end.

Luma3DS doesn't start homebrew after every kind of restart: `configureHomebrewAutoboot` in its `arm9/source/deliver_arg.c`
does nothing when the restart names a title to start. So `agent.c` knows three ways, and goes on to the next when
the console is still there after 10 seconds:

| `--restart` | Call | Why in this order |
|---|---|---|
| `ptm` | `PTM:RebootAsync` | The one that is known to come back by itself, on a New 2DS XL (below). It goes round NS |
| `apt` | `APT:HardwareResetAsync` | What the Homebrew Launcher and Luma3DS's own menu restart with. It names no title |
| `ns` | `NS:RebootSystem` | The same without APT, for when that doesn't answer |

A line `restart=ns` below the address in `agent.txt` chooses the first one too.

On the owner's New 2DS XL (30 December 2026) a run, starting itself again and a hang went as they should. After a crash with `--restart ptm` the
console restarted, came back to ff8 and sent the crashed run's log by itself. After the two crashes before, without `--restart ptm`, ff8 had to be started by
hand. That crash was the third in a row, so ff8 then ended in the Homebrew Launcher, as it is meant to. "Runs that go on after a crash", below, is the test. The emulator's `azahar.py` stops at the last frame, before the agent
has sent anything: leave `agent.txt` out of its data folder.

### Runs that go on after a crash

This is the first try of `hwrun.py` from a Mac, and then of a hang and a crash on purpose. The console kit
(`port/tools/console_kit.py`) has all it needs, in its `mac` folder.

**What you need**

- The New 2DS XL with ff8 working on it, plugged in and **left open** the whole time.
- The Mac on the same Wi-Fi as the console, with Python 3. In Terminal, `python3 --version` has to answer with 3.9
  or newer. If macOS offers to install developer tools instead, get Python from python.org. Nothing else is needed.
- The SD card in the Mac, to begin with.

**1. The card**

1. Unzip the kit on the Mac. Copy `ff8.3dsx`, `psxrel.bin` and `build.txt` from its `3ds/ff8` folder to `3ds/ff8` on the
   card, over the old ones. All three, since they belong together. The disc and your saves stay as they are.
2. In Terminal, write the Mac's address to a file on the card. `NO NAME` is the card's name in Finder:

   ```
   ipconfig getifaddr en0
   ipconfig getifaddr en0 > "/Volumes/NO NAME/3ds/ff8/agent.txt"
   ```

   The first line shows the address, such as `192.168.1.24`. If it shows nothing, try `en1` in both.
3. Eject the card in Finder and put it back into the console.

With `agent.txt` there, ff8 waits for the Mac and doesn't show its start menu. Delete the file to play.

**2. A first run**

1. In Terminal, go to the kit's `mac` folder: type `cd`, a space, drag the folder into the window, and press Return.
2. `caffeinate -i python3 port/tools/hwrun.py --scenario port/scenarios/field.txt --frame 300`
   If macOS asks whether Python may accept incoming connections, allow it.
3. Start ff8 from the Homebrew Launcher. It says "agent: waiting for" and the Mac's address, then plays by itself for
   under a minute.

Good: Terminal says `ran 310 vblanks`, the picture is `300.png` in the folder that it names, `mac/build/port/hw/001`, and the console starts
ff8 again by itself and waits. Each run gets a folder of its own, so nothing is lost. Leave it there. If the console keeps waiting and the Mac says nothing, the address is wrong or
the Mac's firewall is in the way (System Settings, Network, Firewall).

**3. A hang**

`caffeinate -i python3 port/tools/hwrun.py --scenario port/scenarios/field.txt --frame 300 --cause hang`

The picture stands still after a moment. Don't touch the console. Good: some 30 seconds later Terminal says
`hang: see ...`, and the console starts ff8 again and waits.

**4. A crash**

This part needs the console to come back to ff8 after a restart. Three things to change first:

1. On the console, press START to leave ff8, and switch it off. Put the card in the Mac.
2. At the top of the card is `boot.3dsx`, the Homebrew Launcher. Rename it to `hbmenu.3dsx`. Then copy `boot.3dsx` from the
   kit's `mac/restart` folder to the top of the card. **Don't replace the old one, rename it**: it is the launcher.
3. Eject the card, put it back, and switch the console on while holding SELECT. In Luma3DS's settings, set
   `Hbmenu autoboot` to `3DS`, and press START to save. (Or on the Mac: in `luma/config.ini` on the card, change
   `autoboot_mode = off` to `autoboot_mode = 3ds`.)

The console now goes straight to the Homebrew Launcher when it is switched on. Start ff8 there, wait until it says it is
waiting, and on the Mac:

`caffeinate -i python3 port/tools/hwrun.py --scenario port/scenarios/field.txt --frame 300 --cause abort`

Don't touch the console. It should go dark, restart, say "A run of ff8 was going on" for a second, and start ff8. Good:
Terminal says `the console has restarted and come back by itself` and then `crashed: see ...`. Give it three minutes.

If it doesn't get that far, note what the screens show, and what is there after three minutes:

- *It never restarts:* hold the power button, switch it on, and send `3ds/ff8/ff8.log` and `3ds/ff8/agent`. The end of the
  log says what each way of restarting answered.
- *It restarts into the HOME Menu:* start ff8 by hand, so that the log gets to the Mac. Then try the other two ways:
  the same command with `--restart apt` at its end, then with `--restart ns`. Say which of the three came back.
- *It comes back to ff8, which says it is waiting for Wi-Fi:* say how long that lasts.
- *A screen of Luma3DS's with registers on it:* take a photo.

**5. A list**

`caffeinate -i python3 port/tools/hwrun.py --list runs.txt`

That is five runs, with a hang as the second and a crash as the fourth. Good: the table at the end has `ok`, `hang`, `ok`,
`crashed`, `ok`. It takes some ten minutes with nobody touching the console.

**6. Giving up**

Run the command of part 4 three times. Each time Terminal says how many hangs and crashes in a row that makes. After the third the
console stops on purpose and stays in the Homebrew Launcher. That is meant to be so, and not a failure of its own.

**Putting everything back**

1. Press START in ff8, or run `python3 port/tools/hwrun.py --quit` on the Mac.
2. Switch the console on while holding SELECT, set `Hbmenu autoboot` to `Off`, and press START.
3. On the card, delete the new `boot.3dsx` and rename `hbmenu.3dsx` back to `boot.3dsx`.
4. Delete `agent.txt` and the `agent` folder in `3ds/ff8`.

If the console ever starts ff8 when you want the Homebrew Launcher, hold any button (A, for example) while it says "A run of
ff8 was going on".

**To send back**: the `mac/build/port/hw` folder, and what the console did at each part that wasn't as described.

### A first test on a console

`python3 port/tools/console_kit.py`, after `make -j8 port-3ds`, packs the program, its `psxrel.bin` and a few
fixtures into `build/port/kit/ff8-console-kit.zip`. The zip is made from your disc, so it is for your own console
only; the disc itself isn't in it. What follows needs a New 3DS or New 2DS (XL) with Luma3DS and the Homebrew
Launcher, its SD card and a card reader, and no PC on the network.

`--save FILE=TEXT`, given once for each, adds saves to it, so that a test can start in the middle of the story: a file
from `OUT/bu00` of a `play.py` run, and what to say about it in the READ ME. They go on the memory card in slot 2
(`bu10`), in the order given, and slot 1 keeps the player's own.

Never send a kit that `python3 port/tools/console_kit.py --check "rom/<disc 1>.cue"` hasn't passed. It runs the packed
program in Azahar, walks through a field exit and back, and checks that the scratchpad is at a multiple of 1 KiB.

Copy, with the console off:

1. The zip's `3ds` folder to the top of the SD card, into the `3ds` folder there. The program is then
   `3ds/ff8/ff8.3dsx`.
2. Disc 1 into `3ds/ff8`: the `.bin` with its `.cue`, the `.bin` alone, or an `.iso`. The other discs can go beside
   it, all in the same form. This test doesn't need them.
3. For sound, the console's own DSP firmware as `3ds/dspfirm.cdc`, if it isn't there: Luma3DS makes it
   (L, Down and Select together, Miscellaneous options, Dump DSP firmware), and so does the DSP1 homebrew. The
   start menu says when it is missing. The game runs without it, silent.

When the ff8 on the console has "Update from a phone" in its start menu, a new kit doesn't need the card taken out: choose that,
open the address it shows on a phone, type the code, and send the zip as it is. The same page has the logs.

Start ff8 from the Homebrew Launcher. The bottom screen asks what to start: Up, Down and A. Each start boots the
game for some 10 seconds first. HOME, then closing the program, ends it; then start the next. In this order, 30
seconds or more each:

| Start | What to do and look for | Pictures a second |
|---|---|---|
| 1 A field | Walk with the Circle Pad or the d-pad. A talks and confirms, B goes back, X opens the menu and Y asks for a game of cards. Does going back feel right now? Squall starts small, in the middle. Hold Up: the next rooms come up, the gate and then the ticket gates. Walk on into the Garden, and back through a room or two: does each room come up, and does he stay in it? Does he ever stop for a moment while you hold a direction? Is the picture whole, and the music clean? | 30 |
| 2 A busy field | Only look: many people at once. | 30 |
| 3 The world map | Walk until a battle starts: the change to it is the hardest thing for the picture. | 30 |
| 4 A battle | Attack with A until it is won. It then goes to the world map, out at sea, where nothing more happens. | 15 |
| 5 The opening movie | Does the sound stay with the picture, and does either stutter? | 15 |
| 6 The ride over the sea | Only look, for the 10 seconds it lasts: does the boat go smoothly from start to end? | 30 |
| 7 The menus | Press X: Squall has a full party, every item, spell and Guardian Force. Try every line of the menu with the stylus alone. Nothing can be saved here, so nothing is lost. | |
| 8 A game of cards | Press Y in the hall: a game starts, and another one after it. Play it with the stylus alone, then with the buttons. Tap a card and then a square. Drag a card to a square, and once beside the board. Is a card easy to hit, and does it stay under the stylus? Is the card on the upper screen good to look at, and does the picture stop for a moment when another is chosen? The winner takes a card. | 60 |
| 9 A battle by touch | Play it with the stylus alone: attack, magic, an item, a Guardian Force, Draw, and a tap on the row of another member who is ready. Is each line easy to hit and to read? Does a tap ever do nothing, or something else than you meant? | |
| 10 and 11 The robot | The same fight with 30 and with 15 pictures a second. See "smoother battles" below. | 15 |
| 12 A battle | Test 9 with 30 pictures a second. | 15 |
| The game | Let the logos and the staff credits play for a minute: do the fades look jerky? Then press A once for the title menu, then Up for NEW GAME and A, and play as far as it goes. | |

Tests 13, 14, 20 and 21 in the start menu measure what sleep costs the battery. That is done, so leave them out.

The menus are the new part. Open the main one with X in test 7, and in the game: it should come up on the bottom
screen, with the room dimmed on the top one. Is its text sharp and large enough to read? Everything in it and in the
screens behind it answers to the stylus: touch a line, an entry at the top, a member, a picture. Hold it down and slide
along a list. Turn the pages of a long list with the small arrows in its lower corners, or by sliding to the side. In
Config, slide along the bars. Go back with Back and with B. Does anything do something else than you meant? Do the
buttons still do all they did? The title has its picture on the top screen and its lines on the bottom one: are they easy to tap? Names are given on the bottom one too. Two arrows beside Back
go to the next member where L and R do. Y in the start menu puts the menus back on the top screen.

**New: sleep.** Shut the lid for a few seconds while you play: in a room, on the world map, in a battle, in the middle of a spell, in a movie, while a
room loads, while you save, in the menus and while somebody talks. Do the same with HOME. Does the picture ever stay dark, the music stop, get out of step with a movie or hold one note, or a button
stay down?

**New: the Circle Pad is a real stick.** In test 1 and in test 3, walk in a circle, and in any odd direction: does he go exactly where you push? Push it a little: he walks. Push it
further: he runs. Is it easy to walk without running, and to run without pushing hard? Does he ever move while you don't touch it? Go through a menu, a dialog with a question, a battle and
a game of cards with the Circle Pad: it should do what the d-pad does there. The d-pad itself walks in eight directions as before.

**New: autosaves.** Play the game itself, and walk through a few rooms. Does the picture stop for a moment when a new room has just
come up? Then press HOME and close the program, start it again, and choose Autosave on the title: the rooms you were in last are there. Lose a
battle: the title comes with its hand on Autosave. Switch the console off once while you walk into a room, too: at least the
autosave before that has to load. If the card is full, "Autosave failed" shows below the gil for ten seconds.

**New: "Saving...".** Whenever a room is saved, that stands below the gil for a second. Is it long enough to notice, and small enough not to disturb?

**New: the title's hand.** Walk through a door, close the program, and start it again: the hand is on Autosave. Now save at a save point, close it and start it again without
going through another door: the hand is on Continue.

**New: a question.** NEW GAME asks whether to play the original or the enhanced game. Is it clear what the two mean?

**New: the Extras page.** In the menu, open Config and touch Extras beside Back, or press R. Original switches off all that the port
adds, and Enhanced switches it on again. Is it clear that the page is there, and what each switch does? The choice has to be
the same after the next start.

**New: smoother battles.** Tests 10 and 11 are the same fight against the robot of Dollet, with 30 and with 15 pictures a second. It is the heaviest fight,
so play it for a minute or two in each, with a Guardian Force and a few spells. Test 12 is the battle of test 9 with 30. In the game itself Enhanced has it on, but a settings
file from before keeps it off: then open Config, touch Extras, and switch on Smooth battles. Is the camera smoother, and the fighters? Does the fight ever get slower than with 15? Look at camera cuts, dust, shadows,
the hand at a target and fast weapons for anything that jumps, doubles or tears. Spells and numbers still change 15 times a second.

**New: summons that stay even.** In test 10, call Quezacotl and Shiva again: is it still like slowing down in places? Are his bolts whole, where they fell to pieces before? Then call one with
`Widescreen` on in Extras too. The street that shows for a moment in the middle of his strike belongs there. In the middle of a summon, shut the lid for a few seconds, and another time press HOME and go
back: does the picture go on, on both screens, and just as evenly? Close the program from HOME in the middle of one, too: does it end as it should?

**New: soft sides.** The black beside the picture is filled with its own colours, blurred. Tests 15 and 16 are the same room with and without them. Stay a minute in each, for the log.
Is there anything at the edges that shouldn't be: a line, a speck, a flicker, a colour that isn't the picture's? Walk through doors, fight, and watch a film. Do the sides ever come too late, or
stay when the picture is black? Do they draw your eye away from the game?

**New: what an ability does.** In test 7, open Junction, choose Squall, then Ability, and one of the two lower places. Hold the stylus on HP+20%, Str+20% and the like: the upper
screen shows what each would change, with arrows and colours as for a spell. Do it with one that he has on already, too: it shows what he would lose.

**New: junction sets.** In test 7, open Junction and choose Squall. Touch Sets, or press Y, and keep his junctions in the first place. Go to another member with a swipe, touch
Sets again and choose that set. Is it clear what would change, for them and for Squall? Say Yes, and look whether it is what the page said. Is there anything you missed before you said Yes?

**New: the report on the SeeD exam.** Load the save from just before the exam's result, beside the lift on the second floor of the Garden, and walk to
the other end of the hallway: the scenes there lead to the result, about a minute later. The lower screen then shows what was marked and what it did to the rank. Is it
clear, and large enough to read? The map should stay on the lower screen until it comes, and the report should go by itself when that scene ends. Later it is in the main menu, behind Report or Y. Does the red stand out enough?

**New: the lower screen without Log and Menu.** The map of a room and of the world now has the whole screen, and X opens the menu. Is there anything you miss?

Hold L, R and SELECT for half a second to see the log, and again, or touch Close, to leave it. At its foot are the pictures shown in the last second, and how long the
console was busy for each. Much of the game has no C yet: when it needs some, it stops, and the bottom screen names the function. That is
expected; press START and go on with the next test.
Some spells, summons and limit breaks show no picture of their own yet. They still do their damage.

In two or three of the tests, press HOME and go back into the game, a few times. End some of them soon after HOME and
some after a while. If the console shows an error, say whether it came on HOME itself or on closing.

If the picture is garbage or stands still, start the same test again after pressing X in the menu ("careful
drawing"), and say whether that helped.

Then send back:

- the whole `3ds/ff8/logs` folder: each start writes a file of its own there, with `perf` lines every 5
  seconds;
- a photo of both screens for anything that looks wrong;
- after a crash, a photo of the bottom screen before pressing START, and of Luma3DS's own screen if it
  shows one, with the newest files in `luma/dumps/arm11`, if there are any. When the console no longer answers,
  hold the power button: the log has everything up to a moment before.

`python3 port/tools/console_kit.py --lookup LOG` names the functions at a crash's addresses. It needs the ELF of
that very build, which the first command keeps beside the zip.

### A new kit from a phone

"Update from a phone", the last line of the start menu, takes a console kit without a computer or a card reader. The phone has to be on the
same Wi-Fi as the console.

1. Choose it on the console. It shows an address, as text and as a QR code, and a code of four digits.
2. Open the address on the phone, with the camera or in the browser, and type the code.
3. Choose `ff8-console-kit.zip`, as it is, and send it. Both screens show how far it is. The console then checks the kit, puts it in
   place, and starts the new program by itself where Luma3DS's loader is there for it. Otherwise it says to close ff8 and start it again.

"Download the last logs" on the same page gives one zip with the logs of the last 20 starts, their frame times in them, `ff8.log` and `build.txt`.
The page also says which build is on the console. B leaves the screen.

**What changes on the card.** Only what a kit has, in the program's own folder: the program, `psxrel.bin`, `build.txt`, the two texts, the fixtures
in `tests/` and the game's saves in slot 2 (`bu10`). A save there that isn't the same as the kit's goes to a new folder in `bu10 kept` first. The kit's
`mac` folder is passed over, and a zip with any other file in it is refused. The saves in slot 1, `extras.txt`, `exam.txt`, `sets.txt`,
`autosave/` and the discs are never written to.

**When something goes wrong.** Everything is written to `update/` first, read back and compared with the zip's sums, and the program has to
carry the link id that its `psxrel.bin` is for. Until then the old program stays as it is, whether the Wi-Fi goes, the card is full or
the console is switched off. When it goes off while the files take their names, the next start does the rest. For a moment in between the
only program is `ff8-old.3dsx`: start that one if the Homebrew Launcher shows no other. A kit packed before this was there is
refused, as its program doesn't carry the id.

**The network** is on only while that screen is there. After four minutes without a phone, or one after the logs were sent, it goes off so that the console can sleep,
and the screen says so: A switches it on again. The console answers what comes to its port 5080 and calls nobody. Nothing but the page itself is
served without the code, which is new each time, and after five wrong ones the screen has to be opened again. What is sent isn't encrypted, so
use a network of your own.

`port/runtime/3ds/update.c` has the screen, `phone.c` the server and the page, and `kit.c` the zip. The last two don't need a console, and this tests them
on a computer, with gcc's sanitizers: hostile, broken and changed zips and requests, a full card, and the power going at each step.

```
python3 port/tools/phone_check.py --kit build/port/kit/ff8-console-kit.zip
```

Tried in Azahar with Chromium at a phone's size, not on a console yet. Azahar doesn't have Luma3DS's loader, so there the new program is started by hand.

### Movies

The game's own player runs unchanged (`src/movie/movie.c`): it reads the disc, keeps the picture in step
with the sound, and shows the MDEC's strips. `port/sdk/press.c` is the libpress under it (task D4).
`DecDCTvlc2` copies the frame's compressed data and hands it to a worker thread (`plat_async`:
`runtime/3ds/async.c`, on core 2 below the sound, and `runtime/host/async.c`), which expands the codes
(`movie_vlc.c`) and decodes the whole picture (`mdec_decode.c`) while the game shows the frame before.
`DecDCTout` then copies the strips. The worker never writes into the game's memory.

`port/scenarios/opening.txt` starts in a new game's first field, which plays the opening movie. In
Azahar it runs at the PS1's 15 frames a second. A frame takes the worker some 19 ms and the game's core
some 18, most of that uploading the strips and drawing, out of the 66 it has.

The disc is read in blocks of 32 sectors, and once the game reads on, the next one ahead of it on another
thread (`port/runtime/disc.c`): one at a time, a movie's sectors cost the game's core 22 ms a frame.

The files the game's own loader reads (`src/cdread.c`), rooms and music among them, come in the background when a
person plays on the 3DS or `play.py` does, as they do on the PS1: the loader waits, and the game goes on. A scripted
run waits for each read instead, to be the same each time. `--disc-speed N` puts the reads in the background there
too, at N KB a second at most, also on the host and in `soak.py`.

`movie=N` in a fixture plays another of the disc's movies in place of the opening one, and
`port/tools/movie_check.py` does that for all 31 of disc 1 and compares each with the disc:

```
python3 port/tools/movie_check.py --disc "rom/<disc 1>.cue" --jobs 4
python3 port/tools/movie_check.py --disc "rom/<disc 1>.cue" --3ds --jobs 3 0 24 30
```

It decodes the sound from the disc's sectors and looks for each second of it in the program's recording,
and the program logs which picture it decodes at which sample. On the host and in Azahar every movie plays
to its end, with the sound where the disc has it and the pictures within 1.2 frames of theirs. The game keeps
them that close: it shows a frame for three blanks, or drops one, when the picture falls behind.

### Comparing its frames with the host's

`port/tools/render_compare.py` (tasks D2 and D5) runs both programs from the same options and compares
their frames at the same vblanks. The reference is the host's `--software` option, PSY-Z's software
renderer: it blends and dithers 15-bit pixels as the PS1 does, where the host's usual renderer works
at 8 bits a channel and ignores the mask bit.

```
python3 port/tools/render_compare.py --disc "rom/<disc 1>.cue" --scenario port/scenarios/field.txt --at 60 150 299
python3 port/tools/render_compare.py --disc "rom/<disc 1>.cue" --pad 300:0x08F0 --pad 330:0 --at 1000
```

The second one compares the title menu. For each frame it prints how many pixels differ, in the PS1's 5
bits a channel, and `build/port/render/field-299.png` shows the host's frame, the 3DS's and their
difference side by side. The 3DS program runs through `azahar.py`, whose output goes to
`build/port/render/field/3ds/`.

### Drawing frames of the PS1 game

The renderers can draw a scene that the port can't reach yet, and be compared with the PS1's picture of
it. `port/tools/gpu_capture.py` runs a fixture in the PS1 emulator (`bash tools/emu/setup.sh`) and
writes what the game sends the GPU in one frame, with the VRAM before it. Both programs draw such a
file at every vblank with `--replay`:

```
python3 port/tools/gpu_capture.py --disc "rom/<disc 1>.cue" --frame 60 port/scenarios/world.txt
python3 port/tools/render_compare.py --disc "rom/<disc 1>.cue" --replay build/port/render/captures/world-60.gpu --at 5
```

`--transition` walks until a battle starts, and captures the transition to it. The second command also
compares the two pictures with the emulator's. PCSX-Redux doesn't dither flat textured polygons, which
the PS1 and PSY-Z do, so a battle differs from it by one step in half its pixels.

### SDK functions PSY-Z doesn't have

`port/sdk/psyq.c` defines these for the host program until PSY-Z has them. Most do what FF8's own
copy of the SDK does (its asm under `asm/nonmatchings/psxsdk/`):

- libgte: `RotTransSV`, `ApplyMatrixSV`, `ApplyTransposeMatrixLV`, `LoadAverageCol`, `LoadAverageShort12`,
  `MulMatrix0`, `MulMatrix2`, `ScaleMatrixL`, `SetMulRotMatrix` and `RotColorDpq`, through PSY-Z's GTE registers as the asm
  does.
  `RotMatrix_gte` is PSY-Z's `RotMatrix`, which may round differently (task C8 will show).
- libgte: `VectorNormal` as `port_VectorNormal`, which returns the squared length as FF8's does
  (R33), and `CompMatrix` and `ScaleMatrix` as `port_CompMatrix` and `port_ScaleMatrix`, which also
  write the two bytes after the matrix's last element, as the PS1's 32-bit store does.
- libgpu: `SetDrawStp`, and the four unnamed function forms of `SetPolyFT3`, `SetPolyG3`,
  `SetPolyFT4` and `SetPolyG4` (`func_8004D664` to `func_8004D6C4`). PSY-Z draws an ordering
  table at once, so `BreakDraw` finds nothing to break, `IsIdleGPU` is always idle and
  `ContinueDraw` draws what it is given. `func_8004D3E4`, `func_8004D440`, `func_8004D474` and
  `func_8004D4BC`, which save the GPU's draw mode, texture window, drawing area and offset between
  those two, save the last `DRAWENV`'s.
- libspu: `SpuGetReverbModeType`, `SpuSetReverbModeType` and `SpuSetReverbModeDepth` through
  PSY-Z's `SpuSetReverbModeParam`; `SpuGetVoiceEnvelope` reads the voice's register from the
  emulated SPU.
- libpad: `PadInitDirect` on PSY-Z's `InitPAD` buffers; `PadStopCom`, `PadChkVsync`,
  `PadEnableCom`, `PadInfoAct` (no actuators) and `PadSetMainMode` do nothing.
- libapi and the BIOS: `EnterCriticalSection` and `ExitCriticalSection` (PSY-Z's `PS1_` names),
  `GetSr` (interrupts enabled, outside a handler), `SetMem`, `puts` (`func_80047C3C`), and the
  threads `OpenTh`, `ChangeTh` and `CloseTh` as host contexts with their own host stacks.
- libcard: `func_8004D8C4` and `func_8004D930`, which look like libcard's `InitCARD` and
  `StartCARD`, and `StopCARD`, on PSY-Z's `InitCARD2`, `StartCARD2` and `StopCARD2`.
  The kernel patches `InitCARD` applies have no host counterpart.
- libmcx, the PocketStation library (`src/psxsdk/libmcx.c`): `McxStartCom` and `McxStopCom`
  start and stop its vblank driver, which has nothing to do on the host. `McxCardType` registers
  the command the title menu sends to each port, and `McxSync` finishes it at once with
  `McxErrInvalid`, which is what a plain memory card answers: the host has no PocketStation, and
  PSY-Z's memory cards are always there. `McxExecFlag` returns 0 for a command number outside 1 to
  15, as the original does.
- Not done yet, so they stop the program like a function with no C: `_card_format`, the rest of
  `McxExecFlag`, `McxShowTrans` and `McxHideTrans`.

`preInitStub` from `src/psxsdk/crt0.c` is there too (docs/port-requests.md R4). PSY-Z got
`CdReadBreak` and `Psyz_ArenaSetAllocRange` for the port, and its `CdRead` reads through the
program's read callback. For the boot (task C6) it got a transfer callback that runs at the end
of an SPU transfer (the sound driver waits for it), a GPU status whose field bit changes every
vblank (`GetODE`, which the intro waits on), and `PadGetState`. For the first field (task C7) its
libcd hands the sectors of a `CdlReadN` data read to the game's `CdReadyCallback` at the drive's speed
(75 or 150 a second) until a `CdRead` ends the stream, and `CdGetSector` reads on through a
sector, which the movie player needs;
and the display shows as many lines as the `DISPENV`'s `screen.h`, so a `--frame` capture of the
menus' 216-line display is 216 lines high.

What these reports find that the decompilation side should fix is in
[docs/port-requests.md](../docs/port-requests.md).

## Licence

Everything in `port/` is GPL-3.0-or-later ([LICENSE](LICENSE)), except the submodules and
third-party code inside it, which keep their own licences:

- `port/psyz/`: PSY-Z. Its own `LICENSE` names MPL 2.0 for `psyz/src/3ds/` (with parts of P3P3DS, MIT), `psyz/src/platform/`
  and `psyz/src/psyz/`, and MIT for `nugget/`, `psyq2elf/`, `samples/` and `ztest/`. It lists `psyz/include`, which the port is compiled against,
  as "Unlicensed". `decomp/` has a `LICENSE` of its own, MIT. It is a decompilation of Sony's library, and 35 of its files, of libgpu, libcd,
  libspu, libgte, libcard and libc2, end up in the 3DS program.
  Its files keep their own licence when the port links them, and changes to its MPL files are
  published under MPL 2.0.

The rest of the repository (the decompilation in `src/`, `include/` and `config/`, and the
tools) stays CC0, so matched code can still go upstream. Code may move from the CC0 side into
`port/`, never the other way.

The port is GPL so that it can reuse code from
[ff9-3ds](https://github.com/maurizi/ff9-3ds) (GPL-3.0-or-later, with some GPL-2.0-or-later
code from Mednafen). When you copy or adapt a file from another project:

- keep its copyright and licence header, and add one saying it was changed and where it came
  from (repository and commit);
- check its licence fits GPL-3.0 before you copy it (MIT, BSD, CC0, MPL 2.0 and
  GPL-2.0-or-later do; GPL-2.0-only and AGPL do not);
- note it in the list below.

### Code taken from other projects

- `port/include/port_prelude.h`: adapted from ff9-3ds `port/include/port_prelude.h` (commit
  `41c3c74`), GPL-3.0-or-later.
- `port/tools/portify.py`: adapted from ff9-3ds `tools/portify.py` (commit `41c3c74`), CC0.
- `port/tools/gen_link.py`, `port/tools/gen_relocs.py`, `port/tools/ff8link.py` and
  `port/tools/check_nodata.py`: adapted from ff9-3ds `tools/gen_link.py`, `tools/gen_relocs.py`,
  `tools/psxlink.py` and `tools/check_nodata.py` (commit `41c3c74`), CC0.
- `port/runtime/3ds/ctr.c`: its exception handler adapted from ff9-3ds `port/3ds/platform.c`
  (commit `41c3c74`), GPL-3.0-or-later.
- `port/sdk/mdec_decode.c` and `mdec_decode.h`: from ff9-3ds `port/psx/mdec_decode.c` and
  `port/include/mdec_decode.h` (commit `c38de6b`), GPL-2.0-or-later. Their dequantization, clamps and
  colour conversion are adapted from Mednafen's PSX module (`src/psx/mdec.cpp`, Copyright (C)
  2011-2016 Mednafen Team).
- `port/sdk/movie_vlc.c` and `movie_vlc.h`: from ff9-3ds `port/psx/movie_vlc.c` and
  `port/include/movie_vlc.h` (commit `c38de6b`), GPL-3.0-or-later.
- `port/sdk/press.c` and `port/runtime/3ds/async.c`: partly adapted from ff9-3ds `port/game/movie.c`
  and `port/3ds/async.c` (commit `c38de6b`), GPL-3.0-or-later.
- `port/runtime/3ds/loader.c` and `agent.c`: the way of starting the program again through Luma3DS's loader is
  adapted from ff9-3ds `port/3ds/agent.c` (commit `c38de6b`), GPL-3.0-or-later, and so is ending a hung run from a
  thread that watches the frames (with `port/3ds/platform.c`). The rest, `port/boot/boot.c` and `port/tools/hwrun.py`
  are new, and follow the design of that agent and ff9-3ds's `tools/hwrun.py`.
- `port/tools/render_compare.py`: adapted from ff9-3ds `tools/render_diff.py` (commit `c38de6b`), CC0.
- `port/runtime/3ds/spu_client.c` and `port/runtime/3ds/audio.c`: adapted from ff9-3ds
  `port/3ds/spu_client.c`, `port/include/spu7.h` and `port/3ds/audio.c` (commit `c38de6b`),
  GPL-3.0-or-later.
- `port/runtime/model.c`: new, but that a menu shows the battle's model with its weapon, in memory of the port's own and read by the disc's
  worker, follows ff9-3ds `port/game/model_view.c` (commit `c7566b9`), GPL-3.0-or-later.
- `port/spu/`: from ff9-3ds `port/psx/spu_*.c`, `port/psx/spu_*.h` and `port/include/psx_spu*.h`
  (commit `c38de6b`), GPL-3.0-or-later. Each file says what was changed.
- `port/runtime/wide.c`: new, but how it tells and carries on washes and copies of the screen, and the idea of a larger picture beside the PS1's, follow ff9-3ds
  `port/psx/wide.c`, `port/game/wide_grid.c` and `docs/widescreen.md` (commit `c7566b9`), GPL-3.0-or-later. PSY-Z's side of it was written without that code.
- `port/title/title.rsf`: adapted from ff9-3ds `config/ff9.rsf` (commit `c7566b9`), CC0.
- `port/tools/banner_model.py`: ff9-3ds `tools/banner_model.py` (commit `c7566b9`), CC0. `port/tools/make_banner.py` has its compression and its sound
  container from ff9-3ds `tools/banner3d.py`, CC0 too.
- `port/third_party/pycgfx/`: pycgfx by Floogle, MIT, as ff9-3ds has it (commit `c7566b9`). It only runs in the build.
- makerom, from Project_CTR by 3DSGuy, applestash and Jakcron, MIT, packs the title. None of it is in the repository.
- `port/tools/azahar.py`: written new, but the way it runs Azahar (a display of its own, a portable
  user directory, stopping only its own process) follows ff9-3ds `tools/azahar.sh` (commit
  `c38de6b`), CC0.
- `port/tools/ram_diff.py`: adapted from ff9-3ds `tools/ram_diff.py` (commit `41c3c74`), CC0.
- `port/runtime/load.c` and `port/runtime/host/main.c`: partly adapted from ff9-3ds
  `port/psx/psxrel.c`, `port/psx/mem.c` and `port/pc/platform.c` (commit `41c3c74`),
  GPL-3.0-or-later.

### Credits in the program

`port/tools/notices.py` puts together the credits and licences of everything that is linked into the 3DS program, with links to both sources at the
commits built. The texts are in `port/notices/`, each as its project gives it, and PSY-Z's are read from `port/psyz`. They are at the foot of the install page, in
`notices.txt` beside the files that it writes, and in the program itself: hold SELECT while it starts. A new library in `build/port/3ds/ff8.map` needs its text there.

Anyone given a build of the port must be able to get its full source, including this
directory and the PSY-Z commit it was built with. No build may contain game data.
