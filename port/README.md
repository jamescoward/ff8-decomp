# Native port

This directory holds the native port of the game (New 3DS first). It builds the C under `src/`
for another CPU and replaces the Psy-Q SDK. The work order is in
[docs/port-plan.md](../docs/port-plan.md), and the SDK choice is explained in
[docs/sdk-replacement.md](../docs/sdk-replacement.md).

## Building

`make -j8 port-host` builds the decompilation's C for 32-bit Linux (`gcc -m32`, from
`gcc-multilib`), and `make -j8 port-3ds` builds it with devkitARM (set `DEVKITARM` if it isn't
in `/opt/devkitpro/devkitARM`). `make -j8 port` does both. Neither needs the disc. Everything
goes to `build/port/`:

- `port/tools/portify.py` copies each C file and header there and adapts the copy. `src/` and
  `include/` are never changed.
- Every copy is compiled with `port/include/port_prelude.h` force-included and `NON_MATCHING`
  defined. The prelude turns `INCLUDE_ASM` into nothing and replaces the PS1-only macros: the
  GTE macros (`port_gte.h`), and common.h's OT link, `$gp` and address macros
  (`port_common.h`, `port_mem.h`).
- `port/config/patches.txt` holds exact-text replacements for the few spots nothing else can
  reach, each with the number of times its text must occur, so a patch that stops applying
  fails the build. `port/config/addr_plain.txt` lists literals that look like main RAM
  addresses but are numbers. `port/config/overrides.txt` lists game functions the port
  replaces; they are weakened in the decompilation's objects.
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
  still needs. The 3DS has no runtime yet (phase D).
- `port/tools/gen_relocs.py` makes `psxrel.bin`, the relocation tables, from the disc's
  binaries and the decompilation's split of them (`make extract` and `make split` first):
  `python3 port/tools/gen_relocs.py build/port/host/gen/linkinfo.json build/port/psxrel.bin
  build/port/relocs.txt`. It holds no game bytes but is derived from them, so it is made on
  the player's machine and never committed or shared. `port/config/trampolines.txt` lists
  extra addresses that need a trampoline, when it asks for one.
- The host build also links the program you can run, `build/port/host/ff8`: the game's code,
  the runtime in `port/runtime/` and the C library. Every function still listed in `program.txt`
  is a stub (`port/tools/gen_stubs.py`) that stops the program and names the function the game
  called. The runtime maps `psx_ram` at `0x02000000` with the scratchpad's page below it, reads
  `psxrel.bin` and checks its link id, loads main's data from the disc and relocates it, and
  then calls the game's `main`, which the link renames `ff8main`:

  ```
  build/port/host/ff8 --disc "rom/<disc 1>.cue" [--overlay menumain] [--no-game] [--continue-missing]
  ```

  The disc may be a `.cue`, a raw `.bin` or an `.iso`. `--overlay` loads an overlay into its slot
  first, with its relocations, and marks it resident for the trampolines; only the menu overlays
  can be found that way so far, through the game's table of contents in `FF8DISC1.IMG`. The game
  loads the others itself, and its loader reaches the runtime through the port's libcd (task C5,
  `psx_overlay_landed` in `port/runtime/load.c`). `--continue-missing` logs each missing function
  once and returns 0 from it, to see what a path needs next. `--no-game --ram-dump FILE` writes
  `psx_ram` after loading, and `port/tools/check_load.py` checks it against the disc's binaries:
  `python3 port/tools/check_load.py build/port/host/gen/linkinfo.json build/port/psxrel.bin FILE
  menumain`. `port/tools/host_trace.py --disc DISC` runs the program with `--continue-missing`
  and writes the functions it reached that have no C, in order, to
  `agent/traces/host_boot.txt`, where the agent loop takes them first. The runtime never calls a C library function whose name the game's SDK also has
  (`memcpy`, `strcmp`, `open`, ...), since the game's link defines those; `gen_stubs.py` fails
  the build if it does.
- `port/tools/check_nodata.py [--linkinfo LINKINFO] FILE...` fails if a built file holds any of
  the disc binaries' data, other than what the C itself defines (with `--linkinfo`, the data
  objects in `gen_link.py`'s "defined in C" list). CI runs it on the host program.

What these reports find that the decompilation side should fix is in
[docs/port-requests.md](../docs/port-requests.md).

## Licence

Everything in `port/` is GPL-3.0-or-later ([LICENSE](LICENSE)), except the submodules and
third-party code inside it, which keep their own licences:

- `port/psyz/`: PSY-Z. MPL 2.0 for `psyz/src/psyz/` and `psyz/src/platform/`, MIT for the rest.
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
- `port/runtime/load.c` and `port/runtime/host/main.c`: partly adapted from ff9-3ds
  `port/psx/psxrel.c`, `port/psx/mem.c` and `port/pc/platform.c` (commit `41c3c74`),
  GPL-3.0-or-later.

Anyone given a build of the port must be able to get its full source, including this
directory and the PSY-Z commit it was built with. No build may contain game data.
