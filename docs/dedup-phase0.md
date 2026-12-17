# Duplicate functions across binaries (Phase 0)

`tools/dedup/fingerprint.py` groups functions whose code is the same in every
binary once symbol addresses are taken out. A group's members can share one C
body. This report holds the counts from a run on 2026-11-29 against `main` at
398b015, with every effect overlay split. Group ids are the ones in
`build/dedup/groups.json` from that run (biggest group first).

## How the groups are made

Each function's splat `.s` is normalised: address and byte comments go, opcodes,
registers and immediates stay, a symbol becomes its kind (`CALL`, `DATA`, `JTBL`)
with its `%hi`/`%lo` marker and offset, a branch to a local label becomes its
offset from the function's start, and a jump table becomes its list of label
offsets. Functions with the same text form a group. The groups are then refined
until they stop changing: two functions stay together only if each of their
calls goes to callees in the same group. Data references don't have to agree.

Tiers follow `tools/agent/pick.py`: `field` is field and field_init, `menu` is
the 17 menu overlays, `other` is intro, tripletriad, debug and movie.

Not covered: functions in hand-written asm segments (7 in `src/field/*.s`), and
26 effect overlays that the config splits as a single `bin` segment with no code
(effect_141, 142, 143, 147, 150, 157 to 161, 182, 259, 305, 321, 332 to 337,
339 to 344). 317 effect overlays are covered.

## Totals

"Distinct" is the number of groups with at least one member in that tier.
States: "C" matches, "NM" is the guarded NON_MATCHING form, "asm" is still
`INCLUDE_ASM`, "SDK" is the Psy-Q SDK (not decompiled here).

| Tier | Binaries | Functions | Distinct | C | NM | asm | SDK |
|------|---------:|----------:|---------:|--:|---:|----:|----:|
| main | 1 | 1771 | 1667 | 960 | 0 | 0 | 811 |
| field | 2 | 603 | 583 | 603 | 0 | 0 | 0 |
| battle | 1 | 1239 | 1212 | 843 | 2 | 394 | 0 |
| world | 1 | 368 | 360 | 265 | 0 | 103 | 0 |
| menu | 17 | 903 | 851 | 695 | 0 | 208 | 0 |
| other | 4 | 230 | 220 | 230 | 0 | 0 | 0 |
| effects | 317 | 49611 | 5893 | 11303 | 0 | 38308 | 0 |
| **all** | 343 | **54725** | **10706** | | | | |

The C and asm columns are after Phase 1 (3 functions moved from asm to C, see
below). The core game (main to menu) has 4884 functions in 4639 groups. 2083
groups have more than one member and 8623 are single functions. 63 groups span
more than one tier. The commonest pairs are battle and effects (19 groups),
battle and other (13, battle and Triple Triad share an object-list and VRAM
queue library) and field and world (8).

Group 0 holds 10070 copies of the empty function (return straight away). 10031
of them are in effect overlays and already have C.

## Free matches

A free match is an `INCLUDE_ASM` function whose group already has a member in C.

| Tier | Before Phase 1 | After Phase 1 |
|------|---------------:|--------------:|
| main | 0 | 0 |
| field | 0 | 0 |
| battle | 12 | 12 |
| world | 1 | 0 |
| menu | 5 | 3 |
| other | 0 | 0 |
| effects | 6823 | 6823 |

Another 4 core `INCLUDE_ASM` functions differ from a group with C only in
immediate values (see near-duplicates below).

## Phase 1: core copies

Each of the 18 core free matches was tried. A copy went in only when the C could
be taken over word for word, with nothing changed but placeholder symbol names,
and every type, prototype and global it needs already existed in the target
binary with a matching type, so that it added no compiler warning. 3 copies met
that and are committed. The other 15 were each built once in a scratch edit and
verified, then reverted.

Committed, each verified with `make verify-<binary>`:

| Group | Target | Copied from |
|------:|--------|-------------|
| 2021 | world `0x800C3DB0` | field `0x800AD7AC` (`FieldPause`) |
| 2059 | menuext `0x801E5CF8` | menuitem `0x801E47E0` |
| 2063 | menumgc `0x801E6CCC` | menuitem `0x801E3288` |

Deferred, all verified to match in a scratch build:

| Group | Target | Copied from | Why it was deferred |
|------:|--------|-------------|---------------------|
| 447 | battle `0x800CA078` | effect_027 `0x801A1DF4` (`effectEmitTris`) | needs effect-library types; battle already has its own type for the same packet |
| 448 | battle `0x800CA344` | effect_027 `0x801A20C0` (`effectEmitQuads`) | as above |
| 449 | battle `0x800CA668` | effect_027 `0x801A23E4` (`effectEmitTexTris`) | as above |
| 429 | battle `0x800CA9F0` | effect_027 `0x801A276C` (`effectEmitTexQuads`) | as above |
| 430 | battle `0x800CADD4` | effect_027 `0x801A2B50` (`effectEmitGouraudTris`) | as above |
| 450 | battle `0x800CB0DC` | effect_027 `0x801A2E58` (`effectEmitGouraudQuads`) | as above |
| 451 | battle `0x800CB464` | effect_027 `0x801A31E0` (`effectEmitGouraudTexTris`) | as above |
| 431 | battle `0x800CB820` | effect_027 `0x801A359C` (`effectEmitGouraudTexQuads`) | as above |
| 452 | battle `0x800CBC68` | effect_027 `0x801A39E4` (`effectEmitStream`) | as above, and its battle prototype (`bc_object16.h`, also used by effect_025) has different parameter types |
| 1287 | battle `0x800B2A38` | tripletriad `0x80098BF8` | needs the object-list types; the battle prototype takes `void *` |
| 1290 | battle `0x800B2B68` | tripletriad `0x80098D28` (`updateObjectList`) | as above; effect overlays also call it |
| 1296 | battle `0x800BAEE8` | tripletriad `0x800988E0` (`flushVramTransfers`) | needs the VRAM queue types; battle declares its globals as `u8[]` in two files |
| 813 | menuext `0x801E7D88` | menuabl `0x801E3580` | the original C has 3 "makes pointer from integer" warnings, which a copy would bring along |
| 813 | menugf `0x801E6A8C` | menuabl `0x801E3580` | as above |
| 1281 | menusav `0x801E9ADC` | menuitem `0x801E8DB0` | menusav's own `0x801E9AD0` returns `s32` where the copy needs a sprite table pointer |

The nine emitters are the whole of `src/effect/lib/emit.c`. In battle they would
mean either a second set of types for the packet already described by
`BattleEffectPrim`, or moving the effect library's private types into a header
both sides include. A person should pick one; it isn't a mechanical copy.

### Names to check

The copies keep placeholder names. These originals have names a person may want
to carry over (or not):

- world `0x800C3DB0` is a copy of field `FieldPause`. The copy also brings the
  file-local inline helper `RunFieldPauseScreen`, which has no address of its
  own, into `src/world/we_object11.c` under the same name.
- Deferred: battle `0x800CA078` to `0x800CBC68` are copies of the nine
  `effectEmit*` functions; battle `0x800B2B68` of `updateObjectList`, battle
  `0x800BAEE8` of `flushVramTransfers`, battle `0x800B2A38` of the function the
  Triple Triad C calls `findFreeNode` (not in `symbols.tripletriad.txt`).
  Group 813 also holds menujnc2 `renderMagicItemCallback`.

## The 20 biggest groups

| Group | Members | Bytes | Tiers | In C | One member |
|------:|--------:|------:|-------|-----:|------------|
| 0 | 10070 | 8 | all seven | 10058 (+12 SDK) | main `0x8001152C` |
| 1 | 348 | 24 | effects | 0 | effect_006 `0x8019B7D4` |
| 2 | 301 | 20 | effects | 40 | effect_001 `0x801A4124` |
| 3 | 264 | 160 | effects | 22 | effect_007 `0x801A9B7C` |
| 4 | 173 | 24 | effects | 0 | effect_006 `0x8019B698` |
| 5 | 144 | 36 | effects | 3 | effect_003 `0x801A0020` |
| 6 | 136 | 104 | effects | 3 | effect_008 `0x801ADAC8` |
| 7 | 136 | 104 | effects | 3 | effect_008 `0x801ADB30` |
| 8 | 135 | 124 | effects | 2 | effect_008 `0x801AD1E4` |
| 9 | 135 | 124 | effects | 2 | effect_008 `0x801AD2E0` |
| 10 | 135 | 384 | effects | 3 | effect_008 `0x801AD948` |
| 11 | 134 | 128 | effects | 0 | effect_008 `0x801AD260` |
| 12 | 133 | 144 | effects | 0 | effect_008 `0x801AD35C` |
| 13 | 129 | 260 | effects | 0 | effect_008 `0x801AD47C` |
| 14 | 116 | 40 | effects | 0 | effect_006 `0x80193758` |
| 15 | 116 | 32 | effects | 0 | effect_006 `0x8019AA10` |
| 16 | 116 | 92 | effects | 0 | effect_006 `0x8019AFDC` |
| 17 | 116 | 60 | effects | 0 | effect_006 `0x8019F710` |
| 18 | 115 | 24 | effects | 0 | effect_006 `0x8019CAFC` |
| 19 | 114 | 24 | effects | 0 | effect_006 `0x80196250` |

## Effect overlays

- 38308 effect functions are still `INCLUDE_ASM` (11.08 MB of code).
- They fall into 5748 groups. 176 of those groups already have C somewhere,
  which covers 6823 of the functions.
- If each group were matched once and every copy shared that C, the remaining
  work would be 5572 functions (2.68 MB) instead of 38308: 32736 functions
  (85%, or 76% of the bytes) would need no work of their own.
- 225 of the effect functions share a group with an unmatched core function, so
  matching that core function covers them too.

## Near-duplicates

Ignoring immediate values as well, the 10706 groups collapse to 8748: 2677
groups merge with at least one other. This includes the effect library
functions that take per-effect constants from `effect_params.h`. Not used for
anything here.

## Sanity checks

- Baseline `make verify` matched every target before any change.
- Byte check: in every multi-member group, each member's raw instruction words
  were compared with relocated fields masked (`jal`/`j` targets, `%hi`/`%lo`
  immediates). The first run found 1 group (2 SDK fragments in `libcd`) where a
  conditional branch to a symbol, not a local label, hid a different offset.
  The normaliser now keeps that offset; after the fix all 2083 multi-member
  groups agree.
- Shared effect library: 937 functions in effect overlays come from the 129
  functions of `src/effect/lib/*.c`. 116 of those functions land in a single
  group across every overlay. The other 13 split because they compile against
  each overlay's `effect_params.h`; each split differs only in immediates or in
  a bank size, which is expected.
- Phase 1: all 18 core copies were built and verified, 3 committed and 15 in
  scratch builds (for the emitters, the only differing bytes were in two
  existing callers whose prototype the scratch edit had removed). Grouping
  failures: 0 of 18.
- `make full` reports Match for every target after Phase 1.

## Phase 2: shared library linked into more overlays

`tools/dedup/share_lib.py` looks in each effect overlay for runs of functions
that are copies of a whole `src/effect/lib/*.c` file, in the same order. It
then splits the overlay's config and source around those runs, so they build
from the library's C, as effect_027 already did. The overlay's own functions
between runs move to `src/effect/effect_NNN_XXXX.c`, named by offset. The
emitter and particle counts go into `include/effect/params/effect_NNN/`, read
from the overlay's own allocators.

- 182 overlays converted, every one verified with `make verify-effect_NNN`
  and then by `make full`. None failed.
- 4885 effect functions now build from the library's C. 36 of them were
  already empty functions in C, so 4849 `INCLUDE_ASM`s are gone.
- The library's C refers to its functions and globals by name. So each
  converted overlay's symbols file now lists those names at that overlay's
  addresses: 6231 entries, the same names the first 20 converted overlays
  already use. `tools/agent/lint.py` flags each of them as a new name.
- Left for later: `lib/particlestep` and `lib/list`, which have rodata of their
  own (392 copies); overlays whose config is already split (12); and library
  files whose copy in an overlay writes a battle global where the library
  writes the overlay's own (mostly `lib/common`, which stays out of those
  overlays).

## Phase 3: matched C copied onto identical functions

`tools/dedup/propagate.py` gives each `INCLUDE_ASM` effect function the C of a
copy that already matches, word for word apart from symbol names. It adds
only the headers that declare something the copy uses, and keeps a copy only
when the overlay still matches with no new compiler warning. A copy that
calls a function with no prototype in the target is not tried.

- 1187 candidate copies, 554 matched in 73 overlays.
- 464 were not tried, because the target has no prototype for a function the
  copy calls. Giving the target that prototype is type work for a person or
  the agent loop.
- 169 were undone, because they didn't build or didn't match. Most use a type
  or flag from the source overlay's own header.

`tools/agent/pick.py` now uses `build/dedup/groups.json` when it exists. It
offers one function per group of copies, with the number of copies still
asm, and leaves out an effect function whose copy already has C.

## After Phases 2 and 3

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` | 38308 | 32905 |
| Their distinct groups | 5748 | 5520 |
| Groups with no C anywhere (the matching work left) | 5572 | 5441 |
| Copies whose group already has C | 6823 | 1797 |

Of the 1797 copies left with C elsewhere: 1106 are library copies the
library can't be linked for yet (`lib/rot` 266, `lib/common` 263, `lib/list`
238, `lib/particlestep` 154 and smaller ones), 633 are copies of overlay or
core C that Phase 3 couldn't take over, and 58 are empty functions.

Matching one function from each of the 5441 groups left, and sharing it,
would cover all 32905 functions.

## Phase 4: library files that differ between overlays

`tools/dedup/share_lib.py` now works on configs that are already split, takes
a library file's rodata along, and matches every form a library file compiles
to: a file that includes `effect_params.h` builds differently per overlay, and
`--run LIB@ADDRESS` tries a file at an address in an overlay that has no form
yet.

- `lib/particlestep`: 45 more overlays. Its jump table is cut out of the
  overlay's rodata; when alignment bytes sit in front of it the config gets a
  `pad` entry.
- `lib/list`: 47 more overlays. `lib/bankclear`: 32 more.
- `lib/rot`: 133 more overlays (532 functions). Their `RotY` negates the
  angle, so `EFFECT_ROT_Y_NEGATED` in `effect_params.h` picks the form, and
  `RotX`, `RotY` and `RotZ` are public because other files of those overlays
  call them.
- `tools/cc_check.py` compiles a library file once for each distinct
  `effect_params.h` among the overlays that link it.
- A name the library already uses, given to another overlay's copy in its
  symbols file, is no longer a new name for `tools/agent/lint.py`.
- Not done: `lib/common` (263 copies). In 30 overlays one of its functions
  writes the battle primitive cursor where the others write the overlay's
  own, so the file needs two symbols where it has one. `lib/pose` (71),
  `lib/strands` (56), `lib/spawn` (24) and `lib/drawscript` (19) have copies
  whose code differs in more than a constant.

## Phase 5: prototypes, near-duplicates and runs

`tools/dedup/propagate.py`:

- A copy that calls a function the target has no prototype for brings one
  along: the header that declares it, or the prototype of the source's own
  copy with the symbols renamed.
- An empty function takes the target's own prototype, or `void f(void)`.
- A function with no identical C copy takes the C of a near-duplicate when
  the values that differ are literals in that C.
- A copy that failed isn't built again while its C is the same
  (`build/dedup/propagate.json`, `--retry` builds it anyway).
- An overlay's copies are undone when `tools/portability/run.py` fails with
  them. A copy can match and still repeat a declaration the checks reject:
  93 copies in 38 overlays did, 44 of them a one-call wrapper that took the
  C of `pollCdReadStatus`.

One run over the overlays up to effect_203 kept 82 copies in 38 overlays. It was
stopped there: effect_204 and later are not tried yet, nor is effect_006.

`tools/dedup/fingerprint.py` gives each group a `"near"` class: groups whose
code is the same once immediate values are taken out (8745 classes for 10700
groups). `tools/agent/pick.py` passes `"near_copy_of"` with a function that
has no C copy but has a matched near-duplicate, for the worker to start from.

`tools/dedup/runs.py` lists runs: the same functions in the same order in many
overlays, which is how a shared source file shows up. It finds 857 runs
covering 43254 functions, 28211 of them still asm. The biggest, by asm bytes:

| Rank | Length | Overlays | Still asm | First function |
|-----:|-------:|---------:|----------:|----------------|
| 1 | 75 | 47 | 3055 | effect_018 `0x801ACFC0` |
| 2 | 69 | 48 | 2880 | effect_018 `0x801A0E70` |
| 3 | 57 | 47 | 1645 | effect_006 `0x80199620` |
| 4 | 30 | 47 | 1175 | effect_006 `0x801A05A8` |
| 5 | 48 | 47 | 1833 | effect_018 `0x801AFE08` |
| 6 | 23 | 56 | 1176 | effect_006 `0x80190000` |
| 7 | 33 | 47 | 1363 | effect_075 `0x801AFB4C` |
| 8 | 2 | 101 | 202 | effect_007 `0x801A1CD8` |
| 9 | 8 | 18 | 144 | effect_063 `0x801A0020` |
| 10 | 21 | 48 | 384 | effect_018 `0x801A8590` |

Runs 1 to 7 and 10 are one family of about 47 to 56 overlays based at
`0x80190000` (effect_006, effect_018, effect_075, effect_077 and others) and
hold about 13500 of the functions still asm. None is a library file yet:
almost none of their functions has C. Matching one overlay's copy of a run,
moving it to a file under `src/effect/lib` and running `share_lib.py convert`
gives it to every overlay of the run.

## After Phases 4 and 5

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` | 32886 | 31680 |
| Groups with no C anywhere (the matching work left) | 5437 | 5305 |
| Copies whose group already has C | 1782 | 1155 |
| Functions built from the shared library | 5822 | 6942 |

Of the 1155 copies left with C elsewhere: 473 are library copies
(`lib/common` 263, `lib/pose` 71, `lib/strands` 56, `lib/spawn` 24,
`lib/drawscript` 19 and smaller ones), 624 are copies of overlay or core C
that Phase 3 and Phase 5 couldn't take over, and 58 are empty functions.

## Phase 6: globals, types and prototypes come along

`tools/dedup/propagate.py` copied matched C onto functions whose overlay had
never declared what the C reads. The build then failed on an undeclared
global, for example effect_243's script cursor `D_801CCF7C` or
effectTrailAim's `D_801AF23C`. The tool now:

- declares each global the copy reads: the source's extern, renamed to the
  target's global, with the struct type it needs renamed after that global
  (`D_801CCF78_Struct` becomes `D_801C9CB8_Struct`), so each global keeps a type
  of its own. The declaration goes in the target file's header, or at the top
  of the target file when the source declares it in its .c; when a header of
  the overlay already declares the global, the file includes that header. An
  overlay at the source's own addresses (effect_244 and effect_245 next to
  effect_243) keeps the source's names and is handled the same way;
- brings a view type named after a symbol (`func_801A2EC4_scratch`,
  `func_801A5100_arg0`) and the flags named after it
  (`FUNC_801A5100_ARG0_FLAG_10`), renamed after the target's symbol;
- gives a public copy that another file of the overlay calls (its asm or C,
  the effect library's C included) its prototype in the target file's header;
- writes headers that include what their declarations need, preferring the
  headers that declare a type themselves;
- undoes only the copies a portability finding names, instead of all of an
  overlay's copies, and reports a copy that points at the source's functions
  through data as not tried.

One run over every effect overlay, on `main` at ebd60f2, then again on the
overlays that main's later work or the second form of a global touched (main at
006d57f):

- 2782 candidate copies: 1292 matched in 129 overlays, 627 failed and 863 were
  not tried. Main's own work matched 17 of the 1292 in the meantime, so the
  branch takes 1275 functions in 127 overlays from asm to C.
- The groups that motivated the change: effect_243 `func_801A7178` 324 more
  copies (285 near copies not tried), `func_801A703C` 161, `func_801A3410`,
  `func_801A64F4` and `func_801AB0B4` 108 each, effectTrailAim 23 (all of
  them), effectBuildMeshPacket 13 of 21, effect_167 `func_801A2EC4` 5 of 5.

Failed, with what a sample of each shows:

| Source | Copies | Why |
|--------|-------:|-----|
| main `pollCdReadStatus` | 197 | the target's wrapper passes its argument on, so the C takes one parameter too few (portability) |
| field `0x800ADC9C` | 58 | the bytes don't match |
| battle `0x800AFFF4` | 63 | didn't match from battle's C; main has since matched effect_243's copy (`func_801A0214`), which does, so they are among the new candidates below |
| effect_001 `0x801A42F4` | 46 | `battle/bc_object9.h` needs `battle.h` first, which the target file doesn't include |
| effect_027 `0x801A9330`, `0x801A9208`, `0x801A9318`, `0x801A98EC` | 86 | the C reads `EFFECT_TINT_STEP` from `effect_params.h`, which the target's doesn't define |
| effect_005 `0x801A240C` | 39 | a pointer type the target's `effectDrawScriptRun` prototype disagrees with (a new warning) |
| effectBuildMeshPacket | 8 | the target declares battle's `D_800FA5F0` as an integer where the copy stores a pointer |
| others | 130 | |

Not tried: 498 near copies whose differing values aren't literals in the C,
and 351 copies that point at the source's own functions through a handler
table in data (effect_025 `0x801A70D0` and its family), which the asm of the
copy doesn't name, so the tool can't rename them.

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` (main at 006d57f) | 31489 | 30214 |

After the run, measured with main at c21239c, 5192 groups have no C anywhere
and 3809 asm functions are copies of a function that has C.

Main's matches since ebd60f2 (effect_243's `func_801A6AC0`, `func_801A84A0`,
`func_801A3A78` and others) give about 2800 more candidate copies that this run
didn't try; `--new-since` runs of the agent loop or the next full run take
them.

## Phase 7: the effect_029 dispatcher's copies

Main matched effect_029's script dispatcher `func_801A809C` (group 3, 264
members) by moving its table of three handlers from a `bin` segment into
`.rodata`, and moved the same table into `.rodata` in 44 more overlays. Each
copy's C names its own overlay's handlers, which only that overlay's `.rodata`
holds, so `tools/dedup/propagate.py` now pairs the handlers of the two tables
and gives an empty handler the type the table needs.

`propagate.py --new-since d218106` (main just before the dispatcher was
matched), first with the tool before that change and then again with it, on
`main` at 30d2851:

- 1505 functions in 186 overlays went from asm to C. 187 of them are copies of
  the dispatcher, the rest are copies of other functions matched since
  d218106, mostly effect_243's script opcodes (53 to 106 copies each) and
  effect_047 `func_801AE078` (103).
- effect_261 lost its 20 copies: `tools/agent/lint.py` takes effect_289's
  own `func_801A4C48` for a call to effect_261's.
- The copies drop comments, so three comments of effect_243's that explain a
  cast or a form the match needs were put back by hand.

The dispatcher's 51 copies still in asm:

| Copies | Overlays | Why |
|-------:|----------|-----|
| 34 | effect_030, 041, 042, 071, 080, 095, 096 | the table is still in a `bin` segment, so the tool can't pair the handlers |
| 15 | effect_015, 031, 032, 033, 037, 041, 042, 046, 099, 100 | another file of the overlay calls the dispatcher, and the copy is `static` as in the source, so the link fails |
| 2 | effect_073, effect_078 | the empty third handler is declared `void f(void)` in the file's header, so it keeps that type and the table initialiser warns |

Other copies that failed or weren't tried: 1739 failed, most of them
effect_243 functions failing in blocks of 54 to 57 copies, where a sample shows
the target already declares the global with a struct type that lacks the
fields the copy reads, or the copy uses an array size macro (`D_801A7630_COUNT`)
it doesn't bring along. 244 weren't tried: 178 near copies whose differing
values aren't literals in the C, 36 dispatchers with the table in data, 24 with
no prototype for `gte_SetFarColor` and 6 with no declaration of `D_800FA5F0`.

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` (main at 30d2851) | 30214 | 28709 |
| Groups with no C anywhere | | 5187 |
| asm effect functions that are copies of a function with C | | 2536 |
| Group 3 (the dispatcher) in C | 26 | 213 |

## Phase 8: copies the tool couldn't make before

#135 taught `tools/dedup/propagate.py` four things the failed copies of Phase 7
needed: to bring an earlier copy's struct types up to the source's current
form, to bring the array-size defines a declaration uses, to keep a copy public
when another file of the overlay uses it, and to retype an empty handler that a
header declares. `propagate.py --new-since d218106 --retry` on `main` at c39a01d:

- 1388 functions in 74 overlays went from asm to C. 1361 of them are effect_243's
  script opcodes (52 or 55 copies each), and 16 are copies of the effect_029
  dispatcher, which leaves one of its copies in an overlay with a `.rodata`
  table still in asm.
- 73 more matched in effect_078, effect_206 and effect_261, and were undone:
  `tools/agent/lint.py` takes a function of another overlay at the same address
  for a use from another file.
- effect_244, effect_245 and effect_246, at effect_243's own addresses, failed
  24 copies each: the tool didn't update a type the target already had under
  the source's own name.

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` | 28709 | 27321 |

After #139 (lint counts only files of the same binary as users of a function)
and #141 (the tool also updates types already in scope, which an overlay at the
source's own addresses has), the same run on effect_078, effect_206, effect_261,
effect_244, effect_245 and effect_246 matched 142 more: 1 in effect_078, 26 in
effect_206, 46 in effect_261 and 23 in each of the other three. Left in them:
effect_243 `func_801A0214` in three, whose return type the targets disagree
with, and effect_006 `func_80190E50` in two.

| | Before | After |
|-|-------:|------:|
| Effect functions still `INCLUDE_ASM` | 27321 | 27179 |
