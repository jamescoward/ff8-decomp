# Requests from the port to the decompilation

Task C3 of [port-plan.md](port-plan.md). What the native port (`port/`) needs from the
decompilation, numbered so either side can refer to one. Each request says what the port does
until it is answered. The decompilation side answers in place, under the request, with the
commit or pull request that did it. Nothing here may change the PS1 build's output: `make
verify` must still report Match.

The lists come from the port's build (`make port`, see `port/README.md`). Rebuild it to see
where things stand: a request whose list is empty is done.

## R1. C for the functions the port's link needs

`build/port/host/missing.txt` lists, per binary, every asm function that matched or
NON_MATCHING C calls: 219 functions at the time of writing. The port can't run a function
without C. `tools/agent/pick.py` offers these right after the functions seen in traces, so the
agent loop works through them.

A function that won't match goes in as a NON_MATCHING block, which is all the port needs. The
list only holds functions that C calls. A function that only asm or a data table calls appears
once its caller has C, or in the relocation tables (`gen_relocs.py`'s report).

Until then: the program can't run them (task C6 needs the ones the boot path calls first).

## R2. C for the handwritten `.s` files

15 of R1's names are in handwritten assembly under `src/`, so `pick.py` never offers them:

| File | Functions |
|---|---|
| `src/lzs.s` | `FastMemCpy`, `getOffsetTableEntry`, `func_80039444`, `func_8003947C`, `func_800396E0`, `func_80039728`, and the table `D_80039418` |
| `src/field/14BD4.s` | `func_800ACBD4`, `func_800AD048`, `func_800AD0E8`, `func_800AD300` |
| `src/282EC.s` | `func_80037AEC`, `func_80037B7C` |
| `src/field/99B8.s` | `func_800A19B8` |
| `src/cpu.s` | `FlushInstructionCache` |

The port needs C that behaves the same, with the `.s` file still used by the PS1 build.

Answered: each `.s` file now has a C file of the same name beside it (`src/lzs.c` for
`src/lzs.s`, and so on), with these functions and the ones they call, `D_80039418` included.
The PS1 build assembles the `.s` and never compiles the C, since the subsegment is `hasm`; the
port builds the C (`port/tools/gen_build.py`). `FlushInstructionCache` is empty.

## R3. Functions the link can't find anywhere

These are called from C, but no binary has C, an `INCLUDE_ASM` or a handwritten `.s` for them.
Each probably sits inside another function's asm, or in a block splat didn't split as code:

| Name | Called from | Notes |
|---|---|---|
| `func_800211B4` | field (`fe_object6.c`, `fe_object7.c`) | main's code range |
| `func_8004D8C4`, `McxStartCom` | field_init (`field_init.c`) | main's code range |
| `func_800981BC` | tripletriad (`be_object1.c`) | tripletriad's range: in the `be_data` asm block? |
| `func_8013E000`, `func_8013EE04` | battle (`bc_object10.c`, `bc_object13.c`) | in main's file past the mode slot (R7) |

The port needs each split out as a function with an `INCLUDE_ASM` (and then R1), or the caller
pointed at the real function.

Answered for `func_8004D8C4` and `McxStartCom`: each sat after a BIOS call stub, in the asm of
`_new_card` and of `_card_status` (a stub's `jr $t2` isn't a return, so splat ran the next function
into it). Both are now in `config/symbols.main.txt` and have an `INCLUDE_ASM`, in
`src/psxsdk/libcard.c` and `src/psxsdk/libmcx.c`. They are SDK code, so the port defines them in
`port/sdk/psyq.c`.
`func_8004D8C4` looks like libcard's `InitCARD`: it calls `ChangeClearPAD(0)`, clears its argument
when `ReadInitPadFlag()` is 0, then calls `InitCARD2` and the three kernel patches, as `InitCARD` does.
`McxStartCom` (R11) puts a vblank handler that drives the serial port at the end of the kernel's
priority 2 interrupt chain, and `McxStopCom` takes the same handler out.

Answered for `func_800981BC` (commit 2c4ce7d): it was the asm-only segment `be_dispatch_post`, right before
`be_object1`'s code. It is now C in `src/tripletriad/be_object1.c`, whose `initTripleTriad` is its only
caller. It copies the card game's rule bits and trade rule from `D_80082C90` and picks each player's hand
layout from two of the bits.

Answered for `func_800211B4`: it already had C, as `giveCharacterMagic` in `src/game.c`, but the name
wasn't in `config/symbols.main.txt`, so the field called the function by its address. The owner approved
the name's line there. Its prototype is in `include/game.h`, and `fe_object6.c` and `fe_object7.c` use
the name.

## R4. Symbol types

- `g_cardScaleVec` (`0x80098154`) is `type:func` in `config/symbols.tripletriad.txt`, but C
  reads it as a `VECTOR`. The port treats a `type:func` symbol as code, so it isn't placed in
  `psx_ram`.
- `preInitStub` is defined in `src/psxsdk/crt0.c`. The port leaves out `src/psxsdk/` (PSY-Z
  replaces the SDK), so it needs to know: is this SDK code or the game's?

Until then: the port gives `preInitStub` the same empty body, in `port/sdk/psyq.c`.

Answered for `g_cardScaleVec` (commit 2c4ce7d): it is a 16-byte constant, and `config/symbols.tripletriad.txt`
no longer types it as a function.

Answered for `preInitStub`: it looks like SDK code. It is an empty function right before the start-up code
in `crt0`, and `main` calls it first, as gcc makes every `main` call `__main`. The port's empty body is right.

## R5. Placeholder names that are another binary's function

`gen_link.py` resolves these by the address in the name (`build/port/<target>/gen/report.txt`,
"by address"):

| Binary | Name used | Resolves to |
|---|---|---|
| field | `D_800D60A0` | battle's `func_800D60A0` |
| menushop | `D_801EB150`, `D_801EB2E4` | menusav's `WriteThreeDecimalDigits`, `CalculateBokoIdFromSerialNumber` |

A `D_` name for code works, but it hides that the binary calls into another one. Declaring them
as the functions they are, in the owner's header, would make the port's guess unnecessary.

Answered by the port: all three are data, not code. Each binary uses its name as memory past its
own end (field writes `D_800D60A0`, menushop fills `D_801EB150` with weapon ids), and the binary
that has a function there shares its RAM, so the two are never loaded together. `gen_link.py`
no longer resolves a `D_` name to code in a binary whose RAM overlaps the user's, and places the
name in `psx_ram` like other data. field's `D_800D60A0` resolved to battle's function had made the
first field crash.

## R6. Main RAM addresses not marked yet

`build/port/addresses.txt` lists the literals in `[0x80010000, 0x80200000)` that
`port/tools/portify.py` had to wrap in `PSX_ADDR`, because the source doesn't use `PSX_RAM` or
a symbol for them: 80 at the time of writing, most in `menututo.c` (22), `menusav.c` (20) and
`include/memlayout.h` (9). Each one should become a symbol, a `PSX_RAM(type, addr)`, or, if it
is really a number, a line in `port/config/addr_plain.txt` (port side).

Until then: portify.py wraps them, and the build works.

Answered in part (commit d75da16): the field's `0x801E8000` movie buffer (`fe_object5.c`, both calls) and the `0x80180000` bound in `fe_object2.c` are now `PSX_RAM(u8, ...)`. `bc_object1.c`'s `0x801C0000` ORs the offset into the address, and `battle_results/display.c` returns its address as a `u32`, so both need a type change first and are left as they are.

Answered for the menus' loaders: `loadSubOverlay`, `loadOverlayWithTimCallback`, `LoadDiscFile` and
`func_801F1210` take pointers, and every call passes a symbol or a `PSX_RAM(u8, ...)`. That covers all
of `menututo.c`.

## R7. Main's file past the mode slot

main's file loads up to `0x801A0800`, over the mode overlay slot (`0x80098000`). At run time that
range holds an overlay, so the port only copies main's file up to the slot. Most of the tail is
zero, but `gen_relocs.py` counts 284 nonzero words from `0x8013E000` to `0x801A0388`, none of
them a pointer it relocates. R3 shows battle calls code there (`func_8013E000`,
`func_8013EE04`). The port needs to know what the tail holds: code, which needs C (R1), or data
something reads, which needs symbols.

Until then: the port leaves the tail out.

Answered: the port can go on leaving it out. The tail is two functions that do nothing but call overlays.
The one at `0x8013E000` (0x52C bytes) calls `0x8013E000` 163 times, once for each battle stage. The one at
`0x801A0000` (0x38C bytes) calls `0x801A0000` 107 times and `0x80190000` 4 times, where the effects load.
Run from there, each would only call itself, and the first stage or effect loaded overwrites it. The battle's
calls to `func_8013E000` and `func_8013EE04` reach the loaded stage (R29).

## R8. Code the port patches

`port/config/patches.txt` holds 20 text patches. All but two mark a spot that a clearer
source would make unnecessary (two of them are R12's); the other two are the port's own business: one gives
`getScratchAddr` (`psxsdk/libetc.h`) the port's scratchpad, the other tells the runtime when
the game's loader has finished a read (`cdread.c`). None of these needs to change the PS1 output:

- **Asm macros defined inside a `.c` file** (`setFadeQuadTail` in `btl_transition.c`, `SCRATCH_STACK_ENTER`/`LEAVE` and `gte_nclip` in `fe_object1.c`,
  `SP_SAVE_SCRATCH`/`SP_RESTORE` in `we_object0.c`, `gte_ldfcdir_uniform` in `menumain2.c`,
  `gte_dpcs_get_rgb` in `menumain2b.c`). The port replaces macros from headers in its
  prelude, but one a `.c` file defines takes effect after the prelude. Moving each to a header
  under a name the prelude can redefine would do.
- **An asm statement in a function body**: `transitionRandom` in `btl_transition.c`, and the
  pinned `addu` in `menuabl.c`. These need a NON_MATCHING alternative or a macro.
- **C newer compilers reject**: the untyped `register idx;` in `getBattleEntitySubField`
  (`ui/window.c`), and the call to `func_8009B3D0` before any prototype (`bc_object1.c`).
  Answered for `func_8009B3D0`: it returns `s32` and narrows the slot itself, so its prototype is in the header.
- **The asm label on `ff8main`** (`main.c`): the port calls `ff8main` itself.
- **A kernel area address**: `initIntroOverlay` (`intro.c`) sets the CD mode from the byte at
  `0x80`, `CdControlB(0xE, (u8 *)0x80, 0)`, which is 0 on the PS1. A macro for a kernel area
  address, as `PSX_RAM` is for main RAM, would do.

Answered for `getBattleEntitySubField`, which has an ordinary local now, and for the kernel area address,
which is `PSX_RAM(u8, 0x80)`: in the port that is the same offset into `psx_ram`. The pinned `addu` in
`menuabl.c` was tried in plain C, which only comes out with another register.

## R9. Data defined in C

13 objects matched C defines with an initial value (`g_fieldOpcodeTable` in field, and 12
`g_intro*` globals). The port puts them in its own data, not in `psx_ram`
(`gen_link.py` report, "defined in C"). That is only safe if nothing reaches them through their
PS1 address: a pointer in disc data, a literal address, or another binary's symbol. Please
confirm for each, or say which ones are reached that way.

One is: `g_introDispCtx` holds the intro's ordering tables, and the links between primitives
are 24-bit offsets into `psx_ram`, so PSY-Z can't follow a link into the program's data. The
port now puts it at its PS1 address (`port/config/psx_data.txt`).

Answered: none of the others is reached that way, as far as the extracted binaries show. The search covered
every file under `original/bin`, for words that hold an address inside one of the objects and for `lui`
pairs that build one. The objects are the intro's block from `0x800990B8` to `0x800992B4`,
`g_fieldOpcodeTable` (`0x800C6760` to `0x800C6D88`), and main's `D_80039418`, which the port's report now
lists as well. Only the intro, the field and main build these addresses, each for its own object. The debug
menu and the battle use a few of the same addresses, but for their own data: they load into the same slot,
so they are never in memory together with the intro or the field. The search didn't cover the disc's data
files, which aren't extracted.

## R10. Code addresses in data that aren't a function's start

`gen_relocs.py` turns each code address in the binaries' data into a native function. It can't
for these, and keeps the PS1 address (`build/port/relocs.txt`, made from the disc; CI prints the
first lines):

- **"mid-code"** (52 words): a data word points inside a function, mostly in effect overlays
  (effect_004, 005, 009, 013, 021, 022, 034, 035, 038, 045, 049, 055, 062, 072, 090, 092) and a
  few in main (`0x800565DC`, `0x8005EB9C` and on) and menumain (`0x801F7F6C`). These look like
  jump tables, or functions splat didn't split out.
- **"own code"** (168): a binary uses an address or a `func_` name inside its own code where
  no function of it starts, such as effect_004's `func_801A4E14`. The function is in the asm,
  but no C file has an `INCLUDE_ASM` or C for it. It is probably inside another function's
  asm block.
- **"unresolved function pointer"** (117): a typed `.word` names a function no binary the
  table's binary can reach has.

The port needs each of them split out as its own function (with an `INCLUDE_ASM`, then C under
R1), or marked as a jump table, which the port's C reaches through `switch` and never needs in
data.

Until then: those words keep their PS1 values, and calling one would crash.

## R11. The PocketStation library under libsnd's names

Answered upstream: what was `src/psxsdk/libsnd.c` is libmcx, Psy-Q's PocketStation library, and is
now `src/psxsdk/libmcx.c`, with `McxStartCom` (R3), `McxStopCom`, `McxSync`, `McxExecFlag` and the
others named. `port/sdk/psyq.c` defines the ones the title menu calls (`port/README.md`).

## R12. Disc files that hold main RAM addresses

A field's two data archives, which `func_800983F0` (`fe_object1.c`) unpacks to `0x800E1000`, start
with the absolute main RAM addresses of their members (`FieldData` in `include/field/field_data.h`
for the second; two addresses and a VRAM slot for the first), and the game reads them as pointers.
docs/port-design.md section 5 expected data files to hold only offsets, so nothing relocated these.

Until then: two patches in `port/config/patches.txt` call `port_file_ptrs` (`port/runtime/load.c`)
after each archive is read, which turns each word that is a main RAM address into a pointer into
`psx_ram`. A marker in the C for "this word of a disc file is a PS1 address", as `PSX_NULLABLE` is
for NULL reads, would replace the patches. Other files with addresses in them may turn up as the
port gets further.

## R13. Arrays declared `[1]` and indexed past

Structs that end in a variable number of entries declare them as one-element arrays: `CmdQueue`'s
`entries[1]` (`include/field/fe_object3.h`), `entries[1]` in `include/world/we_object3.h` and
`include/world.h`, and two in `src/battle/bc_object11.c`. Indexing past the first element is
undefined in C, and modern gcc uses that: given a `CmdQueue` it knows, it stopped the field's
model loader after one model, so the first field after the opening movie read past main RAM.

Until then: the port is built with `-fno-aggressive-loop-optimizations` (`port/Makefile`). A
flexible array member (`entries[]`) would make the flag unnecessary if the PS1 compiler takes it;
otherwise a `VAR_ARRAY` macro that is `1` for the PS1 and empty for the port would do.

Answered in part: the PS1 compiler rejects `entries[]`, but takes `entries[0]` with the same output, and
modern gcc treats that as a flexible array member too. `CmdQueue`, `WorldBlock`'s polygons, the
three in `bc_object11.c` and the other structs that end this way now use it. Still `[1]`: `Entry12`'s
list in `include/world.h`, `unk8` and `unk4` in `include/battle/bc_object10.h`, and `unkC` and `unk8`
in `src/battle/bc_object14.c`. They can change the same way.

## R14. Functions that use a value the original never set

These match, so the original does the same, and a native build of the C is free to do something
else. Each site has a comment saying so:

| Function | File | What is unset |
|---|---|---|
| `func_800B8A98` | `src/battle/bc_object10.c` | the return value, when the node before the one asked for is the last in its list |
| `func_800B6764` | `src/battle/bc_object10.c` | `handler`, written through when `unk2` is neither 0x3EA nor 0x3EB |
| `func_800C8E54` | `src/battle/bc_object15.c` | `slot` and `vec`, stored in the new entry when `unkE` is not 1 to 4 |
| `func_800B8564` | `src/battle/bc_object10.c` | returns the address of `unk8` in a NULL entry when the list is full (after `SystemError`) |
| `func_800D15B4` | `src/battle/bc_object17.c` | returns the address of `unk8` in a NULL entry when the list is full |
| `func_800C02D8` | `src/world/we_object11.c` | the return value, the caller's `$s3`, when the mode argument is neither 0x11 nor 0x12 |

The last two are marked `PSX_NULLABLE`. On the PS1 the first three read whatever the register or
stack slot held.

`func_800C02D8`'s only caller, `func_800C0CA4`, passes 0x11, and the 0x11 pass calls it again only
with 0x12, so the game never takes the unset path. It was a guarded NON_MATCHING block that returned
NULL there until the owner accepted its matching C on 2026-12-23. That C returns the unset variable,
as the original does. The owner allowed clang's unset-variable warning for this function only: the
comment on the line it names is what lets it through (`host_warnings` in `tools/agent/pi_pilot.py`).

Until then: the port builds them as they are. It should give the first three a defined value (0
and NULL) under its own guard if a trace ever shows the unset path taken, and treat the small
address the last two return as "no entry".

Answered: no defined form of the first three matches. On the unset path nothing writes the register (or, for
`vec`, the stack slot) the value is read from, so any value the C gives it adds an instruction.

## R15. Locals the original reads before setting them

These come from the portability baselines (`config/portability/arg_check.txt`), not from the
port's build. Each function has a local that some path never sets. On the PS1 the value is
whatever the register held, and the matching C can't give it a value without changing the
output:

| Function | Local | Path that leaves it unset |
|---|---|---|
| `func_8009EF64` (`src/battle/bc_object2.c`) | `result` | switch value above 2 |
| `func_800A7D8C` (`src/battle/bc_object4.c`) | `var_a3` | `arg2` above 5 |
| `func_800BD658` (`src/battle/bc_object11.c`) | `slotIndex` | no party slot has the flag |
| `func_80036C74` (`src/gamestate.c`) | `first`, `second` | no party member qualifies |
| `func_801E5928` (`src/menu/menusts/menusts.c`) | `unkE`, `unk10`, `unk12`, `unk9` | every character but Squall, Zell and, for the first two, Rinoa while bit 0x80 of her `statusFlags` is clear |
| `func_801E5928` (`src/menu/menusts/menusts.c`) | `unk18` | Rinoa |
| `func_801E5928` (`src/menu/menusts/menusts.c`) | everything it stores but the ID, the count and the two texts | a `characterId` above 10, which no character has |
| `func_80021B58` (`src/gf_curve.c`) | `val` | character id outside 8 to 10 while the party is locked |
| `opHandler_ACTORMODE` (`src/field/fe_object5.c`) | `a2_val` | modes 2 and 3 |
| `func_8009F6EC` (`src/world/we_object2.c`) | `target` | `D_800C4D3C` above 1 |
| `func_801E6018` (`src/menu/menutips/menutips.c`) | `value`, passed to `intToDecString` | the text's first number code is one the function doesn't know |

Task C8's RAM comparison found one more kind: `func_800A1CFC` (`src/field/fe_object1_2b.c`)
passes `func_800A736C` and `func_800A7224` its locals `v38` and `v30`, three halfwords each, and
both copy four (`RenderSlotVec4`). The fourth is the padding after the local on the stack, which
lands in each model's `unk1E` and the copies made from it. It was 0 on the PS1 in the run
compared; the port copies whatever its own stack holds. The world map does it twice:
`func_8009C1A4` (`src/world/we_object1.c`) copies a `VECTOR` whose `pad` nothing set into
`D_800C9748`, and `func_800B881C` (`src/world/we_object7.c`) copies a struct whose last byte
nothing set into `D_800DC9B8` and `D_800DCAC8`.

Back in the field after a game of Triple Triad, `ram_compare.py --frame 4500 port/scenarios/cards.txt` finds 54 bytes in 26
ranges that `cards.ram_diff.txt` doesn't list, since that file is for frame 1800. Ten ranges are the clocks that
`field.ram_diff.txt` lists for this room. The other 16, two bytes each from `0x8013031E` to `0x80152D86`, look like the halfword
above: they lie 8 bytes apart in the models' data, and again 0x98 further on, in the copies. Each one's origin was not traced.

None of the values `func_801E5928` leaves unset reaches the screen or the save. Only `func_801E5D28` reads
them: `unkE`, `unk10`, `unk12` and `unk9` for types 0 and 1 alone (Squall and Zell, whose cases set all
four), and `unk18` times a column that is always 0 for Rinoa's type 2.

`func_800BD658` takes no arguments, so its callers can't pass the missing value either. The
baseline lists it once for each file that calls it: `bc_object11.c` and `bc_object12.c`
(`func_800BF168` and `func_800BF308`).

No text of the game takes `func_801E6018`'s unset path. All 425 tips texts on disc 1 were checked, whatever
the save says to show or hide: 10 of them hold number codes, 52 in all, and the function knows every one.
Only 0xC4 to 0xCF would be unknown to it.

The checker only sees such a local when it sits in an argument register, so there may be more.
The port needs each one to start from a known value. A macro that initialises a local in the
port and is empty for the PS1 would let the C say so; compiling the port's copies once with
`-Wmaybe-uninitialized` would list the rest.

Until then: the port reads whatever its compiler left there.

Answered: no defined form was found for any function in the table. On the listed path nothing writes the
register the value is read from, so any value adds an instruction. That includes the ones the baseline
calls "still to be tried": `func_80021B58`, `opHandler_ACTORMODE` and `func_8009F6EC`. The same goes for
`func_801E61B4` (`src/menu/menuext/menuext.c`), whose `output` is unset when `unk45` is above 4.

`gcc -Wmaybe-uninitialized -O2` on the sources (the effect and stage overlays weren't looked at) lists more.
In these the C does leave the local unset on some path:

| Function | Local | Path that leaves it unset |
|---|---|---|
| `GetMemoryCardStatus` (`src/peripherals/memcard.c`) | `chanId` | every path: it picks which retry counter is set to 2 |
| `func_80021C10` (`src/gf_curve.c`) | `curve`, `magicId`, `jValue`, `bonus` | a `kind` that isn't a stat |
| `func_8009CF38`, `func_8009DEF0`, `func_8009E110` (`src/battle/bc_object2.c`) | `dmg`, `s1`, `var_s1` | an attack type the `switch` doesn't list |
| `func_800A4B88` (`src/battle/bc_object3.c`) | `var_s0` | a count of 0 |
| `func_800DE0C0` (`src/battle/bc_object21.c`) | `candidates[3]` | three candidates and a random value of 32766 or 32767, which gives index 3 |
| `func_800B2224` (`src/battle/bc_object9.c`) | `ret` | a size of 0 |
| `func_8009AC9C` (`src/field/fe_object1.c`) | `bestIdx` | the point is in no triangle |
| `func_800A8DAC`, `func_800A97E4` (`src/field/fe_object1b.c`) | `ret` | most commands |
| `setupPlayerHand` (`src/tripletriad/be_object3.c`) | `node` | a card game where the hand is picked. The register has the only caller's context, whose counter is `arg0`; the port has a patch |
| `buildGradientFade` (`src/tripletriad/be_object3.c`) | `lvl` | a variant other than 2 to 4 |
| `func_800B1FD0` (`src/world/we_object6.c`) | `val` | no slots |
| `getAbilityNamePtr` (`src/menu/menujnc2/menujnc2.c`) | `result` | a type above 2 |

`chanId` was tried: passing `chan` changes the code. gcc names about 30 more functions, which nobody has
gone through. Some are false alarms, such as `func_800C02D4` (`src/battle/bc_object12.c`).

## R16. Calls that pass fewer arguments than the function takes

The callers have no prototype in scope, so the PS1 compiler accepts these, and the missing
arguments are leftover registers. Passing a value changes the output:

- `RunMenu` takes four arguments. `src/main.c` and `src/debug/debug.c` pass one, and
  `func_8009A60C` (`src/debug/debug_menu.c`) passes two.
- `sndCmd21(D_801EC2F8)` in `src/menu/menusav/menusav.c` passes one of two.
- `PrintDebugText` in `src/debug/debug.c` and `src/debug/debug_menu.c` is called with the text
  only; it hands three more arguments to `sprintf`, which these formats don't use.
- `func_800AB9B4` (`src/battle/bc_object6.c`) calls `func_800AA034` with four of its five. The fifth
  is never used, and the C, which matches, leaves it out too.

Answered in the port for one kind: about 40 effects call `effectDrawScriptStart` through a cast that
passes nothing (`((void (*)())func)()`), as `lib/particlestep.c` and `lib/spawn.c` do with a function
each, because the caller's own arguments are still in the registers. `port/tools/portify.py` makes those
calls pass the parameters of the function they are in.

Until then: the port's callers pass whatever is on their stack or in their registers. A patch in
`port/config/patches.txt` that passes 0 would make them defined.

Answered: none of these can pass the missing arguments and still match, since the original has no
instruction that sets them.

Six more functions have no prototype because a caller's argument count differs from theirs. All six are
harmless in the port, since both ABIs ignore arguments the function doesn't take:

| Function | Takes | Callers that differ |
|---|---|---|
| `func_800B1624` (`src/battle/bc_object9.c`) | 4 | `func_800A52E4` passes 1. The other three go to `func_800A6288`, which never reads them |
| `func_800381BC` (`src/283B0.c`) | none | `opHandler_REFRESHPARTY` passes `actor` |
| `func_80037240` (`src/gamestate.c`) | none | `opHandler_REST` passes `actor` |
| `sumItemQuantities` (`src/item.c`) | none | `opHandler_CARDGAME` passes `params` |
| `setupWorldMapView` (`src/world/we_object2.c`) | 3 | `WorldMain` passes a fourth, `&D_800C9828` |
| `resolveKernelPtr` (`src/game.c`) | 2 | `func_8009F040` passes a third, `&g_kernel` |

## R17. `func_8009D864` returns the -1 it compared against

`func_8009D864` (`src/world/we_object2.c`) is `void`, but its callers read `$v0`: the result of
`getDialogChoice` when the slot is active, and otherwise the -1 the function loaded to test the
slot. No C form that returns -1 was found that keeps the match
(`config/portability/void_returns.txt`).

Answered (commit c365fa9): it returns `s32`, `getDialogChoice`'s result or -1, and still matches.

## R18. Narrow types seen as `int`

- `applyButtonRemapTranslation` takes and returns `u16` (`include/peripherals/button_remap.h`).
  `src/field/fe_object1.c`, `src/tripletriad/be_object4.c` and `src/world/we_object3.c` declare it
  locally as `s32 (s32)`, because the real prototype makes the caller mask the argument and the
  result, which changes the output (`config/portability/narrow_args.txt`).
- Functions that return an 8 or 16 bit type are declared, or called with no prototype and so
  assumed, to return `int`: `getGfAvailabilityMask` (`include/gf.h`, `u16` in `src/gamestate.c`),
  `getDiscId` (`include/intro.h`, `s8` in `src/cdrom.c`), `getFieldTextSpeed`
  (`include/world/we_object1.h`, `u16` in `src/283B0.c`), and the calls with no prototype that
  `tools/portability/narrow_args.py` lists as IMPLICIT with a narrow return type.

On MIPS the callee widens the value in both directions. A compiler that leaves the upper bits of
a narrow argument or result undefined gives the caller garbage there.

Answered for the four functions named above: each now returns `s32`, narrowed inside the function, and
`applyButtonRemapTranslation` takes one. They have one declaration each, which every caller uses. The
same change should work for the calls with no prototype, one function at a time.

Answered for five more in the same way: `findPartySlot`, `findCharacterSlot`, `encodeCardFilename`,
`getRenderFlag` and `GetAutoRepeatedButtons`.

Two are still open. A prototype with their present types changes the output of the callers below, which
have none in scope, and the change above changes other code:

| Function | Narrow types | Callers without a prototype | What the change above breaks |
|---|---|---|---|
| `findBattlePartySlot` (`src/283B0.c`) | takes and returns `u8` | `opHandler_ADDPARTY`, `opHandler_SUBPARTY`, `opHandler_CHANGEPARTY`, `opHandler_ISPARTY`, `opHandler_SETPARTY2` | `func_800381BC` in its own file, which masks the argument and the result |
| `func_8009C8E0` (`src/world/we_object1.c`) | takes `u16` | `WorldMain`, which passes an `s16` | the function itself, which then uses other registers |

## R19. Enum size on the 3DS

`port/Makefile` builds the 3DS target with `arm-none-eabi-gcc` and no `-fno-short-enums`. If that
compiler makes an enum as small as its values allow, a struct field, global or parameter of an
enum type (`CharacterId`, `MagicId`, `BlendMode`, `CdReadStatus`, `GameVersion` and others) is one
byte there and four on the PS1, and every later offset in the struct moves. Nobody has checked
which default devkitARM uses.

Answered: it does make enums smaller, and it matters in one place. `BattleEntity.controlFlags`
(`include/battle.h`) was two bytes, so the fields after it moved and its bits 16 to 18, which the
battle uses, were lost. No other struct, global or array holds an enum. The game's files are now
built with `-fno-short-enums`, `port_prelude.h` stops the build if an enum isn't four bytes, and
every offset of `BattleEntity` is the PS1's. PSY-Z, libctru and the runtime keep the compiler's
default: the game passes them no enums.

Answered: it does make them small. Without the flag, `arm-none-eabi-gcc` 13.2 gives an enum of three values
one byte, and with `-fno-short-enums` four (Ubuntu's build was checked, not devkitARM's). So the game's
files need the flag. `DECOMP_CFLAGS` is a better place than `3ds_ARCH`, which the runtime also uses: libctru
is built with small enums.

## R20. The field font's glyph table is two bytes short

`g_fieldFontGlyphs` (`src/ovl/field_init/field_init_font.c`) starts with the first and last
character it covers, 0xE8 and 0xFF: 24 pairs of bytes, which `func_80098330` copies to
`D_8008369C`. The C array holds 23. The last pair, `0x5F, 0x65`, is the two-byte `bin` subsegment
that ends `field_init`'s file (`[0x990, bin]` in `config/ff8.yaml`), so the PS1 reads on into it
and the port read whatever followed its own array. Task C8's RAM comparison found it.

The port needs the array to hold all 24 pairs. The file is 0x992 bytes long, so a `.data`
section that ends there can't be padded to a multiple of four.

Answered: the pair is in the C array and the `bin` subsegment is gone. The linker doesn't pad the
last section, so the file still ends at 0x992.

## R21. The field's DrawSync callback is data

`FieldMain` passes `D_800982F0` to `DrawSyncCallback` (`src/field/fe_object1.c`). It is a
function of nine instructions that the split keeps as `.rodata` (`asm/field/data/2F0.rodata.s`):
it calls `VSync(1)` and stores the result in the word at `0x800D5EA8`, which nothing else
names. The port has no C for it, so the callback it registers points at MIPS code in `psx_ram`.

The port needs it split as a function, with C.

Answered: it is the first function of `src/field/fe_object1.c`, `func_800982F0`, and has C.

PSY-Z draws an ordering table at once and never calls a DrawSync callback, so the
word stays 0 in the port, which `port/scenarios/field.ram_diff.txt` lists. Nothing reads it.

## R22. A script word with no argument

`func_80037B7C` (`src/282EC.s`) splits a script word into an opcode and an argument. For a word
with no top byte it stores `$v1` as the argument without setting it: whatever the caller, the
field's script loop in `func_800BD9C4`, last had there. `src/282EC.c` gives 0 instead, as its
comment says. Some handlers keep the argument all the same: in the field of
`port/scenarios/field.txt` the third actor's script runs such a word in the first frame, and its
handler stores the argument in the actor's `field_0x1FC`, which is 0xFF on the PS1 and 0 in the
port (task C8's RAM comparison, `port/scenarios/field.ram_diff.txt`).

The port needs to know whether any handler's behaviour depends on that value, and if one does,
what `$v1` holds at the call: it is left by the handler that ran before, or by the code ahead of
the loop.

Until then: the port passes 0.

## R23. Four handwritten GTE functions in `we_object11`

`func_800C3278`, `func_800C3674`, `func_800C3714` and `func_800C3918` are handwritten assembly
inside `src/world/we_object11.c`'s `INCLUDE_ASM`s, marked `/* Handwritten function */` in their
`.s` files. They load vertices into the GTE, project them with `rtpt` and store the screen
positions and depths into arrays. They use the trapping `add`, `addi` and `sub`, which the
compiler never emits, so no C will match them, and `pick.py` never offers them.

The port needs C for each when the world fixture's trace (`agent/traces/host_world.txt`)
reaches them, not before. Each goes in as a guarded NON_MATCHING block, with the GTE reached
through the macros in `include/psxsdk/libgte.h` (`gte_ldv3`, `gte_rtpt`, `gte_stsxy3`, ...),
not a hand-written `.s` beside the C as in R2, and no new subsegment in `config/ff8.yaml`.
`equiv.py` compares what each GTE command is given, so it can check them;
`tools/emu/nonmatching.py` on the world fixture checks the projected output. The C can't trap
on overflow, which the original only does if a counter or pointer it adds to overflows.

Done: all four have C. So do the two matrix functions `func_800C3278` calls, `func_800C3B74` and
`func_800C3CE4`, and `func_800BF80C`, which draws the map's blocks when the player flies the
Ragnarok. `func_800C3278` keeps a loop counter in `$t9` over its calls to the two matrix functions,
which never write it, so `equiv.py` now keeps such registers for the original when the callee is
handwritten.

## R24. The battle stage's load address taken from a function's name

`func_800B6584` (`src/battle/bc_object10.c`) passes `func_8013E000` to `func_800C5304` as the
place to read the battle stage's file to, and `func_800BAE6C` sets `D_800F082C` to it as the
start of a buffer that reuses the stage's memory. Both use the address `0x8013E000`, not the
function: the stage's code lands there and the battle later calls it (`func_8013E000(0)` and so
on, R3 and R7). In the port the name is a native trampoline, so the read went into the program's
own code and the battle fixture crashed in the LZS unpacker under its first disc read.

The port needs a data name for the stage's load address that these two sites use, so a native
build can tell the address from the code that runs there.

The battle does the same with the effects' load addresses. `include/battle/bc_object10.h` declares
`func_801A0000` as a data buffer, and most of `bc_object10.c` reads the monsters' files from it.
`bc_object11.c` calls the same name as the loaded effect's entry (`FUNC_801A0000_ENTRY`), and passes
it, `func_801B0000` and `func_80190000` as addresses to load to or copy to.

Not solved yet: an effect linked at `0x80190000` is read to `0x801A0000`, and `func_800B3574` then
copies it to where it runs (`bc_object11.c`, two sites). The port relocates an overlay when it lands
at its load address, so it never sees that one arrive. No fixture reaches it.

Until then: `port/config/patches.txt` gives these sites `PSX_ADDR(0x8013E000)`,
`PSX_ADDR(0x80190000)`, `PSX_ADDR(0x801A0000)` and `PSX_ADDR(0x801B0000)`.

## R25. Handwritten functions on the port's path

`pick.py` never offers a function that is handwritten assembly (`handwritten()` in
`tools/agent/pick.py`), since no C will match it. That is right for matching, but a handwritten
function the port reaches blocks the port like any other function with no C. R2 and R23 are
the cases found so far.

The port needs `pick.py` to offer a handwritten function once it is on the port's path (in a
trace in `agent/traces/` or in the link's list), to the core lane's ladder, and only as a guarded
NON_MATCHING block, never as a matching attempt. The C has to do what the assembly does, not
copy how it does it:

- GTE code goes through the macros in `include/psxsdk/libgte.h`, in the same order of GTE
  operations, without the hand-made pipelining.
- A register used outside the calling convention, or a value passed in a way C can't say, gets
  a short comment, as in R22.
- The C can't trap on overflow where the original uses `add`, `addi` or `sub`; one line says so.
- `equiv.py` must agree, and `tools/emu/nonmatching.py` on the fixture that reaches the function
  checks the result in the game.

Handwritten functions off the port's path stay away from workers.

Until then: a person or a one-off session writes them, as for R2.

`func_800B3534` (`src/battle/bc_object9.c`) can't be written in C at all: it clears memory from its
argument up to the stack pointer. The battle calls it on `0x801A0000` before it loads an effect
there. The port replaces it (`port/config/overrides.txt`, `port/runtime/kernel.c`) and clears as far
as the PS1 does, whose stack pointer is `0x801FFEE0` in that call.

## R26. `func_800DCC08` leaves RGBC different

`func_800DCC08` (`src/battle/bc_object20.c`) draws six shaded triangles over a battle slot. The
original loads each triangle's three colours into the GTE's RGB0 to RGB2 with `mtc2` and runs
DPCT. Its C is a guarded NON_MATCHING block. It has to use `gte_ldrgb3`, the only Psy-Q macro that
loads those three registers, and that macro also loads RGBC (GTE data register 6) with the third
colour. Psy-Q has no macro that keeps or stores RGBC, so the C can't put the old value back. Two
things differ:

- In memory, only each POLY_G3's `pad1` and `pad2` bytes, which take the code byte that DPCT
  copies from RGBC. The GPU ignores them. The primitive's own code byte is set afterwards and
  is the same.
- RGBC itself is left holding the third colour after the function. A later GTE command that
  reads RGBC as a value without loading it first (NCCS, NCCT, NCDS, NCDT, CC, CDP, DPCS or
  DCPL) would see a different value.

`config/portability/equiv.txt` leaves register 6 out of `equiv.py`'s comparison for this
function only (`gte-ignore=6`). Every other check still runs, and `equiv.py` refuses the option
if the original itself writes RGBC or runs one of those commands.

A decision review scanned for code that could see the difference. In battle, only
`func_800DCC08` runs a command that reads RGBC without loading register 6 first. The SDK's
`Intpl`, `NormalColor` and `NormalColor3` do too, but nothing calls them. The effect overlays
that aren't split yet and the stage overlays weren't scanned.

The symptom to look for: objects in battle that are lit or coloured wrongly after this
function runs, in the port and not on the PS1. If that happens, there are two ways out: a
register macro outside the SDK that loads RGB0 to RGB2 with `mtc2` as the original does, or
checking that every GTE colour or lighting command that runs after it loads RGBC first.

## R27. The nightly battle check counts loading frames

The nightly check (`tools/nightly.py`, `config/nightly.yaml`) plays the battle fixture with the
original code and with all the NON_MATCHING C swapped in, and compares the two at the 2000th and
3000th call of `func_800B26B8`, the battle's frame function. While the battle loads, that
function runs many times a vblank, so how many frames go by before the stage shows depends on how
many cycles each frame takes. Two NON_MATCHING functions take a different number of cycles from
the asm while computing the same thing, and each moves the end of loading by one frame:

- `func_800C675C` (`src/battle/bc_object14.c`). The asm multiplies the buffer index by 0x1C000
  or 0x24000 with `mult`, and gcc turns the same multiply in the C into shifts. Everything else
  is the same instruction for instruction. With it swapped, the stage shows one frame later.
  The asm moved to another address runs exactly like the original.
- `func_800DCC08` (`src/battle/bc_object20.c`). With it swapped, the stage shows one frame
  earlier.

With all 46 NON_MATCHING functions the battle runs swapped together, the stage shows one frame
earlier, so frames 2000 and 3000 are one frame apart from the original's and the whole screen
differs. Compared one frame apart (swapped 1999 and 2999 against original 2000 and 3000),
both screenshots are identical. Counting frames with `func_800BAEE8` instead, which the frame
function calls only once the stage shows, its frames 25 and 1025 land on the same vblanks
(2355 and 6356) as the frame function's 2000 and 3000, and both screenshots are identical with
all 46 swapped. R26's RGBC difference doesn't show in this fixture.

RAM still differs at those frames, by 28 KB and 69 KB. Almost all of it is the double buffering:
`D_800E3F78` flips on every frame, loading frames included, so one extra frame swaps which half of
`D_80106000` (two 0x1C000-byte display-list buffers) and which of the ordering tables
`D_800F1BE8` and `D_800F606C` is in use. The same bytes are there, in the other half. A few
hundred bytes in `g_animCurveFadeIn`, `D_80063388` and `D_801E8000` differ too.

Until this is answered: `emu-battle-screens` and `emu-battle-ram` report a difference whenever a
NON_MATCHING function in the battle's per-frame path takes a different number of cycles, and so
can't find a real one. Two ways out, both for the owner of the nightly check to choose: count the
battle's frames from when the stage shows (`mark: func_800BAEE8`, `frames: [25, 1025]`), and
for the RAM check either compare the two halves of each double buffer crosswise or list
`D_80106000`, `D_800F1BE8` and `D_800F606C` under `ignore`.

Answered for the screenshots, by the owner's decision of 23 December 2026: the check counts
`func_800BAEE8`'s frames, 25 and 1025. `config/nightly.yaml` is all that changed. With all 129
functions that can be swapped in (44 of them run in the battle), both screenshots are identical. At
the old frames, the same functions give 44,064 and 4,228 pixels of difference. A deliberate break is
still caught: moving the screen's centre one pixel in `func_800C675C`'s C changes 38,883 and 36,881
pixels of the 69,120. Frame 25 is on vblank 2355 in both runs, and frame 1025 on 6356 with the
original code and 6357 with the C.

`emu-battle-ram` still differs, by 28,320 and 69,676 bytes, and so can't show a new difference yet.
Nothing was added to `ignore`. `D_800E3F78` is 0 in one run and 1 in the other at both frames, as
above, so the two runs use opposite halves of the double buffers, which hold 27,784 and 67,968
of those bytes. Compared crosswise, with pointers into the other half taken as equal, the halves
agree but for 176 bytes of old data that sit in the same half in both runs, and 4 words at frame 25
and 3 at frame 1025 that nobody has traced. Outside the double buffers, 536 and 1,708 bytes
differ, most of them in `g_animCurveFadeIn`, `D_801E8000`, `D_80063388` and `D_800FB458`. Nobody has
traced those either. Comparing the halves crosswise in the RAM check is still open.

## R28. Primitives in arrays the C defines

`src/world/we_object4.c` defines the world map's strip primitives as `static` arrays (`D_800D3510`
to `D_800D42D0`). The port puts what the C defines in its own data (R9), but primitives are linked
by 24-bit offsets into `psx_ram`, so no link could reach these: the links between them, and from
the ordering table to them, pointed at unrelated memory. Task C8's comparison of the world map
showed the PS1 building 1,600 bytes of primitives that the port's `psx_ram` didn't have.
`gen_link.py`'s report doesn't list them, since it only knows the global objects.

The port needs any array of primitives, ordering tables or draw environments to be declared
`extern` and named in the symbols file, or a macro in place of `static` that the port can
redefine.

Answered: they are declared `extern` in `we_object4.c`, and the split's `world_bss` holds them, so the port
places them in `psx_ram` like other data. No other array of these types is `static` outside the effect
overlays.

## R29. The battle stages' own code

Each battle stage (`battle/stage/a0stg000.x` to `a0stg162.x`) is an overlay that loads at
`0x8013E000`, with code at its start and its model and textures after that. The battle calls it
at `func_8013E000` (R3, R24): with 0 and 1 while it loads, 2 to get the stage's object, and 3
from `bc_object12.c`. No stage was in `config/ff8.yaml`, so none had C, and the port stops there:
`port/scenarios/battle.txt`, which uses stage 6, says `the game called func_8013E000, which has
no C yet`. With `--continue-missing` the battle runs on without a stage and never shows a frame.
`agent/traces/host_battle.txt` doesn't show it, because `host_trace.py` leaves out a name that is
in no binary, so the trace has looked finished.

The code is small and mostly the same: 1,420 bytes in stage 6, in a handful of functions. With the
addresses masked out, the 163 stages have 15 versions of it, and two versions cover 139 of them.

The port needs the stages split as overlays, with C for their code, stage 6 first.

Answered: all 163 stages are split and have C. All but stage 142 build on stage 6's code, which is in
`include/stage/stage_code.h`. What differs is in the files in `src/stage/`, each used by one or more
stages: a constant, and in some a function or two of their own. Each stage's symbols file gives where the
functions and the stage's data are. The port loads whichever stage is read into a slot of its own.

Stage 142 has code of its own in `src/stage/stage_142.c`. Effect 076, which plays the
sound-only stream, calls two of its functions.

## R30. Functions that end without returning their value

Some matched C functions are declared to return a value and end without a `return`. On the PS1
the caller still gets whatever the last call left in `$v0`, so the C matches. Another compiler
leaves nothing useful there: the field's menu crashed on its first frame because
`func_801F6358` (`src/menu/menumain/menumain2b.c`) lost the display list pointer that its last
call returns. That one is fixed and still matches. `gcc -Wreturn-type` finds 36 more in the main,
field, world, battle and menu sources (the effect overlays weren't looked at):

- `src/battle/`: `func_8009B270`, `func_8009B390` (`bc_object1`), `func_8009BB98` (`bc_object2`),
  `func_800A7080`, `func_800A774C`, `func_800A8B7C`, `func_800A9370` (`bc_object4`),
  `func_800AA71C`, `func_800AA768`, `func_800AA840`, `func_800AA88C`, `func_800AA980`,
  `func_800AA9C8`, `func_800AAA10` (`bc_object5`), `func_800AE6F8` (`bc_object6`),
  `func_800B00E8` (`bc_object8`), `func_800B0F9C`, `func_800B1050` (`bc_object9`),
  `func_800BB084`, `func_800BEFD0` (`bc_object11`), `func_800BF0E8`,
  `func_800C07B4` (`bc_object12`), `func_800C372C` (`bc_object13`).

  Answered: `func_8009B270`, `func_8009B390`, `func_8009BB98`, `func_800A7080`, `func_800AA71C`,
  `func_800AA768`, `func_800AA840`, `func_800AA980`, `func_800AA9C8`, `func_800AAA10`, `func_800AE6F8`,
  `func_800B00E8` and `func_800BF0E8` now return what the PS1 leaves in `$v0`. The first two are still unset when
  their count is 0, which no caller passes.
  No matching form was found for the rest. `func_800A774C`: nothing sets `$v0` on that path.
  `func_800A9370`: a character id above 10. `func_800AA88C`: a comparison other than 0 or 3.
  `func_800B0F9C`, `func_800B1050`: `0x30` set in the target info. `func_800BB084`: the queue is full.
  `func_800BEFD0`: a state above 2. `func_800C372C`: cases 0x12 and 0x14 and unlisted values.
  `func_800A8B7C` and `func_800C07B4` cover every value, so they never get to their end.

- `src/world/`: `func_8009AEE4`, `func_8009B358` (`we_object1`), `func_800AC0A0` (`we_object5`),
  `func_800BB150` (`we_object9`), `func_800BD998`, `func_800BDEF4`, `func_800BE7FC`,
  `func_800BEED4` (`we_object10`).

  Answered for `func_800BD998`, which now returns its 0x31. No caller uses a value from the other
  seven, and both a `void` return type and a written-out value change their code, so they stay as
  they are.

- `src/field/`: `func_800A9434` (`fe_object1b`).

  Its callers ignore the value, and making it `void` changes its code, so it stays as it is.

- `src/menu/`: `func_801F0994` (`menumain2`), `func_801E688C` (`menutips`).

  Answered for `func_801E688C`, which now returns 0 without a Boko. No caller uses a value from
  `func_801F0994`, and making it `void` changes the code of a caller in `entity_naming.c`.

- `src/ui/`: `setDialogBrightness`, `getDialogChoice` (`dialog`).

  Answered: `getDialogChoice` never got to its end, and now has a `return` there. No caller uses a
  value from `setDialogBrightness`, but making it `void` changes the code of `opHandler_MESMODE`, so
  it stays as it is.

Each needs `return` in front of the call or value it leaves in `$v0`, or a `void` return type if no
caller reads one.

`func_800BD434` was another lost `return`, and stopped every action in the battle. It matches with it.

In these the caller reads the value, and on the PS1 it is always the same:

| Function | Path | Value |
|---|---|---|
| `func_8009B390` (`src/battle/bc_object1.c`) | no free entry | 0 |
| `func_800AE6F8` (`src/battle/bc_object6.c`) | no party member has the flag | 0 |
| `func_800A7080` (`src/battle/bc_object4.c`) | an argument above 255 | 0 |
| `func_800A774C` (`src/battle/bc_object4.c`) | an argument of 0 | 1, from its one caller |
| `func_800BD998` (`src/world/we_object10.c`) | any other map id | 0x31 |
| `func_800A3C9C` (`src/world/we_object3.c`) | the Ragnarok landing or taking off | 0x2BE8, from `$s1` |

In the rest, the path is one no caller has been seen to take (a `switch` with no `default`), or
nothing reads the value.

The last one does return, but a local it never set on that path.

Until then: `port/config/patches.txt` adds the values the C can't return.

## R31. A division by zero the PS1 allows

`func_800D1A20` (`src/battle/bc_object17.c`) works out the width of each ATB gauge as
`currentAtb * 48 / maxAtb`, and `maxAtb` is still 0 in the battle's first frames. The PS1's `div`
doesn't trap: it leaves -1, or 1 when the number divided is negative. A native division stops the
program on x86 and gives 0 on ARM.

The same happens in the field: `func_800A39D8` (particles, `fe_object1_2b.c`), `opHandler_MACCEL`
(`fe_object7.c`) and `func_800A0EB8` (`fe_object1.c`) divide by zero in six of disc 1's fields.

Answered in the port: its runtime gives every division the PS1's result, so the C needs no macro
(`port/runtime/host/divide.c` handles x86's signal, `port/runtime/3ds/divide.c` stands in for libgcc's
division by zero).

## R32. Loops that wait for an interrupt

These loops do nothing until the vblank handler changes the variable they test:

| Loop | Waits for |
|---|---|
| `src/battle/bc_object1.c` | `g_renderMode` to be `RENDER_IDLE` |
| `src/field/fe_object1.c`, two loops | `g_fadeMode` to be 0, `g_renderMode` to leave `RENDER_BATTLE_RESULTS` |
| `src/world/we_object0.c` | `g_renderMode` to leave `RENDER_BATTLE_RESULTS` |
| `src/debug/debug.c` | `g_renderMode` to be 0 |
| `func_800D0714` (`src/battle/bc_object17.c`) | `func_800CF3FC` to return `NULL` |

The port has no interrupts: the handler runs from `VSync()`, so none of them would end.

The port needs a macro in such a loop's body that is empty for the PS1 and waits in the port.

Answered: `PSX_WAIT_INTERRUPT()` (`include/common.h`) is that macro, and each of these loops has it, as
do two in `src/main.c` and the battle's pause loop. The port defines it as `VSync(0)`. A new loop like these
shows as a program that hangs.

## R33. `VectorNormal`'s return value

`include/psxsdk/libgte.h` declares `VectorNormal` as returning `s32`, and `src/battle/bc_object15.c`
uses it: the original leaves the squared length of the vector in `$v0`. PSY-Z's returns nothing, so
in the port the result was whatever the register held, and `D_800F02F0` came out wrong. PSY-Z needs
to return it too.

Until then: the port calls its own `port_VectorNormal` (`port/sdk/psyq.c`).

## R34. An argument nobody sets

`func_800B4AA0` (`src/world/we_object7.c`) gets the player on and off vehicles. When the player rides
Balamb Garden, the original passes `$s5` as the first argument of `func_800A2D50` without ever
setting it (`0x800B5440`). C has to pass something, so `equiv.py` can't agree with any C, and the
function has none in `src/`. `func_800ACF84` (`src/battle/bc_object6.c`) has the same problem.

What the original passes can be traced here. The only caller is `WorldMain`, whose `$s5` holds the
address of `D_800D2278` at that point. `func_800A2D50`, and the two functions it hands the value to
(`ConvertVehicleIdToModelId` and `func_800B21EC`), only compare it with vehicle codes, some of them
in its low 16 bits. Neither the address (low half 0x2278) nor -1 passes any of those tests, so -1
does the same.

Answered for `func_800B4AA0`: its C is a guarded NON_MATCHING block that passes -1. `equiv.py` has an
option for this, `undefined-arg=REG`, the counterpart of `undefined-return=REG`: it leaves out a call
argument only where the original passes that register's starting value, and only in that one call. The
owner approved `undefined-arg=s5` for this function on 2026-12-23.

## R35. The effects between NEW GAME and the end of the Dollet mission

**The Guardian Forces (26 December 2026):** Quezacotl (116), Shiva (185) and Ifrit (201) play to their end, on the host and in
Azahar, and look like the PS1 game. The other effects here are free to take. The new C
of these three also fits other effects: Quezacotl's `func_801985E0` is the same function as 276's `func_801A48BC`, and most of
Ifrit's have copies in the overlays that share his engine (201 to 270).

The owner wants to show this stretch in late January 2027 (Phase E of `docs/port-plan.md`). It has 57 battles: 10 on the world
map around Balamb, and the ones that the rooms and their scripts start in the Fire Cavern, the training centre and
Dollet. The effects that can show there, by the monsters' abilities and what the player can have by then,
all have their C now. These play to their end since 28 December 2026 and look like the PS1's: 5, 13, 19, 33, 40, 71, 183, 184, 212
and 273, and since the 29th Seifer's 200 (#598) and Zell's 274 (#601). Sleep (145), 153 and 169 have all their C since #562, #551 and #571.

A route from NEW GAME to the comm tower, played as in `port/scenarios/`, showed the summons, 11, 13, 18, 110 and 154 of these.
With monsters of a higher level, 14 and 102 to 105 can show too. Siren (95: 179),
who can be drawn from Elvoret, can only be summoned at the very end of the stretch.

**The two bosses at Dollet (27 December 2026):** Elvoret and the robot are done. 110, 18, 276, 10 and 26 play to their end and look like
the PS1 game. Before starting on another effect, look for its functions among the ones that have C: most of 18 was Ifrit's code
with other addresses, and two of 110 were effect 213's.

**The monsters' attacks and magic (27 December 2026):** 234, 154, 179, 180, 235, 152, 168, 113, 32, 106, 111 and 148 play to their end
and look like the PS1 game, and so do Fira (142), Firaga (143), Regen (147) and the Gatling Gun (150). They were compared in place
of another attack, mostly in battle 40, where the target is in full view.

These already play to their end: Fire (2), Thunder (3), Cure (1), Cura (25), Esuna (24), Blind (121) and Silence (122), and
28, 51, 57, 109 and 120, and the Guardian Forces Quezacotl (116), Shiva (185) and Ifrit (201). Blizzard (144) does too, and looks like the PS1 game.

## R36. `SquareRoot0` of a negative number

Found on 25 December 2026 in the 3DS program's log, for track battles. `func_8009A0E8` squares a distance in a field, and in 32
bits the sum overflows when the two are far apart. In `newgame.route` `JOIN`, which brings the party back to its leader, does that
four times: twice after the log names room 232, and once each after 172 and 159.

The PS1's `SquareRoot0` doesn't check for it. It reads its table (`0x8005760C`) at an index below 0, so it gets the data in front of
the table. PSY-Z logs two warnings and wraps the index into the table instead:

| Number | Index | On the PS1 | In the port |
|---|---|---|---|
| -793136875 | -254 | 15304 | 28524 |
| -1390334863 | -147 | 32112 | 42760 |

The PS1's column is worked out from the asm and the data in `SLUS_008.92`, not seen in the emulator. `func_8009A0E8` divides by the
root to get an angle, so the angle differs too. What that changes on the screen hasn't been looked at. The runtime could do it the PS1's
way by reading the table from `psx_ram`, which has main's data. PSY-Z can't, since what lies in front of the table is the game's own.

Answered in the port on 26 December 2026: `port_SquareRoot0` (`port/sdk/psyq.c`) does what the asm does for a negative number, reading
main's own data in `psx_ram`. In front of the square root table is the end of the sine table, which nothing changes. It gives the PS1's
column for both numbers.

## R37. The longest single pictures at Dollet

Found on 26 December 2026, for track speed, in Azahar with the 3DS program of `e5e0543`: `dollet.route` from `exit 340` on,
and `tower.route`, each from a save. The times are the "worst" of `perf.c`'s lines, in ms, split as there. None of these was
traced, or compared with a build without the room's map.

| Where | Route line, vblank | Time | The game's part | Drawing | Showing |
|---|---|---|---|---|---|
| Room 123, as the field loads after the world map | `tower.route`, `field 123`, before 88796 | 371.0 | 370.5 | 0.1 | 0.4 |
| The menu opened at the save point in room 309, soon after `menusav.ovl` loads | `dollet.route`, after `tap circle`, 52007 | 306.9 | 306.5 | 0.0 | 0.4 |
| The world map, as it loads after a battle, twice | `tower.route`, among the `go` lines, after 95971 and 98410 | 302.3, 302.2 | 301.2 | 0.7 | 0.4 |
| The battle that starts in room 321, on stage 1 | `tower.route`, before 67674 | 164.3 | 156.0 | 0.2 | 8.0 |

All of them come where something loads or starts. Other battles began with some 160 ms too, and the movie in room 323 with
174.5. The first three have no `long picture` line of their own in the log, only the five-second line, and why wasn't looked at. So
don't search for the longest by `long picture` alone. Over five seconds no room took more than 24.7 ms a picture of its 33.

Answered: most of it is the disc, where the game does nothing but wait for a file, as on the PS1. The first three had no line because the
log only looked at whole pictures, and a load shows none for longer than a quarter of a second. It has a `long wait` line for
those now, and both lines say how much was waiting for the disc. In Azahar, started from fixtures:

| Load | Time | Of it, waiting for the disc |
|---|---|---|
| The world map after a battle | 302.8 ms | 265.6 |
| The world map from a room | 111.2 | 73.2 |
| Room 145, its longest wait | 183.4 | 160.6 |
| Room 309, its longest wait | 177.2 and 175.0 in two runs | 161.4 and 159.3 |
| Room 123, its longest wait | 101.8 | 91.9 |
| A battle on stage 6 | 159.3 | 122.7 |

What is left after the disc is 10 to 38 ms, for unpacking and setting up. The game polls for the file in a loop without VSync in these
places, so nothing on the screen is held up that would move on the PS1. Not started again: room 123 after the world map.

The menu at the save point was something else: the save itself. PSY-Z looked at the SD card four times for each file it opened, and a save
opens its file four times. In Azahar the game stood still for 258 to 336 ms while it wrote a save, with nothing of it for the disc. PSY-Z
opens with one look now (jamescoward/psyz#60), which leaves 93 to 140 ms. The list of saves
took 430 ms to open with 15 saves on the card, as PSY-Z looked each up for its size. It takes 69 now (jamescoward/psyz#61). A console's SD card hasn't been measured.

## R38. White blocks in a battle after Quezacotl's effect has stopped

Found on 26 December 2026 with `817b48e`, on the host and in the 3DS program in Azahar. Quezacotl's effect (116) stops at
`e116_func_801964F4`, which has no C. For the rest of that battle, parts of other effects are solid white or striped squares, where
there should be a soft shape on nothing.

**Solved on the same day.** Attacks, Draw and small spells share one page of pictures, file `0xA3`. Some 140 effects put their own over
it and read the shared one again at their end, with `func_800B2FF8`. An effect that stops early never gets there, whichever it is. The port
now does it for such an effect, once the effect's own last read is over, and the battle waits for it (`port_effect_textures` in
`port/config/patches.txt`). With the fixture below, and 116 still stopping, dust, hits, slashes and Fire look right afterwards.

**On the host**, with this fixture and the lower screen's layout as it is:

```
kind=battle
battle=29
buffer=1
kit=1
party1=3
party2=1
seed=5
```

1. An attack by Zell: the dust at his feet and around the hit is soft. Draw, and the monster's Thunder (3), look right too.
2. GF by Squall, who has Quezacotl. The log says `effect: number 116 loads`, then `it calls e116_func_801964F4, which has no C yet,
   and ends there`.
3. Attacks again: Zell's and Squall's dust is now white squares, some of them striped, and so is the hit. The monster's Fire (2), which has all its C,
   begins as a light blue and white block.

**In the 3DS program**, from a save on the world map outside Balamb Garden (where `newgame.route` ends), with Quezacotl junctioned to
Quistis and Shiva to Squall: a battle with two Fastitocalon on the beach. What loaded, from the log:

| Effect | Where | How it looked |
|---|---|---|
| 15, Draw | slot 1, `0x801A0000` | right |
| 116, Quezacotl | slot 1, `0x80190000`; it was read to `0x801A0000` first and not relocated there | right until it stops |
| none, Squall's attack | | white squares where he runs and hits, one in orange and white as large as he is |
| 15, Draw | slot 1, `0x801A0000` | the light is a striped white square, twice as high as Quistis |
| 144, Blizzard | slot 1, `0x801A0000`; it stops too, at `e144_func_801A1698` | the same, smaller |

Shiva's effect (185) stops at `e185_func_80193764`. Whether it leaves the same behind wasn't seen: that battle ended with it.

**Found on 30 December 2026, one picture of the same kind.** The owner saw flashes and flicker in Quezacotl's and Shiva's summons on a New 2DS
XL. Every picture of both was compared with the PS1 (`effect_compare.py --film --summon 116 185`), on the host and in Azahar. The white
flashes and the quick changes between bright and dark are the PS1's own, in the same frames. One picture wasn't: just before the lightning
hits the ground (frame 306), pale shapes of dust lay over the blue streaks. At that point the effect starts to read its next pictures while the current
frame's list still needs the old ones. The PS1's drive needs longer than that frame. The host's read was over at once, and the new pictures
came too early. Now a read that an effect starts takes at least as many frames as on the PS1 (`too_soon` in `port/runtime/load.c`). Played in
Azahar as a person plays, with reads in the background, it didn't show even before that. A console, whose timing is its own, wasn't tried.

**And a stray spike in the lightning.** In one build of the host a long blue line crossed the picture for one frame (171), and the one before
it had none. Lightning is a chain of strips, and each needs the direction of the one before. When the chain's first point is behind the
camera, or in the same place as the second, the original never sets the first direction and uses what is on the stack. In the port that is
something else in each build. Now the last chain's direction stays (`port/config/patches.txt`), which is most likely what the PS1 has too: the
frames that differed between builds are closer to the PS1's or as close, but for three that are off by three pixels more at most. The same code
is in effects 128, 129, 138, 275, 276, 279 and 317, which have the same patch.

## R39. `func_801B0E04` of effect 18, Elvoret's death

Found on 27 December 2026. The effect calls it at its start, and it is the last of its functions that the port needs C for. It is the
same code as Ifrit's `func_8019CEF4`: it calls `func_801B1050` with nothing set in `$a0`. That function returns its argument
only when `D_801DF300` isn't 0, and `func_801B0E04` has just checked that it is. So the value never matters.

With `s32 func_801B1050(s32 arg0)`, which matches, no C for `func_801B0E04` can leave the argument unset, and `equiv.py` rightly says
that a 0 there isn't what the original passes. Without the argument, as in Ifrit's `func_8019D140`, both match, but the
portability checks report the unset result. For Ifrit the owner accepted that in `config/portability/arg_check.txt`.

For now `src/` keeps the asm, and `port/config/patches.txt` has the C for the port, with a 0. **For the owner:** may effect 18 have the
same two lines in `arg_check.txt` as effect 201? Then the function matches and the patch goes. `func_801A22E8` is left
in effect 18 too. Nothing calls it, and it writes through a register that it never sets.

All effects that share the summons' engine have this function. In each that has the rest of its C, the port gets it from one
template in `port/config/patches.txt` (`%leftover_a0`), with a line of names for the effect.

## R40. GTE sequences and calls of effects that wait for the owner

Found on 27 and 28 December 2026, for track battles. Three effects are held back by a rule that only the owner can change, and one
has guarded C where a match is within reach.

- **`func_800C7134`'s fourth argument.** `arg_check` thinks that function reads `$a3` before setting it, which is a false positive. Eight
  files that call it have a line for that in `config/portability/arg_check.txt`. `effect_153.c` (#551) and `effect_169.c` (#571) each
  need the same line. The effects play to their end with it.
- **Sleep (145).** Its last two functions match with six new macros, listed in #562. They need the owner's leave in `AGENTS.md` and in
  `tools/agent/lint.py`. The loop in `gte_func_801A119C_rt` is in effect 169 too, whose `func_801A2120` has guarded C until then.
- **Meltdown (148).** `func_801A079C` and `func_801A28CC` match with two more macros: one stores `MAC1 << 12` as a word (`mfc2`, `nop`,
  `sll`, `sw`), the other moves IR1 to IR3 into TRX to TRZ. `func_801A2D10` uses the second one, and doesn't match yet for another
  reason. All three have guarded C that `equiv.py` agrees with, so the port doesn't wait for this.

## R40. The effects of disc 2

The test player went through disc 2, from Laguna's dream in Winhill to Edea in Galbadia Garden, in the night of 27 December 2026
(`docs/port-plan.md`, Phase E item 5). These effects showed there and stopped at a function with no C. The battles go on without
them. They stand in the order in which the story meets them first. The second column has the functions
with no C on 28 December, counted over all files of the effect.

| Shown by | Effect: functions with no C |
|---|---|
| The soldiers in the missile base (fields 764 to 769) | 31: 7, 49: 20, 104: 5, 105: 5. 43, 48, 102 and 103 have all their C since 29 December |
| The missile base's last fight, the tank BGH251F2 (field 776) | None. 241 to 248 have the C that the port needs since 30 December |
| Zell's and Selphie's limit breaks | None. 188 and 274 have all their C since 29 December |
| The fights in Balamb Garden (fields 162, 224, 225 and 230) | None. 325 has all its C since 29 December |
| The shelter under Balamb Garden (fields 199 and 205), the second with its two Oilboyles | 137: 10, 139: 2 |
| Master NORG (field 189) | 22: 16, 23: 8. 103 has all its C since 29 December |
| Fishermans Horizon (fields 626 and 629), the soldiers and the tank in its last form | None. 190 and 298 have all their C since 29 December, and 249 what the port needs since the 30th |
| Raijin and Fujin in Balamb (field 109) | None. 322 has all its C since 29 December |
| The soldiers in the battle of the two Gardens (fields 185 and 233) | None. 107 has all its C since 29 December |
| Edea with Seifer in the master's room and the hall of Galbadia Garden (fields 715 and 688) | 14: 16, 104: 5. 102, 207 and 251 have all their C since 29 December |

Phoenix Down (5), Elixir (58), Shell (33), Protect (32), Sleep (145), 71, 106, 111, 123, 129 and 148 showed there, too, and have all their C since.

**Copies.** Most of what the effects of the summons' engine (6, 18, 75, 77 and 201 to 270) lack is the same code as in 18, 201 and 235, with
other addresses. For 34 of them the C is already on the branch `claude/port-battles-copies`: 6, 75, 77, 205, 208, 211, 220, 222, 223,
228, 230 to 233, 236 to 240, 252, 256 to 258, 261 to 270 and 331. All of them match. What is left there:

- The function with the leftover `$a0` (#604, the owner's decision). Without it an effect stops within its first pictures.
- `equiv.py` disagrees in one or two trials for 17 functions: the one with 205 instructions (240's `func_801A3DD8`) in 77, 208, 211,
  240, 261, 264 and 266 to 270 and `func_80195464` in 6, the large mesh function in 75, 220, 261 and 270, and `func_80198DA4` in 6. For the
  mesh function of 220 it is the check itself, which reads the compiled C at 0x80600000 as data. The others weren't looked into.
- Plain lines in `equiv.txt` for the functions with weak evidence.
- One or two functions without a copy: `func_80198744` in 6, `func_801AE21C` in 223, `func_801AAA3C` in 77, `func_801A5AD8` in 261 and
  `func_801A430C` in 262, which are the same.
- A look at each in the port next to the PS1.

68 is most of Scan (40) again: 62 of its 66 functions. All 20 of 35 are the same as functions that have C.

## What the port should do with the unset values (R14, R15, R16, R30)

For each function that no defined C matches: whether the unset value can be used, from reading its callers,
and what a patch in `port/config/patches.txt` should give it. The padding copies in R15 aren't here.

These matter: the value is used, and a wrong one crashes or misbehaves. Each has a patch.

| Function | What the PS1 has there | Patch |
|---|---|---|
| `func_800A774C` | R30: 1, from its caller | returns 1 |
| `GetMemoryCardStatus` | the right card: its only caller, `CheckAndPrepareMemoryCard`, keeps the card in `$s1` | passes `chan` to both calls |
| `sndCmd21(D_801EC2F8)` in `menusav.c` | the button repeats `func_801F0DC0` returned last that frame, so 0 unless one fires. The argument is a mask of tracks to stop, and 0 stops the ones the handle names | passes 0 |
| `func_8009AC9C` | the triangle the last call found, still in the same stack slot. The trail loops use it as an index into `g_fieldWalkmeshVerts` | `bestIdx` is `static`, so it keeps the last triangle, and starts at 0 |
| `func_800BB084` | the queue's own address, `D_800F1468`, when 32 images are queued. `func_800B9518` reads the next TIM through it | returns `(Tim *)D_800F1468` |
| `func_800B6764` | for command 1001, `handler` is 0x3E9, and storing a word at 0x3F9 is an unaligned write, which stops the PS1. So no working battle sends it | returns 8 before the writes |
| `func_800B8A98` | never unset: every caller has just read the entry it removes, so there is one | returns 0, which `func_800B8838` takes as no entry |

`func_8009AC9C` was watched in the emulator, in field 145 made to lay the player's trail as if arriving from
another field. All 63 points were in a triangle. With ten of them moved off the mesh, each returned the last
triangle found. With all of them moved, each returned 960, which was in the slot from before; the port has 0 there,
since that can't be out of range. The others were traced in the asm. No fixture takes any of these paths.

These could be used, but nobody has seen the path taken. A patch is cheap and keeps the value the same on
every run. The PS1's own value is known only where it says so:

| Function | Patch |
|---|---|
| `func_800C372C` | 0 for a value that isn't listed, and `0x800C3984` for 0x12 and 0x14, both as on the PS1 |
| `func_800AA88C` | return 3, as on the PS1 |
| `func_800B0F9C`, `func_800B1050` | return 32, as on the PS1 |
| `func_800BD658` | start `slotIndex` at 0: it picks a battle slot to read and write |
| `func_80021B58` | use the character's `weaponId`, as when the party isn't locked: it indexes the kernel's weapons |
| `func_8009F6EC` | `target = D_800C9730` in the first block and `target = D_800D2390.tail.vx` in the pitch block, so the camera stays put |
| `func_801E61B4` | `input = 0` and `output = 100`, which returns 0 |
| `opHandler_ACTORMODE` | for a mode above 3, `a1_val = 0`, which `func_800A97E4` ignores. `a2_val` isn't read for modes 2 and 3 |
| `func_800B1FD0` | start `val` at 0: it becomes the map id |
| `func_800A4B88` | start `var_s0` at 0 |
| `func_800D674C` in `func_800D4294` | pass 0: the callee stores it in `D_801032A0.unk04.byte.unk07`, which no C reads by that name |

These need nothing. The path is never taken, or nothing reads the value:

- `func_8009EF64`: `func_800A7C64` only stores 0 to 2 in `unk46`.
- `func_800A7D8C`, `func_80021C10`, `func_8009CF38`, `func_8009DEF0`, `func_8009E110`: every call passes a listed constant.
- `func_800C8E54`: every place in `bc_object15.c` that fills in `unkE` stores 1 to 4.
- `func_80036C74`: a full party of three different members has at least two that aren't character 0.
- `func_800B2224`: its caller returns first when the size is 0.
- `buildGradientFade`: `g_gradFadeCallbacks` only has it for variants 3 and 4.
- `getAbilityNamePtr`: `unk56` is only set to 0, 1 or 2 in `menujnc2.c`.
- `func_800A9370`: character ids stop at 10. `func_800BEFD0`: its states stop at 2.
- `func_800A8DAC`, `func_800A97E4`: no caller uses the result of a command that leaves it unset.
- `RunMenu`: only its second argument is read, and only for the main menu (and ids not in `MenuId`),
  `MENU_PARTY_JUNCTION`, `MENU_PET_SHOP` and `MENU_JUNCTION_TUTORIAL`. The calls that leave it out ask for a naming screen or the title.
- `PrintDebugText`: the formats don't use the extra arguments.
- `func_800AA034`: it never reads its fifth argument.
