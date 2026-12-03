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
| This repository | `ca561ce` | |

`Fancy2209/psyz` is a fork of `Xeeynamo/psyz` that stopped a year ago. Upstream has since
gained a software GTE, a register-level software SPU, MDEC, a bin/cue CD drive, a PSP backend
and a licence change. Both are covered below, but only upstream is a real candidate.

## Summary

- **Upstream PSY-Z covers FF8 best**: it implements 37 of the 44 libgte functions FF8 calls,
  all 23 libcd calls, 14 of 18 libspu calls and 38 of 42 libgpu calls. The Fancy2209 fork
  stubs almost everything outside libgpu.
- **FF8's sound driver writes SPU registers directly** (`src/snd_voice.c`, `src/snd_dma.c`).
  Only upstream PSY-Z has an SPU emulated at register level that can take those writes.
  PsyCross's OpenAL SPU works at the `SpuSetVoiceAttr` level and would never see them.
- **Licences**: upstream PSY-Z is MPL 2.0, PsyCross is MIT, and both fit a CC0 fork. The
  Fancy2209 fork is AGPLv3, which doesn't fit.
- **Neither renderer runs on the 3DS as it is.** Both look up CLUTs in fragment shaders, and
  the PICA200 has no programmable fragment stage. PSY-Z's PSP backend already solves the same
  problem with a CPU-side texture page and CLUT cache, so it is the right template for
  citro3d. PSY-Z's GPU backend interface is a small C function table (`src/draw.h`).
  PsyCross's is a C++ OpenGL abstraction (`GR_*`) built around shaders.
- **Primitive layout is the main 32-bit issue, not `u_long`.** Both libraries make every
  primitive tag wider on the host, and FF8 depends on the PS1 layout in at least 33 structs and
  43 address-masking sites. See section 4.
- **Recommendation: fork upstream PSY-Z**, pinned to a commit. Add a `3ds` platform modelled
  on its `src/psp/` backend, change the tag to keep the PS1 layout, and fill the gaps listed
  in section 1 (mostly libpad and the libpress VLC2 calls). Borrow PsyCross's PGXP only if
  stereoscopic 3D or sub-pixel precision becomes a goal later.

## 1. Coverage of the calls FF8 makes

### How the list was made

Every function and function-like macro declared in `include/psxsdk/*.h`, plus every named
`INCLUDE_ASM` in `src/psxsdk/`, was searched for as a call in the C under `src/`, leaving out
`src/psxsdk/` itself. Counts are call sites in the C and number of files.

This is a lower bound. About 700 game functions (battle 394, menu 208, world 103 by the
2026-11-29 count in `docs/dedup-phase0.md`) and most effect overlays are still `INCLUDE_ASM`,
and their calls are not visible in C. `asm/` is not in this checkout, so the asm callers were
not counted. Run the same search over `asm/` before the gap list below is closed.

Each library was checked for a definition of the same name that is compiled into its host
build (for PSY-Z, the `PSYZ_SOURCES` list in `psyz/CMakeLists.txt`). A definition whose body
is only `NOT_IMPLEMENTED` / `PSYX_UNIMPLEMENTED`, or is empty, counts as a stub. The check
works on text, so treat a single entry as a pointer to look at, not as proof.

### Totals

Columns give implemented functions, with stubs in brackets.

| Library | FF8 uses | Call sites | PSY-Z upstream | PSY-Z fork | PsyCross |
|---|--:|--:|---|---|---|
| libgpu functions | 42 | 505 | 38 | 38 | 32 (+4 stubs) |
| libgpu macros (`setPolyFT4`, `addPrim`, ...) | 40 | 482 | 40 | 40 | 40 |
| libgte functions | 44 | 367 | 37 | 0 (+16 stubs) | 32 |
| GTE inline macros (`gte_rtpt`, `gte_ldv3`, ...) | 59 | 649 | 50 | 11 | 50 |
| libcd | 23 | 112 | 22 | 1 (+5 stubs) | 14 (+1 stub) |
| libspu | 18 | 89 | 14 | 0 (+2 stubs) | 9 (+5 stubs) |
| libetc (`VSync`, callbacks, video mode) | 5 | 105 | 5 | 3 (+2 stubs) | 4 (+1 stub) |
| libapi (events, critical sections, root counters, threads, files) | 27 | 128 | 16 (+1 stub) | 14 (+3 stubs) | 3 (+14 stubs) |
| libpad (`PadInitDirect`, actuators) | 10 | 17 | 0 (+4 stubs) | 0 | 5 (+5 stubs) |
| libpress (MDEC) | 7 | 10 | 4 | 0 (+1 stub) | 5 (+1 stub) |
| libcard | 7 | 9 | 4 (+2 stubs) | 1 (+3 stubs) | 0 (+7 stubs) |
| libc (`memcpy`, `rand`, `sprintf`, ...) | 10 | 183 | host libc | host libc | host libc |

In all, FF8's matched C calls 186 SDK functions and about 100 SDK macros.

### Gaps that matter

Calls that upstream PSY-Z or PsyCross doesn't implement. "PSY-Z" means upstream from here on.

| Library | Missing in PSY-Z | Missing or stubbed in PsyCross |
|---|---|---|
| libgpu | `BreakDraw`, `ContinueDraw`, `IsIdleGPU`, `SetDrawStp` | `BreakDraw`, `ContinueDraw`, `IsIdleGPU`, `GetDrawEnv`, `GetODE`, `OpenTIM`, `ReadTIM`, `SetDrawOffset`, `SetPriority`, `SetGraphDebug` |
| libgte | `ApplyMatrixSV`, `ApplyTransposeMatrixLV`, `LoadAverageCol`, `LoadAverageShort12`, `MulMatrix0`, `ScaleMatrixL`, `RotMatrix_gte` | the same minus `ApplyMatrixSV` and `MulMatrix0`, plus `MatrixNormal_2`, `OuterProduct12`, `SquareRoot12`, `TransposeMatrix`, `VectorNormal`, `VectorNormalS`, `VectorNormalSS` |
| GTE macros | `gte_dpct`, `gte_gpf1`, `gte_gpl1`, `gte_ldbkdir`, `gte_ldfcb`, `gte_SQR`, `gte_intpl`, `gte_ldsv`, `gte_mvmva` under these names | `gte_gpf1`, `gte_gpl1`, `gte_ldfcb`, `gte_SQR`, `gte_rtps`, `gte_ldv3c`, `gte_stsxy3c`, `gte_stsxy3_ft3`, `gte_stsxy3_gt3` under these names |
| libcd | `CdReadBreak` | `CdFlush`, `CdLastPos`, `CdMix`, `CdMode`, `CdReady`, `CdStatus`, `CdGetDiskType`, `CdReadBreak`; `CdSyncCallback` stubbed |
| libspu | `SpuGetVoiceEnvelope`, `SpuGetReverbModeType`, `SpuSetReverbModeType`, `SpuSetReverbModeDepth` | `SpuStart`, `SpuSetNoiseClock`, `SpuGetVoiceEnvelope`, `SpuGetReverbModeType`; IRQ and reverb calls stubbed |
| libpad | all 10 (it only has libetc's `PadInit`/`PadRead`) | `PadChkVsync`, `PadEnableCom`, `PadInfoAct`, `PadSetActAlign`, `PadSetMainMode` stubbed |
| libpress | `DecDCTvlc2`, `DecDCTvlcBuild`, `DecDCTvlcSize2` (it has the older `DecDCTvlc`/`DecDCTvlcSize`) | `DecDCTvlcSize2`; `DecDCTvlc2` stubbed; no MDEC at all (`DecDCTin`/`DecDCTout` don't decode; listed as TODO in its README) |
| libapi | `GetSr`, `SetMem`, `OpenTh`/`ChangeTh`/`CloseTh`; `SystemError` stubbed | events, root counters, threads and `_bu_init` stubbed |
| libcard | `_card_format`; `_card_auto` and `_card_wait` stubbed | all stubbed |

The missing GTE macros are thin wrappers over GTE operations that both software GTEs already
have, so they cost an adapter header, not new GTE code. The missing libgte functions are a few
lines each on top of either GTE. The libpad gap is the largest one PSY-Z has, but FF8 makes
only 17 calls to it.

Some calls do not need a replacement on the 3DS. `GetSr` and `SetMem` read and set
processor and memory-controller state, and `EnterCriticalSection`/`ExitCriticalSection` turn
interrupts off and on. PSY-Z maps the critical sections onto its emulated kernel's interrupt
lock.

### Two things to settle in this repository first

- **The `psxsdk/libsnd` segment.** Its named entries `sfxInit`, `sfxUpdate` and `cdTick` are not
  Psy-Q libsnd names, and `src/menu/menusav/menusav.c` calls `sfxUpdate(0, 0, &result)` in the
  shape of a memory-card library call, not a sound call. Neither library has these functions.
  Before the port maps them, someone should check against the Psy-Q libraries which library
  this segment actually is.
- **Hardware access outside the SDK.** The C still touches hardware directly in places the
  replacement layer can't intercept: SPU voice and control registers in `src/snd_dma.c` (about
  40 sites), `src/snd_voice.c` and `src/snd_note.c`, the MDEC-out DMA channel control register
  in `src/movie/movie.c` (polled for busy), and scratchpad addresses in battle, field, world, menu and Triple Triad
  code. The fork's rules already require these to become symbols. For the SPU, the useful
  symbol is a register block the backend owns (see section 3).

## 2. Licences

| Project | Licence | Fits this fork? |
|---|---|---|
| PSY-Z upstream | MPL 2.0 for `psyz/src/psyz/` and `psyz/src/platform/`; MIT for the matching Psy-Q decomp in `decomp/` and for samples and tools; `psyz/include` marked "Unlicensed" | Yes. MPL 2.0 is copyleft per file: changes to PSY-Z's own files must be published under MPL 2.0, and a distributed 3DS binary must say where that source is. FF8's code and new files we add stay CC0. Keep PSY-Z in its own directory (a submodule or a vendored copy) so the line between the two stays clear. |
| PSY-Z fork (Fancy2209) | AGPLv3 for `psyz/src/psyz/` and `psyz/src/platform/` | No. Linking it would put the whole port binary under AGPLv3. Any code taken from PSY-Z should come from upstream at an MPL commit. |
| PsyCross | MIT | Yes, with attribution kept. |
| Parasite Eve II port | CC0 | Yes, the same as this repository. Useful for its design and for reading. |
| P3P3DS | MIT | Yes, for reference and borrowed 3DS code. |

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

3. **The headers differ, and the shared structs must agree.** FF8 prototypes use `s32`/`u8`
   where PSY-Z uses `long`/`u_char`. On ARM32 these have the same size, so calls between the
   two link and run correctly as long as each side compiles against its own headers. The
   structs that cross the boundary (`RECT`, `DRAWENV`, `DISPENV`, `MATRIX`, `VECTOR`,
   `SVECTOR`, `CVECTOR`, `CdlLOC`, and every primitive) must have the same layout on both
   sides. Add a host-only test with `sizeof`/`offsetof` checks for each.

4. **Name clashes with the host C library.** FF8 calls `open`, `read`, `write`, `lseek`,
   `close`, `rand`, `memcpy`, `strcpy` and has a symbol named `index` in the `psxsdk/libsnd`
   segment. PSY-Z renames its file calls with macros (`#define open psyz_open`). The port
   needs one decision on whether the game links against newlib's versions or PSY-Z's, and the
   PS1 file calls (`bu00:` memory cards) must reach PSY-Z's.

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
   the libgte and GTE macro gaps, `SpuGetVoiceEnvelope` and the reverb mode calls,
   `BreakDraw`/`ContinueDraw`/`IsIdleGPU`/`SetDrawStp`, `CdReadBreak`, `_card_format`/
   `_card_auto`/`_card_wait`, and thread calls if the asm callers show they matter. Send
   upstream what is generic.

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

1. Run the coverage search over `asm/`, so the gap list includes calls from functions that
   are not matched yet.
2. Find out which library the `psxsdk/libsnd` segment actually is.
3. Prototype the arena-relative tag on PSY-Z's Linux build with a PSY-Z sample, to check that
   the packet walker and `ClearOTagR` work with it, before relying on it.

## Sources

- [Xeeynamo/psyz](https://github.com/Xeeynamo/psyz), [Fancy2209/psyz](https://github.com/Fancy2209/psyz)
- [OpenDriver2/PsyCross](https://github.com/OpenDriver2/PsyCross)
- [endercodezz/P3P3DS](https://github.com/endercodezz/P3P3DS)
- [Snaity-CORE/pe2-pc-port](https://github.com/Snaity-CORE/pe2-pc-port)
