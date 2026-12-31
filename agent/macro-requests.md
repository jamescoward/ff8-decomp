# Macros and check options that effects sessions asked for

Collected by the lead session on 30 December 2026, checked against `main` on 31 December. The owner's decision on the 30th: the packet link gets a
proper write-up, everything else waits until after the release. Nothing here is allowed yet, unless a row says so.

Every function below behaves like the original in the port, so all of them play; the macros would only turn them into matches. Most have guarded C
in `src/`. 72 effect functions have no C in `src/` and get theirs from `port/`: the 57 with the leftover `$a0`, the 13 handwritten ones (both below)
and `func_80197EE4` and `func_80198708` of effect 204.

The functions named in the tables were looked up and are all still guarded. Rows that only name effects weren't tried again.

## For each request, before it goes to the owner

- How many functions match with it, tried, not guessed, and which.
- Whether Sony's kit has it (`inline_c.h`, `gtemac.h`, DMPSX), or another PS1 game's decompilation, or only our own guess.
- Whether a developer of 1998 would have written it. How it differs from what is allowed already.
- Requests that are the same thing in other words count as one.

## Packet link

**Decided on 31 December 2026:** the owner leaves this until after the release, so neither macro is allowed now. The lead session's proposal for then is narrower than the
recommendation below: only a version that tells the compiler that it changes the pointer (`"+r"`). It covers the 69 small functions (func_801A3F88 and func_80195908 with their
copies), and not the 116 that need the hidden side effect. The trial branch stays, unmerged.

**The question for the owner:** may effect functions use one more inline asm macro, `link_func_801A3F88(ot, p)` (a placeholder name), and may func_801A5744 and
its copies use a second one, `tail_func_801A5744(p)`? Tried on the branch `claude/trial-packet-link`, which isn't for merging.

**What it is.** Game code draws by putting each primitive into the ordering table, a list the GPU walks. Sony's `addPrim` macro does that in C. Some effect functions
do it with 14 instructions that are the same every time, always in `$a0` to `$a3`, whatever the code around them does:

```
lui  $a2, 0xFF              # the two masks, loaded again at every use, also inside a loop
ori  $a2, $a2, 0xFFFF
lui  $a3, 0xFF00
lw   $a1, 0($t0)            # $t0 is the primitive, $v0 the table entry
lw   $a0, 0($v0)
and  $a1, $a1, $a3
and  $a0, $a0, $a2
or   $a1, $a1, $a0
sw   $a1, 0($t0)
lw   $a0, 0($v0)
and  $t0, $t0, $a2          # the primitive's own pointer loses its top byte
and  $a0, $a0, $a3
or   $a0, $a0, $t0
sw   $a0, 0($v0)
```

### How much it gives

I searched the machine code of every split function in the game for these 14 instructions with any two registers for the primitive and the table entry. 186 functions
have them, all in battle effects; main, battle, world, field and the menus have none. None of the 186 is matched today. They are five different functions and their
copies. For the count, every copy got the C and `make verify EFFECTS=all` reported Match for all binaries.

| Function | Copies | With the link alone | With the link and the tail macro |
|---|---|---|---|
| func_801A3F88 of 243 | 58 | match | match |
| func_80195908 of 202 | 11 | match | match |
| func_801A40F8 of 243 | 58 | match | match |
| func_801A5744 of 243 | 58 | 13 instructions differ | match |
| func_801A3D14 of 223 | 1 | no | no |
| **Matches** | **186** | **127** | **185** |

- So it helps on its own, but func_801A5744 needs help. The three macros an earlier session named for it are this link, `setPrimLen`, which is allowed already
  (func_801A40F8 uses it too), and the tail: `setFadeQuadTail` of `src/btl_transition.c` with a length of 10 instead of 7 and the offset 0x28 instead of 0x1C.
- func_801A3D14 has the block once, but its C is 73 instructions shorter than the original, so most of what is missing there is ordinary work. I didn't try to match it.
- Guarded effect functions would go from 1358 to 1173. **No effect becomes fully matched by it**: each of the 58 has other guarded functions. Players notice nothing.

### Where it comes from

- **Sony's kit:** the library function `AddPrim` in this game's own executable is the same sequence, instruction for instruction and in the same order, also where it takes the
  top byte off the primitive's pointer in place. Only `$v1` and `$v0` became `$a1` and `$a0`. In a function that is harmless, since the pointer is a copy. Somebody most
  likely took the library function's code and made an inline version of it, to save the call.
- As a macro I haven't found it in the kit. `libgpu.h` has `addPrim` only in C. I couldn't check Sony's own `inline_c.h`, `gtemac.h` and the DMPSX manual, because
  I had no copy I could reach. This is the main gap in this write-up.
- **This game elsewhere:** `addPrimFast` in `include/common.h`, used in 25 files, is another handwritten way to add a primitive. So its developers did write such macros.
- **Other games:** the [Ape Escape decompilation](https://github.com/SSZero88/apes-escaped) says about 52 of its functions add primitives with an inline asm macro of the original. It is
  the same as our `addPrimFast`, not this one. I found this exact block in no other project. Nothing was copied.
- **Would a developer of 1998 have written it?** I think so. The compiler picks registers to suit the code around, and moves constants out of loops. Here it does neither,
  in five functions that have little in common. I know no other explanation than inline asm.

### The C now, and with the macro

func_801A3F88 now, guarded:

```c
static void func_801A3F88(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_801A3F88_COUNT) {
        addPrim(&D_801CCF60->unk4C[arg0], arg1);
    }
}
```

With the macro, matching:

```c
#define link_func_801A3F88(ot, p) __asm__ volatile ( \
    "li     $6, 0xFFFFFF;" \
    "li     $7, 0xFF000000;" \
    "lw     $5, 0( %0 );" \
    "lw     $4, 0( %1 );" \
    "and    $5, $5, $7;" \
    "and    $4, $4, $6;" \
    "or     $5, $5, $4;" \
    "sw     $5, 0( %0 );" \
    "lw     $4, 0( %1 );" \
    "and    %0, %0, $6;" \
    "and    $4, $4, $7;" \
    "or     $4, $4, %0;" \
    "sw     $4, 0( %1 )" \
    : \
    : "r"(p), "r"(ot) \
    : "$4", "$5", "$6", "$7")

static void func_801A3F88(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_801A3F88_COUNT) {
        link_func_801A3F88((u32 *)(arg0 * 4 + (s32)D_801CCF60->unk4C), arg1);
    }
}
```

In func_801A40F8 and func_801A5744 the guarded C writes the lost top byte out (`poly = (POLY_FT4 *)PSX_LINK_ADDR(poly)`). With the macro that line goes away, because the
macro does it.

### How it differs from what is allowed

- **It isn't on the list.** AGENTS.md names each allowed macro and says no other inline asm is allowed. CONTRIBUTING.md is milder: inline asm is okay when the original
  clearly had it.
- **The reason is weaker than for the GTE macros.** Those hold instructions that C can't produce. These 14 are ordinary; C only can't put them in these registers.
  `setPrimLen` was allowed for a reason of this kind, but it is two instructions.
- **It changes its argument without telling the compiler.** Inline asm has a way to say so (`"+r"`). With that, the two small functions still match, but func_801A40F8 then
  differs in 24 instructions and func_801A5744 in 97. A local copy of the pointer in the macro doesn't work for them either. So 116 of the 185 need the version that
  breaks gcc's rules. The original must have broken them too: in func_801A5744 a second pointer that gcc made from the first keeps its top byte.
- **The C around it isn't all nice.** The 69 small functions need the entry's address as `index * 4 + (s32)base` instead of `&base[index]`, so a cast and a raw offset.
  func_801A40F8 repeats a clamp in both branches of each `if`. func_801A5744 uses one variable for several unrelated values. A reviewer should look at each of these first.
- **The port** needs its own version, which takes the top byte off the pointer as a visible assignment. The trial has none, and I didn't build the port or run `equiv.py`
  with it.

### Recommendation

Yes to both macros, for these functions only: a function may use the link only where the original has all 14 instructions, and the header says that it changes `p`. The
port's version comes in the same pull request. It is the best supported request in this file: Sony's own function has the same code, and 185 functions match with it. If only
one is wanted, take the link; the tail alone gives nothing. It can wait until after the release, since it changes nothing that plays.

**The strongest reason against it:** the macro says something untrue to the compiler, and to the reader. `link_func_801A3F88(ot, poly);` looks as if it leaves `poly` alone, and the
lines after it only work as they do because it doesn't. The guarded C says so openly. A yes swaps honest C that plays correctly for a hidden side effect, 185 times, and in return
only the number of matches goes up. It also moves the line from "instructions C can't write" to "registers C won't pick", and the next request can point to that.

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

- The `do { } while (0)` around `gte_ldv3` (`gte_ldv3_block`), allowed on 29 December, for 218's four triangle functions too (func_801932BC, func_80193B70,
  func_80194590, func_80194EE4).
- A `do { } while (0)` for the function that sets a texture frame, func_801A0AE0 of 100 and func_801A1D44 of 95. It has 22 identical copies: effects 8, 14, 74, 79,
  80, 83, 84, 86 to 88, 90 to 100 and 345. Tried on 100: it matches with the `do { } while (0)` around the first
  `entity->unk130 = ...; entity->unk132 = ...;` pair, and with none of the 12 other places tried. Without it one load is an instruction early. This is what
  AGENTS.md forbids: a loop that only holds instructions in place. The allowed one holds an SDK macro, this one would hold two plain assignments.
- Two macros for Meltdown.
- 57 effects whose small function passes on a register the original leaves unset (leftover `$a0`, func_801A0298 of 6): two lines each in `arg_check.txt`. The owner preferred to wait for something neater.

## Options for the checks (stricter than macros)

- equiv.py skips a trial that reads the word where the original saved a register: 13 of the 16 copies of one handwritten function (240's func_801A3DD8). The other three
  have guarded C.
- Done without an option: 229's func_801A40F0 has guarded C since then, and a plain line in `equiv.txt`.

## Jump tables that no C can place

The table's address minus the start of its file's .rodata isn't a multiple of 8, so the file needs a split in `config/ff8.yaml` first. This needs no
permission, only work.

- Left, in battle: func_800D636C, func_800DB280, func_800DF9A4 and func_800E1270. All four have guarded C.
- Done in #678: the files of effects 85, 87, 88, 95, 99 and 100 are split, and #686 did the same for 90. The functions with the tables match now: 85 func_801B31D4,
  87 func_801B3FF8, 88 func_801B3988, 90 func_8019D1E8, 95 func_801A8058, 99 func_801A2A88 and 100 func_801A38BC.
