# Port work order

The order of work toward the native port (New 3DS first), from a review of two Final Fantasy IX
projects that have done the same thing:

- [ff9-decomp](https://github.com/maurizi/ff9-decomp) at `ca2bcb2` (2026-11-30): a finished
  matching decompilation that was kept portable as it went.
- [ff9-3ds](https://github.com/maurizi/ff9-3ds) at `41c3c74` (2026-11-30): a native 3DS port
  built from it, running in the Azahar emulator but not yet tested on hardware.

Read their files at those commits. Paths below starting `ff9-decomp:` or `ff9-3ds:` are in
those repositories.

## Rules for whoever works on this

- Do the tasks in order. One task per pull request, unless the task says otherwise.
- Tasks marked **Ask** need a decision from the repository owner before any code is written.
  Write up the options and stop.
- Licences (see `port/README.md`). Phase A is in the CC0 part of the repository: you may adapt
  `ff9-decomp:tools/` and `ff9-3ds:tools/` (both CC0), but nothing from `ff9-3ds:port/`.
  Phases C and D are in `port/` (GPL-3.0-or-later), where ff9-3ds's `port/` code may be adapted
  with its headers kept and an entry in `port/README.md`.
- `make verify` must still report Match after every change. Nothing in this plan may change
  the PS1 build's output.
- No game data in the repository or in a build, ever.
- AGENTS.md and CONTRIBUTING.md still apply in full.

## Phase A: keep the decompilation portable (CC0)

The agent loop adds matched and NON_MATCHING C every day. Each problem below matches the PS1
binary but breaks a native build, and ff9-3ds found every one of them by crashing. Checking for
them now is much cheaper than finding them in the port later.

### A1. Checks for C that only works on MIPS

Adapt these from `ff9-decomp:tools/` to this repository (its asm layout, `config/ff8.yaml`,
the compilers and flags the Makefile gives each file):

| Tool | Finds | FF9's fix at the source |
|---|---|---|
| `void_returns.py` | functions declared `void` whose callers read `$v0` after the call | give the function its real return type |
| `arg_check.py` | functions that read more argument registers than their C declares, and calls that pass fewer arguments than the callee reads | declare and pass the argument |
| `decl_check.py` | declarations that disagree with the definition (return, parameter count, pointer against integer), and calls with no prototype in scope | fix the declaration |
| `arg_order.py` | calls where two arguments share side effects, so the result depends on evaluation order | evaluate into a local first |

Also adapt the idea of `ff9-3ds:tools/narrow_args.py`: functions with an 8 or 16 bit
parameter whose callers see a wider prototype. ARM leaves narrowing to the caller, MIPS to the
callee.

Done when:

- each tool runs on the whole tree and its findings are fixed or listed one per line in a
  baseline file under `config/`, with the reason;
- `make check` runs them and fails on any finding not in the baseline;
- `tools/agent/lint.py` or `agent/review.md` runs them, so the agent loop can't add new ones.

FF9 needed `REG_PASSTHROUGH(x)` and a register-pinned local for a few cases no plain C could
match. This repository forbids register pinning. When a finding can't be fixed without breaking
the match, list it in the baseline and leave it. Don't add a workaround macro without asking.

### A2. Behaviour check for NON_MATCHING functions

`tools/emu/nonmatching.py` compares screenshots after a schedule. It can't see a path the
schedule never takes, or a wrong store that doesn't change the picture.

Adapt `ff9-decomp:tools/equiv.py`. It runs the original asm and the C in a small MIPS-I
interpreter from the same random states, and compares the calls each one makes, the memory
each one writes and the return value. Battle functions that use the scratchpad through `$gp`
need `$gp` preset to `0x1F800390`.

Done when: it runs on all 38 NON_MATCHING definitions (7 files at the time of writing), the
results are reported in the PR, real differences are fixed, and `agent/review.md` requires
a clean `equiv.py` run for every new NON_MATCHING function. Keep `nonmatching.py`: the two
checks find different things.

`equiv.py` doesn't object when the C's stack frame is deeper than the original's. The owner decided
on 23 December 2026 to leave it that way, since an audit of every such function (#198) found no bug.

### A3. Marking PS1-only behaviour in the C (Ask)

FF9 wraps code that only works on the PS1 in macros that are the identity in the PS1 build and
that a port redefines (`ff9-decomp:include/ff9.h`, `ff9-3ds:docs/porting-notes.md`):

- `PSX_NULLABLE(p)`: a pointer the original dereferences while it can be NULL (low RAM is
  valid memory on the PS1).
- `PSX_IS_PTR(v)`: a value that holds a number or a pointer, told apart by its sign
  (`0x80xxxxxx` is negative).
- `PSX_RAM(type, addr)`: a fixed PS1 address used as memory, for the cases where the original
  loads the address with `lui`/`ori` and a linker symbol would change the output.

The last one conflicts with this repository's rule "no raw PSX addresses, use a symbol", which
`tools/agent/lint.py` enforces. Ask the owner whether to allow it for the cases a symbol can't
match, and whether to add the other two macros to `include/`. Then add the agreed macros and a
tool that lists each kind of site, like `ff9-decomp:tools/raw_addr.py`.

Decided: `PSX_RAM` is allowed inline where a symbol can't match, and all three macros are in
`include/common.h`. `tools/agent/lint.py` accepts a main RAM address only inside `PSX_RAM`, and
`tools/portability/raw_addr.py` lists the marked sites and the ones still to look at. B1 says
what each macro becomes in the port.

## Phase B: decide the port's memory model (Ask)

### B1. The PS1 RAM image

`docs/sdk-replacement.md` section 6 ends by suggesting that the arena-relative tag arena become
a 1:1 image of PS1 RAM, and lists three problems it leaves open. ff9-3ds has built that design
and solved all three (`ff9-3ds:docs/design.md` section 3, `ff9-3ds:port/include/psx_mem.h`,
`ff9-3ds:tools/gen_link.py`, `ff9-3ds:tools/gen_relocs.py`):

- PS1 data lives in `psx_ram[]`, a 2 MiB array inside the executable, and every data symbol
  of every binary is placed at its PS1 offset with generated `PROVIDE(name = psx_ram + offset)`
  lines. A named global and the literal address the code uses reach the same memory.
- Pointers stored in data loaded from the disc are relocated when it is loaded, from a table
  built from splat's typed `.word`s. Data pointers become `psx_ram` addresses, and function
  pointers become a position in a table of the program's native functions. The table is made
  on the user's machine from their disc, so the program holds none of the game's bytes.
- All overlays are linked into the program at once, each with its own name prefix
  (`objcopy --redefine-syms`). Calls into whichever overlay is loaded go through generated
  trampolines.
- OT links keep 24 bits and are rebuilt as `(psx_ram & 0xFF000000) | addr`, as in our PSY-Z
  prototype. `psx_ram` must therefore sit at a 16 MiB aligned address.

Write `docs/port-design.md`: how each part of that design applies to FF8 (its overlays, effect
overlays, field and battle data, and the `0xFFFFFF` and `| 0x80000000` sites from section 4 of
`docs/sdk-replacement.md`), and how it fits the PSY-Z arena prototype (the arena becomes
`psx_ram`). Update section 6 of `docs/sdk-replacement.md` to point at it. The owner reviews the
design before Phase C starts.

Written: [port-design.md](port-design.md). The owner agreed all five decisions in its section 9,
so Phase C can start.

## Phase C: the port's build, on the host (GPL, `port/`)

### C1. Building the decompilation natively

Following `ff9-3ds:tools/portify.py` and `ff9-3ds:port/include/port_prelude.h`:

- copy each C file into `build/`, never editing `src/`;
- a force-included prelude turns `INCLUDE_ASM` into nothing and replaces the hardware macros
  with port versions;
- link-time overrides replace game functions the port reimplements (`ff9-3ds:config/overrides.txt`);
- the few spots nothing else can reach get text patches with an expected count, so a patch that
  stops applying fails the build (`ff9-3ds:config/patches.txt`);
- NON_MATCHING C is used for functions that aren't matched; functions with no C at all are
  listed by the link.

Build two targets from the start: 32-bit Linux (`gcc -m32`), the fast loop, and devkitARM.
They reject different things.

Done when every binary compiles for both targets, and the link's list of missing functions is
in the PR.

Built: `make port` (see `port/README.md`). Every binary compiles for both targets, and
`build/port/<target>/missing.txt` lists the functions the link needs that have no C.

### C2. Link and relocation tables

Write this repository's versions of `gen_link.py` and `gen_relocs.py` for the design agreed in
B1, and a check like `ff9-3ds:tools/check_nodata.py` that a build holds no game data.

Written: `port/tools/gen_link.py`, `gen_relocs.py` and `check_nodata.py` (see `port/README.md`).
`make port` links every binary into one program, and CI's disc job makes `psxrel.bin` and runs
the no-data check.

### C3. Requests from the port to the decompilation

Start `docs/port-requests.md` in the style of `ff9-3ds:docs/decomp-requests.md`: numbered
requests for what the port needs from the decompilation (functions without C, cross-binary
pointers, fixed addresses, hardware access). The decompilation side answers each one in place.

Written: `docs/port-requests.md`, R1 to R10, from the C1 and C2 reports.

### C4. A runtime for the host program

`make port` links every binary into one program, but it has no entry point. Write the host
`main` and the runtime around it, in `port/`:

- map `psx_ram` at its fixed address (`0x02000000` on the host) and the scratchpad below it
  (docs/port-design.md);
- load main's data from the user's disc and apply `psxrel.bin` (`port/tools/gen_relocs.py`),
  checking its link id against the program's;
- load an overlay into its slot with its relocations, and set `psx_ovl_resident` so the
  trampolines dispatch to it.

The `port` names in `program.txt` (`port_*`, `psx_*`) are this task's to define.

Done when the program starts, loads main and an overlay from the disc, and reaches
`ff8main`.

Built: `build/port/host/ff8` (see `port/README.md`). It loads main and the menu overlays from
the disc, `port/tools/check_load.py` checks them against the disc's binaries, and it runs the
game's `main` until the first function with no C. The `port_gte_*` names are left to C5, since
PSY-Z has a software GTE.

### C5. The SDK through PSY-Z

Link PSY-Z for the functions the Psy-Q SDK supplied, so the `sdk` names in `program.txt` are
gone, and give the `port_gte_*` calls of `port/include/port_gte.h` PSY-Z's GTE. Connect the
game's overlay loads to `psx_overlay_landed` (`port/runtime/load.c`) through PSY-Z's libcd. Where PSY-Z lacks one, add it there (upstream where it belongs) or list it in
`port/README.md`. Give `Psyz_ArenaAlloc` its allocation range (docs/port-design.md, the
kernel area).

Done when `program.txt` lists only functions that have no C (R1 and R2 of
`docs/port-requests.md`).

Built: PSY-Z is linked into the host program (`port/README.md`), with the GTE, the C library
names and the SDK functions PSY-Z lacks in `port/sdk/`, and its arena allocating from the kernel
area. `program.txt` lists no `sdk` or `port_gte_*` names. PSY-Z's libcd reads the disc through
the runtime, and the game's loader lands overlays through `psx_overlay_landed`: the runtime
follows the sectors libcd reads, and the loader's end of a read (a patch to `src/cdread.c`, after
LZS-packed files are unpacked) relocates an overlay it covered. `--overlay` loads any overlay
through that loader, and CI's disc job checks menus, battle, field and an effect loaded that way.

### C6. Booting to the title screen

Run the host build to the title screen with PSY-Z's software backends. The functions with no
C that the boot path calls come first: record which ones the program reaches (a trace in the
format of `agent/traces/`, so `tools/agent/pick.py` offers them first), and work through R1
and R2 for them. Check with a write watch that nothing writes to the kernel area
(docs/port-design.md).

Done when the title screen draws on the host.

So far: the title screen draws. The program boots through the sound driver's start, `field_init`
and the intro on SDL_GPU with Mesa's software Vulkan driver, which does the job PSY-Z's software
rasterizer would (the rasterizer isn't wired to a backend yet). The intro loops until a button is
pressed, so the trace presses one (`--pad`, port/README.md). The game then loads `menumain` and
`menusav` and draws the title menu (logo, NEW GAME and Continue, the hand pointer). Without
`--continue-missing` it runs there for the trace's 60 seconds without calling a function that has no
C, so `agent/traces/host_boot.txt` lists none. The title menu's own functions are all matched C, from
upstream's menusav decompilation; the memory card and PocketStation calls the
boot makes are in `port/sdk/psyq.c` (R3, R11). The write watch (`--watch-kernel`) sees no write
into the kernel area from the game's start to the title menu.

PSY-Z's display shows as many lines as the `DISPENV` sets, so the title's 216-line display no
longer shows the CLUT strips below it.

### C7. Scenario fixtures

Start straight into a field, a battle or the world map, as `ff9-3ds:docs/scenario-testing.md`
does, so a bug in one mode doesn't need a playthrough to reach.

Done when each of the three modes starts from a fixture.

Built: `--scenario FILE` (`port/README.md`), with a fixture for each mode in `port/scenarios/`
and `port/tools/scenario_check.py`, which CI's disc job runs on them. A fixture is a few
`key=value` lines and holds nothing of the game's. The program presses its own way through the
intro and the title menu's NEW GAME, so the game sets up a new game's state itself, and `main`
then goes where the fixture says instead of to the first field. The 3DS program reads
`scenario.txt` from its data folder. All three fixtures run and draw. Some fields don't start from a new game's state
(`port/README.md`), which task C8's emulator runs should explain.

Before the fixtures, the boot reached the first field without one. The trace presses Up and
Cross on the title menu to choose NEW GAME. `menusav` then sets up the new game, the opening movie
plays, and the field loads, draws the infirmary and runs its script to Dr. Kadowaki's first
question. Without `--continue-missing` it gets there without calling a function that has no C.
The port needed three fixes to get there:
- a field's data archives hold main RAM addresses, which two patches turn into host pointers (R12
  in `docs/port-requests.md`);
- PSY-Z's libcd hands a streamed read's sectors to the game's `CdReadyCallback`, which the movie
  player needs;
- the port is built with `-fno-aggressive-loop-optimizations`, as the decompilation declares
  arrays it indexes past as `[1]`.

### C8. RAM comparison with the emulator

Compare the port's `psx_ram` with the emulator's at the same frame
(`ff9-3ds:tools/ram_diff.py`), which is how ff9-3ds found most of its port bugs. Add the
traces of the fixtures' runs to `agent/traces/`, so `pick.py` puts their functions first.

Done when a fixture runs a set number of frames with the RAM matching the emulator's,
apart from differences listed and explained.

Built: `port/tools/ram_compare.py` (`port/README.md`), which CI's disc job runs on the
three fixtures. The host program and the emulator start the same new game, apply the same fixture and
seed, and write their RAM at the start of the field's frame 300, counted by the calls of the
function the field makes first in each frame. `port/tools/ram_diff.py` compares the two with
pointers taken as equal to their PS1 values, and every byte that differs is in a range with its
reason: what the port doesn't keep in `psx_ram` (the kernel area, main's code, the SDK's own
data, the stack) and clocks in `port/config/ram_diff.txt`, and this field's own in
`port/scenarios/field.ram_diff.txt`. `agent/traces/host_world.txt` and `host_battle.txt` hold
the functions with no C the two other fixtures reach, and the orchestrator renews them each run.

What the comparison found, beyond the fixes it needed in the test's own setup (the same presses
on both sides, a connected pad): the field font's glyph table is two bytes short in C, so the
port read its last pair from elsewhere (patched in the port, R20 in `docs/port-requests.md`);
a script word with no argument hands its handler a register's leftover on the PS1 and 0 in the
port (R22); the field's DrawSync callback is code the split keeps as data (R21); and two
functions copy a halfword of stack padding into each model (R15).

The world map is compared at the start of its frame 200 and matches with every difference
explained. The blocks around the player are loaded and drawn by then, and so is the player's model.
Getting there found the world map's strip primitives outside `psx_ram`, where no ordering table
could reach them (R28), and the length of a triangle packet that hands the GPU a word too many,
which the PS1's GPU ignores and PSY-Z logged. The battle is compared at frame 80, counted from the first that shows its stage, and matches with
every difference explained. Its monsters are loaded and drawn by then. Getting there found what the port did differently: busy loops that waited for
a vblank handler that never ran (R32), a division by zero (R31), a return value PSY-Z's
`VectorNormal` doesn't give (R33), the effects' load addresses taken from function names (R24), and
a data name of battle's that the link took for the movie overlay's first function
(`port/tools/gen_link.py`), and the host program running at twice the game's speed.

Longer runs, made by hand with buttons in the fixture (`pad=`), agree with the PS1 in the same way:
the walk from the world map into Balamb Garden's gate, the first 720 frames of `field.txt` with the
player walking about, the opening movie and the infirmary up to Dr. Kadowaki's question, and about 20
other fields. So does a whole fight in `battle.txt`: the attacks,
the victory, the results screen and the way back to the world map.

### The nightly integration check

Matched functions compile to the original bytes, so they can't break the game. What can is the
NON_MATCHING C and the port layer. `tools/portability/equiv.py` checks each NON_MATCHING function
on its own, and nothing checked them all together, so `.github/workflows/nightly.yml` does it
once a night (17:41 UTC), and on demand from the Actions tab (Run workflow). It runs
`tools/nightly.py`, which:

- plays four fixtures in the emulator twice, once with the original code and once with every
  NON_MATCHING function swapped for its C at the same time (`tools/emu/nonmatching.py
  --together`), and compares the screenshots and main RAM at fixed frames. The boot fixture is a
  schedule from power-on (`tools/emu/schedules/boot.txt`, frames are vblanks); the field, world
  and battle fixtures are the port's (`port/scenarios/`), started in the emulator the way
  `port/tools/ram_compare.py` does it, with frames counted by the function each mode calls once
  a frame;
- runs `port/tools/ram_compare.py` on the field, world and battle fixtures;
- builds the game with `make build NON_MATCHING=1`.

The run's page shows a summary with one row per check: clean, DIFFERS, ERROR or not run, and
what differed (frames, how many pixels and where on the screen, how many bytes of RAM and the
symbols the largest differences start in). Under a check that differs it lists the suspects: the
NON_MATCHING blocks added or changed since the last night that check was clean, with the commit
that last touched each file. When a check has never been clean, the list covers the time since
the previous nightly run. The same results are in the `nightly-results` artifact,
`nightly.json`, which holds counts, frames, addresses and symbol and function names, nothing
from the game. The next night reads it to know when each check was last clean.

Below the table it lists, for each emulator fixture, the swapped functions that ran in it. A
clean result says nothing about a function that didn't run. Of the NON_MATCHING functions in
December 2026, the boot and the field fixtures run none, the world fixture 3 and the battle 45.

A few things to expect when reading it. RAM in the emulator checks often differs a little,
because code that isn't the original byte for byte takes a different time, and the game keeps
clocks and counters. A function that uses its own file's data can't be swapped in on its own
copy, so it is listed as left out and isn't covered by the emulator checks. The battle's port
comparison says ERROR until the port reaches the frame it compares at (R29 in
`docs/port-requests.md`).

Every check reports only for now: the job passes whatever it finds. Each check has a
`required` switch in `config/nightly.yaml`, off for all of them, and the file says what turning
each one on means. Once a check comes out clean, turn it on, and from then on the job fails the
night that check finds a difference again. The RAM checks stay report-only until they have been
clean for a week (the owner's decision, 23 December 2026). For a RAM check in the emulator, list
the symbols that only hold clocks under `ignore` first.

## Phase D: the 3DS backend (GPL, `port/`)

The plan in `docs/sdk-replacement.md` section 5 stands: PSY-Z supplies the Psy-Q API, with a
`3ds` platform modelled on its PSP backend. ff9-3ds is now the main reference for the 3DS side.
Choose per subsystem between PSY-Z's code and ff9-3ds's, and write down why in each PR.

1. **Platform**: OS, input, files on the SD card, sleep and HOME menu (`ff9-3ds:port/3ds/platform.c`).

   Built: `build/port/3ds/ff8.3dsx` (`port/README.md`, "The 3DS program"), on the 3DS platform
   PSY-Z already had, which now also stops the PS1's clock in the HOME Menu and asleep. In Azahar
   it boots from the disc on the SD card to the title menu as the host does, and the pad moves
   the hand. HOME and sleep are checked with simulated events only ("Sleep and the HOME Menu" in `port/README.md`): Azahar has neither.
   The owner's tests on a console are 13 and 14 of the start menu.
   Pausing and going on with sound playing works in a test build (`port/README.md`).
2. **Renderer** on the PICA200 (`ff9-3ds:port/3ds/render.c`, `ff9-3ds:docs/design.md`
   section 4): PS1 VRAM mirrored as a 1024x512 RGBA5551 render target with the mask bit in
   alpha, CLUT pages converted to RGBA8 in 32x32 blocks and cached by content hash, PS1 blend
   modes as GL blend equations, semi-transparent textures drawn in two passes split on texel
   bit 15.

   Built, in PSY-Z's `3ds` platform (`port/psyz/psyz/src/3ds/3ds_gpu.c`): its render target, blending
   and texture passes stay, with ff9-3ds's ideas for the cache by content hash, the 5-bit blending and
   the dithering. In Azahar the title, the menus and the fields compared so far match PSY-Z's software
   renderer but for steps of one in 5 bits and pixels at the edges of the models. So do frames of the
   world map, of a battle and of the transition to it, captured from the PS1 game
   (`port/tools/gpu_capture.py`), but for 2% of the world map's pixels, where a shrunken texture gives
   a neighbouring texel. Not checked yet: a real console.
3. **Sound**: FF8's driver writes SPU registers directly, so the SPU must be emulated at
   register level. Run it on the second core, fed by a ring of register writes
   (`ff9-3ds:port/3ds/spu_client.c`, `ff9-3ds:port/psx/spu_*.c`).

   So far: the game's music and sound effects play through ff9-3ds's SPU, on the 3DS on the second
   core, and the host program writes them to a WAV (`--wav`). They are as close to PCSX-Redux's as
   `port/README.md` ("Sound") says. The SPU interrupt runs the game's streams, the movies' sound
   among them. The time the SPU takes hasn't been measured on a console.
4. **Movies**: MDEC decoding on a worker thread (`ff9-3ds:port/game/movie.c`). Note that
   `ff9-3ds:port/psx/mdec_decode.c` is GPL-2.0-or-later code from Mednafen.

   Built: `port/sdk/press.c` (`port/README.md`, "Movies"), with ff9-3ds's decoder on a worker
   thread. All 31 movies of disc 1 play to their end on the host and in Azahar with their sound in
   step, as `port/tools/movie_check.py` checks against the disc. Still to check: the other discs and
   the speed on a console. Disc 1's fields have no stream with sound only: the scripts that ask for one
   (`SPUREADY`) use an entry of size 0. The one on the disc, 30 seconds at sector 128106, belongs to
   battle effect 076, which plays it with its own player (from `func_801A0188`). In encounter 981, the
   fight that uses the effect, all of it plays on the host and in Azahar.
5. **Testing**: the Azahar harness (`ff9-3ds:tools/azahar.sh`), frame comparison between the
   host's software renderer and the 3DS (`ff9-3ds:tools/render_diff.py`), and later the
   hardware harness (`ff9-3ds:docs/hardware-harness.md`).

   Built: `port/tools/azahar.py` runs a fixture in Azahar with no display and saves the frames the
   program shows (`port/README.md`, "Running it in the emulator"). The field fixture runs its 300
   vblanks there. `port/tools/render_compare.py` compares its frames with the host's software renderer.
   `port/tools/hwrun.py` does the same as `azahar.py` on a console over the network ("Running it on a
   console"), tried only in Azahar so far.

Stereoscopic 3D, the dual-screen UI and touch come after the game runs at full speed. ff9-3ds's
`docs/ui-design.md` and its GTE depth capture (`docs/design.md` section 4.3) are the reference
for those.

**An Extras page** (the owner's idea, 26 December 2026): one place to switch off what the port adds to the game, for those who
want it as it was. It is a page of the game's own Config menu, in its style, and answers to touch. Build it with autosave, the first thing that needs it.

- Two choices at the top set everything at once. *Original* turns every extra off, and the second screen then shows only the game's
  own menus. *Enhanced* turns on the set we suggest. Below them, each extra has a switch.
- What gets a switch: whatever tells the player something the game doesn't (hints about cards, an enemy's weaknesses, warnings
  about the story), and whatever changes how it plays (autosave, junction slots, smoother battles). Each has its own.
- What doesn't: where things are shown, touch itself, and mended faults.
- The settings are stored outside the game's save, so that a save still loads on the PS1.
- Every check that compares the port with the PS1 runs with *Original*, whatever a player gets by default.
- A switch that is only there so that the owner can choose between two ways, such as the preview of a card in Triple Triad, doesn't
  belong here. It goes once the choice is made.

So far (26 December 2026): built, with switches for autosaves, the maps of rooms and of the world, and a room's exits ("The Extras page" in `port/README.md`).
Config had no line left, so it is a second page, behind L and R. NEW GAME asks
which of Original and Enhanced it is to be (the owner's decision of 27 December 2026), with the last choice under the hand, and Enhanced
the first time. Loading a save doesn't ask.

**Autosave** comes straight after the touch menus (the owner's idea, 25 December 2026), before the smoother battles
below, as it is small and helps testing too: after a crash on the console little is lost.

- Save when the player walks into a new room, but only once they have control. A save made during a scene could load
  into the middle of it. Work out from the field's scripts and state when it is safe, and skip the room if it isn't.
- Leave the player's own saves alone: autosaves go into files of their own on the SD card, the last three at least, with the
  room and the time, and can be loaded from the title screen.
- The game saves only at save points and on the world map. Find out what loading in any other room does, and test it by
  saving and loading in every room of the demo's stretch.
- Write in the background, so that walking into a room doesn't stutter, and never leave half a file behind.
- It can be switched off, and is off in the comparisons with the PS1.

So far (26 December 2026): built ("Autosaves" in `port/README.md`). What came
out of the questions above:

- A save has all of `g_gameState`. That includes a running countdown and where it shows. It doesn't have the music, the sounds that
  scripts have loaded, where people stand, or how far a script has got.
- So what is saved is the state from the room's door, before its scripts run, and it is written once the player can walk. Loading
  it walks through that door again, and a scene that plays there plays again. The sound and the mode the player came from are kept beside it.
- From NEW GAME to the night of the ball that made 94 autosaves in 54 rooms. All were loaded and played on from, twelve of them
  as far as the next real save. In the game's own state only the clock and a few moving things differed from the run that made them.
- Nothing is saved in 19 rooms, because the player is never free there: 74, 90, 177, 178, 180, 181, 220, 221, 223, 229, 234, 235, 260,
  261, 262, 311, 313, 314 and 324. Nor with less than two minutes left in the Fire Cavern and at Dollet.

Smoother battles come after the touch menus (the owner, on 24 December 2026). Battles draw 15 pictures a second,
as on the PS1, and use 12 to 14 of their 67 ms on the console. The first goal is 30, as an experiment that can be
switched off:

- The game keeps its own pace. It moves things by a fixed amount for each picture, so running it more often would
  only make it faster. The port draws one more picture between two of the game's, with the camera and the models
  part of the way from one to the other.
- Start with the camera and the fighters. Leave effects at 15 until those look right.
- Blend the camera, each fighter's place and its bones, and have the game's own drawing code draw the scene again from those. Don't blend the
  finished polygons. The PC mod FF8 Reborn (github.com/Faga250885/FF8-Reborn) began with polygons and gave that up: triangles stretched, gauges
  flickered, and pictures had to be thrown away. Its code has no licence, so take ideas from its README and no code.
- Its known trouble spots are a list of tests for us: camera cuts in the opening shots of a battle, puffs of dust that jump towards each other,
  pieces of a spell that share an edge and come apart, and Quezacotl's storm and Doomtrain's arrival, which are the heaviest moments.
- What appears, goes or jumps, and every camera cut, must not be blended. Without a sure match between the two
  pictures, draw a thing where the game has it.
- The delay from a button to the picture may not grow by more than one of the game's pictures. Check timed presses, such
  as Squall's trigger.
- It has to stay inside the frame time in the busiest battles, measured on the console.

The order (the owner, on 27 December 2026): battles from 15 to 30, then rooms from 30 to 60, then the world map, the last two after the release. Going from 15
to 30 is the one that players will notice most. It starts once the owner has set up testing on the console, with new times for
battles, since touch, the new layout and whole summons came after the first test. On its averages rooms have plenty of time left
for 60, the world map only just, and battles hardly any.

For rooms and the world map the other way may be better: FF8 Reborn runs the game's own loop 60 times a second there and halves each step, while
scripts, encounters and moving objects keep their pace. Nothing is blended and no delay is added. Try that before drawing pictures in between.

Two things to watch with rooms at 60 (the owner, on 29 December 2026):

- While a movie plays, everything drawn over it keeps the movie's step, or it slides against the picture. A movie that stands on its last
  picture is a still background, so 60 is fine there. There is no hitch when the one turns into the other. The same goes for the world map
  where a movie runs into it or out of it.
- The setting for battles never leaks into a room.

The scene to test is the attack on Galbadia Garden (the owner, on 30 December 2026): there the movie is the background, and people run and fight on
it while the camera moves inside the movie. It is on disc 2. When `gardens.route` played it, rooms 138, 140, 144, 152, 164, 187, 233, 253 and 678
started a movie. Going by their scripts, the ones to test are 152 (movie 33), 164 (27 and 28) and 187 (25 and 26): only there are several people told to
do something before the movie ends. On disc 3, the party walks over a playing movie in room 549, where Esthar appears. On disc 1, 29 rooms start a
movie. Going by their scripts, people are told to move while it plays in rooms 712, 735 and 745, and the player can walk before it ends. Five
rooms have a mask to draw over a movie: 229, 339, 735, 755 and 903. Start with 735, which has both.

The owner's test on the console on 28 December 2026 gave those new times for battles, by touch and by buttons: 12 to 14 ms of work for a picture
on average, 20 to 26 at worst while spells play. So 30 can start without waiting for the automated tests, and the owner wants to see how that
goes before anything about 60.

So far (28 December 2026): battles show 30 pictures a second, with a switch on the Extras page that is off until the owner
has seen it ("Smoother battles" in `port/README.md`). The camera, the stage, the fighters and the models of effects are drawn again between two pictures. Spells and other effects change
15 times a second as before, but go with the camera. No delay is added: the battle shows a picture only when the next is drawn. The game's
own pictures and memory are the same as without it, in 60 stretches of fights with `port/tools/smooth_check.py`.
Since 30 December the opening sweep is smooth as well, and the pictures between have the game's dither pattern.
**For the owner to try on the console:** tests 10 to 12 of the kit, a summon, and the `perf battle` and `smooth:` lines of the log. Then decide whether Enhanced has it: "Yes turn them on please" (31 December 2026). Left for later: effects at 30,
the picture between while a timed move is on the screen, and Doomtrain's arrival, which hasn't been looked at.

The owner's test on 30 December 2026: ordinary fights are fine, but Quezacotl and Shiva visibly slowed down in the fight with the robot, and something was slightly
broken in one of them. Both are mended, to be seen on the console:

- The game's picture only got to the screen when the game had done its work for the next one, 20 to 57 ms later, and the one between had to wait for that too. So neither
  came evenly, and past about 50 ms the one between was left out. Now each has its own vblank, whatever the game is doing.
- The parts of Quezacotl's bolts came apart in the pictures between.
- The street that shows for one picture in the middle of his strike is the original's: the PS1 has it too.

**Widescreen battles** come straight after smoother battles (the owner, on 28 December 2026), not together with them, so that a fault can be
traced to one or the other. A battle's picture is 320x216, shown at one pixel for one on the 400x240 top screen, which leaves about 40 pixels
of black at each side and 12 above and below. Fill the screen by drawing more of the scene, not by stretching the picture:

- The projection keeps its scale, and its centre moves to the middle of a 400x240 picture. Buttons, touch and the PS1's own picture don't change.
- Look for what assumes the old size: the clip area, the VRAM beside and below the picture, what is skipped just outside its edges, flashes, fades
  and tints that cover only the old area, effects that copy or bend the picture, and the swirl that starts a battle.
- Look at every stage and camera path for edges of the arena that the old picture hid. Where one shows, that shot may stay narrower.
- What the game places in the 320x216 picture in 2D, such as damage numbers, has to stay on its fighter.
- It gets a switch on the Extras page, off in *Original*. Every comparison with the PS1 runs with it off.
- Measure it on the console together with 30 pictures a second, as both draw more.

- FF8 Reborn found summons made for the old shape that end where the old picture ended: Siren's wave and shafts of light, and Shiva's field of ice.

The owner added three checks on 29 December 2026:

- Go through every fight: where everybody stands at the start and at the end, arrivals, escapes, deaths and summons. List who stands in the 40
  columns at each side that the original never showed, such as party members idling at the edge or monsters waiting outside.
- Every fade, wipe and flash, and the swirl, covers all 400 pixels and the soft sides, with no strip left out. Test it by filming one of each kind
  and checking the outer 40 columns.
- There is no visible jump between a room at 320 and a battle at 400.

What to do first (30 December 2026). ff9-3ds v0.8 (`c7566b9`, 26 December 2026) has battles, the world map and rooms in widescreen:

- Read `ff9-3ds:docs/widescreen.md`, `port/psx/wide.c`, `port/game/wide_grid.c` and `port/game/field_wide.c` before starting. They are GPL, so
  their code goes only into `port/`, outside `port/psyz`.
- Its approach: the PS1's own 320 picture stays as it is in video memory, so that everything that copies the screen sees what it always did. A
  second plane of 400x240 gets the scene past the edges. On the 3DS each frame is drawn once, into the plane, and copied back only when something
  reads it. It shows one pixel for one, unscaled, and all 240 lines.
- What broke in its battles, the most frequent first:
  1. Washes and flashes built from upright rectangles that end at the old edge. 46 of 156 spells had a seam, and spreading the rectangles that
     touch the edge left 14.
  2. Effects that draw the picture on the screen back over the next, zoomed, turned or waved. They need the wide plane as their source.
  3. Grids laid out over 320.
  4. The lines above and below.
  5. Cones and pictures that end just outside the old frame.
- Its swirl into a battle kept black sides. Ours has to cover them (above).
- Its test: a sweep plays every spell and every enemy attack wide on the host, takes a picture every 20 frames and scores it for a seam at the old
  frame's edges. Somebody looks at each high score. Build ours on `port/tools/effect_compare.py`, with the effects that play.
- Test on the console early. The PICA200 drops a triangle whole when a corner lies past x 1024 of the render target, and Azahar doesn't show
  that. Cut those in software.
- What it costs there: about a quarter more to fill, and what is newly visible. Its battle background is drawn past the edges without any culling.

The owner on 30 December 2026: "worth building and seeing how it looks. I guess it'll have a flag to switch it off in config so we can always say it's a
bit janky". The owner on 31 December 2026, after the first tests on the console: "I think we'd have it on, looks great." So it is on in *Enhanced* and
off in *Original*. Somebody who has a settings file already keeps what it says.

So far (31 December 2026): built ("Widescreen battles" in `port/README.md`). What is
known to show, and what is left:

- Of the effects that play, two stay narrow: 62, a picture of 320 by 240 itself, and 175, which breaks the screen into pieces.
- Seen as real orders of the party, not only as `effect=`: all 16 Guardian Forces, Irvine's shots (188, 192 to 198), the moves that end Zell's Duel, and 162 and 163.
- Not seen yet: 110, 159, 161, 164, 165, 224, 225 and 334 to 337. Run `wide_check.py` on each effect that gets its C.
- Where the camera is close to the ground, a few lines of it can be missing at the bottom for a moment, as in Gilgamesh's swords (327 to 330). The game leaves out
  a piece of the arena that comes too near, and the PS1's picture ended just above.
- The outermost edges are ragged for a moment in 65 (the ring of light that opens), 89 (dark strips), 124 (a ball of fire) and 325 (as Diablos leaves),
  and the static of Eden's arrival (206) ends where it always did. The wall of flames of 307 has an end of its own, which only the wider picture shows.
- In Quezacotl's strike (116) the thick band of lightning ends with a straight cut about 30 pixels before the right edge, for a fifth of a second. It is the
  model's own end, just past the PS1's edge, so it needs a mend in `wide.c`. It waits until after the release.
- On the host only, the lower screen's picture spoils the sides of single wide pictures, because it is drawn in the same video memory.

Rooms are painted pictures, so only those wider than the screen could show more. The world map follows once battles are done ("Feature freeze", below).

**Rooms in widescreen** are decided (the owner, on 30 December 2026: "let's do both, keep wide rooms after release"). The soft coloured sides come
first, before the release as planned below. After it, rooms whose picture is wide enough fill the screen, and all others keep the sides.
Of the 301 rooms on disc 1 that have data, 69 have a picture of 400 or more, going by the first camera range in the room's file, and
three more by another of its ranges. 211 are exactly 320 wide. The other discs aren't counted yet.

ff9-3ds shows a room wide where its picture is wider than 320, pulls the camera's limits in by 40 at each side, and masks the rest black. The
hard part was people waiting just outside the old picture.

**Soft sides for rooms** (the owner's idea after FF8 Reborn, 28 December 2026), a small job that can go before or after widescreen battles. The
black around a room's picture is filled with a very blurred, mirrored continuation of the picture's edges, so that its colours reach the edge of the
screen and change with the scene:

- Blurred until no face, letter or outline can be made out, and a little darker than the picture, so that the eye stays on the room.
- Smooth over time, so that somebody walking past an edge doesn't make it flicker. A cut to another room changes it at once.
- Above and below the picture too, where it is 8 pixels. Black where the game itself is black: fades, titles and films.
- A movie inside a room must not switch them on and off (the owner, on 29 December 2026).
- Also for Triple Triad, and for battles until they fill the screen by themselves.
- The graphics chip does the work, from the picture that is already there. Measure it on the console.
- A switch on the Extras page, off in *Original*.

So far (30 December 2026): built, for rooms, the world map, battles and Triple Triad ("Soft sides" in `port/README.md`). A picture that covers the whole screen has no
sides, so widescreen battles only have to say that theirs does (`plat_upper_area`). Where a battle is shown narrower, they are there again by themselves.
**For the owner to try on the console:** tests 15 and 16, and how the sides look on the screen itself.

**A console that cloud sessions can use** (the owner's idea, 25 December 2026), once the owner has tried `port/tools/hwrun.py` by
hand and the console starts itself again reliably. The console stays at home on its charger, and a computer there passes jobs on:

- A session puts a job in the private storage: a build, its `psxrel.bin`, a fixture or route, and the `hwrun.py` options.
- A small program on the home computer looks for jobs, runs them one at a time through `hwrun.py`, and puts the log, the
  frames, the sound and the outcome back. The session waits for them there.
- The home computer only makes connections out, so nothing at home can be reached from outside. A job is data and never a
  command: the program accepts a fixed list of options, checks their values, and runs nothing else that a job names. Builds go only to
  the console. It gets storage keys of its own that reach nothing but the mailbox.
- To build: the program for the home computer with a limit on the time of each run, a note to the owner when the console no
  longer answers, the session's side (`hwrun.py --remote` or similar), the
  build, console and time in every result, and clearing out old jobs. Jobs hold game data, so they stay in the private storage.
- The home computer is the owner's MacBook (M1 Max), switched on when it's needed and not always. So jobs have to wait, for days if
  need be, and a session must not sit waiting for one: it leaves the job, ends, and a later one reads the result.
  The program keeps the Mac awake while it has jobs (`caffeinate`; it has to be plugged in with the lid open), and needs only
  macOS and Python 3, with no build tools. Builds are made in the cloud. The permuter may run on the same Mac, but not
  while a run is being timed.
- First use: the speed track's own checks. Then smoother battles, with agents trying changes against the frame time.
- **After a crash or a hang** a run goes on with nobody at the console. Built on 25 December 2026 and tried in Azahar, not
  on a console yet: the test for the owner is "Runs that go on after a crash" in `port/README.md`, and how it works is in
  "Running it on a console" there.
  - *A run that hangs* is ended by a thread on core 2, which sends the log and starts the program again.
  - *A crash* saves the log and restarts the console. Luma3DS starts `/boot.3dsx` then (`autoboot_mode = 3ds`), and
    `port/boot/boot.c` takes the Homebrew Launcher's place there and starts `ff8.3dsx`. The owner turns the setting on for
    such nights, and may leave it off otherwise.
  - *After three in a row* the program ends in the launcher, so that a bad build can't restart the console all night.
  - *Only the console can show:* which of the three ways to restart is one after which Luma3DS starts homebrew (it doesn't after
    every kind), that Wi-Fi is back by then, and that both work from the crash handler. A freeze of the whole system still
    needs a person.
- **A sweep of the whole game**, once runs through the mailbox are reliable: every room, battle stage, battle effect, menu and
  world map region that a fixture can start, some 30 seconds each, over several nights. It has to pick up where it stopped, and one
  that crashes is noted and skipped on the next start. For each it keeps the CPU's and the GPU's time (the
  average and the worst), the memory left, a frame and the log.
  The result is a list of the slowest, those that crash, and the frames that differ from Azahar's. Frames may differ a
  little without a fault, and each fault is looked for on the PC or in Azahar first, where it's quicker to find.
- After one full sweep, only what a change can affect runs again, with a small fixed set beside it. Long runs of `wander` look for
  slow leaks.
- What it can't judge stays with the owner: whether text is readable on the screen, how touch feels, and how it sounds.

## Phase E: a game that plays from start to finish

The owner set this order on 23 December 2026. Scheduled sessions work on it on two tracks, one part
per pull request, and add a "So far:" note under the item. By that evening items 1 and 2 were nearly
done, and the owner agreed to widen both tracks. This goes before a narrower list in a session's own
instructions:

**The January demo comes first** (the owner, on 24 December 2026). By late January the owner wants to show the
game on a New 2DS XL doing what an emulator can't. Until then this goes before the two tracks' lists below:

1. **Touch menus**, as `docs/touch-ui-research.md` and its decisions say: the main menu first, then every other
   menu, then the room map. Triple Triad by touch comes after that if there is time. Start with the game's own
   menus as they are, and get them all working. New layouts come after that, from what the owner finds when
   using them: don't redesign a screen before then. These have sessions of their own, so the two tracks leave
   them alone.

   After the menus, in this order (the owner, 25 December 2026): Triple Triad, the room map, battles by touch (put
   here on 26 December), autosave, the world map on the lower screen (put here on 26 December, since the lower screen goes dark
   there), the stats on the top screen of the junction menu, and then the battle model in the status
   menu and at the junk shop. On 27 December the owner added two after it: the report on the SeeD exam and the junction slots. Battles are described in `docs/touch-ui-research.md` (decision 3) and go in two steps, first the
   game's windows with touch, then a layout made for the lower screen. The others are described further down. The demo doesn't wait for the last two. Faults found on the console come before all of these.

   So far (24 December): the main menu is on the lower screen, with the room dimmed on the upper one. Its lines and
   party members answer to the stylus, and Back and Log are on the screen ("The menu on the lower screen" in
   `port/README.md`). The screens opened from it show there too, with buttons and Back only. The owner has yet to say
   whether the squeezed text is readable.
   Since 25 December those screens answer to the stylus too, and shops, naming, save points, the title and lessons are
   on the lower screen with them (`port/runtime/touch_menu.c`). The five `*_touch.route` files in `port/scenarios/` go
   through them.
   Since 26 December Triple Triad is there too, by tapping and by dragging a card to its square, with the chosen card large
   on the upper screen ("Triple Triad" in `port/README.md`). New layouts, a sheet of the rules, and the ideas for a card
   scanner and a collection are not begun.
   The room map followed on the same day: the room's floor, its exits, the player, the place, the party, the time and the gil on the
   lower screen while the player walks, with a button for the menu ("The room's map" in `port/README.md`).
   Battles followed on the same day, in their first step: the game's own windows are on the lower screen and answer to the
   stylus, so that a whole battle can be played by touch, and so are the screens after it ("Battles" in `port/README.md`). The timed moves
   stay on the buttons. The layout made for the lower screen followed. The owner played with it on
   the console on 28 December ("worked really well with touch and dpad"), so it stays, and the first step's way is gone.
   The world map's lower screen followed on the same day too: the game's own full map with what that marks, beside it what the room's map
   has, and no globe on the upper screen ("The world's map" in `port/README.md`).
   The numbers beside the junction menu came the same evening ("The junction menu" in `port/README.md`, and "The junction menu on two
   screens" below).
   The battle model followed on 27 December, above the status menu and the junk shop ("The battle model" in `port/README.md`).
   The report on the SeeD exam came after it ("The report on the SeeD exam" there, and `docs/seed-exam.md`), and the junction slots on
   28 December ("Junction sets" there).
2. **From NEW GAME to the end of the Dollet mission, at full speed and without a fault.** Track battles compares
   this stretch with the PS1, and also plays it in ways the routes don't: other doors, optional talks and card games,
   losing, saving and loading. Track speed keeps every room, battle and load in it inside its frame time,
   and makes the console kits for it.

   So far (track battles, 24 December): `play.py --emulator` plays the same routes on the PS1 game itself, and
   `play_compare.py` compares what each would save after every line. From NEW GAME to the Garden after the exam
   (`tower.route`), 900 lines, both get through. Up to the first random battle nothing differs. After that only
   what fights change does (HP, experience, items, spells), and a number that a room in Balamb takes at random. The pictures
   of the `frame` lines that were looked at show the same.
   `wander N SEED` in a route plays at random. 35 runs of some 20 minutes on the port, from saves in the Garden's hall
   (with and without a card deck), the dormitory, Balamb, the world map, the beach and the comm tower, went through 55
   rooms, with fights and card games. None stopped or got stuck.
   On 25 December the routes were played again after the menus had moved to the lower screen, from NEW GAME to
   `tower.route`, and got through. So did the 3DS program in Azahar, in two runs with the exam's save loaded between them.
   In a room with an exit to the world map, the port threw away the next room it had read
   ahead and read the world map instead, because of a size it looked up outside a table. It now keeps the room, as the PS1 does.
   `port/tools/ram_sweep.py` compares the port's whole memory with the PS1's in many places at once, with buttons at random:
   the 46 battles that this stretch's rooms and scripts start (400 frames each), 97 of its rooms (900 frames of walking, talking and
   the menu), five walks on the world map and twelve runs through the menus. No fault was found but the read-ahead above. Until an effect has
   to be stopped, a battle is the same but for gauges a tick apart. Where a room or a menu differs, the PS1 was still
   loading something and missed a button or started a scene later, or the two are a frame apart after a door. In a fixture the
   Fire Cavern's rooms (129 to 136) end in Game Over when the player moves on, as the clock is at zero.
   Running out of time in the Fire Cavern or at Dollet ends in Game Over, as on the PS1. A lost battle goes to the
   title, and the save loads from there. A save made in the port loads on the PS1, and the other way round.
3. **Only the effects this stretch shows:** the magic, items, Guardian Forces, limit breaks and monster attacks up to
   Dollet. Track battles lists the ones that still stop early in `docs/port-requests.md`, for the effects runs to do first.

Later parts of the story, the other discs and the last battle stages wait, unless a fault there also hits this stretch.
Nothing needs a new name for this: keep the placeholders. Say in the pull request, by address, what each function
that a touch menu hooks into does, so that the owner can check those in the running game later.

- **Track battles, the story:** item 3, then what is left of item 1, then item 5. It fixes what stops
  the game or makes it play wrongly.
- **Track speed, the console:** what the owner's console tests found (item 4) and nobody has fixed, then
  item 2 by the console's own numbers, then the next console kit, then what the other three discs
  still need. It fixes what is slow or looks wrong on the 3DS.

A bug on the other track's subject goes into `docs/port-requests.md`, not into a fix. Battle effects with
no C belong to the effects runs (`agent/effects-order.md`): make the port carry on without one, and name
the ones the story needs in the summary.

1. **Battles that play from start to finish**, on many stages, with attacks, magic, Guardian
   Forces and items, ending in a win, a loss or an escape, and going back to the field or the world
   map afterwards. A battle whose effect overlay has no C yet must carry on without the animation.
   `port/tools/soak.py` and `port/tools/ram_compare.py` find what's wrong: check first that the PS1
   game doesn't do the same in the emulator.

   So far: an effect that stops at a function with no C still does what its action does to its targets.
   The battle works that out first, but the hit points only change when the effect calls `func_800BFE1C`,
   once for each target and hit. The port does the calls that a stopped effect has left
   (`port_effect_hits`), and ends a summon's boost first, since its damage waits for that.
   Three effects (20, 303 and 315) also bring in the battle's next monster at their end, and the port does
   that too. Without it the Fake President (battle 104) never became Gerogero and the battle couldn't end.
   A stopped effect also puts back the fighters it has moved: Elvoret's entrance (17) lifts him above the screen
   first, and he was out of sight for his whole battle (29).
   It gives back the room it took in the scratchpad too, and the stage's tint. Summons take 0x180 bytes there, and
   after two or three stopped ones the battle wrote over its own flags and stood still (309).
   Then it reads back the page of pictures that attacks and small spells share, which many effects replace while they run (R38).
   And it shows the battle's windows again, which 59 effects hide while they run (`func_800D056C`). With ATB on Wait and a list open, the
   battle stood still for good without them (effect 211).
   The bosses of the Dollet mission play to their end since 27 December 2026: Elvoret blowing Biggs and Wedge away (110) and his
   death (18), the robot's Ray-Bomb (10), its charge (26) and its explosion (276). `effect_compare.py` puts an effect of the
   port next to the PS1's, and all five look the same there. So do Fire, Thunder, Blizzard, Cure, Cura, Esuna, Blind, Silence, 28, 57,
   109 and 120, eight pictures each. That was in battle 9 in place of the robot's attack, where the camera often misses the target:
   compare those again in a fight that shows them well (`--battle`) before calling them done.
   What comes after an effect can be some battle frames later in the port than on the PS1, and still be on time. The PS1 can't keep up while a
   big effect plays, and its battle falls behind the clock, but the sound doesn't, and the battle waits for the effect's last sound
   (`func_800BD464`). So count vblanks there and not battle frames: from the start of the effect to the camera's cut after it are 331 on the PS1 and
   332 in the port for 155, and 393 and 392 for 287, though the frames differ by four. After 308 the next attack comes 26 frames later, and that is
   2227 and 2224 vblanks. 275 looks different where the camera flies through the attacker, but only in the emulator: its software GPU leaves out a whole
   quad when one half of it is too large, and the PS1 looks at each half.
   Irvine's Shot plays its effects itself: `port/scenarios/battle_shot.txt` fires it. 196 and 198 look the same on both. In 200 a large green
   shape near the camera shows at other moments than in the PS1 emulator, and the port is right. Its far corners are at -1024, where the GTE
   stops, so the GPU's size rule decides: the PS1 leaves out a triangle wider than 1023 or higher than 511. Computed that way from the
   polygons in the port's memory, the port's picture comes out. The emulator also draws one that is 1208 high.
   262 is Kiros's limit break, Blood Pain, and needs one of Laguna's dreams, because a fixture has no data for Kiros and draws a giant. In the
   dream of `saltlake.route` it plays to its end, and the red trail follows both blades. It hasn't been put beside the PS1's.
   Since the night of 27 December 2026 these play to their end too, and look like the PS1's in the same comparison: the Bomb's three
   attacks (179, 180 and 235), the Bite Bug's (234), the Caterchipillar's 154, the Geezard's (113), the Red Bat's (152), the Grat's
   Sleeping Gas (168), Protect (32), Reflect (106), Aura (111), Fira (142), Firaga (143), Regen (147), Meltdown (148) and the Gatling
   Gun (150). Battle 40 with `--every 4` shows an effect on one of the party in full view, and is the best place to compare
   one. The effect replaces a monster's own attack there. Sleep (145), the Caterchipillar's 153 and the Grat's Gastric Juice (169)
   have all their C since (#562, #551 and #571).
   Since 28 December 2026 these play to their end too, and look like the PS1's: Scan (40), Shell (33), Haste (125), Slow (123),
   Defend (183), Mad Rush (273), Phoenix Down (5), the healing items (7, 53, 58 and 59), Zell's Burning Rave (212), Quistis's Laser
   Eye (71) and Ultra Waves (184), the Granaldo's Raldo Ball (19), the Anacondaur's Dark Mist (13) and Breath (129). The last two effects of
   the January demo followed on 29 December: Seifer's No Mercy (200, #598) and Zell's Duel (274, #601). So did the attacks of the missile
   base's tank (241 to 249) on 30 December. The other effects of that family, most of the summons
   among them, have their C since the same day too (R40).
   Griever's death (79), Angel Wing (84), The End (85), Wishstar (88) and the Tonberry's Chef's Knife (90) play to their end since 31
   December 2026. Two faint
   differences are open, and a real PS1 or a second emulator would settle them. In 84 the sky has dark bands in PCSX-Redux that the host's
   software renderer lacks (some 29 to 38 frames after the effect starts), and in 90 the rim of the black pool is reddish there and greenish
   on the host (from 36 frames after it starts). Both draw a faint colour with subtraction. It isn't the game's C: `--replay` of the PS1's own
   drawing commands shows them too. `gpu_capture.py --frame 595` with the fixture that `effect_compare.py` writes for 84 (the effect starts in
   frame 561 there), and `--frame 480` with the one for `--summon 90` (it starts in 440), capture such a frame.
   Quezacotl, Shiva and Ifrit play to their end since 26 December 2026. In Azahar the battle keeps its 15
   pictures a second through all three. Its busiest pictures there take 45 ms of the 67 there are, which says nothing about the
   console's GPU or caches.

   **Before each console kit, run all 343 effects once.** An effect that gains C gets further before it stops, and
   can then crash or leave something behind that it didn't before:
   `python3 port/tools/soak.py --disc DISC.cue --kind effect --fight 60 --seed 2 --frames 20000 1-343` plays a battle
   for each, with the effect in place of every action's (`effect=` in a fixture). The effects of Guardian Forces that
   load at `0x80190000`, such as Ifrit (201), take the place of a summon's only. "Ran 0 times" means that nothing in
   that battle could show it: try another `--seed`. Look for crashes, and for a battle whose last effect loads long
   before its end. No fault are 76, which needs its own stage, 20, which moves a monster that only battle 63 has, and an
   effect that was played to its end in place of a limit break's (commands 11, 14 and 15 in the log), since the battle
   waits there for what only a limit break's effect does. For an effect that has just gained C, also compare the
   battle's memory before it and after it stops: the fighters, the scratchpad's pointer `D_800EEED8`, tints and flags.
   It takes one to two hours.
   In a limit break it also ends the character's pose, which goes round until the effect takes over: the next
   action waited for it for good. Every kind of limit break now goes on, but for the pictures of its effect.
   Zell's Duel and Irvine's Shot call the first function of their effect again for each move or shot. When the effect was
   stopped before, each of these calls counts as over at once. The battle used to wait for the first of them for good.
   A battle on every stage but one, 162 in all, has been won on the host with random buttons and weakened
   monsters, and goes back to the world map. Losses and escapes work too, tried on a few.
   All 281 different sets of monsters were won that way too, a few only after another start. Battle 510, a later
   part of the last boss's fight, can stop for good when started on its own, and does so on the PS1 too: the
   boss loads a monster into a place that is still taken. Battles started from a field go back to that field.
   The effects were also tried in fights they don't belong to, and none leaves a battle stuck.
   The 3DS program does the same in Azahar: a win with limit breaks back to the world map, a loss back to the
   title, and the Fake President becoming Gerogero.

   Effect 101 leaves the battle standing still in such a run, and that is no fault either. It belongs to one attack only, 290, with
   which monster 109 calls the next monster 110 into battle 431. The effect hides its target, who is the newcomer there, and
   the newcomer's own animation 14 shows it again. In battle 147 the target is Squall, who has nothing that
   does so and stays hidden, and the battle waits for that turn for good. In battle 431 the port and the PS1 had the same fighters
   with the same flags in every frame compared around two such calls, and the battle goes on to its end (27 December 2026).
   In the same run 280 crashed with seed 2 only because it took the place of effect 223, which hits ten times: 280 has
   room for three. 217 and 307 didn't end within 20000 vblanks, but effects were still loading near the end.

   18, 110 and 276 go wrong in swapped battles in the same way, seen in battle 147 at level 20 and 40, and all three play to their
   end in the battles they belong to (28 December 2026):
   - 18, Elvoret's death, leaves the battle standing still with its target, Squall, hidden. So does the PS1: played from the
     same start, it still showed the same standing fighters and frozen bars 4900 frames later.
   - 110 blows two people away and starts with the second of its targets. With one target there is no second, and
     `e110_func_801A18CC` reads through a NULL pointer. The PS1 reads low memory there and the port stops with signal 11.
   - 276 moves joints of the robot by number. Another monster has fewer joints, so `e276_func_801A5420` reads past its
     skeleton: the PS1 reads whatever is there, and the port stops with signal 11.

   The last two come from reading the C and from where the port stopped. They weren't played on the PS1.

   Battle 832 can stop for good on the PS1 too, so it's nothing to fix. It's a copy of battle 104
   whose second form is monster 142, with 10 HP. When its turn comes it uses ability 0x83 (effect 289), and
   after that nobody acts again, in the emulator as in the port. It can only be won before then.
   Battle 981, the last boss's last form on its own, never ends on the PS1 either, and 982 is the same but for
   her place in the list. The finale is battle 511, which goes through all her forms by itself. There she stands
   in slot 5, and her script removes slots 5 and 6 at the end. In 981 she stands in slot 3, so it misses her.

   What battles need from an effect besides its hits, from a search of the 333 effects with split asm for
   what they call and store in the battle's code:

   - **Needed:** the next monster of 20, 303 and 315, which the port brings in itself.
   - **Only seen or heard, so a battle goes on without it:** what a monster says during 66, 76, 110, 218 and 227,
     another stage's model in 69, 76 and 209, Scan's window (40 and 68), and the camera, tints and sounds of
     many. 77, the last boss's death, also stops the fighters' time and takes the menus away. The port wins
     battle 511 without it.
   - **Never the effect's work:** monsters that a script brings in or removes, GFs and items to win, and how the battle
     ends.

   Effects 157, 158, 182, 305, 321 and 344 aren't split yet. Run the same search on them when
   they are: calls of `func_800AB11C`, of `func_8009ACEC` and of anything else that changes `D_800ED148`. 142, 143, 147 and 150
   have none of these.
2. **Speed on the 3DS.** Keep the world map, busy fields and battles well inside their frame time
   in Azahar, with the pictures unchanged. The emulator's times are only a guide until item 4.

   So far: in Azahar everything measured keeps its frame time. The game's core is busy 14 to 19 of the world
   map's 33 ms, 2 to 20 of a field's 33 (17 fields, the cafeteria and a room with 2800 polygons among them)
   and 14 to 27 of a battle's 67 (six encounters, four fights among them, with magic and summons called). In
   25 of these scenes, two frames each, at most 0.6% of the pixels are more than one colour step from the
   software renderer's. A readback, which stops the CPU and the GPU for each other on a console and costs
   next to nothing in Azahar, happened in none of them but the battles' openings, where nobody had looked: each picture
   there blends with the last in ten strips, and each strip was read back, some 160 in one opening. The renderer copies
   the picture on the GPU now. When reading Azahar's times, know that a call that
   flushes the CPU's cache costs 35 µs there whatever its size (measured with 1 KB to 128 KB), which makes
   loading and fades look slower than they need be.
   The console's own numbers are in item 4: it keeps the full rate in everything tried. What is left from them:
   the single long pictures at loads (up to 347 ms when the world map loads, 60 to 80 ms between rooms). The
   logos and the staff credits (`intro.ovl`) are fast enough: 8 to 11 ms of the 17 each vblank has, at 59 a second in
   Azahar. The console's 73 to 99 ms were a quarter of a second's work added up, some 5 to 7 ms a vblank: the
   intro never changes its display buffer, and the log took all of that for one picture. It now counts from VSync
   to VSync there.
   All 296 rooms of disc 1 that start were timed in Azahar on 24 December, from a new game with nobody walking. They keep
   30 pictures a second (15 where a movie or a battle starts), and take 2 to 27 ms of 33 with a middle of 10. Only 77, a
   test room, reads back: it uses the picture itself as a texture, as on the PS1. The junction menu read back every other
   picture, since a portrait's palette lies right below the menu's 216 lines. jamescoward/psyz#49 ended
   that. PSY-Z's line in the log every ten seconds counts readbacks.
   Seventeen rooms of the other discs were timed too, those with the most models and the largest backgrounds
   among them. They take 4 to 18 ms, with one exception: room 976 on disc 4 takes 34 ms, 21 pictures a second. Its models draw each
   face twice, opaque and then as a glow on top, which makes some 530 draw calls. The renderer now keeps a batch open for
   each of the two kinds and puts faces together that share no pixel. The monsters that appear when a battle starts are
   drawn the same way: 270 draw calls where there were 2100, and 32 ms a picture where it was 59. Room 976 takes 7 to
   12 ms now.
   All 567 rooms of discs 2, 3 and 4 that disc 1 doesn't have and that start were timed in Azahar on 27 December, from a fixture with three in the
   party and nobody walking, and compared with the software renderer in two pictures each. All keep their 30 pictures a second (15 where a
   film plays or a battle starts). The middle is 10 ms, and the slowest, 838, takes 25.5 of its 33. At most 0.7% of the pixels are more than one
   step away, but for seven rooms. Five of those are the swirl before a battle, which blends each picture with the last. In 578 and 636, beams of
   light lie over each other, and each layer can come out a step too bright while their colour is just under 128, for some pictures.
   Two other ways to round, tried in a simulation, were no better overall. Only the film in rooms 359 and 487 on disc 3 reads
   back again and again, in every other picture, and has 44 of its 67 ms left.
   They ran once more with all the extras on, for the room's map on the lower screen. It takes 2 ms a picture at most. The maps were looked
   at, one picture each, and none is broken. A fixture's party has the wrong highest HP there, since nothing works it out again after the
   fixture has changed the party. The game does that itself.
   The battle model above the status menu takes about 4 ms a picture of 17.
   The world map in the mobile Garden, on a chocobo and in the Ragnarok (`vehicle=` 48, 49 and 50) was timed for the first time, with disc 3 and
   from 19 entrances each. The first two keep 30 pictures a second, with at most 21.5 ms over five seconds. In the Ragnarok the game asks for 20
   itself, and takes at most 27 of the 50 ms it then has. What differs from the software renderer is what turns by itself, such as the Garden's
   ring, which is at another angle. A car and the train (32 and 16), from 8 entrances each, keep 30 with at most 18.9 ms. Started like this both
   drive by themselves and end in room 159, which disc 3 doesn't have, so use disc 1 for them. The train crashes the port at once from
   entrances 13 and 69. No track is there, and the world map then looks up a model outside its table. The game only starts one at a
   station, so nothing was changed. It wasn't tried on the PS1.
   Battle effects: the 189 that had C on 24 December, whole or in part, were timed in Azahar in one battle, each until its
   end or its first function with no C. No picture takes more than 63 ms of its 67, and all but eleven effects stay under
   50. Only 146 reads back, seven times in one picture. Not timed: 76, which needs its own stage, 101, 301, and those that
   load at `0x80190000` (6, 116, 140, 201 to 206, 291 and 325, Guardian Forces among them). To do it again, make
   `port_effect_load`'s place in the battle load the effect you want in a scratch build, and time each picture until the
   next effect loads.
   From NEW GAME to the end of the Dollet mission, played from the routes in Azahar on 24 December: every room, battle and
   movie keeps its rate, and nothing reads back. One scene didn't: the landing craft's ride back over the sea, on the world
   map, showed 21 pictures a second, with up to 180 draw calls each. The world map keeps many small textures in a page,
   each with a palette of its own, and the renderer kept a whole page's room for each palette, spread over four textures.
   They share their room now (jamescoward/psyz#51), and the ride takes 18 ms a picture, with some 20 draw calls. Over the
   whole mission a picture takes 15 draw calls where it took 40, and the battles are up to 7 ms shorter. To see the ride
   again, start the world map with `entrance=12`, `vehicle=66` and `facing=60`; 11, 66 and 61 is the ride there.

   | | Busy, on average | Of |
   |---|---|---|
   | The rooms | 3 to 22 ms | 33 ms |
   | The world map | 15 ms, and 18 on the ride | 33 ms |
   | The battles | 20 ms, and 34 in the slowest five seconds, against Elvoret | 67 ms |
   | The movies | 21 ms | 67 ms |
   | Triple Triad | 5 ms | 17 ms |

   Pictures that take longer (the log's `long picture` lines) come only while something loads, behind a fade or a battle's
   transition, or are a room's first one, at 34 to 60 ms: it decodes the room's textures as the fade begins. A door takes
   2.2 seconds. The files are there after 0.3, and the rest is the game's own fade of 128 vblanks, as on the PS1.
   Free memory stays the same from the second minute on.
   Of the 72 places where the world map can be entered, on foot, timed in Azahar on 25 December, two were too slow: entrances
   13 and 21, with 34 and 36 ms a picture. Finding the ground under a point tries every polygon of a block of the map, and there it
   has very many. The port leaves the ones beside the point without the GTE now (`port/include/port_world.h`), and they take 20
   and 16 ms. All 72 look as they do in the software renderer.
   The pictures of 295 of disc 1's 296 rooms that start, two frames each, have at most 0.9% of their pixels more than one
   colour step from the software renderer's, and most under 0.1%. The one left, 324, goes to Game Over when started alone,
   on the PS1 too, as the clock of the escape is at zero, and its fade through copies of the picture gathers rounding.
   The menus on the lower screen, played with the five touch routes in Azahar on 25 December, take 2 to 5 ms of their 17, and 28
   of the routes' 30 pictures are the software renderer's exactly. A magazine's pages were the one exception, at 40 pictures a second:
   their paper is drawn through a texture window, and its palette lies right below the picture, so the renderer looked at the
   whole page again every other time. They run at 60 now, in 5 ms (jamescoward/psyz#53).
   The pictures of battle effects were compared with the software renderer for the first time on 25 December: 85 effects, up to eight
   pictures each, those of the demo's stretch that have C and those that gained it since the 24th among them. They showed one fault.
   The PS1 skips a triangle that is more than 1023 pixels across or 511 down, and looks at each half of a quad on its own. The 3DS
   lost both halves then, and the software renderer drew both (jamescoward/psyz#54). What else differs is a see-through layer's
   rounding, or the fight itself, which drifts apart by a frame after some 2000 vblanks. None of them takes more than 47 ms of its 67
   over five seconds, and none reads back.
   The opening of a battle on each stage, 162 of the 163 as no battle uses 38, matches the software renderer's too, in eight pictures
   each. At most 1% of the pixels are more than one step away on 158 of them, and the rest is a fighter a frame apart or rounding.
   Only stage 45 read back, once for each picture: it tints a palette with the mask bit forced. The CPU does
   that now (jamescoward/psyz#55).
   Of the 61 effects whose code changed after that, 56 were compared on 26 December. The summons that play to their end, Quezacotl,
   Shiva and Ifrit, look right in 16 pictures each, and the others in eight, from where they load on. What differs is edges, rounding and
   how far the fight has got. Effects 6 and 202 to 206 stop before they draw anything of their own. In 75, 233, 249 and 264 nothing in the
   battle could show the effect, and 211 was left out, as its battle can stop for good. `render_compare.py` now has a battle's windows
   where the host has them, and `--late` for two fights that have drifted apart.
   The demo's stretch was played again in Azahar on 26 December with all the extras on and its battles by touch, from NEW GAME to the
   robot's chase after Elvoret. The last part of `tower.route` was played on
   28 December, from the save before the comm tower to the Garden. No five seconds took more than 24 ms a picture of 33 in a
   room, 22 of 33 on the world map or 44 of 67 in a battle. The longest stalls without the disc were the saves, at 260 to 320 ms. PSY-Z
   looked files up on the SD card far too often, and a save takes at most 122 now. The list of saves opens in 69 ms with 15 on the
   card, where it took 430 (R37 in `docs/port-requests.md`). On a console, look at the `long wait` lines around a save.
3. **The last battle stages** that aren't split yet: 37, 92, 137 and 147.

   So far: done. All 163 stages are split and have C.
4. **A test on a New 3DS** (Ask). Only the owner can do this. Until then, keep
   `port/tools/hwrun.py` and its instructions in `port/README.md` ready, so that it takes a few
   minutes.

   So far: the first test, on 23 December 2026, on a New 2DS XL with Luma3DS and kit 4 (17fd9a2f with #390). It ran
   NEW GAME through the opening movie to the first dialogue, a field with its doors, the cafeteria, and the world map
   with a battle and back. The core's work per picture:

   | Scene | Pictures a second | Busy | Of |
   |---|---|---|---|
   | Fields | 30 | 4 to 9 ms | 33 ms |
   | World map | 30 | 13 to 14 ms | 33 ms |
   | A battle | 15 | 12 to 14 ms | 67 ms |
   | The opening movie | 15 | 12.5 ms | 67 ms |

   The GPU takes 1 to 4 ms of each. The sound dropped nothing, and the disc image reads at about 5.5 MB a second. One
   of the four runs crashed when HOME was pressed: PSY-Z's interrupt thread woke up after libctru had given the heap
   back, with its stack in it. The thread is stopped first now, and the log says when the HOME Menu opens and names
   each step of closing. HOME, resuming and closing from there still need a try on the console, since Azahar has no
   HOME Menu here.

   Reads from the disc don't stop the game any more when a person plays. Whenever the nearest exit changed while the
   player walked, the field read the room behind it ahead, and the port stood still for 45 to 60 ms until it had it.
   The disc's worker reads now while the game goes on, as on the PS1, and a room's first picture takes 25 to 34 ms
   where it took 69 to 89. What still waits is what waits on the PS1, with the screen black.
   The 3DS's buttons are the owner's now (24 December 2026: going back "felt backwards" when they went by position).
   The table is `ctr_set_buttons` in `port/runtime/3ds/ctr.c`, and scripts and routes go round it:

   | 3DS | PS1 | In FF8, with its standard controls |
   |---|---|---|
   | A | Cross | confirm, talk |
   | B | Triangle | go back |
   | X | Circle | open the menu |
   | Y | Square | challenge to cards |

   The game draws the 3DS's buttons since 2 January 2027, when the owner met Zell's Duel in the status menu on their console
   (`port/runtime/signs.c`, and "The pictures of the buttons" in `port/README.md`):

   - All the texts and menus take their symbols from the game's one table of icons (12 in a row from `ICON_BUTTON_L2`), and its
     pictures from one sheet, so ours go over that sheet: magazines, dialogue, the help lines, the settings screen's list, the
     results of a battle, and Duel, which has the same symbols in battle and in the status menu. Triple Triad shows none while it is played. The one exception are the tutorial's
     three pages about the controls, which are finished pictures. They get ours one by one.
   - The texts say "talk to them by pressing (Y)" (rooms 137 and 174), "press (A) to select" (177), "(B) to Read On, (X) to Quit"
     (235), and "(A) to rest, (Y) to change clothes" (245). In 235 B reads on and X quits, which is the odd one.
   - Duel takes the buttons of the pad as they are, whatever the player has set in Config, and shows them so.
   - The locks of the president's train (rooms 896, 902 and 903) show 4 above, 1 on the right, 2 below and 3 on the left, as the symbols lie on the PS1's
     pad. The letters beside the numbers are right (B is 4, X is 1, A is 2, Y is 3), but they don't lie so on a 3DS.
   - Squall's trigger is R1, so R, as before. Boosting a Guardian Force is Square, so Y.

5. **The story, from NEW GAME on.** Play on from where the committed routes of `port/tools/play.py` end,
   through disc 1 in the order of the story, with nothing preset: on the host first, then the same route in
   Azahar. Fix what breaks, compare it with the PS1 game in the emulator, and commit the longer route, so
   that the next session goes on from there.

   So far: `newgame.route` goes from NEW GAME through the first save and the first battle, and
   `firecavern.route` after it through the Fire Cavern: Ifrit is beaten and named, and the route ends with a save
   on the world map outside the cave (player at 29839 29350). `exam.route` goes on through the Garden, with a save in
   the dormitory, to the landing at Dollet, and `dollet.route` through the town and up the hill to the save point on
   the ground floor of the comm tower (field 309). `tower.route` is the rest of the exam: the lift, Biggs, Wedge and
   Elvoret, the 30 minutes back to the beach with the robot behind, and the Garden. `seed.route` has the results and
   the ball, `training.route` the training centre with Granaldo, `timber.route` the train, and `dream.route` Laguna's
   first dream and the way to the Forest Owls' base in Timber, with a save there (field 894). `president.route` has the
   plan and the two train locks, the president, who is Gerogero, and the contract. `broadcast.route` goes through
   Timber to the TV station, hides after the broadcast, and takes the last train to East Academy. `mine.route` is
   Laguna's second dream, in the mine at Centra, `galbadia.route` Galbadia Garden with Irvine, and `deling.route` the
   train to Deling City and General Caraway's guard. `caraway.route` gets the student's number from the
   Tomb of the Unknown King and hears the general's plan. Each ends with a save, the last one in front of his
   mansion (field 726), with Selphie in the party, as Rinoa stays behind.
   `parade.route` is the rest of disc 1: the general's plan, Rinoa at the residence, Quistis's team in the sewers, the Iguions, the
   gate, Seifer and Edea. It ends with the save for disc 2.
   `winhill.route` begins disc 2 with that save and both discs: the change of discs and Laguna's third dream, to the save
   beside his bed (field 648). `prison.route` has the D-District Prison up to the save on its sixth floor (field 795), and
   `escape.route` the way out over the bridge, the desert, where the party splits, and a save beside the army's car on the
   world map, with Selphie, Zell and Irvine. `missile.route` takes them through the missile base, over its last fight and the film of
   the explosion, and ends with Squall's party and a save on the world map outside Balamb Garden (story 490).
   `garden.route` goes through the fight over the headmaster to the flying Garden, and ends with a save in Squall's room.
   `horizon.route` beats Master NORG and reaches Fishermans Horizon, `concert.route` has the concert, `balamb.route` frees Balamb, and
   `trabia.route` visits Trabia Garden and the orphanage in the friends' memories, and ends on the beach south of Trabia. `gardens.route`
   is the battle of the two Gardens with the duel in the air, and the way through Galbadia Garden with two of its card keys, to a
   save in the great hall (field 685). `edea.route` gets the last key, meets Seifer and Edea in the master's room and beats them in the
   hall below. It ends with the save for disc 3 (story 900).

   Disc 3 has nine routes, and ends with the save for disc 4. `orphanage.route` starts in the infirmary (story 900) and goes to
   Edea's house on the cape. `whiteseed.route` steers the Garden through the strait to the White SeeDs' ship, then carries Rinoa
   over the railway to Esthar's edge. `saltlake.route` crosses the lake, has Laguna's dream of Esthar and the hired car, and
   ends at the Lunar Gate. `lunargate.route` sends Squall and Rinoa into space, `contactpoint.route` gets Zell's party aboard the
   Lunatic Pandora, and `lunarbase.route` has the Lunar Base and Rinoa lost in space. There is no place to save between those
   two, so they are played one after the other. `ragnarok.route` clears the ship of its Propagators and brings it home,
   `memorial.route` gets Rinoa out of the Sorceress Memorial, and `pandora.route` boards the Lunatic Pandora with the Ragnarok and
   beats Raijin, Fujin and Seifer. On disc 4, `adel.route` beats Adel and saves in the time compression, and `castle.route` has
   the sorceresses, the way up to Ultimecia's castle, the guardian on the stairs, the clock tower and the first of Ultimecia's fights.

   The story has been played to the last picture of the ending without a crash. For that the party was made strong (`strong`), the
   fights on the way were switched off from Esthar on, and in the last fight the party's HP was filled up from outside. With `strong` alone,
   everything up to Ultimecia's third form plays, and `castle.route` ends there: nobody has won the last fight without help yet.

   A party that came from the new game, with nothing added, has beaten Adel on disc 4, and needs these routes on the way: `train.route`
   after `orphanage.route`, and after `memorial.route`, in this order, `retrain.route`, `curaga.route`, `tornado.route`, `diablos.route` and
   `shell.route`. The first two only fight. The others draw Curaga, Tornado, Shell and Protect, from monsters that the world map's table of
   encounters (`wmset.obj`) says are there, and win Diablos out of the Magical Lamp. Magic did more than levels: Curaga heals 2700 HP a turn,
   Shell halves what Adel does, and Aura, drawn from Seifer, gives Squall a limit break at any time.

   With Enhanced (widescreen, 30 pictures a second in battles, soft sides, the lower screen), the same party went from the new game to the end
   of disc 2 on 31 December 2026, on the host, and through Dollet in Azahar. No fault in the game came up. Pictures of every part were looked at,
   and two faults in widescreen mended: what most summons have past the old edges, and Eden's ghost of the last picture. On disc 3 it
   came as far as the entrance of the Lunatic Pandora, again without a fault in the game. Straight from `memorial.route` it lost every try against
   Raijin and Fujin there, and it lost in the fifth and last round of `retrain.route`. Still to play with Enhanced: the five routes of training
   named above, the rest of `pandora.route`, and disc 4.

   In the castle, where all of this is sealed at first, `castle.route` wins back magic from the guardian on the stairs, and limit breaks from
   Krysta. The chandelier on the way to her holds only while the other party stands on the lever in room 576. That party then gets through
   Ultimecia's first form in about half of its attempts (19 of 34), and had her second down from some 90000 HP to 35678. She grows with the
   party's levels, picks three of the six herself, and the second form can fell all of them with one blow.

   **Next**: more seals, items and revival first. Catoblepas needs the key to the treasure vault, the Red Giant the one to the prison, and
   Tri-Point in the cellar answers every blow with lightning, so somebody has to absorb that. Then levels and magic for Irvine and
   Selphie, who come to the last fight with 700 HP.
   The routes of disc 1 leave out what players take along: Siren (drawn from Elvoret), Carbuncle (from the Iguions), Diablos (the Magical
   Lamp, which `diablos.route` uses on disc 3), the Brothers, and magic to junction. The shop in Balamb's station sells Phoenix Downs, but
   nobody has tried it yet while the soldiers hold the town.

   The train to Timber crashed the port: sounds given by their address were never stopped, so the next room was
   loaded over the train's.

   What the next route needs to know:

   - Walking keeps off the scripts' trigger lines where it can. One of them can lead out of the room, as on the way through
     Balamb Garden in `exam.route`, where it depended on who stood in the way.
   - `equip`, `save`, `back` and `var` do what older routes spell out press by press. After a talk that matters, check with
     `var` that it counted.
   - `travel` finds the way over the world map by itself, on foot, by car or in the Garden.
   - `ask ROW` answers a question, and `through N` goes on through a scene but does nothing when the player is free. `hear` takes a
     few steps to see whether they can, and can walk back out of the door.
   - `boss` fights with a plan (`play_fight.py`): Guardian Forces, Phoenix Downs, limit breaks, Hi-Potions. `boss 12` draws twelve times
     first. `battles plan` does the same in the fights on the way. It needs potions, so `sell` what the party can do without, and `buy`
     some where there is a shop. At the prison's bridge and in the missile base's last fight the party still loses now and then, and goes on
     from the save, or with `--autosave` from the last room. After "saved", the tool allows five more tries at each fight that is
     further on than the last lost one.
   - Everything in the missile base has to be over in the time that Selphie sets. With 30 or 40 minutes the way out opens
     only when 20 are left, so the route takes 20. Nobody can save while the clock runs.
   - The party is weak on disc 2: level 12, three Guardian Forces, and little magic. The game takes the Guardian Forces from everyone but
     Squall at the start of the disc, and who has none can only attack. So each member in the party should have one. Zell and Selphie take
     two along to the missile base, but Junction Exchange, under Switch, works with members who are away, and `garden.route` gets them back that
     way. Before that the party lost to the Oilboyles two times in three and always to Master NORG. Now it beat both on the first try.
   - The battles' clock runs while the tool goes through the windows, so `garden.route` sets the battle speed to slow in Config.
   - A retry goes on from the last room's save, with the HP of that moment. So put `heal` right before a hard fight, in the same room.
   - Some rooms don't open the menu, like the hotel in Balamb (field 109) between its two fights, and `heal` fails there.
   - A hidden save point (Move-Find) doesn't let the party save. In Galbadia Garden there is one in field 692. Those in 685 and 714 can be seen.
   - To go on without playing the start again, give the save of an earlier run (`--card`, a folder with only that
     file from its `bu00`) and `load.route` before your own.
   - A `-` as the last route reads lines by hand, and `where` and `frame` say where the game is. That is the
     quickest way to find the next steps.
   - Fights go differently in each run. With attacks alone the party lost to Ifrit once in three tries. With
     a GF and the GF command for each of them (`fight 900 down`) it won each time so far. Elvoret and the robot can
     still win. Put `saved` after a save, and the tool loads it after a lost battle and tries again.
   - The robot can't be beaten. It breaks down for a while, and only then can the party escape: `flee`, or
     `battles down flee` for the fights on the way. It catches a party that stands still.
   - `scene N` presses Cross until the player can move again. Use it rather than guess how long a scene is.
   - `walk`, `exit` and `cross` go round people where the floor's triangles let them. Someone in a narrow place can
     still stop them, and `to ACTOR` too: walk to a place beside them first.
   - `where` also prints the scripts' variable 256, which most rooms look at to see how far the story is. A
     fixture's `field=` and `var256=` start close to a scene that way, to try it out before the real save gets there.
   - With `--autosave`, `DIR/autosaves` has a save for each room. `--autosave-from` and `load_autosave.route` go on from one, much
     quicker than from the last save point.
   - Heal and save at each save point (a Tent, in the menu there). The party of the exam is weak: in one try it
     died on the hill without that.
   - A GF who is knocked out stays so, and a Tent doesn't wake it. With Shiva at 0 HP the party lost to Elvoret
     five times in a row. `heal` uses a G-Returner for that.
   - On the world map, `go` walks straight on and round what is in the way only a little. Where cliffs or a river
     are between, give it places on the way. The triangles of `wmx.obj` with the on-foot flag (0x80, `WorldBlockPolygon`
     in `include/world.h`) show where one can walk.
   - A dream takes the GFs and commands from whoever leaves the party for it. Junction them again afterwards.
   - Don't look for battles on the beach. The fish there hide in the sand, and those fights cost much HP.
   - In a talk with a question, `scene` and `talk` always pick the first answer, and near a person or a draw point
     their last press can start the talk again. `hear N` stops in time, and `choose` picks another answer.
   - When Azahar and the host differ, suspect the port: the exits that threw the player back (#390) showed in
     Azahar only.

   The systems around the story work on the host too. Triple Triad goes from a challenge in Balamb to the end,
   with each rule and trade rule, won, lost and drawn. So do shops (buying and selling), the junk shop, the SeeD
   test, draw points, items and magic from the menu, junctioning Guardian Forces and magic, refining, the junction
   party for Laguna's dream, the tutorial and Information pages, and saving over an old save and loading it. Most
   were started directly from a field, with a party and items set for the test, and none was compared with the PS1.
   Since 25 December Triple Triad is: a game with buttons at random, from the challenge to the end and back in the field, and
   the first 2600 frames of another, are the same on both, down to the random numbers (`port/scenarios/cards.txt`).

After that: what is left of the other three discs (below), then what the end of Phase D leaves for later.

**The fields that aren't on disc 1.** Of the field numbers 72 to 981, disc 1 has 306 rooms and disc
2 has 480. The field overlay has a table of each disc's rooms (at `0x800C2568` on disc 1). It gives
every other number its entry 0, a placeholder called `testno` whose model table the loader can't
read, so starting there crashes while loading: on the host, the 3DS and the PS1 (tried in the
emulator with 433, 550 and 706). It isn't a fault to look for. Disc 1 has:

73-75, 77-80, 82-83, 85-97, 99-102, 104, 106, 108, 110, 112, 114, 116, 118, 120-121, 123, 125, 127,
129-137, 139, 141, 145, 148, 150, 154, 156, 158-163, 165, 168, 170, 172, 174-175, 177-182, 185,
214-215, 217-232, 234-249, 251, 260-275, 307-345, 354-358, 381, 384, 387, 390, 393, 676-677,
679-682, 684-687, 690-692, 697, 700, 702-704, 708, 712-713, 716-768, 774, 783-792, 817-822, 892-932.

From a new game, 296 of the 306 run for 200 vblanks on the host. The other ten don't, and don't
reach frame 60 on the PS1 either. Eight are test rooms by their file names: 83 (`test6`), 89, 93,
94, 96, 97, 99 and 100 (`testbl0` to `testbl14`). The others are 329 (`domt6_1`) and 718
(`glclub3`), whose model tables have the placeholder's old form on both discs.

No real game comes to room 83, which stops the port because its people have no animations. Only the test rooms 73 and 78 to 80 lead there on
discs 1 to 3, and on disc 4 also 978, which only 979 leads to: that is the ending, where the player can't walk and the exits are off. The world map's
table of entrances has 83 too, but none of the map's scripts uses that entry.

Disc 2 has 203 of disc 1's rooms, byte for byte the same, and 277 that disc 1 doesn't have:

103, 105, 107, 109, 113, 115, 117, 119, 122, 124, 126, 128, 138, 140, 142-144, 146-147, 149,
151-153, 155, 157, 164, 166-167, 169, 171, 173, 176, 183-184, 186-213, 233, 250, 252-259, 276-293,
498-510, 600-622, 625-637, 640-675, 678, 683, 688-689, 693-696, 698-699, 701, 705-707, 709-711,
714-715, 769-773, 775-782, 793-816, 827, 831, 834, 849-858, 879-891, 933-950, 965-966.

Of those, 147, 186 and 200 load from disc 2 on the PS1 emulator, from a new game and past its
request for disc 1.

Disc 3 has 593 rooms, and these 257 are on neither disc 1 nor disc 2:

98, 294-306, 346-353, 359-376, 378-380, 382-383, 385-386, 388-389, 391-392, 394-497, 511-555,
596-599, 623-624, 638-639, 823-826, 828-830, 832-833, 835-848, 859-878, 967-968, 970-973.

Disc 4 has 202 rooms. These 67 are on no other disc:

76, 111, 216, 377, 556-595, 951-964, 969, 974-981.

Only 72, 81 and 84 are on no disc at all. A room that is on several discs is byte for byte the same on
each of them. Some of the rooms can't be started, because their model tables have the placeholder's old form:

- on disc 3, 25 that are one sector long: 403, 405, 410, 413, 416, 421, 423, 426, 428, 433, 436, 439, 442,
  445, 448, 451, 454, 457, 460, 463, 466, 490, 493, 496 and 835 (disc 4 has 835 too);
- on disc 4: 216, 959, 960, 962, 977, 980 and 981.

**What the other discs need from the port.** No decompilation of their own: their code is disc 1's. The main
program is the same byte for byte on all four. In disc 2's field overlay, 741 instructions differ, all of them
in an address: its tables of rooms and movies have another size and move the data after them, by 4200 bytes. Discs 3
and 4 do the same with 786 and 681 instructions, and move the data 6896 bytes up and 2688 bytes down.
The other overlays that differ keep their size. Battle and the intro have tables of file
positions on the disc, which change. The world map, cards, the debug menu, seven of the menus, three battle
stages and nine battle effects differ in at most five words each, which look like leftover bytes between
strings and tables.

So far: the port runs disc 2, with the program and the `psxrel.bin` made for disc 1 (`port/README.md`,
"Several discs"). It finds the overlays through the disc's own tables and puts the field overlay's data back
where disc 1 has it. When the game asks for another disc and the player has its image, the port changes it
by itself. So the story goes on from disc 1 to disc 2: disc 1 ends in room 95 with the scripts' variable 256
at 392 (`field=95` and `var256=392` in a fixture), offers to save, and jumps to room 648 on disc 2. Of the
277 rooms that disc 1 doesn't have, 274 ran on the host for 300 or 400 vblanks, from a new game with random
buttons. The other three can't start this way: 628 crashes the PS1 emulator too, 710 has a model table in
the placeholder's old form, and 152 leads to room 818 (see below). Rooms 147, 186 and 200
leave the same memory as on the PS1 at frame 100, but for what differs in a room of disc 1 too. The 3DS
program does the same in Azahar. Two more of disc 2's rooms crashed in runs of
2000 vblanks: 689, where a camera command follows an actor that isn't there, and 701, one run in
seven, where a music track goes back to a loop it never started. Both are fixed.

Discs 3 and 4 run the same way, with nothing added to the port. The story goes on from disc 2 to disc 3
(`disc=2` and `var256=900`, to room 245) and from disc 3 to disc 4 (`disc=3` and `var256=3855`, to room 352), the
second in Azahar too. The first waits in room 95 for its music to fade, on the PS1 as well, so a fixture without
music stops there; it was tried with that wait skipped. Of the rooms new to each disc whose model table can be
read, all 232 of disc 3 and all 60 of disc 4 ran on the host with random buttons, for 400 or 2000 vblanks. They
ran again for 200, with all but 628 and 710 of disc 2's, and every one drew its frames.
Rooms 296 on disc 3 and 565 on disc 4 leave the same memory as on the PS1 at frame 100, but for clocks, particles
that follow a clock, music tracks in other slots and which of the two draw buffers is up.
Only our filming goes wrong, in room 76 on disc 4: on the vblank after its movie ends, `--film` crashes the host program, because PSY-Z's
copy of the picture (`Psyz_VideoAllocCapturedFrame`) gets a width that makes no sense. Without `--film`, or with one that starts later,
the room runs on.
In these runs a story room can leave for room 95, which goes to room 818 while variable 256 is under 216. Only
disc 1 has 818, so on another disc the run ends there. Rooms 146 and 152 on disc 2 and 349 and 350 on disc 3 do
that. Give `soak.py` a `--var256` from that disc's part of the story.
The world map and battle 48 run on both discs too. The first place on the world map, room 159, is only on discs
1 and 2, so walking into it with disc 3 or 4 in the drive ends the run in the same way.

Later, once the game plays through (the owner's idea, 23 December 2026): **one data file made ahead
of time**. A tool on the player's PC would turn their own four discs into a single file for the
console, or an installable app that holds it. It would do away with changing discs, make installing
simpler, store once what several discs repeat, and could hold textures already converted to the
3DS's format and movies in a smaller one. The four discs hold 2466 MB of game data
(`FF8DISC1.IMG` to `FF8DISC4.IMG`), and 1421 MB once every 2048-byte sector is stored only once: disc 1's 548 MB,
then 274, 255 and 344 more for each disc after it. By file, 2047 of
disc 1's 2414 files are on disc 2 unchanged, 271 MB of its 636. The 32 movies are 328 MB of disc 1,
and only one small one is on disc 2 too. Measure what converting textures costs on a console before
choosing. If the console test shows that converting textures while playing is too slow, that part
may come sooner. The file is made from the player's discs, so it is never shared or committed. Until
then the port reads the discs as they are, which leaves fewer places for bugs.

**The junction menu on two screens** (the owner, on 25 December 2026) is the first of the top-screen details in
`docs/touch-ui-research.md`, ahead of shops and the others. In this order:

1. The game's own junction menu on the bottom screen, answering to touch.
2. On the top screen all of the character's stats, before and after the spell being pointed at, with elemental and status
   attack and defence. The game computes this for its own preview (`previewJunctionChange`), so show its numbers and don't
   work them out again.
3. Extras: the spells for the chosen stat sorted by how much each adds; a warning when a spell is already on another stat,
   with what that stat would lose; and the junction slots below, with a preview of a whole set before it is loaded.

Step 2 is meant for the January demo if there is time, before the battle model below. Step 3 can wait.

So far (26 December 2026): steps 1 and 2 are done, and of step 3 the sorted spells, with a switch on the Extras page, and what another
stat would lose, which is red on the top screen ("The junction menu" in `port/README.md`). The junction slots followed on 28 December (below).

**Friendlier menus for touch** are parked (the owner, on 28 December 2026): the menus work with touch as they are, and most people will use the
buttons.

**The battle model on the top screen** (the owner's idea, 25 December 2026, seen in the FF9 port's equipment menu). FF8 has no
equipment menu: a character has one weapon, changed at the junk shop. So show the character's battle model, holding the weapon,
in the status menu, and at the junk shop the new weapon before it is bought. The junction menu can have it beside the
stats, if there is room. To work out:

- The battle's code draws these models, and the menu is opened from a room or the world map, when neither the battle nor its
  models are loaded. The port needs its own way to read a model and its weapon from the disc and draw it outside a battle,
  without disturbing the memory the game uses.
- Start with a model that stands still, then its idle animation, then turning it with the Circle Pad or the stylus.
- Look at how ff9-3ds does it first. It comes after the stats on the top screen.

So far (27 December 2026): the status menu has it, animated ("The battle model" in `port/README.md`). It could be turned too, until the owner
found on the console that the picture shifts with the sword and that turning isn't needed (28 December). Now it stands at one angle, and
a swipe goes to the next character there and in every other menu where L and R do. All
characters, clothes and weapons work. The port reads the files into memory of its own and draws the model itself, so neither the game's
memory nor its video memory is touched. The junk shop has it too, with the weapon that the hand is at. Beside the junction stats there is no room: they
fill the top screen.

**More for the second screen** (the owner's list, 25 December 2026), after the January demo and in this order. Most of it shows what
the game already keeps but hides, so read the game's own values and don't keep a second copy.

1. A battle screen, shown while no command is being given: the party's HP, ATB, status effects and what is wearing off, and
   beside them the enemy's HP, weaknesses, status immunities and spells to draw, with the party's stock of each. Of
   the enemy only what the player has scanned or drawn from already, or Scan would be of no use.
   After that, in this order: the turns to come, worked out from the ATB gauges and speeds (an estimate, since Haste, Slow and
   Stop change it), and a bestiary of scanned enemies with weaknesses and drops, to read from the menu too. Find out
   what the game itself remembers about enemies, and keep the rest outside its save.
2. Triple Triad rules: the region's rules and trade rule, and the ones the player carries, with a warning before a
   game that could spread one. With it a card scanner: beside somebody who plays cards, what kind of cards they use, read from
   the room's script (`CARDGAME`), and whether they hold a rare one, which the save keeps (`cardLocations`). Only a hint at first,
   and the card's name once the player has seen it played. A record of the people played, where they are and how it went
   goes with it. The game keeps only totals, so the port has to store that outside the save.
3. Refining: the items or cards on one screen, and on the other each character's stock of the spell, out of 100.
4. Zell's Duel: the tree of moves that can follow. The moves are still entered on the buttons.
5. SeeD rank, the steps left until the next salary, and a way straight to the SeeD tests.
6. Junction: draw the sorted spell list above as bars.
7. Abilities: say when a Guardian Force has learned one, with a way straight to choosing the next. No progress bars
   while playing, since AP only comes after a battle.
8. World map: vehicles and the draw points already found, on the map that is always on. A mark for where the story goes next
   would need hints written by hand for the whole game, so decide on that separately.
9. The card collection, with how many the player has, and for each card the whole chain: the item it turns into, what that
   refines into, and which weapons need it. Read it from the game's own refine and weapon tables.
10. Magazines and weapon recipes to read at any time, once found.

**No guide needed** (the owner, on 25 December 2026): things nearly every player looks up, shown where they come up in the game. The rule:
remind the player of what they have seen, hint at what they haven't, and never just give the answer. A setting chooses off,
hints or full detail. In this order, after the list above; the notes on how the game works are from memory, so check
each in the code or the scripts first:

1. The SeeD exam: after Dollet, a report in the style of Garden that shows what was marked and why the rank is what it is. It
   falls at the end of the demo's stretch, but the demo doesn't wait for it.
   So far (27 December 2026): built, with a switch on the Extras page. It shows with the game's own result, and later behind Report in the main
   menu. [docs/seed-exam.md](seed-exam.md) has how the exam is marked, from the scripts. What the game never tells: Judgment is
   the time left in the Fire Cavern, where less is better, and showing the gunblade in the Garden before the exam costs a whole rank.
2. Guardian Forces to draw from bosses: "???" and a glow in the Draw list of the battle screen.
3. The point of no return: a warning before places and side quests close for good.
4. Guardian Force compatibility: an arrow up or down when a spell or item changes it.
5. Enemies growing with the party's level: a line in the status menu.
6. Weapon ingredients: once the magazine is found, which of the enemies already met drop them.
7. Hidden draw points: a faint shimmer on the room map when one is near.
8. Magazines and the Queen of Cards: what has been found, and a hint at the rest.

Puzzles stay as they are, such as how to get Doomtrain or Bahamut. At most, the clues already found are kept in one place.

A look for the lower screen like a handheld device of Balamb Garden belongs to the second round of layouts, once
the original menus work with touch and the owner has tried them.

Boosting a Guardian Force and Renzokuken stay on the top screen and the buttons: the player has to watch the prompt, and at the
bottom that would mean missing the action.

**After the demo's features** (the owner, on 27 December 2026) the work goes in this order:

1. The features already queued: the battle model, the report on the SeeD exam and the junction slots. All three are built (28 December 2026).
2. A first test on the console, early, for real frame times and for faults that only show there. Then smoother battles, then widescreen battles.
3. Every battle effect plays. Functions are matched as before, but one that won't match after a proper, short attempt gets C that
   behaves the same, and the run moves on. Runs finish whole effects, those met earliest in the story first.
4. The test player goes through discs 2 to 4, at the same time as step 3.
5. The sweep of the whole game on a console, and mending what it finds.
6. The port is announced to the public, when the list below is done.
7. The NON_MATCHING functions become real matches, in the background, before and after the announcement. It doesn't wait for them.

**Feature freeze** (the owner, on 29 December 2026, and again on the 30th). Before it come the soft coloured sides and widescreen battles, beside the
smoother battles that are there already. The world map in widescreen is a bonus: it comes too if it is quick, and otherwise in the first update.
After that there are no new features until the public release, only effects, faults, speed, polish and the full sweep on a console. Rooms at 60
pictures a second and the smoother world map have moved behind the release. It doesn't wait for widescreen battles either: the owner looks at them
on 3 January 2027 and then says whether they are in it.

The freeze doesn't hold up **the Circle Pad as a real stick**. That isn't a new feature: it brings back how the original moves with a DualShock.

**Fewer exceptions** (the owner, on 28 December 2026), once every effect plays. The exceptions to the matching standard grew quickly in the
week before: from 31 to 145 functions with weak evidence (`config/portability/equiv.txt`), from 36 to 115 lines in `arg_check.txt`, from 24 to
37 lines of inline asm macros, and the C has more `do { } while (0)`. The binaries still match. A session or two then makes the lists shorter:

1. Weak evidence first, since a fault there shows only in the game: better inputs for `equiv.py`, so that more of the code runs, or a real match.
2. False positives in `arg_check.py` that repeat, such as the calls of `func_800C7134`: mend the check, if that hides nothing else.
3. The larger macros, such as those of the Sleep effect, and every `do { } while (0)` that isn't part of an ordinary macro or allowed in `AGENTS.md`.

The digest gives the numbers every Monday.

**Before the port is announced to the public** (the owner, on 27 December 2026: "confident the game is playable with no missing
effects"). Showing the demo in January as work in progress is something else.

1. Every battle effect plays to its end and has been compared with the PS1, not only run without a crash.
2. The test player finishes the story, through all four discs.
3. The sweep of the whole game on a console is clean: every room, battle and menu.
4. The owner has played a good part of it. Tests find what is broken, not what is annoying.
5. A few other people have tried it on their own consoles, with their own discs.
6. Sleep and resume work well (the owner, on 29 December 2026): with the lid and with HOME, everywhere in the game, and a night asleep hardly uses
   the battery.

**A report from the player** (the owner, on 28 December 2026, seen in
[Twilight Princess 3D](https://github.com/EstebanPdN/twilight-princess-3d)) should be in before others try the port. A few buttons held
together write a folder on the SD card: both screens, the log, the last frame times, the build, the room or battle and the story's progress,
and the switches of the Extras page. The lower screen says when it is saved. The program sends nothing by itself.

- The player sends the folder on, with a line on what they were doing. Decide where to before the announcement: pictures and memory of
  the game don't belong in a public issue. So keep a small report without them, and the full one with the game's 2 MB, which lets a
  session start the port in the same place.
- After a crash or a hang the port already saves its log. Offer the same report at the next start.

That project's `docs/PICA200_NOTES.md` and `docs/DIAGNOSTICS.md` are also worth reading before work on the 3DS's speed or on runs with nobody at
the console: hardware facts with sources, some measured on a New 3DS, and guards against a graphics chip that stops. Its own code is CC0; see the
FFX notes for its other parts.

**After the release** (the owner's list, 29 December 2026). Nothing here starts before it. The world map in widescreen comes in the first update if it isn't in
the release. Rooms at 60 pictures a second and the smoother world map, as described under Phase D, were to be in the first update too. On 1 January 2027 the owner moved them
out of it, as they are large jobs. They have no update yet.

1. **Triple speed**, as in the remaster, with a button on the touch screen.
   - Music, speech and movies keep their normal speed.
   - Only some of the steps are drawn.
   - It doesn't run together with smoother battles.
   - Whether battles reach a full 3x has to be measured.
2. **Stereoscopic 3D.** Battles and the world map have real depth, rooms only that of their layers, and menus and movies stay flat.
   - Everything is drawn twice, and the depth has to be kept from the GTE.
   - Azahar shows both eyes. It still needs a tester with a New 3DS, since the owner's 2DS has no 3D screen.
3. **No random encounters.** It is off by default, in Extras and not in *Enhanced*, and bosses
   and fixed fights stay.
4. **A folder for mods** on the SD card, `3ds/ff8/mods/<name>/`: whole files, by their name on the disc, that are read in place of the original's.
   It is for balance mods, and later for replacement textures (at the end of this plan).
   - Each mod has its own saves.
   - A bad or oversized file must not crash the console.
   - FFVIII Crystal is made for the PC and Remaster versions and may change the program too. Compare the formats before promising anything.
   - Nobody's mod is shipped or converted without their yes.
5. **Volume sliders** for music, sound effects and movies, on the Extras page or a page of their own (the owner, on 30 December 2026). Small.
   ff9-3ds has them, and the log below, in its `port/`: GPL, so only into `port/`, outside `port/psyz`.
6. **A log of past dialogue** on the lower screen that can be scrolled back (the owner, on 30 December 2026). Small. It is cleared at the title, shows a
   line as its window showed it, and leaves choices out.
7. **One remembered setup for each character** in place of the eight numbered junction sets (at the end of this plan). The owner likes the idea and
   wants to play more first. It is updated on leaving the junction menu, but not when the character has no Guardian Forces then or the
   story takes them away.
8. **Rooms in widescreen**, where the picture is wide enough ("Rooms in widescreen", under Phase D).
9. **Support for the old 3DS** (the owner, on 30 December 2026). It begins with a day of measuring, before anything is promised.
   - Memory first: an old model gives a program about half as much. Then rooms, the world map, battles and movies.
   - An estimate, not a measurement: our times on the New 2DS XL (rooms 3 to 22 ms of 33, the world map 15 of 33, battles 20 of 67, movies 21
     of 67), times an assumed 3 to 5. By that, busy rooms, the world map, movies and battles need work.
   - It does without smoother battles, rooms at 60 and triple speed, and probably without widescreen battles.
   - ff9-3ds runs on it, and its `docs/widescreen.md` tells of an Azahar slowed down to match a real one. So most of the work needs no
     console, but a volunteer has to confirm it. That may be somebody with an original 3DS, who can test stereoscopic 3D too.
   - What makes the port faster there saves battery on the new models too.
10. **Chocobo World** in a corner of the lower screen (the owner's idea, on 31 December 2026), last. It is shown at twice the PocketStation's size, 64 by 64
   pixels, and a tap makes it large enough to play.
   - Decided by the owner: a small ARM7 core runs the PocketStation program from the player's own disc, and the game's World and Home menus are connected to a
     virtual save block. The few BIOS calls are written by ourselves, since Sony's BIOS can be neither shipped nor asked for.
   - Set aside: the same program translated to C, perhaps later.
   - Set aside: no mini-game, and its items by another way, as the remaster does.
   - Open: the last three digits of the PocketStation's serial number decide which items come. It can be a fixed good number (211), a random table for each
     item as on the PC, or a number made from the console that meeting other players changes. The item ranks aren't verified.
   - To check first: that the program is whole on the USA disc, and which BIOS calls it makes.
11. **One tidy file** with the discs inside, as a second choice of the install page. ff9-3ds does it, with 1.7 GB. For now the discs stay separate.
   - **The whole game as one `.cia`** (the owner's idea, on 2 January 2027) is a form of it: the install page makes a title with the discs inside, and nothing else has to be on the card. It may come some day.
   - Only the player's own browser can make it, from their discs. It is never offered for download, since it holds the game.
   - To find out first: whether a browser can pack a title of that size, how long that takes, and how much room the card needs while FBI installs it, as the file and the title are both there then.
     Each update would also mean to make and install the whole file again, unless the program can be renewed by itself. Saves have to stay outside the title.
12. **Headers of our own in place of `psyz/include`**, in an early update and piece by piece (the owner, on 1 January 2027), because PSY-Z states no licence for
   that folder. Counted at psyz `1ff88af`, without comments and blank lines. The efforts are guesses.
   - The game's own C uses `include/psxsdk` already. `psyz/include` is for `port/runtime/`, `port/sdk/` and PSY-Z's own code, so the new headers go into our fork of it.
     They can start from `include/psxsdk`, which is CC0. Code of ff9-3ds is GPL and can't go into `port/psyz`.
   - Each header is a step of its own. The layout check (`port/sdk/layout.h`), the host and the 3DS build, PSY-Z's tests and the comparisons of pictures and sound say whether
     it is right.

   | Headers | Lines | What is used of them | What can stand there | Effort |
   |---|---|---|---|---|
   | `libetc`, `libapi`, `kernel`, `libpress`, `romio` and the small ones of the C library | 520 | the pads' buttons, events, files, the MDEC's calls | `include/psxsdk`, with the missing prototypes | small |
   | `libcd`, `libspu` | 490 | about 100 of 380 names, most of them by PSY-Z itself | `include/psxsdk`, and constants written from public hardware documents | small to middling |
   | `libgpu` | 600 | the primitives, the environments and their macros | `include/psxsdk/libgpu.h` has most. The 24-bit tag relative to `psx_ram` is the port's own | middling |
   | `libgte` | 1460 | about 90 of 300 names by the port: the types and the `gte_` macros, which are calls here | the types of `include/psxsdk/libgte.h`, and calls into `port/sdk/gte.c` | middling |
   | `psyz.h`, `psyz/*.h` | 750 | PSY-Z's own interface: video, sound, input, arena | new headers for the same functions, last of all | middling |
   | `libgs`, `libsnd`, `libhmd`, `libds`, `libmcrd`, `libmcx` | 990 | libmcx by `port/sdk/psyq.c`, the others only by PSY-Z's `libgs.c` and `libsnd.c` | `include/psxsdk/libmcx.h`, and the others left out of our build with those two files | small |

   **The decompiled library parts** (`decomp/`, MIT) come after that, and only as far as it is worth it: 35 files with 3150 lines, some 42 KB of the program.

   | Library | Files, lines | What can stand there | Effort |
   |---|---|---|---|
   | libspu | 24, 1050 | the port's own SPU has the registers (`port/spu/`), so each call is a few writes to them | small to middling |
   | libgpu | 4, 1300 | of our own: the drawing and display environments, the ordering table and the queue, over PSY-Z's renderer; ff9-3ds's `port/psx/gpu.c` as an example, or used outside `port/psyz` | large, and every picture depends on it |
   | libcd | 3, 530 | `port/runtime/disc.c` reads the discs already. ff9-3ds's `port/psx/cd.c` has the commands and their timing | middling |
   | libgte | 2, 260 | `ratan2` and `MatrixNormal`, which must give the PS1's values to the last bit | small |
   | libcard, libc2 | 2, 20 | a few lines of our own | small |

13. **Updating from inside the game** (the owner, on 1 January 2027), in this order. The first two belong to the first update, the third to the second.
   1. **The console makes `psxrel.bin` itself**, from the recipe in the program and disc 1 on the card. Today the install page does it (`port/install/psxrel.js`).
      - It does so at the first start and whenever the link id differs, with a progress line. It writes a new file and renames it once that is whole.
      - An update is then one file, the `.cia` or the `.3dsx`. There are no tables to copy, so none can be cut short or belong to another version.
      - The recipe has nothing from the disc in it: 0.5 MB, 79 KB compressed. The work is to read and unpack 531 overlays (67 MB on the disc, 119 MB unpacked), one at a time. The page takes 2 to 5 seconds on a
        computer. The console may need a minute or more, which is a guess: time and memory have to be measured.
      - It needs disc 1, whichever disc the player is on. The `.cia` and the `.3dsx` share the folder, so two versions side by side would make the file again at each change, or
        each keeps its own, named after its link id.
   2. **"Update from a phone" for everyone**, in the style of the game's own menu and reachable from the ordinary game, for the installed title as well as the `.3dsx`. Today it is in the
      test menu, and takes only test kits for the `.3dsx`.
      - It takes a release file, and checks that it is whole before anything is replaced.
      - On leaving it the network is off and the console can sleep again, as now.
      - The title needs the system's right to install titles (`am:net` in `port/title/title.rsf`), which it doesn't have yet.
   3. **"Check for updates"** in the same menu. It looks at the project's releases on GitHub only when the player asks, shows the version and what is new, and offers Install or Not now.
      - It sends nothing about the player, and nothing runs in the background. GitHub sees the console's internet address, as with any download, and the page that explains it has to say so.
      - It needs HTTPS that GitHub accepts. Rather than the system's own, which is old: curl (8.4.0) and mbedTLS (2.28.8), which devkitPro has for the 3DS, with certificates of our own choice. Those
        run out, and then the phone is the way.
      - Before anything is installed, a signature is checked against a public key in the program. The private key is the owner's, and is never in the repository, nor in CI unless they
        decide so. Without it there are no updates this way, so it needs a safe copy.
      - It downloads to a new file, and nothing is replaced until that is whole and its signature is right. When an installation breaks off, the title may be gone from the HOME Menu. The
        downloaded file stays on the card, so that FBI can install it.
      - The releases hold nothing from the discs.

   Open: whether the title can replace itself while it runs, as FBI is said to do. That has to be tried on a console, also with the power going off in the middle. Saves aren't touched, since they are in
   `3ds/ff8` and not in the title. Versions from before this know nothing of it, and are updated by hand once more (`port/install/GUIDE.md`).
14. **The model above the status menu at 30 pictures a second** (the owner, on 2 January 2027), in the first update. Its animation goes 15 steps a second (`port/runtime/model.c`),
    which shows now that battles draw 30. One more picture goes between two steps, with the bones half-way. The junk shop's model is the same one. Look at all eleven
    characters with each weapon: the fault shows on Zell, who moves a lot, and hardly on Squall, who stands almost still.
15. **The victory poses go on behind the results** (the owner's idea, on 2 January 2027), some time later: the party keeps moving on the upper screen while the screens with what
    a battle has brought are on the lower one. First find out what the original still has in memory then, and what it still draws.
16. **The lower screen in a scene** (the owner, on 2 January 2027), in the first update. In a room that begins with a scene, such as the one in front of Dollet's comm tower,
    the lower screen is black until the player can walk, which looks like a fault. The place's name, the party with their HP, the time and the gil are to show there from the start, and the map once the player can walk.
17. **Driving with the C-stick** (the owner, on 2 January 2027), in the first update. The game's page "How to drive" says that the right stick goes forward and back, for a car, the Garden and
    the Ragnarok. The port does nothing with the C-stick yet. On a console without one the line on that page has to go.
18. **The upper screen in the GF menu** (the owner's idea, on 2 January 2027), in the first update. Before a GF is chosen, it shows all of them at a glance, with the junction abilities each has
    and the ability it is learning. Once one is chosen, it shows that GF in detail, with everything it has learned and a picture of it. It looks like the game's own menus, and
    shows nothing that the player hasn't found yet.

The order (the owner, on 31 December 2026 and 1 January 2027; it can still change until work on an update starts): the first update brings the switch for no random encounters, triple speed and rooms in widescreen. The
second is stereoscopic 3D, and the third the old 3DS. Then comes the folder for mods, with research first: what exists, which is mostly for the PC, and what could be
converted. Battle assist and other changes to the game itself are for some day. Unattended runs on the console are shelved for FF8.

**Easy to install** (the owner, on 27 and 30 December 2026) belongs to this too, once the game plays through: people make the game from their own
discs without a terminal. This is packaging, so the feature freeze doesn't stop it.

- A title for the HOME Menu, a `.cia` with an icon and a banner of our own, beside the `.3dsx`.
- A builder that makes the player's own copy from their discs: the one data file described above, or an installable app that holds it. ff9-3ds has
  one (`builder/`, and `tools/make_banner.py` for the banner).
- Ideally the builder is also a website, as below.
- The releases hold no game data, and a check proves it.

The website:

- A static page, for example on GitHub Pages, with no server behind it. The discs are read in the browser on the player's own
  computer and never uploaded, and the page holds nothing from the discs.
- The steps: drop in the four discs, choose the app or the file for the Homebrew Launcher, build, copy one file to the SD card.
- It goes online with the first release (the owner, on 2 January 2027), as the GitHub Pages of `ff8-3ds`, the repository for players: the release's `install.html`, unchanged. Each release renews it, and has the same
  file to download for those who want it offline. Pages needs that repository to be public. Before the release is announced, install once from the page at its real address.
- It checks each disc at once and says in plain words what is wrong and what to do: another region's version, a damaged copy, the
  same disc twice, a card that is too small. Try it on somebody who has never used a terminal.
- ff9-3ds has one that runs its Python builder in the browser (`builder/web/`), and an app that does the same. It is GPL, like `port/`, so
  it can be built on, with credit. Find out which browsers can write a file of over 1 GB, and say so on the page.

That is also a good moment to give the port a repository of its own, with the decompilation as a submodule, as ff9-3ds has it. Until the
effects are done, too many changes touch both sides. So keep `port/` apart as it is now.

**A trial of naming by agents** (the owner, on 27 December 2026), once the effects are well under way, in January. Until the
owner has decided on its result, the naming rules in `AGENTS.md` stay as they are, and nothing gets a name from it.

1. Take some 30 functions that people have named, and hide the names from the agent: in the code, the symbols, the
   notes, the documents and the history.
2. The agent reads the code, then shows what the function does in the running game, for example by changing a value and
   looking at the result. It gives a name, its evidence and how sure it is.
3. Another agent compares the answers with the real names. Count the right, the wrong and the unsure ones, and above all the
   wrong ones that it was sure of: a wrong name is worse than none.
4. If that goes well, the same with 30 functions that have no name, with a person checking some of them in the game.

Then the owner decides whether the rules change for this fork, and whether the loop for FF7 (`docs/ff7-notes.md`) names functions from the start.

**Chocobo World** (the owner, on 25 December 2026) is wanted, but only once the whole game plays through and everything above it
works. The US version still has the code that sends Boko out, brings him home and reads his save data (`src/menu/`, the save
menu; `config/symbols.menusav.txt`). The PocketStation's own program is missing. Work out what Boko found from the time the player was
away, when they come back, since homebrew doesn't run while the console sleeps. No StreetPass.

**Ideas that need the owner's word first** (25 December 2026). No agent starts on any of these, not even on research or a
prototype, until the owner has said so for that one by name. Being in this plan isn't permission.

- Angelo's training at the bottom: the trick being learned and how far it is, and a button to pet Angelo that does nothing else.
- Ultimecia's Castle breaking the lower screen: wax seals on what is sealed, following the game's own record
  (`sealedAbilities`), until the boss is beaten. In Laguna's dreams it turns into an old field journal. Nothing the player needs may be
  hidden, and it can be switched off. It needs the Balamb look first.
- A Garden message board with posts that follow the story, such as where the Queen of Cards is. Most of it is writing.
- Battles by turns, as in FFX, as an option: time stops whenever one of the party is ready, and the list of turns to come
  is always shown. The battle system stays as it is and only the clock changes. Status timers, summon countdowns and
  limit breaks need checking, and battles get easier. It needs the list of turns from the battle screen above first.
- A game of rhythm while drawing magic, for a larger yield. A normal Draw stays as it is.

Later too (the owner's idea, 25 December 2026): **junction slots**. The game can swap all junctions between two characters
(Junction Exchange, in the Switch menu), but can't keep a set for later. A slot would hold a character's Guardian Forces, the
spell on each stat, the commands and the abilities, and put them on any character. To work out:

- Each character has a stock of magic of their own, so a set may need spells that the new character lacks. Offer to move them
  from the others, and say before confirming what is missing.
- A Guardian Force can only be with one character. Taking it from another changes that one's junctions too, so show it.
- Keep the slots outside the game's own save, so that saves still work in the original.
- It suits the touch screen: the slots at the bottom, the stats before and after on top. It comes after the junction menu
  answers to touch.

So far (28 December 2026): built, with eight of them, called sets on the screen since Slot is also a limit break ("Junction sets" in `port/README.md`). What was
decided on the way:

- A set also keeps how many there were of each spell, and tops the new character up to that. Whose spells may go is the player's choice each time: only those that nobody uses, anyone's, or
  nobody's.
- Everything goes through the game's own functions, and the preview is the real thing done and undone. So it can't show something else than what happens.
- The sets belong to the console and not to a save. What a save lacks for a set is listed before the player confirms.
- Late in the game everybody has 32 spells. Then the two change a whole place for another, as by hand in the magic menu. The spell that goes for it is the one
  of which there are fewest, never one of the set, and the page names it.

Also later (the owner's idea, 23 December 2026): **replacement textures**. The 3DS renderer already caches
textures by a hash of their contents, so a pack could be looked up by that hash while playing, or built
into the data file above. To work out: textures drawn with several palettes, tools that match whole
images to the cache's 32x32 blocks, and memory. The 3DS's 400x240 screen gains most in text, menus and
close-up models; a PC version would gain much more.
