# Macros and check options that effects sessions asked for

Collected by the lead session on 30 December 2026. The owner's decision that day: the packet link gets a proper write-up in the days that follow,
everything else waits until after the release. Nothing here is allowed yet. Every function below has guarded C or C for the port that
behaves like the original, so all of them play; the macros would only turn them into matches.

## For each request, before it goes to the owner

- How many functions match with it, tried, not guessed, and which.
- Whether Sony's kit has it (`inline_c.h`, `gtemac.h`, DMPSX), or another PS1 game's decompilation, or only our own guess.
- Whether a developer of 1998 would have written it. How it differs from what is allowed already.
- Requests that are the same thing in other words count as one.

## Packet link (write-up first)

Adding a primitive to the ordering table the way these effects do it. Seen in func_801A3F88, func_801A5744 of 243 and its copies in about 50 effects, func_801A40F8 of 243,
func_801A3D14 of 223. An earlier session matched func_801A5744 with it and two more macros, one of them like `setFadeQuadTail`.

## GTE

| What it does | Where |
|---|---|
| gte_func_801A119C_rt without its `andi` | 327 to 330, 187, 326 |
| The GTE's result straight into the translation vector | 191 func_80195304, six functions in 187, their copies in 326 |
| Store IR1 to IR3 at an offset of -8 | 314 (3E50, 64B4), 316 (0BA0, 1CE4) |
| IR1 to IR3 into registers | 13 functions; the owner said no on an earlier day |
| Read or store IR2 only | 210 (72F0), 338 (4D6C), 317; the owner said no for 317 |
| Distance with the sum of squares not stored, or `sqr 0` | 290 (4444), 308 (435C), 304, 323, 140; the owner said no for 140 |
| Load a difference together with its pad | 291 func_80196D8C |
| Store IR1 and IR2 as bytes, shifted right by 3 | 303 |
| Load and store only IR1 and IR2 around `gpf` | 139 |
| Store OTZ >> 2 as a halfword | 132 |
| Load only x and z into V0 | 301 func_801A3258 |
| Store MAC1 << 12 | 66 func_801A56E0, 148 func_801A079C |
| Store IR2 only (`mfc2`, `nop`, `sh`) | 215 func_801A51D0, 216 func_801A845C, 70 func_801A65DC, 251 func_801A5E0C |
| IR1 to IR3 into the translation (see 191 above) | 157 func_801A0B10 |

## Others

- `do { } while (0)`, allowed for func_801A0F10's family of 58, for 218's four triangle functions too (func_801932BC, func_80193B70, func_80194590, func_80194EE4).
- Two macros for Meltdown.
- 43 effects whose small function passes on a register the original leaves unset (leftover `$a0`): two lines each in `arg_check.txt`. The owner preferred to wait for something neater.

## Options for the checks (stricter than macros)

- equiv.py skips a trial that reads the word where the original saved a register: 13 copies of one handwritten function (240's func_801A3DD8).
- An `equiv.txt` option for 229's func_801A40F0.

## Jump tables that no C can place

The table's address minus the start of its file's .rodata isn't a multiple of 8, so the file needs a split in `config/ff8.yaml` first. Battle: func_800D636C, func_800DB280,
func_800DF9A4, func_800E1270. Effects: 85 func_801B31D4, 87 func_801B3FF8, 88 func_801B3988, 95 func_801A8058, 99 func_801A2A88, 100 func_801A38BC. This needs no permission, only
work: 16 or more private functions become public for each of 95 and 99.
