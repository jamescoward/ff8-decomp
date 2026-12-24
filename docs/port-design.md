# Port design: the memory model

Task B1 of [port-plan.md](port-plan.md). This is how the native port lays out PS1 memory, finds
the pointers in what it loads from the disc, links FF8's overlays, and keeps the PS1's 24-bit
ordering table links working. The owner has reviewed it and agreed the decisions in section 9.

The design is ff9-3ds's ([ff9-3ds](https://github.com/maurizi/ff9-3ds) at `41c3c74`:
`docs/design.md` section 3, `port/include/psx_mem.h`, `tools/gen_link.py`,
`tools/gen_relocs.py`, `tools/psxlink.py`, `port/psx/mem.c`). It was built for FF9 and runs
there, and it answers the three open problems at the end of section 6 of
[sdk-replacement.md](sdk-replacement.md). This document says how each part applies to FF8 and
where FF8 differs. Nothing here changes the PS1 build. Paths starting `ff9-3ds:` are in that
repository.

The decisions the owner agreed are in [section 9](#9-decisions).

## 1. Summary

- **One 2 MiB image of PS1 RAM, `psx_ram`, at a fixed 16 MiB-aligned address.** PS1 address
  `0x80xxxxxx` is `psx_ram + (addr & 0x1FFFFF)`. Every data symbol of every binary, every
  `PSX_RAM` address and every overlay slot sits at its PS1 offset in it. Code is native and
  isn't in the image.
- **The PSY-Z arena is `psx_ram`.** The arena prototype's tags stay as they are. Because
  the base is 16 MiB aligned, the low 24 bits of a native pointer into `psx_ram` equal the
  PS1 address's low 24 bits. A tag the game builds is then the same value the PS1 holds, and
  `nextPrim` rebuilds it with `psyz_arena_base | addr24`.
- **Pointers stored in data loaded from the disc are relocated when they land**, from a table
  made on the user's machine from their disc and splat's typed `.word`s (`psxrel.bin`). Data
  pointers become `psx_ram` addresses. Function pointers become entries in a table of the
  program's native functions.
- **Every binary is linked into the program at once.** Each overlay gets its own name prefix.
  Calls whose target depends on which overlay is loaded go through generated trampolines.
- **Two targets, both 32-bit:** `gcc -m32` on Linux and devkitARM. A pointer stored in a
  4-byte PS1 field must fit, so a 64-bit host is out of scope.

## 2. FF8's memory, and what goes where

All addresses are PS1 KSEG0. The binaries and their load addresses are from
`config/ff8.yaml`. The buffer addresses are from `include/memlayout.h`.

| PS1 range | On the PS1 | In `psx_ram` |
|---|---|---|
| `0x80000000`-`0x8000FFFF` | BIOS kernel area | Kept. Reads through NULL land here (section 7). PSY-Z's own statics go in its upper part (section 8) |
| `0x80010000`-`0x80097FFF` | main: `.text`, `.rodata`, `.data` from `0x80051694`, then `.bss` | main's data at its offsets. main's code bytes are never copied |
| `0x80090000` | `NAME_DICTIONARY_ADDR` | in main's range, as on the PS1 |
| `0x80097400`, `0x80097940` | `IMG_TOC_ADDR`, `wm2field` (`WM2FIELD_ADDR`) | the same |
| `0x80098000`- | mode overlay slot (`OVERLAY_ADDR`): battle, debug, field, field_init, intro, tripletriad, world. The largest, tripletriad with its `.bss`, ends at `0x801D4B38` | the loaded overlay's data at its offsets |
| `0x8013E000` | battle stage overlays (163 on the disc, one split so far), over the free part of the mode slot while battle is loaded | the loaded stage's data |
| `0x80190000`, `0x801A0000`, `0x801B0000` | battle effect overlays (28, 285 and 4 split ones; 26 more aren't split yet), over the free part of the mode slot while battle is loaded | the loaded effect's data |
| `0x801A0000` | `LOAD_BUFFER_ADDR`, the CD load buffer | the same |
| `0x801B0000`, `0x801BF000` | `SCRATCH_ADDR`; the framebuffer save in `overlay.c` | the same |
| `0x801D0000`-`0x801D3FFF` | `MUSIC_BUFFER_ADDR`, `MENU_SUBOVERLAY_ADDR`, `MENU_LOAD_BUFFER_ADDR` | the same |
| `0x801E0000` | sub-overlay (`loadSubOverlay`, load type `0x11`) | the same |
| `0x801E2800`, `0x801E5800` | menu screen overlays (4 and 12), under menumain | the loaded screen's data |
| `0x801E8000` | movie | its data |
| `0x801EF800`-`0x801FA277` | menumain, kept loaded under the menu screens | its data |
| top of RAM | stack | unused: the port's stack is native |
| `0x1F800000`-`0x1F8003FF` | scratchpad | `psx_scratchpad[0x400]`, a separate array |
| `0x1F801000`- | hardware registers | the emulated SPU register file. Other devices go away with the SDK (sdk-replacement.md section 1) |

Because the image is 1:1, FF8's time-shared areas keep working without any port knowledge
of them. That includes the CD buffer that is also an effect slot, the scratch area that is
also a field script stage (`FIELD_SCRIPT_STAGE` in `src/field/fe_object1.c`), and menu buffers
inside the menu overlay range. The port never needs a lifetime map of PS1 RAM. That is the
main gain over keeping each buffer in its own host allocation.

**main's file runs past its own data.** `SLUS_008.92` is 0x191000 bytes and loads up to
`0x801A0800`. Everything from `0x80098000`, the start of the mode overlay slot, is zero except
284 words between `0x8013E000` and `0x801A0388`. The loader copies main's data in chunks and
leaves out long zero runs, as ff9-3ds's does (`ZERO_RUN` in `ff9-3ds:tools/gen_relocs.py`).
`psx_ram` starts zeroed, so this gives the same memory. The 284 words are loaded, and C2 has
to say what they are. If any of them are pointers, they need relocating like the rest of
main's data.

## 3. `psx_ram`: where it lives

The array is 2 MiB, aligned to 16 MiB, and at an address fixed at link time. It must be
fixed at link time because the data symbols are placed with
`PROVIDE(name = psx_ram + offset)`. A run-time allocation can't be named by a linker script.

| Target | Placement |
|---|---|
| Linux `-m32` | `--defsym=psx_ram=0x02000000`, mapped before `main` with `mmap(MAP_FIXED_NOREPLACE)`, as `ff9-3ds:port/pc/platform.c` does. `0x02000000` is 16 MiB aligned |
| 3DS | Recommended: `--defsym=psx_ram=0x08000000`, the start of the application heap area and 16 MiB aligned. The port replaces libctru's weak `__system_allocateHeaps` so that it maps the first 2 MiB of the heap area for `psx_ram` and starts the normal heap after it. Fallback: a 2 MiB `.bss` array, as ff9-3ds has, with a link-time `ASSERT` that it doesn't cross a 16 MiB boundary |

ff9-3ds uses the fallback. Its `psx_ram` is `.bss` aligned to 4 KiB
(`ff9-3ds:port/3ds/platform.c`), and `PSX_OT_PTR` rebuilds a link with
`psx_ram & 0xFF000000`. That works only while the array doesn't cross a 16 MiB boundary, and
nothing checks it. It also means a link's low 24 bits are not the PS1 offset. FF9 never
noticed because nothing compares a link with a PS1 value. The arena prototype assumes the
stronger alignment (`Psyz_ArenaInit` refuses a base that isn't 16 MiB aligned), and FF8 has
code that builds link words itself (section 6), so this design keeps the alignment. The 3DS
placement is checked in D1, when the platform layer exists. Until then only the host build
uses `psx_ram`.

The arena prototype's caveat 2 (sdk-replacement.md section 6) said the debug check can't tell
a host pointer below 16 MiB from an offset. With `psx_ram` at `0x08000000` on the 3DS and
`0x02000000` on the host, the check can compare full pointers with
`[psx_ram, psx_ram + 2 MiB)`. A static in the program's `.data` at `0x001xxxxx` then fails
the check, which is what we want.

## 4. Names and literal addresses

**Data symbols.** A generated linker script holds `PROVIDE(name = psx_ram + offset)` for every
data symbol in every `config/symbols.*.txt` (`psx_syms.ld`, as in
`ff9-3ds:tools/gen_link.py`). Symbols in the scratchpad get
`PROVIDE(name = psx_scratchpad + offset)`. C that names a global and C that uses the literal
address then reach the same byte. Where two binaries define the same name at different
addresses, each binary's references get its prefix (section 5) and each prefixed name gets its
own `PROVIDE`. The same applies to placeholder `D_XXXXXXXX` names that no symbol file lists:
they are placed by the address in their name.

**Literal addresses in C.** Phase A3 (PR #67) marks them in the source, so the port needs no
text matching for them:

| In `include/common.h` | PS1 build | Port prelude |
|---|---|---|
| `PSX_RAM(type, addr)` | `((type *)(addr))` | `((type *)(psx_ram + ((u32)(addr) & 0x1FFFFF)))` |
| `PSX_NULLABLE(p)` | `(p)` | `p`, or `psx_ram` when `p` is NULL, evaluated once (ff9-3ds's `PSX_NZ`) |
| `PSX_IS_PTR(v)` | `((s32)(v) < 0)` | `(u32)(v) - (u32)psx_ram < 0x200000` |

`PSX_IS_PTR` changes meaning on the port. Pointers into `psx_ram` are positive on both
targets, so a sign test would call every pointer a number. The port asks "is it inside
`psx_ram`" instead. The values these sites test are either small file offsets or pointers the
game made by adding a base into `psx_ram`, so the range test gives the same answer the sign test
gives on the PS1.

The defines in `include/memlayout.h` are integers that code casts. They need `PSX_RAM` at
the use site, or the port prelude redefines them. `tools/portability/raw_addr.py --kind RAW`
lists 165 address-like literals outside `PSX_RAM`. C1 goes through them: each one is either
marked in the decompilation or listed as a plain number.

**The scratchpad and `$gp`.** `getScratchAddr(n)` becomes `psx_scratchpad + n * 4` in the
prelude. Battle code that reaches the scratchpad through `$gp`, which battle threads point at
`0x1F800390`, is decompiled as `getScratchAddr` with a struct view, so it needs nothing more.
Any NON_MATCHING function that still reads `$gp` can't be built for the port. C1's list of
missing functions shows those.

**Hardware registers.** The 47 SPU register addresses in matched sound C
(sdk-replacement.md section 1) map to the emulated register file, like ff9-3ds's `PSX_HW`. D3
replaces that mapping with the register ring. The MDEC-out DMA register polled in
`src/movie/movie.c` maps to a port flag that says the DMA is idle. Any other
`0x1F80xxxx` address stops the program with its address.

**Data defined in C.** Matched C has 13 definitions of initialised data, such as
`static u8 D_8009B53C[16]` in `src/debug/debug.c` and `D_80098120` in `src/world/we_object4.c`.
A native build puts those in the program's `.data`, outside `psx_ram`. That is safe unless
something reaches the same object through its PS1 address: a pointer in disc data, another
binary's literal, or a symbol another file uses. C2's link step reports every symbol that is
both defined by an object and the target of a relocation (section 5), so each such case is
found at build time. The fix is in the port (the prelude or `portify` turns the definition
into an `extern`), not in `src/`.

## 5. Binaries from the disc: relocation and the native function table

**What gets relocated.** The program holds none of the game's bytes and is built without the
disc. At run time each binary's data reaches `psx_ram` from the disc: main's at boot, an
overlay's when the game loads it. Before anything reads it, the port rewrites the words that
are pointers:

- a PS1 data address becomes `psx_ram + (value & 0x1FFFFF)`;
- a scratchpad address becomes `psx_scratchpad + (value & 0x3FF)`;
- a function's address becomes the native function, by its position in `psx_native_index`
  (with an addend when the word points inside a function).

Code bytes are copied too, so that offsets in the slot stay right, but they are never
executed. Code that only reads them, such as a checksum, still sees the original bytes.

**Where the table comes from.** `psxrel.bin` lists the words to rewrite and what each one
becomes. `gen_relocs.py` makes it from the disc's binaries and the decompilation's splat
output of them. Splat's typed `.word`s with a symbol operand are the pointers. A second pass
picks up aligned words that splat typed as halfwords or bytes but whose value is a function
start or an address in the binary's own or main's data. It lists each of them, because those
are the places a wrong guess would come from. The table holds positions and indices only, but
it is derived from the game's bytes, so it is made on the user's machine and never committed or
published. `make` makes it on a developer's machine. A player's build makes it from their
disc 1, with splat pinned to the decompilation's version. The file carries the link id (a
hash of `linkinfo.json`) so a table made for another build is refused.

For FF8 the sections are:

| Section | Binaries | Relocated |
|---|---|---|
| main | `SLUS_008.92` | at boot, after a hash check of main's data chunks |
| mode overlays | battle, debug, field, field_init, intro, tripletriad, world | as their sectors land in the mode slot |
| menu | menumain and its 16 screens | the same |
| movie | movie | the same |
| effects | the 317 split effect overlays now, and the other 26 once they're split | the same |

The port learns that an overlay has landed from FF8's own loader. `func_80035D30` in
`src/overlay.c` reads an overlay's sectors to its load address, and the port's libcd tells
the relocator which sectors it is reading: each overlay's file has its place in `FF8DISC1.IMG`
(the lock file). Several overlays (field, world, intro, movie, the effects) are LZS-packed on
the disc: the loader reads them 10 sectors at a time into a staging buffer in main and unpacks
them itself, so their bytes are in place only when the loader finishes the read. The port hooks
that end (`cdClearStatusAndCallback`, before the read's callback runs) and relocates the
overlay a finished read covered, if it went to the overlay's load address. That is where
`ff9-3ds:port/psx/mem.c` `psx_overlay_patch` hooks in. A sector read again after it has been
relocated is left alone.

**Disc data that isn't a binary.** FF8's field, battle and effect data files hold offsets,
and game code turns them into pointers after loading. `effectPoseTablesRelocate` in
`src/effect/lib/tables.c` adds the table's own address to each entry, for example. On a
32-bit target that works unchanged, because the base is a `psx_ram` address and the sum fits
in the same word. No table is needed for these files. If C8's RAM comparison finds a data
file with absolute PS1 addresses in it, that goes in `docs/port-requests.md` (C3) and gets
its own section in `psxrel.bin`.

## 6. Overlays, name prefixes and trampolines

**All in one program.** Memory is plentiful on both targets: even the Old 3DS gives an
application 64 MiB, against the PS1's 2 MiB. The disc's overlay files total 1.9 MiB for the
mode overlays and movie, 0.3 MiB for the menus and 77 MiB for the effects. The effect figure is mostly textures and
other data, which the port reads from the disc and never links. Only native code is in the
program. C1 measures the code size. If the effects' code turns out too large, they can be
built as separately loaded modules later without changing anything else in this design.

**Prefixes.** Overlays loaded at the same address use the same `func_XXXXXXXX` and
`D_XXXXXXXX` names. battle's and field's code both start at `0x80098000`, for example. Each
non-main binary's symbols are renamed with `objcopy --redefine-syms`. Proposed prefixes:
`bat_`, `dbg_`, `fld_`, `fli_`, `int_`, `tt_`, `wld_`, `mvi_`, `mnu_` for menumain, `m` and a
short name for each menu screen (`msav_`, `mitm_`, ...), and `eNNN_` for effect `NNN`. A reference from one binary
to another binary's function is pointed at the prefixed name. A reference that could mean any
of several overlays goes to a trampoline (below). `gen_link.py` writes the maps, and its
report lists every reference it had to guess. A `config/xrefs.txt` line pins a guess.

FF8's symbol files already record which binaries stay loaded under which. Each effect
overlay's `symbol_addrs_path` includes battle's symbols, and each menu screen's includes
menumain's. The resolver uses that order: a name is looked up in the binary itself, then in
the binaries under it, then in main. ff9-3ds needed `config/xrefs.txt` for most of this. FF8's
configs give it for free.

**Slots and trampolines.** A slot is a set of load addresses whose overlays replace each
other. From `config/ff8.yaml`:

| Slot | Load addresses | Binaries |
|---|---|---|
| 0 mode | `0x80098000` | battle, debug, field, field_init, intro, tripletriad, world |
| 1 effect | `0x80190000`, `0x801A0000`, `0x801B0000` | effect overlays |
| 2 menu screen | `0x801E2800` | the menu screens loaded there |
| 3 menu | `0x801EF800` | menumain |
| 4 movie | `0x801E8000` | movie |
| 5 second menu screen | `0x801E5800` | the menu screens loaded there |
| 6 battle stage | `0x8013E000` | battle stage overlays |

A screen at `0x801E5800` can call into one loaded at `0x801E2800` before it: menutmag calls
`func_801E2800` of menuabl or menututo, and menushop calls menusav code that lies past
menushop's own end. So the two addresses are separate slots.

`psx_ovl_resident[slot]` holds the file id of the overlay loaded in each slot, and the loader
hook in section 5 sets it. Some slots overlap others: effects reach `0x801FE990`, and movie
runs from `0x801E8000` over menumain. So a load into one slot also clears every other slot
whose range it overwrites. A stale entry would send a call to code whose data is gone. A trampoline compares it with each candidate and jumps to the matching
native function, with arguments untouched. One that matches nothing stops the program and
names itself. Trampolines are needed where main or a resident overlay calls into a slot:
main's mode dispatch into `0x80098000`, battle's calls into the effect entry point, and
menumain's calls into the loaded screen. A call goes through one even when a single overlay in the
slot has the function, since the overlay loaded there may be one with no C yet, such as most battle
stages. They're also needed for function pointers in data
that point into a slot. `psxrel.bin` can name a trampoline in `psx_native_index` like any
other function.

**The effect entry point.** An effect overlay's entry is the function at its load address.
`func_801A0000` in `src/effect/effect_001_entry.c` is Cure's. Battle calls it through its load
address, so the call becomes a trampoline on (slot 1, load address) that picks the resident
effect's entry. ff9-3ds's battle effect modules are loaded anywhere and identified by a hash of their
code (`ff9-3ds:docs/porting-notes.md`, "Native battle effect modules"). FF8's load at fixed
addresses through the same loader as the other overlays, so the file id is known and no hash
is needed.

**The sub-overlay at `0x801E0000`** (`loadSubOverlay`, load type `0x11`, loaded as a
dependency from `load_table`) gets a slot of its own once C2 knows what it holds. If it is
data only, it needs only relocation.

## 7. OT links, `0xFFFFFF` and `| 0x80000000`

With `psx_ram` 16 MiB aligned, the low 24 bits of a pointer into it are the PS1 address's
low 24 bits. So:

- `setaddr`, `getaddr`, `termPrim` and `setaddr(p, 0xFFFFFF)` work unchanged, as in the arena
  prototype.
- A site that masks a pointer with `0xFFFFFF` to make a link stores the right value.
- A site that rebuilds a pointer from a link with `| 0x80000000` must use
  `psyz_arena_base | addr24`, which is `psx_ram` here. In C this goes through a macro in the
  port prelude, or through `nextPrim`.
- A link the game reads back and compares with a PS1 constant gives the same answer as on the
  PS1. Under ff9-3ds's 4 KiB alignment it wouldn't.

**FF8's sites.** sdk-replacement.md section 4 counted about 43 sites that mask with
`0xFFFFFF` or OR in `0x80000000`. In matched C today, none of the `0xFFFFFF` masks are links:

| Kind | Where | Port action |
|---|---|---|
| SPU addresses (`addr & 0xFFFFFF`, `spuSetIrqAddr(0xFFFFFF)`) | `src/snd_init.c` (14), `snd_bank.c`, `snd_dma.c`, `snd_param.c` | none: SPU RAM offsets, not CPU pointers |
| colours and primitive codes (`CODE_G4_BLENDED \| 0xFFFFFF`, `WINDOW_COLOUR_MASK`, `EFFECT_PRIM_RGB`) | `src/btl_transition.c`, `src/ui/window.c`, `include/effect.h`, `src/tripletriad/be_object3.c` | none |
| thread handles (`handle & 0xFFFFFF`) | `src/thread.c` | none: handled by PSY-Z's libapi |
| 24-bit flag fields and value ranges | `src/battle/bc_object13.c`, `src/field/fe_object4.c` | none |

No matched C ORs a computed address with `0x80000000`. The `0x80000000` literals in matched
C are flag bits (`MENU_FROM_WORLD_MAP`, `BATTLE_SPRITE_COUNT_FLAG`, entity flags).

The unmatched asm (searched at `c41f6d7`, outside the psxsdk folders):

- `0xFFFFFF` ANDed with a register: 5,121 sites in 1,329 function files. Almost all are in the
  effect overlays (5,055, in 159 overlays), and 1,299 of the files also load `0xFF000000`.
  That is `addPrim`'s `(*ot & 0xFF000000) | (p & 0xFFFFFF)`, inlined into each overlay's copy
  of the same library functions. Battle has 50 and world 16. Link stores like these work
  unchanged.
- `0x80000000` ORed into a register: 11 sites, all in two battle functions,
  `func_800CF630` and `func_800D2A48`. They build GP0 `0x80` (VRAM-to-VRAM copy) command
  words, not pointers.

**Found since:** 58 of the effects keep the address of the next free primitive in a word, and OR `0x80000000`
into it (`D_800FA5F0`, and the field 0x7C of the effect's own struct). Their flag has a name that ends in
`D_800FA5F0_FLAG_80000000` or `UNK7C_FLAG_80000000`, and `portify.py` gives it the value of `psx_ram`, which does the
same for a whole pointer and for a link's 24 bits. Another word used in this way needs adding there: the port crashes
on the next primitive without it.

So the 43 sites section 4 of sdk-replacement.md counted are not pointer rebuilds, and the
search found no other. A rebuild could still be written another way, such as an `addu` of
`0x80000000` or a link compared with an address, so each function is still checked when it is
decompiled. A rebuild found then gets a macro at the source, `PSX_OT_PTR(link)`: the OR with
`0x80000000` in the PS1 build and `psx_ram | link` on the port. Like A3's macros, it needs
the owner's approval. Until then such sites are listed in `docs/port-requests.md`.

**`PSX_IS_PTR` sites.** `raw_addr.py --kind SIGN` lists 11 tests of bit 31, 7 of them in field.
Each one gets `PSX_IS_PTR` once it is checked, and the port's range test (section 4) then
does the right thing.

**Reads through NULL.** Low RAM is readable on the PS1. With `psx_ram` holding the kernel
area, `PSX_NULLABLE(p)` on the port points a NULL `p` at `psx_ram`, which reads what the PS1
would read there. ff9-3ds loads an optional dump of the BIOS's low 64 KiB, which a user makes
from their own console or emulator (`ff9-3ds:port/psx/kernel.c`), because FF9's NULL reads saw
BIOS data that changed field behaviour (`ff9-3ds:docs/decomp-requests.md` F20). FF8 starts
with zeros and adds the same option only if C8's RAM comparison shows a difference that
comes from a NULL read.

## 8. Fitting the PSY-Z arena

The arena prototype (sdk-replacement.md section 6, PSY-Z `psyz/src/psyz/arena.c`) becomes
`psx_ram`:

- The port calls `Psyz_ArenaInit(psx_ram, 0x200000)` before anything else. It already takes a
  caller's block aligned to 16 MiB.
- **The game's own OTs and primitives need nothing.** They are FF8's globals and buffers at
  their PS1 addresses, so they're in `psx_ram` already. The prototype's caveat 1 (every
  linked primitive must be in the arena) holds for every game object automatically. The
  debug check then catches only the port's own mistakes, such as a native static linked
  into an OT.
- **PSY-Z's own statics still need arena memory**: the OT terminator, the font sprites and
  tile, GsSortClear's tiles, and BreakDraw's `_CntDrEnv` if it is built. `Psyz_ArenaAlloc`
  is a bump allocator over the whole arena. Here it would hand out memory that FF8 uses at
  fixed addresses. It needs one change: the port gives it a range to allocate from. Once
  PSY-Z has replaced the BIOS, nothing in FF8 should use the kernel area except reads through
  NULL, which land in its first few hundred bytes. So the allocation range is
  `[0x8000, 0x10000)`, which leaves the low 32 KiB alone. C6 checks this with a write watch
  on the kernel area. The PSY-Z change is small and belongs upstream: an
  `Psyz_ArenaSetAllocRange(lo, hi)` beside `Psyz_ArenaInit`.
- `Psyz_ArenaRewind` and `Psyz_ArenaUsed` keep their meaning inside that range.
- The prototype's `| 0x80000000` caveat (point 5) is section 7 here. Its 3DS memory caveat
  (point 6, `posix_memalign` wasting memory) goes away with the placement in section 3.

PSY-Z's packet walker and `ClearOTag`/`ClearOTagR` already work with this layout. The
prototype tested them on 32-bit Linux.

## 9. Decisions

The owner agreed all five recommendations (2026-12-05):

1. **16 MiB alignment for `psx_ram`** (section 3), so that a link equals the PS1 value. On
   the 3DS that means taking the start of the heap area with a replaced
   `__system_allocateHeaps`. Not chosen: ff9-3ds's `.bss` array with a no-crossing check,
   which is simpler but makes links differ from PS1 values.
2. **PSY-Z allocates its statics from `[0x80008000, 0x80010000)`** (section 8), through a
   new `Psyz_ArenaSetAllocRange`, offered upstream. Not chosen: a fixed list of PSY-Z
   statics placed by the port's linker script, which avoids a PSY-Z change but has to be
   kept in step with the library.
3. **All effect overlays linked into the program** (section 6), until C1's code size says
   otherwise.
4. **A source macro for link rebuilds**, `PSX_OT_PTR(link)` (section 7), added like A3's
   macros when the first such site is decompiled. This agreement covers adding it then. It isn't added now, because no matched C
   needs it yet.
5. **The prefixes in section 6.** They are short, so linker maps stay readable. Any scheme
   works as long as it is unique per binary.

Phase C follows ff9-3ds otherwise. C1 builds the C, C2 writes `gen_link.py`,
`gen_relocs.py` and the no-game-data check for this layout, and C3 starts the request list.
C4 and C5 give the program a runtime and the SDK, C6 boots it, and C7 and C8 add scenario
fixtures and the RAM comparison with the emulator.
