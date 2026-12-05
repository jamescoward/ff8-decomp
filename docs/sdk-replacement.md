# Psy-Q replacement layer: PSY-Z or PsyCross

The native port needs the Psy-Q libraries FF8 calls (libgpu, libgte, libspu, libcd, libpress,
libetc, plus libapi, libpad and libcard) reimplemented on the host, with a New 3DS backend
(citro3d, NDSP, files on the SD card). This report checks two existing reimplementations
against what FF8 actually calls, and recommends what to build on.

Trees read on 2026-12-03:

| Project | Commit | Date |
|---|---|---|
| PSY-Z, `Xeeynamo/psyz` (upstream) | `00fb42e` | 2026-11-21 |
| PSY-Z, `Fancy2209/psyz` (the fork named in the request) | `72fb5e7` | 2025-12-11 |
| PsyCross, `OpenDriver2/PsyCross` | `a54c1ec` | 2026-12-03 |
| P3P3DS, `endercodezz/P3P3DS` | `ce587d4` | 2026-11-06 |
| Parasite Eve II port, `Snaity-CORE/pe2-pc-port` | `f4eadd4` | 2026-12-02 |
| This repository | `ca561ce` (matched C), `620c953` (asm, section 1) | |
| Psy-Q signatures, `lab313ru/psx_psyq_signatures` | `e9e46e7` | 2022-01-09 |
| Psy-Q decomp, `sozud/psy-q-decomp` | `a3f7da2` | 2026-11-14 |

`Fancy2209/psyz` is a fork of `Xeeynamo/psyz` that stopped a year ago. Upstream has since
gained a software GTE, a register-level software SPU, MDEC, a bin/cue CD drive, a PSP backend
and a licence change. Both are covered below, but only upstream is a real candidate.

## Summary

- **Upstream PSY-Z covers FF8 best**: counting calls from both matched C and the functions
  that are still asm, it implements 44 of the 57 libgte functions FF8 calls, 22 of 23 libcd
  calls, 14 of 18 libspu calls and 43 of 51 libgpu calls. The Fancy2209 fork stubs almost
  everything outside libgpu.
- **The unmatched code adds 22 library functions but changes little.** They are 13 libgte
  functions (`MulMatrix2` alone has 681 call sites), four libgpu getters, `AddPrims`, `PadInit`,
  `srand` and two libmcx calls, plus 8 of gcc's soft-float helpers. The battle, world, menu
  and effect asm makes no libspu, libpad, libpress or libcard calls, and touches no hardware
  register except the scratchpad.
- **The `psxsdk/libsnd` segment is libmcx**, Psy-Q's PocketStation library (signature match
  with Psy-Q 4.5). FF8 calls 11 of its functions; no library implements them, and a port only
  needs them to report that no PocketStation is present.
- **FF8's sound driver writes SPU registers directly** (`src/snd_voice.c`, `src/snd_dma.c`).
  Only upstream PSY-Z has an SPU emulated at register level that can take those writes.
  PsyCross's OpenAL SPU works at the `SpuSetVoiceAttr` level and would never see them.
- **Licences**: the decompilation stays CC0 and the port in `port/` is GPL-3.0-or-later (decided
  2026-12-04, section 2). Upstream PSY-Z (MPL 2.0), PsyCross (MIT) and ff9-3ds (GPL-3.0) all fit
  the port. The Fancy2209 fork is AGPLv3, which doesn't fit.
- **Neither renderer runs on the 3DS as it is.** Both look up CLUTs in fragment shaders, and
  the PICA200 has no programmable fragment stage. PSY-Z's PSP backend already solves the same
  problem with a CPU-side texture page and CLUT cache, so it is the right template for
  citro3d. PSY-Z's GPU backend interface is a small C function table (`src/draw.h`).
  PsyCross's is a C++ OpenGL abstraction (`GR_*`) built around shaders.
- **Primitive layout is the main 32-bit issue, not `u_long`.** Both libraries make every
  primitive tag wider on the host, and FF8 depends on the PS1 layout in at least 33 structs and
  43 address-masking sites. See section 4. A PSY-Z prototype that keeps the PS1 tag,
  relative to a 16 MiB aligned arena, passes PSY-Z's tests and samples unchanged on 64-bit
  and 32-bit Linux (section 6).
- **Recommendation: fork upstream PSY-Z**, pinned to a commit. Add a `3ds` platform modelled
  on its `src/psp/` backend, change the tag to keep the PS1 layout, and fill the gaps listed
  in section 1 (mostly libpad, the libpress VLC2 calls and a few libgte functions). Borrow
  PsyCross's PGXP only if stereoscopic 3D or sub-pixel precision becomes a goal later.

## 1. Coverage of the calls FF8 makes

### How the list was made

The SDK list is every function named in an `INCLUDE_ASM` or defined in C under `src/psxsdk/`
(including `src/psxsdk/libetc/`), plus every function prototype in `include/psxsdk/*.h`:
392 named functions. Another 419 entries are placeholders (`func_*`, `*_OBJ_*`, `EXT_*`,
`SYS_*`), counted per file in the table below. Unnamed SDK functions can be called too, so
calls to them were counted by address and then identified (see below).

Calls were counted in two places, leaving out the SDK calling itself:

- **Matched C**: every call of a listed name in the C under `src/`, leaving out
  `src/psxsdk/`. Function-like macros were counted the same way, as in the first version of
  this report.
- **Asm**: every `.s` file under `asm/` and every hand-written `.s` under `src/`, leaving out
  `asm/**/psxsdk/` and the `matchings/` folders (those functions are already in the C count).
  A site is a `jal` or `j` to the function, or its address loaded with a `%hi`/`%lo` pair or
  `la`. `.word` entries in data tables were checked by hand: all 28 are in the SDK's own
  tables (libetc's interrupt table, libgpu's `SYS_OBJ` dispatch table and `printf` hook,
  libpad's and libmcx's handler records), so they are left out.

`asm/` was made with `make split` plus `make split-effect_NNN` for every effect overlay, so all
343 effect overlays were looked at. 26 of them (`effect_141` to `effect_143`, `147`, `150`,
`157` to `161`, `182`, `259`, `305`, `321`, `332` to `337`, `339` to `344`) are still one
`bin` segment in `config/ff8.yaml` and have no asm yet. For those, the raw overlay was searched
for `jal` instructions whose target is the start of an SDK function: 1,715 calls to 21
functions, all of which the split code already calls. They are not in the asm columns below.

Counts are per binary: the effect overlays carry their own copies of the same code, so one
routine in 58 overlays counts 58 times. The asm counts come from commit `620c953`.

Placeholder SDK entries per file:

| File | Named | Placeholders |
|---|--:|--:|
| libgpu | 57 | 92 |
| libgte | 108 | 22 |
| libcd | 43 | 54 |
| libspu | 35 | 34 |
| libetc | 15 | 21 |
| libetc/pad, pad_init | 17 | 6 |
| libapi | 41 | 10 |
| libpad | 16 | 48 |
| libpress | 12 | 16 |
| libcard | 16 | 9 |
| libc | 16 | 23 |
| libsnd (libmcx, see below) | 4 | 64 |
| softfloat | 10 | 20 |
| crt0 | 2 | 0 |

Each library was checked for a definition of the same name that is compiled into its host
build: for PSY-Z, the source files `psyz/CMakeLists.txt` lists; an `INCLUDE_ASM` in a listed
`decomp/` file compiles to nothing on the host, so it counts as missing. A definition whose
body is only `NOT_IMPLEMENTED` / `PSYX_UNIMPLEMENTED` (with or without a log line or `(void)`
casts of its arguments), or is empty, counts as a stub. Every function new in this version was
then opened by hand in all three libraries.

### Totals

"FF8 uses" gives the count in the first version of this report, from matched C only, and, where
it changed, the count now. Asm sites are calls from functions that are still `INCLUDE_ASM`.
Library columns give implemented functions, with stubs in brackets.

| Library | FF8 uses | C sites | Asm sites | PSY-Z upstream | PSY-Z fork | PsyCross |
|---|--:|--:|--:|---|---|---|
| libgpu functions | 42, now 51 | 510 | 1,795 | 43 | 43 | 35 (+4 stubs) |
| libgpu macros (`setPolyFT4`, `addPrim`, ...) | 40 | 482 | not visible | 40 | 40 | 40 |
| libgte functions | 44, now 57 | 367 | 18,151 | 44 | 0 (+16 stubs) | 39 |
| GTE inline macros (`gte_rtpt`, `gte_ldv3`, ...) | 59 | 649 | not visible | 50 | 11 | 50 |
| libcd | 23 | 112 | 23 | 22 | 1 (+5 stubs) | 14 (+1 stub) |
| libspu | 18 | 89 | 0 | 14 | 0 (+2 stubs) | 9 (+5 stubs) |
| libetc (`VSync`, callbacks, video mode, `PadInit`) | 5, now 6 | 105 | 239 | 6 | 4 (+2 stubs) | 4 (+2 stubs) |
| libapi (events, critical sections, root counters, threads, files) | 27 | 128 | 71 | 16 (+1 stub) | 14 (+3 stubs) | 3 (+14 stubs) |
| libpad (`PadInitDirect`, actuators) | 10 | 17 | 0 | 0 (+4 stubs) | 0 | 5 (+5 stubs) |
| libpress (MDEC) | 7 | 10 | 0 | 4 | 0 (+1 stub) | 5 (+1 stub) |
| libcard | 7, now 9 | 11 | 0 | 6 (+2 stubs) | 1 (+5 stubs) | 0 (+9 stubs) |
| libmcx (PocketStation; the `psxsdk/libsnd` segment) | 0, now 11 | 15 | 4 | 0 | 0 | 0 |
| libc (`memcpy`, `rand`, `sprintf`, ...) | 10, now 12 | 184 | 3,830 | host libc | host libc | host libc |
| gcc soft-float runtime (`__addsf3`, ...) | 0, now 8 | 0 | 170 | host compiler | host compiler | host compiler |

In all, FF8 calls 231 Psy-Q library functions (the first version found 193 in matched C; its
text said 186, but its own table adds up to 193), about 100 SDK macros, and 8 soft-float
helpers that gcc emits for `float` code in battle and two effect overlays (`effect_165`,
`effect_200`). Macros are expanded into the code, so the asm can't show them.

What changed in the matched-C numbers: a recount with the same method gives every C-only
figure of the first version again. The C site counts above are higher in four rows only,
because the first version did not count SDK functions that the C calls by placeholder name:

- libgpu, from 505 to 510 sites: `SetPolyFT3`, `SetPolyG3`, `SetPolyFT4` and `SetPolyG4`
  (`func_8004D664` to `func_8004D6C4`, called from `src/field/fe_object1b.c` and
  `src/field/fe_object1_2b.c`). One of the 505, `SetDrawArea`, is inside a `NON_MATCHING`
  block, so the normal build makes that call from asm and it is also in the asm count.
- libcard, from 9 to 11 sites and from 7 to 9 functions: `StartCARD` (`func_8004D930`) and
  `StopCARD` (`func_8004D968`).
- libc, from 183 to 184 sites: `puts` (`func_80047C3C`).
- libmcx, from 0 to 15 sites: the `cdTick`, `sfxInit` and `sfxUpdate` calls, which the first
  version left out, plus six calls by placeholder name (see the libmcx section).

The unnamed functions were identified by matching the executable against the Psy-Q
signatures in `lab313ru/psx_psyq_signatures`.

### Asm call sites by binary

Sites / files. Main, field and the other overlays (`debug`, `field_init`, `intro`,
`tripletriad`, `movie`) have no unmatched game code left, so they have no asm sites. The
unmatched code is in battle (339 functions), world (103), the menus (211) and the effect
overlays (32,886 function files over 317 overlays).

| Library | battle | world | menu | effect overlays | Total |
|---|--:|--:|--:|--:|--:|
| libgpu | 35 / 12 | 23 / 4 | | 1,737 / 689 | 1,795 |
| libgte | 144 / 44 | 77 / 28 | | 17,930 / 5,867 | 18,151 |
| libcd | | 5 / 1 | | 18 / 3 | 23 |
| libetc | 4 / 2 | 1 / 1 | 2 / 2 | 232 / 116 | 239 |
| libapi | 13 / 6 | | | 58 / 58 | 71 |
| libmcx | | | 4 / 2 | | 4 |
| libc | 42 / 10 | 21 / 11 | | 3,767 / 943 | 3,830 |
| soft-float | 40 / 3 | | | 130 / 6 | 170 |
| libspu, libpad, libpress, libcard | | | | | 0 |

The effect overlays' share is mostly libgte and `rand`. 58 effect overlays also contain the
same small setup routine, twice each, that calls `ResetCallback`, `PadInit(0)`, `ResetGraph(0)`,
`srand`, `SetFogNear`/`SetFogFar` and `SetMulRotMatrix`. It looks like a leftover from a
stand-alone effect viewer and is probably never run in the game, but it is linked in, so the
port must provide these functions or remove the routine.

### Functions found in the asm only

None of these is called from matched C. Sites / files per tier, and how each library covers it.

| Library | Function | Sites | PSY-Z upstream | PSY-Z fork | PsyCross |
|---|---|---|---|---|---|
| libgpu | `AddPrims` | effect 6 / 5 | yes | yes | yes |
| libgpu | `GetDrawArea`, `GetDrawMode`, `GetDrawOffset`, `GetTexWindow` (`func_8004D474`, `func_8004D3E4`, `func_8004D4BC`, `func_8004D440`) | battle 1 / 1 each | missing | missing | missing |
| libgte | `ApplyMatrix` | battle 1 / 1, effect 35 / 28 | yes | missing | yes |
| libgte | `MatrixNormal` | effect 40 / 40 | missing | missing | missing |
| libgte | `MulMatrix2` | battle 1 / 1, world 1 / 1, effect 679 / 609 | missing | missing | yes |
| libgte | `NormalColorCol` | effect 30 / 13 | yes | missing | yes |
| libgte | `ReadGeomOffset` | effect 18 / 18 | yes | missing | missing |
| libgte | `RotColorDpq` | effect 4 / 4 | missing | missing | missing |
| libgte | `RotMatrixY` | battle 2 / 2, effect 58 / 58 | yes | missing | yes |
| libgte | `RotMatrixZYX` | effect 2 / 2 | yes | missing | missing (has `RotMatrixZYX_gte`) |
| libgte | `RotTransSV` | effect 145 / 46 | missing | missing | yes |
| libgte | `SetFogFar` | world 1 / 1, effect 58 / 58 | missing | missing | missing |
| libgte | `SetFogNear` | world 1 / 1, effect 58 / 58 | yes | missing | yes |
| libgte | `SetFogNearFar` | effect 4 / 4 | yes | missing | yes |
| libgte | `SetMulRotMatrix` | effect 58 / 58 | missing | missing | missing (has `MulRotMatrix`) |
| libetc | `PadInit` | effect 116 / 116 | yes | yes | stub |
| libmcx | `McxGetMem`, `McxCardType` (`func_8004EF68`, `func_80050848`) | menu 1 / 1 each | missing | missing | missing |
| libc | `srand` | effect 58 / 58 | host libc | host libc | host libc |
| soft-float | `__addsf3`, `__subsf3`, `__mulsf3`, `__divsf3`, `__fixsfsi`, `__floatsisf`, `__floatsidf`, `__ltdf2` | battle 40 / 3, effect 130 / 6 | host compiler | host compiler | host compiler |

The functions that the matched C calls by placeholder name, listed above under "What changed",
cover like this: `SetPolyFT4` and `SetPolyG4` are in all three; `SetPolyFT3` and `SetPolyG3`
are in both PSY-Z trees and only declared in PsyCross. `StartCARD` and `StopCARD` work in
upstream PSY-Z (its memory card is a file, so they have nothing to start), and are stubs in the
fork and in PsyCross. The PSY-Z headers declare `GetDrawArea`, `GetDrawMode`, `GetDrawOffset`,
`GetTexWindow`, `RotColorDpq`, `RotTransSV`, `SetFogFar` and `SetMulRotMatrix`, and
`decomp/` holds the original asm of these and of `MatrixNormal` and `MulMatrix2`, but nothing
compiles a body for the host.

`MulMatrix2` is the largest new gap: 681 sites in 215 binaries. It and `RotTransSV` are
missing in PSY-Z but present in PsyCross.

### Gaps that matter

Calls that upstream PSY-Z or PsyCross doesn't implement. "PSY-Z" means upstream from here on.
Entries added by the asm search are in the "New" rows.

| Library | Missing in PSY-Z | Missing or stubbed in PsyCross |
|---|---|---|
| libgpu | `BreakDraw`, `ContinueDraw`, `IsIdleGPU`, `SetDrawStp` | `BreakDraw`, `ContinueDraw`, `IsIdleGPU`, `GetDrawEnv`, `GetODE`, `OpenTIM`, `ReadTIM`, `SetDrawOffset`, `SetPriority`, `SetGraphDebug` |
| libgpu, new | `GetDrawArea`, `GetDrawMode`, `GetDrawOffset`, `GetTexWindow` | the same four, plus `SetPolyFT3`, `SetPolyG3` |
| libgte | `ApplyMatrixSV`, `ApplyTransposeMatrixLV`, `LoadAverageCol`, `LoadAverageShort12`, `MulMatrix0`, `ScaleMatrixL`, `RotMatrix_gte` | the same minus `ApplyMatrixSV` and `MulMatrix0`, plus `MatrixNormal_2`, `OuterProduct12`, `SquareRoot12`, `TransposeMatrix`, `VectorNormal`, `VectorNormalS`, `VectorNormalSS` |
| libgte, new | `MatrixNormal`, `MulMatrix2`, `RotColorDpq`, `RotTransSV`, `SetFogFar`, `SetMulRotMatrix` | `MatrixNormal`, `ReadGeomOffset`, `RotColorDpq`, `RotMatrixZYX`, `SetFogFar`, `SetMulRotMatrix` |
| GTE macros | `gte_dpct`, `gte_gpf1`, `gte_gpl1`, `gte_ldbkdir`, `gte_ldfcb`, `gte_SQR`, `gte_intpl`, `gte_ldsv`, `gte_mvmva` under these names | `gte_gpf1`, `gte_gpl1`, `gte_ldfcb`, `gte_SQR`, `gte_rtps`, `gte_ldv3c`, `gte_stsxy3c`, `gte_stsxy3_ft3`, `gte_stsxy3_gt3` under these names |
| libcd | `CdReadBreak` | `CdFlush`, `CdLastPos`, `CdMix`, `CdMode`, `CdReady`, `CdStatus`, `CdGetDiskType`, `CdReadBreak`; `CdSyncCallback` stubbed |
| libspu | `SpuGetVoiceEnvelope`, `SpuGetReverbModeType`, `SpuSetReverbModeType`, `SpuSetReverbModeDepth` | `SpuStart`, `SpuSetNoiseClock`, `SpuGetVoiceEnvelope`, `SpuGetReverbModeType`; IRQ and reverb calls stubbed |
| libetc, new | | `PadInit` stubbed |
| libpad | all 10 (it only has libetc's `PadInit`/`PadRead`) | `PadChkVsync`, `PadEnableCom`, `PadInfoAct`, `PadSetActAlign`, `PadSetMainMode` stubbed |
| libpress | `DecDCTvlc2`, `DecDCTvlcBuild`, `DecDCTvlcSize2` (it has the older `DecDCTvlc`/`DecDCTvlcSize`) | `DecDCTvlcSize2`; `DecDCTvlc2` stubbed; no MDEC at all (`DecDCTin`/`DecDCTout` don't decode; listed as TODO in its README) |
| libapi | `GetSr`, `SetMem`, `OpenTh`/`ChangeTh`/`CloseTh`; `SystemError` stubbed | events, root counters, threads and `_bu_init` stubbed |
| libcard | `_card_format`; `_card_auto` and `_card_wait` stubbed | all stubbed, including `StartCARD`/`StopCARD` |
| libmcx, new | all 11 (only the header, `libmcx.h`) | all 11 |

The missing GTE macros are thin wrappers over GTE operations that both software GTEs already
have, so they cost an adapter header, not new GTE code. The missing libgte functions are a few
lines each on top of either GTE; that includes the new ones, which are matrix products, fog
constants and colour calculations with standard definitions. The four libgpu getters read back
the current drawing settings. The libpad gap is the largest one PSY-Z has in the C, but FF8
makes only 17 calls to it, none from the asm.

Some calls do not need a replacement on the 3DS. `GetSr` and `SetMem` read and set
processor and memory-controller state, and `EnterCriticalSection`/`ExitCriticalSection` turn
interrupts off and on. PSY-Z maps the critical sections onto its emulated kernel's interrupt
lock. The soft-float helpers come from the host compiler. libmcx talks to a PocketStation,
which a 3DS doesn't have: its 11 calls only need to answer that no PocketStation is there (see
below).

### The `psxsdk/libsnd` segment is libmcx

The segment named `psxsdk/libsnd` in `config/ff8.yaml` (file offset `0x3E7F4` to `0x41E94`,
68 entries in `src/psxsdk/libsnd.c`) is not libsnd. It is libmcx, Psy-Q's PocketStation
library, followed by libc's `index`. FF8 uses the PocketStation for the Chocobo World game.

The evidence:

- **Signatures.** Psy-Q 4.5's `LIBMCX.LIB` has four objects. Three match FF8 byte for byte
  with relocations masked: `MCXINIT.OBJ` at `0x8004DF84` (1,136 bytes), `MCXMAIN.OBJ` at
  `0x8004E3F4` (1,152 bytes) and `MCXDSR.OBJ` at `0x80051354` (816 bytes). The fourth,
  `MCXCMD.OBJ`, fills the gap between them (`0x8004E874` to `0x80051354`): each of its
  functions matches on its own, in the same order, and FF8's copy is 32 bytes shorter than
  4.5's (10,976 against 11,008), so it is a slightly different revision. 4.4's libmcx doesn't
  match, and 4.6 and 4.7 split `MCXCMD` into 27 objects. The last 16 bytes of the segment are
  `index`, a BIOS call stub (`A0` table, function `0x1C`), which comes from libc.
- **Hardware.** The code calls only kernel routines (`SysEnqIntRP`/`SysDeqIntRP` at priority 2,
  `EnterCriticalSection`/`ExitCriticalSection`, `FlushCache`) and keeps pointers to the
  controller and memory card serial port (`0x1F801040`), the interrupt status register
  (`0x1F801070`) and root counter 2 (`0x1F801120` to `0x1F801128`). It doesn't touch the SPU.
  This is how libmcx talks to the PocketStation: directly over the serial port, from its own
  interrupt handlers, with root counter 2 as the timer.
- **Callers.** `src/menu/menusav/menusav.c` compares a header with `"MCX0"`, the
  PocketStation application signature, and then calls `func_8004EC64(port, block, 0)` and
  `sfxUpdate(0, 0, &result)`. In libmcx those are `McxExecApl(port, block, 0)` and
  `McxSync(mode, cmd, result)`, which waits for the last command and gives back its result.
  `func_8004F200` is called with `(port, buffer, 0x280, 0x80)`, the arguments of `McxSetMem`.

The entries of the segment, by Psy-Q 4.5 label. `text_*` labels are static functions inside
the object; the names are those in PSY-Z's `decomp/symbols.470.txt` and in the signature files.

| Entry here | Psy-Q libmcx |
|---|---|
| `func_8004DF84` (inside the `_card_status` asm of the libcard segment) | `McxStartCom` |
| `cdTick` | `McxStopCom` |
| `func_8004E034`, `func_8004E088`, `func_8004E0C8`, `func_8004E108`, `func_8004E2B0` | `MCXINIT` statics `text_B0`, `text_104`, `text_144`, `text_184`, `text_32C` |
| `func_8004E3F4` | `_mcxInitSioMode` |
| `func_8004E4C8` | `_mcxSetRC2wait` |
| `func_8004E4E8` | `_mcxChkRC2wait` |
| `func_8004E588` | `_mcxSioRW` |
| `sfxUpdate` | `McxSync` |
| `func_8004E874` | `_mcxChkRsrv` |
| `func_8004E8C4` | `_mcxStepSio` |
| `func_8004EAE0` | `McxGetApl` |
| `func_8004EB8C`, `func_8004EBD0` | `MCXCMD` statics `text_328`, `text_36C` |
| `func_8004EC64` | `McxExecApl` |
| `func_8004ED38`, `func_8004EDEC` | statics `text_4D4`, `text_588` |
| `func_8004EE14` | `McxGetTime` |
| `func_8004EEB4`, `func_8004EED4` | statics `text_650`, `text_670` |
| `func_8004EF68` | `McxGetMem` |
| `func_8004F07C`, `func_8004F11C` | `_mcxTxGetMem`, `_mcxRxGetMem` |
| `func_8004F200` | `McxSetMem` |
| `func_8004F314`, `func_8004F3D8` | `_mcxTxSetMem`, `_mcxRxSetMem` |
| `func_8004F4A0` | `McxReadDev` |
| `func_8004F560`, `func_8004F638` | `_mcxTxReadDev`, `_mcxRxReadDev` |
| `func_8004F848` | `McxWriteDev` |
| `func_8004F908`, `func_8004FA0C` | `_mcxTxWriteDev`, `_mcxRxWriteDev` |
| `func_8004FBF8` | `McxSetTime` |
| `func_8004FD18` | `McxGetUIFS` |
| `func_8004FDD8` | `McxSetUIFS` |
| `func_8004FEAC`, `func_80050018` | statics `text_1658`, `text_17C4` |
| `func_800502C8` | `McxShowTrans` |
| `func_80050378` | `_mcxTxSetTrans` |
| `func_800503F8` | `McxHideTrans` |
| `func_8005049C` | `McxCurrCtrl` |
| `func_80050558` | static `text_1D04` |
| `func_800505D8` | `McxFlashAcs` |
| `func_8005067C` | static `text_1E28` |
| `func_800506B8` | `McxGetSerial` |
| `func_80050774` | `McxSetLED` |
| `func_80050848` | `McxCardType` |
| `func_80050874` | `McxGetMcxInfo` |
| `func_8005091C`, `func_80050940` | statics `text_20C8`, `text_20EC` |
| `func_800509C0` | `McxAllInfo` |
| `func_80050A60`, `func_80050A84` | statics `text_220C`, `text_2230` |
| `sfxInit` | `McxExecFlag` |
| `func_80050C8C`, `func_80050E34` | statics `text_2438`, `text_25E0` |
| `func_80051168` | `McxGetInfo` |
| `func_80051210`, `func_80051234` | statics `text_29BC`, `text_29E0` |
| `func_800512F4` | `chkMemArea` |
| `func_80051354` | `_mcxStartFastDsr` |
| `func_80051448` | `_mcxStopFastDsr` |
| `func_800514C0` | `_mcxVecDsr` |
| `func_800514D4` | static `text_180` |
| `func_80051514` | `_mcxFastDsrEnt` |
| `index` | libc `index` (BIOS stub) |

The rodata at file offset `0x1C4C` (`0xE0` bytes) holds jump tables for `MCXCMD`, not
strings. The data from `D_8005EB98` on (handler records for `SysEnqIntRP`, the port pointers)
and the BSS around `D_8008E7F0` are libmcx's.

Two things in the configuration follow from this, and nothing has been changed here:

- The segment starts 0x70 bytes too late. `McxStartCom` (`0x8004DF84`) is in the libcard
  segment, where the split has joined it onto `_card_status`, a BIOS call stub at `0x8004DF74`
  (12 bytes and a `nop`). The `_card_status` asm is 0x80 bytes because of it, and
  `field_init` calls `func_8004DF84` into the middle of it. libmcx starts at file offset
  `0x3E784`.
- `index` belongs to libc, not to this segment.

FF8 calls 11 libmcx functions: `McxStartCom`, `McxStopCom`, `McxSync`, `McxExecFlag`,
`McxExecApl`, `McxSetMem`, `McxShowTrans`, `McxHideTrans` and `McxAllInfo` from matched C
(`menusav.c`, `btl_anim.c`, `field_init.c`), and `McxGetMem` and `McxCardType` from the menusav
asm. None of the three libraries implements libmcx; upstream PSY-Z has only its header. A port
can implement the 11 so that they report no PocketStation, as on a console with only ordinary
memory cards.

### Raw hardware addresses outside the SDK

Searched for literal `0x1F80xxxx` addresses in `asm/` outside the psxsdk folders and the
`matchings/` folders, and in the C under `src/` outside `src/psxsdk/`.

**Unmatched game code (asm) touches no device registers.** Every `0x1F801xxx` address found
outside the psxsdk folders is a `.word` in main's data, in the register pointers the SDK keeps
for itself, and only SDK code reads them. By device: serial port (`0x1F801040`, libpad and
libmcx), interrupts (`0x1F801070`, `0x1F801074`), DMA (`0x1F801080` to `0x1F8010F4`), timers
(`0x1F801100`, `0x1F801110`, `0x1F801114`), CD (`0x1F801800` to `0x1F801803`), GPU
(`0x1F801810`, `0x1F801814`), MDEC (`0x1F801820`, `0x1F801824`), SPU (`0x1F801C00`) and memory
control (`0x1F801014`, `0x1F801018`, `0x1F801020`). They go away with the SDK.

**Scratchpad (`0x1F800000` to `0x1F8003FF`), unmatched asm.** Counted as `lui` of a scratchpad
address; one `lui` can serve several accesses.

| Tier | Sites | Function files | Main addresses |
|---|--:|--:|---|
| battle | 46 | 25 | `0x1F800390` (20), `0x1F8003D8` (6), `0x1F8003C4` (4), `0x1F8003FC`, `0x1F8003AE` |
| world | 7 | 6 | `0x1F800000` to `0x1F800024` |
| menu | 2 | 2 | `0x1F800300` |
| effect overlays | 62 | 62 | `0x1F8002E0`, once in each of 62 overlays |

Battle code also reaches the scratchpad through `$gp`, which battle threads point at
`0x1F800390`: 766 `$gp`-relative accesses in 99 battle function files. These carry no address,
so a text search for `0x1F80` misses them. Per the fork's rules they are decompiled as
`getScratchAddr` with a struct view.

**Matched C.** 47 SPU register addresses (`src/snd_dma.c` 42, `src/snd_note.c` 4,
`src/snd_voice.c` 1), one MDEC-out DMA register in `src/movie/movie.c` (polled for busy), and
45 literal scratchpad addresses, most in `src/battle/bc_object16.c` to `bc_object19.c` and some
in field and world code (a few of the 45 are in comments). This matches what the first version
of this report found; the asm adds no device access to it.

## 2. Licences

Decided 2026-12-04: the decompilation (`src/`, `include/`, `config/`) and the tools stay CC0, so
matched code can still go upstream. The port in `port/` is GPL-3.0-or-later (`port/LICENSE`,
`port/README.md`), so it can reuse ff9-3ds's PS1 layer and 3DS renderer. The game will never be
sold, so the GPL's one real cost, no closed builds, doesn't apply. Code moves from the CC0 side
into `port/`, never back.

| Project | Licence | Fits this fork? |
|---|---|---|
| PSY-Z upstream | MPL 2.0 for `psyz/src/psyz/` and `psyz/src/platform/`; MIT for the matching Psy-Q decomp in `decomp/` and for samples and tools; `psyz/include` marked "Unlicensed" | Yes, in the port. MPL 2.0 is copyleft per file and allows combining with GPL code: PSY-Z's own files stay MPL 2.0 (changes to them must be published under it) and the port around them is GPL. Keep PSY-Z in its own directory (`port/psyz`) so the line stays clear. |
| PSY-Z fork (Fancy2209) | AGPLv3 for `psyz/src/psyz/` and `psyz/src/platform/` | No. Linking it would put the whole port binary under AGPLv3. Any code taken from PSY-Z should come from upstream at an MPL commit. |
| PsyCross | MIT | Yes, with attribution kept. |
| Parasite Eve II port | CC0 | Yes. Useful for its design and for reading. |
| P3P3DS | MIT | Yes, for reference and borrowed 3DS code. |
| ff9-3ds `port/` | GPL-3.0-or-later; `port/psx/mdec_decode.c` adapted from Mednafen, GPL-2.0-or-later | Yes, in `port/` only, with its headers kept. Never in the decompilation. |
| ff9-decomp and ff9-3ds `tools/` | CC0 | Yes, anywhere. |

Both PSY-Z and PsyCross ship Psy-Q-compatible headers that follow Sony's. PSY-Z marks its
headers "Unlicensed" for that reason. This repository's `include/psxsdk/` is in the same
position. The port should keep building the game against `include/psxsdk/` and compile the
replacement layer against its own headers (see section 4), so the two sets of headers never
have to be merged.

## 3. How the backends split from the API, and what a 3DS backend costs

### PSY-Z upstream

PSY-Z has a clean two-layer design. `psyz/src/psyz/` implements the Psy-Q API on top of an
emulated device model: GPU command stream, SPU registers and RAM, CD drive, MDEC, DMA and a
small kernel that delivers interrupts. Each platform supplies a fixed set of C functions,
chosen at link time with no `#ifdef`s in the API layer:

| Seam | Interface | Size of an existing backend |
|---|---|---|
| GPU | `src/draw.h`: about 25 `Draw_*` calls (`Draw_PushPrim` takes raw GP0 packets, plus `Draw_LoadImage`, `Draw_StoreImage`, `Draw_MoveImage`, display area and mode, draw area, offset, mask) | `psp_gpu.c` 2,870 lines; `sdl3_gpu.c` 2,180; software rasteriser `sdl3_software.c` 605, with no SDL dependency despite the name |
| Audio | `Psyz_SpuPullSamples(out, frames)`, called from the platform's audio thread | `sdl3_audio.c` 116 lines; `psp_audio.c` 149 |
| SPU | `psyz_spu.c`: SPU at register level (24 voices, ADPCM, ADSR, reverb, capture, CD and XA audio mixed in), written through `Psyz_SpuWrite(offset, value)` | 420 lines plus `spu_voice.h` |
| CD | `libcd.c` reads bin/cue images with `fopen`; decodes XA; `Psyz_CdSetDiskPath` | no platform part beyond stdio |
| OS | `Psyz_Os*`: time, thread start, lock, semaphore ("bell") | `sdl3_os.c` 49 lines; `psp_os.c` 55 |
| Input | `MyPadInit`, `Psyz_PadsPoll`/`Psyz_PadsSet` | `psp_input.c` 104 lines |
| Files and memory card | `psyz_open` and friends; memory card files emulated behind `bu00:` | `psp_file.c` 277 lines; `plat_unix.c` 271 |

The PSP backend is the closest existing model for the 3DS. It is a 32-bit console without
SDL, it turns PS1 texture pages and CLUTs into native textures on the CPU, with a CLUT cache
and separate passes for the STP bit, and it plays audio from a pull callback.

What a 3DS platform directory would need, sized from those backends:

- **GPU (largest piece).** The PICA200 has no paletted textures and no programmable fragment
  stage. A citro3d backend therefore needs what `psp_gpu.c` does plus CLUT expansion: decode
  4-bit and 8-bit texture pages through their CLUT into RGBA5551 textures on the CPU, cache
  them by (texture page, CLUT, transparency mode), throw away entries when `LoadImage`,
  `MoveImage` or a draw touches their VRAM, and swizzle them into the 3DS tile order. Blending
  modes, the mask bit and dithering map onto the fixed texture combiners and blend unit, with
  extra passes where PS1 semi-transparency has no direct equivalent. P3P3DS's
  `platform/3ds/gpu_renderer.cpp` (1,300 lines, citro3d) already does a CLUT-keyed texture cache
  and runs draw preparation on the New 3DS's second core, which is worth copying. Estimate: 2,500
  to 3,500 lines.
- **Bring-up path for the GPU.** PSY-Z's software rasteriser can run first: it renders into a
  1024x512 VRAM array, and the 3DS backend only copies the display area to the top screen each
  frame (one texture upload or a GX transfer). That gives a working, accurate picture early and
  a reference to compare the citro3d backend against. Whether it is fast enough for gameplay on
  an ARM11 at 804 MHz has to be measured.
- **Audio.** Run `psyz_spu.c` on its own thread (the New 3DS's second core, as P3P3DS does
  for graphics) and feed two-channel PCM into NDSP wave buffers. NDSP cannot play PS ADPCM
  or do PS1 ADSR and reverb, so playing the 24 voices on NDSP channels the way the PSP backend
  uses `sceSas` is not a good fit. Estimate: about 150 lines. The CPU cost of 24 voices with
  Gaussian interpolation and reverb at 44.1 kHz on ARM11 needs measuring.
- **CD.** libctru gives `fopen` on `sdmc:/` through newlib, so PSY-Z's bin/cue reader should
  work unchanged with a path to an image on the SD card. Expect tuning of read sizes and
  buffering for SD card speed.
- **OS, input, saves.** About 60 lines for `Psyz_Os*` on libctru threads and `LightLock`, about
  100 for pads on `hidKeysHeld`, and memory card files under an `sdmc:/` folder.

FF8's sound driver writes voice registers itself (`src/snd_voice.c` writes volume, pitch,
start address and ADSR through a pointer to the voice's register block). With PSY-Z, those
writes go to PSY-Z's register block, `_spu_RXX`. Key-on, key-off and the transfer registers
must go through `Psyz_SpuWrite`, because writing them starts something in the emulated SPU. So
the portability rewrite of `src/snd_*.c` should turn the raw `0x1F801Cxx` and `0x1F801Dxx`
accesses into a symbol for the register block plus a write helper. On the PS1 build both
resolve to the hardware.

MDEC (`src/movie/movie.c`) runs on PSY-Z's `mdec.c` and `vlc.c` once the three VLC2 calls are
added. They use the same bitstream as the `DecDCTvlc` that PSY-Z already has, with a lookup
table.

### PsyCross

PsyCross puts its API layer in `src/psx/*.C` and the devices next to it: `src/gpu` (packet
parsing and polygon splitting), `src/gte` (software GTE and PGXP), `src/render` (OpenGL),
`src/audio` (OpenAL) and `src/pad` (SDL). The split exists but is loose:

- The renderer interface, `GR_*` in `include/PsyX/PsyX_render.h`, assumes a shader GPU: PS1
  VRAM is kept as a texture and CLUTs are looked up in GLSL. On the PICA200, each `GR_*` call
  would need reimplementing, with the texture page and CLUT cache added under `GR_SetTexture`.
  That is about as much work as a new PSY-Z backend, with no PSP-style example to start from.
- Platform code is spread around: `LIBCD.C` uses SDL threads and mutexes directly,
  `PsyX_main.cpp` (115 SDL and GL uses) owns the window, timing and main loop, and the pad
  code is SDL.
- Audio is the larger problem. SPU-AL maps libspu calls (`SpuSetVoiceAttr`, `SpuSetKey`)
  onto OpenAL sources, has no ADSR (listed as TODO) and no register model. FF8's driver
  bypasses that API, so the SPU would have to be written again from scratch.
- No MDEC and no CD-DA or XA playback (both listed as TODO).
- Much of the core is C++ (`.cpp`). devkitARM builds it, but it is a second language in the port.
- Its API files are named in upper case (`src/psx/LIBGPU.C`, ...), and its `CMakeLists.txt`
  collects sources with `file(GLOB_RECURSE ... "*.c")`. That pattern is case-sensitive on
  Linux, so a build there leaves the API files out. The coverage figures in section 1 count
  them anyway.

PsyCross's strong point is PGXP-Z: GTE results keep sub-pixel precision and depth, and the
renderer can use real perspective and a Z buffer. On the 3DS this could later make true
stereoscopic 3D possible. It is tied to PsyCross's extended primitive layout, though (section
4), and it is not needed for a first port.

### The Parasite Eve II port as a layout reference

Its `port/` directory (6,900 lines of C) holds only the Psy-Q API: headers, primitive and
environment helpers written from psx-spx, and a software GTE. All devices (GPU, SPU, CD, the
window) live in a separate host (Rust, `crates/pe2-host/`) that takes the PS1 GPU command
stream and register writes. That is the same split as PSY-Z's API layer and platform, which
supports keeping that split here.

It does something the 3DS can't: it maps PS1 RAM at `0x80000000` in a 32-bit Windows process,
so game pointers, hard-coded addresses and pointers in disc data are valid host pointers as
they are. On the 3DS, user processes can't map memory at `0x80000000`, so pointers stored the
PS1 way need the arena approach in section 4.

## 4. 32-bit ARM issues

The 3DS's ARM11 is 32-bit and little-endian like the R3000, and `long`, `int` and pointers are
all 32 bits. PSY-Z's warning about `u_long` being 64 bits doesn't apply. The real issues are
these:

1. **Both libraries change the primitive tag on the host.** On the PS1 the first word of a
   primitive (`P_TAG`) holds a 24-bit address and an 8-bit length. Under `__psyz`, PSY-Z's
   `O_TAG` is two `u_long`s (address, then length), so every primitive grows by 4 bytes.
   PsyCross's default `USE_EXTENDED_PRIM_POINTERS` adds a full-width address and a 16-bit
   PGXP index, so primitives also grow by 4 bytes on 32-bit. FF8 depends on the PS1 layout:
   there are 33 game structs with their own `u32 tag` first word (`include/ui/sprite.h`,
   `include/tripletriad/be_object3.h`, `include/effect/lib/emit.h`, ...), `setlen` with fixed
   word counts, packet buffers advanced by fixed sizes, and about 43 sites that mask with
   `0xFFFFFF` or OR in `0x80000000`. PsyCross's other setting,
   `USE_EXTENDED_PRIM_POINTERS 0`, keeps the PS1 layout. But then it stores a truncated
   pointer, and its comment says not to use it.

2. **A 3DS pointer doesn't fit in 24 bits.** The application heap starts at `0x08000000` and
   the linear heap at `0x30000000` on the New 3DS. So the PS1 tag can only work if the
   address in it is relative to a known base. The approach that keeps FF8's layout untouched:
   allocate the PS1 "main RAM" as one arena at a 16 MiB-aligned address, keep all ordering
   tables and primitive buffers in it, and have `nextPrim`/`getaddr` rebuild a pointer as
   `arena_base | addr24` instead of `| 0x80000000`. On the PS1 build the base is still
   `0x80000000`. This needs the same change in PSY-Z's packet walker (`decomp/src/libgpu/otag.c`
   and `Draw_PushPrim`'s caller) and in the tag macros. It is the main reason to fork PSY-Z
   rather than adopt it unchanged. The same arena is where loaded overlays and disc data that
   hold PS1 pointers would live, so this probably serves the port's other pointer problems too.
   Section 6 has the prototype: it works, and it shows every global primitive and OT must
   live in the arena too, not only the packet buffers.

3. **The headers differ, and the shared structs must agree.** FF8 prototypes use `s32`/`u8`
   where PSY-Z uses `long`/`u_char`. On ARM32 these have the same size, so calls between the
   two link and run correctly as long as each side compiles against its own headers. The
   structs that cross the boundary (`RECT`, `DRAWENV`, `DISPENV`, `MATRIX`, `VECTOR`,
   `SVECTOR`, `CVECTOR`, `CdlLOC`, and every primitive) must have the same layout on both
   sides. Add a host-only test with `sizeof`/`offsetof` checks for each.

4. **Name clashes with the host C library.** FF8 calls `open`, `read`, `write`, `lseek`,
   `close`, `rand`, `srand`, `puts`, `memcpy`, `strcpy`, and libc's `index` (linked after
   libmcx, at the end of the `psxsdk/libsnd` segment). PSY-Z renames its file calls with macros
   (`#define open psyz_open`). The port needs one decision on whether the game links against
   newlib's versions or PSY-Z's, and the PS1 file calls (`bu00:` memory cards) must reach
   PSY-Z's.

5. **The GTE's 32-bit path.** PSY-Z's GTE chooses a 64-bit fast path only on LP64 or Win64,
   and on 32-bit targets it uses a slower path that avoids 64-bit arithmetic. ARMv6 has
   single-instruction 32x32 to 64 multiplies (`SMULL`, `SMLAL`), so the 64-bit path may well be
   the faster one on the 3DS. Benchmark both. PSY-Z says its GTE is checked by unit tests that
   pass on real hardware. PsyCross's GTE makes no such claim.

6. **Unaligned and packed access.** PsyCross declares its primitives under `#pragma pack(1)`.
   The ARM11 handles unaligned single loads, but `LDRD`/`LDM` fault on unaligned addresses,
   and gcc can emit them for packed structs that are copied as a whole. PSY-Z's structs are
   naturally aligned, so this risk is mostly PsyCross's.

## 5. Recommendation: fork upstream PSY-Z

**Fork `Xeeynamo/psyz` at a pinned MPL 2.0 commit**, kept in its own directory, and do the
following in it:

1. Add a `3ds` platform modelled on `src/psp/`: OS, input, files and audio first. Bring up
   graphics with the software rasteriser, then write the citro3d `Draw_*` backend with a texture
   page and CLUT cache, using P3P3DS's renderer and second-core offload as the 3DS reference.
2. Keep the PS1 tag layout and move to arena-relative 24-bit addresses (section 4, items 1
   and 2), instead of the widened `O_TAG`. Offer the change upstream: it helps any 32-bit
   console target.
3. Fill FF8's gaps: libpad (`PadInitDirect` and the actuator calls), the libpress VLC2 calls,
   the libgte and GTE macro gaps (`MulMatrix2` and `RotTransSV` first, by call count),
   `SpuGetVoiceEnvelope` and the reverb mode calls, `BreakDraw`/`ContinueDraw`/`IsIdleGPU`/
   `SetDrawStp` and the `GetDraw*`/`GetTexWindow` getters, `CdReadBreak`, `_card_format`/
   `_card_auto`/`_card_wait`, the thread calls (one call each, all from matched C), and libmcx
   as a "no PocketStation" stub. Send upstream what is generic.

Why not the alternatives:

- **Adopt PSY-Z unchanged.** It doesn't work, because the widened primitive tag breaks FF8's
  own primitive structs and packet code.
- **PsyCross.** Its MIT licence is the most permissive, but FF8 would need a new SPU, MDEC, CD
  audio and a new renderer, and would still have the same primitive-layout problem. That leaves
  little of PsyCross in use besides the API surface and the GTE, and PSY-Z's GTE is at least
  as complete for FF8 and is tested against hardware.
- **Write our own.** The Parasite Eve II port shows it can be done. But a register-level SPU,
  XA decoding, MDEC, a bin/cue drive, an emulated interrupt kernel and a tested GTE are the
  slow, error-prone parts, and PSY-Z has all of them under a licence we can use.

**What to borrow from elsewhere:**

- From PsyCross (MIT): its libpad implementations, as a starting point for the libpad gap.
  Later, PGXP-Z, if stereoscopic 3D becomes a goal.
- From P3P3DS (MIT): the citro3d texture cache, swizzling, second-core render thread and the
  clock and memory setup in `platform/3ds/main.cpp`.
- From the Parasite Eve II port (CC0): the API-layer and host split, and its idea of
  checking the port's library routines against the original library (`PE2_LIBTEST`). The
  matching `src/psxsdk/` here allows the same check for FF8.

**Do first, before writing backend code:**

1. ~~Prototype the arena-relative tag on PSY-Z's Linux build with a PSY-Z sample, to check
   that the packet walker and `ClearOTagR` work with it, before relying on it.~~ Done: it
   works on 64-bit and 32-bit Linux with identical test and sample output. See section 6.

## 6. Prototype: the arena-relative tag in PSY-Z

Branch `claude/arena-relative-primitive-tag-gqragy` in `jamescoward/psyz` (head `71c7298`),
six commits on `ff8` (00fb42e). The `port/psyz` submodule still points at `ff8`. Everything is behind one CMake option, `PSYZ_ARENA_TAG` (OFF by default).
With it OFF the library builds as before.

**What changed in PSY-Z**

- `src/psyz/arena.c`, `include/psyz/arena.h` (new). There is one arena, 2 MiB by default
  (`PSYZ_ARENA_SIZE`), aligned to 16 MiB. Memory comes from `Psyz_ArenaAlloc`, a bump
  allocator. `Psyz_ArenaInit(mem, size)` lets a port supply its own aligned block, for example
  a fixed region on the 3DS. Debug builds (no `NDEBUG`) check every `setaddr` and `nextPrim`.
  A pointer outside the arena, an offset past the arena's end, or `nextPrim` on the end
  marker logs and aborts. Release builds truncate silently, as the PS1 does.
- `include/libgpu.h`. `P_TAG`, `O_TAG` and `OT_TYPE` go back to the PS1 word (`addr:24,
  len:8`). `setaddr` stores the low 24 bits of the pointer. Because the base is 16 MiB
  aligned, that is also the offset, and it means `setaddr(p, getaddr(q))` and
  `setaddr(p, 0xFFFFFF)` work as they do on the PS1. `nextPrim` rebuilds the pointer as
  `base | addr24`. `getaddr`, `isendprim`, `addPrim`, `addPrims`, `catPrim` and `termPrim`
  are unchanged. The `u_long` packet words in `DR_*` and `LINE_*` become `PSYZ_GPU_WORD`:
  `u32` with the switch on and `u_long` with it off. Without that, 64-bit hosts get the
  wrong struct sizes.
- Places that walk or build tags and needed a change:
  - `psyz/src/psyz/libgpu.c` `GPU_Enqueue` (the DrawOTag walker). It now walks with
    `getlen`/`isendprim`/`nextPrim` and widens 32-bit words into the `u_long` queue on
    64-bit hosts. This also replaces the old `u_long` memcpy path.
  - `psyz/src/psyz/libgpu.c` `psyz_cwb` (DrawPrim). It widens the words on 64-bit hosts.
  - `decomp/src/libgpu/sys.c` ClearOTag/ClearOTagR. The last OT entry links to the
    library's terminator packet (`D_800B89E4`), a static, so the terminator now lives in
    the arena.
  - `sys.c` MoveImage. It builds a PS1-layout `u32` packet.
  - `sys.c` SetDrawEnv/SetDrawEnv2. They wrote packet words through a `u_long*` cast,
    which writes 8-byte words on 64-bit hosts.
  - `decomp/src/libgpu/font.c` FntOpen/FntFlush. The font tile and the 1024 `SPRT_8`
    sprites are statics that get linked into a chain. They move to the arena.
  - `psyz/src/psyz/libgs.c` GsSortClear. Its `tile_bg_clear` statics are linked into the
    user's OT. They move to the arena.
- Places that walk tags and needed no change: `otag.c` (DrawOTagIO, DumpOTag, CheckPrim)
  and `prim.c` (NextPrim, IsEndPrim, AddPrim, AddPrims, CatPrim, TermPrim, MargePrim)
  already use only the macros. `psyz_otc` uses `setaddr`. No GPU backend (`sdl3_gpu`,
  `sdl3_gl`, `psp`) sees a tag. `Draw_PushPrim` and the dispatcher only get GP0 words, so
  no backend needs a full pointer.
- Tests and samples. With the switch on, the existing GPU, video and libgs tests, and the
  samples `gpu_shapes`, `gpu_balls`, `gs_cube`, `gpu_hello`, `gpu_transp`, `gs_hello` and
  `gpu_horizontal_grid`, take their OTs and linked primitives from the arena. The debug
  check found every place that still used the stack or a static. New tests:
  `arena::clear_otag`, `clear_otag_r`, `add_prim_chain`, `term_prim_and_is_end_prim`,
  `pointer_outside_arena_faults`, `ps1_primitive_layout`, `base_is_16mib_aligned`, plus
  `gpu::drawotag_chain_crosses_buffers`, which runs in both modes.

**Results** (Linux, headless `SDL_VIDEODRIVER=offscreen`, Debug unless noted)

| Build | Default | `PSYZ_ARENA_TAG` |
|---|---|---|
| x86_64, sdl3_gpu (Vulkan/lavapipe), full suite | 572 pass, 0 fail, 1 skip | 579 pass, 0 fail, 1 skip |
| x86_64, sdl3_gl, gpu/native (+arena) | 68 pass, 1 fail | 75 pass, 1 fail |
| i686 (`-m32`), sdl3_gpu, full suite | 572 pass, 0 fail, 1 skip | 579 pass, 0 fail, 1 skip |
| i686 (`-m32`), sdl3_gl, gpu/native (+arena) | 68 pass, 1 fail | 75 pass, 1 fail |
| x86_64 / i686, Release (unchecked fast path) | 568 pass, 4 fail | 574 pass, 4 fail |

Before any change the baseline was 571 pass and 1 skip (sdl3_gpu), and 67 pass and 1 fail
(sdl3_gl). Every failure in the table was already there:

- `gpu::drawenv_clear_vram` on sdl3_gl. It is flaky on the unmodified build too (99.48%
  and 99.79% match on two runs), and one arena run produced the same image byte for byte.
- `bu::for_first_file`, `bu::for_multiple_files` and
  `truncation::firstfile/nextfile_truncates_long_filename` in Release builds. These are
  memory-card tests and fail the same way without the switch.

The 1 skip is `events::card_info_on_empty_slot_raises_timeout`.

Samples ran for 10 frames each with a `VSync` wrapper. It dumped the front buffer and all
1024x512 of VRAM, and took no change to the samples. With the switch on, the front buffer
and full VRAM were byte-identical to the default build for `gpu_shapes` (which also runs
DumpOTag/CheckPrim over the whole OT every frame), `gs_cube`, `gpu_hello`, `gpu_transp`,
`gs_hello` and `gpu_horizontal_grid`, on both x86_64 and i686. `gpu_balls` differs only in
its on-screen VSync and elapsed-time counters. Two runs of the unmodified build differ there
too.

**Layout with the switch on.** This is checked by `arena::ps1_primitive_layout`, and the
values are the same on x86_64 and i686:

| Type | sizeof | offsets checked |
|---|---|---|
| `OT_TYPE` | 4 | |
| `P_TAG` | 8 | `r0` 4, `code` 7 |
| `POLY_FT4` | 0x28 | `code` 7, `x0` 8, `u0` 12, `clut` 14, `tpage` 22, `x3` 32, `u3` 36 |
| `POLY_GT4` | 0x34 | `x0` 8, `clut` 14, `r1` 16, `tpage` 26, `x3` 44, `u3` 48 |
| `SPRT` | 0x14 | `x0` 8, `u0` 12, `clut` 14, `w` 16 |
| `TILE` | 0x10 | `x0` 8, `w` 12 |
| `DR_MODE` | 0x0C | `code` 4 |
| `DR_TPAGE` | 0x08 | `code` 4 |

All other PSY-Q primitives also match their PS1 sizes: POLY_F3/F4/FT3/G3/G4/GT3, LINE_*,
TILE_1/8/16, SPRT_8/16, DR_ENV 0x40, DR_TWIN, DR_AREA, DR_OFFSET, DR_MOVE 0x18, DR_LOAD 0x44,
and GsOT_TAG 4. Without the switch, x86_64 has an 8-byte tag word and 16-byte headers.

**A pointer outside the arena.** `addPrim(arena_ot, &stack_tile)` in a debug build stops
with `psyz arena: setaddr: pointer outside the arena (0x7fff2d61cd60), arena at
0x7f98a8000000 size 0x200000` and SIGABRT on x86_64. On i686 the message is the same, with
the arena at 0xf7000000. In a release build the pointer is truncated and the program
carries on.

**Where the approach doesn't hold up, or needs care**

1. Every primitive that a tag points to must be in the arena, and that includes the
   library's own. PSY-Z had four such statics: the OT terminator, the font sprites and
   tile, and GsSortClear's tiles. `break.c`'s `_CntDrEnv` (BreakDraw/ContinueDraw) would be
   a fifth, but PSY-Z doesn't build `break.c`. For FF8 this means every global or static
   primitive or OT in its `.data`/`.bss` must be in the arena too, not only the packet
   buffers.
2. The debug check can't tell a host pointer below 16 MiB from a 24-bit offset. It accepts
   any value below the arena size as an offset. On Linux no data pointer is that low, but
   on the 3DS `.text`/`.data`/`.bss` start at 0x00100000. A static primitive there would
   pass the check and be walked as an arena offset.
3. Release builds truncate silently, as the PS1 does. FF8 bugs that the PS1 survives
   because of RAM mirroring won't be caught there.
4. On 64-bit hosts, packet words have to be `u32` (`PSYZ_GPU_WORD`). Any code that builds
   GPU packets as `u_long` arrays breaks there. `SetDrawEnv` did, and so does PSY-Z's
   default 64-bit `DrawPrim` path on any primitive with 32-bit fields: a pre-existing bug,
   fixed under the switch. This doesn't matter on the 3DS, where `u_long` is 32-bit.
5. The 43 FF8 sites that OR in `0x80000000` must use the arena base instead
   (`psyz_arena_base | addr24`, or `nextPrim`). Sites that mask with 0xFFFFFF keep working.
6. `posix_memalign(16 MiB, 2 MiB)` is fine on Linux, where the slack is only address space.
   On the 3DS it wastes memory, so use `Psyz_ArenaInit` with a region the port places
   itself.

Nothing failed because a backend or a PSY-Z API needs a full pointer in the tag. Not
covered by this prototype: the PSP, Windows, Emscripten and iOS builds; DrawOTagIO (no
test calls it; it only uses the macros); and BreakDraw/ContinueDraw (not built).

Found along the way, and pre-existing: `IsEndPrim` is defined in `prim.c` but not declared
in `libgpu.h`, and `libhmd.h` uses `O_TAG tag;` / `O_TAG length;` as if `O_TAG` were a
type.

### Can the same arena hold overlays and disc data with PS1 pointers?

Yes, if the arena becomes a 1:1 image of PS1 RAM: offset = PS1 address − 0x80000000. Then
FF8's fixed load addresses, its `| 0x80000000` arithmetic, its tags and any absolute PS1
pointer all map with the same `base | (addr & 0xFFFFFF)`. Point 1 above already pushes that
way. Once every global primitive and OT has to sit in the arena, the natural design is to
put FF8's `.data`/`.bss`, its overlay data areas and its packet buffers there at their PS1
offsets, for example with a linker section at a 16 MiB-aligned address, and keep only
recompiled code and host-side state outside.

What it doesn't fix:

- Pointers stored in data are still PS1 values (0x80xxxxxx), not host pointers. Every
  dereference needs the translation, or loaded data needs relocating in place, which only
  works where it's known which words are pointers. On the 3DS a translated pointer fits in
  the same 4-byte field. On a 64-bit PC it doesn't, so PC builds must translate at use.
- Recompiled overlay code lives in host `.text`, not in the arena. Function pointers stored
  in overlay data or tables can't be rebuilt from 24 bits and need a lookup table instead.
- The 2 MiB mirror pins the layout. Anything FF8 places at a fixed PS1 address must not
  collide with what the host allocates, so `Psyz_ArenaAlloc` would have to hand out memory
  only from regions FF8 leaves free (the PS1 heap). It can't stay a free-for-all bump
  allocator.

I'd treat the tag arena and the RAM image as the same object from the start. The tag
prototype shows the mechanism costs nothing at run time beyond one OR. The checked debug
mode was what found the stray statics, and would do the same for FF8's.

[port-design.md](port-design.md) takes this further, following ff9-3ds, which built the
design for FF9 and solved all three problems above. Data pointers in loaded binaries are
relocated when they land, from a table made from the user's disc. Function pointers become
entries in a table of native functions, and calls into a loaded overlay go through generated
trampolines. PSY-Z's allocator hands out memory only from part of the PS1 kernel area. That
document is the current design. This section is kept as the prototype's record.

## Sources

- [Xeeynamo/psyz](https://github.com/Xeeynamo/psyz), [Fancy2209/psyz](https://github.com/Fancy2209/psyz)
- [OpenDriver2/PsyCross](https://github.com/OpenDriver2/PsyCross)
- [endercodezz/P3P3DS](https://github.com/endercodezz/P3P3DS)
- [Snaity-CORE/pe2-pc-port](https://github.com/Snaity-CORE/pe2-pc-port)
- [lab313ru/psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures), [sozud/psy-q-decomp](https://github.com/sozud/psy-q-decomp)
