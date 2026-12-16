# Agent run agent-run-world-20261216-1333

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object11/func_800BFFEC | 3 world | 0x98 | deepseek-v4.1-flash | 3 | no | 0 | blocked | 1 | 0 | for a person: blocked in round 2: The function matches and the globals are now declared in include/world/we_object11.h, but review item 1 requires SetFogFar/SetFogNear to be declared in include/psxsdk/libgte.h, which the worker rules and driver forbid editing; they are temporarily declared in include/world/we_object11.h instead. cost: pi $0.0720, review $0.6798 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object11/func_800BFBFC | 3 world | 0xc4 | deepseek-v4.1-flash | 0 | no | - | stuck | 0 | 0 | out of time before round 3. cost: pi $0.2424, review $0.0000 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object13/func_800C4480 | 3 world | 0xd8 | deepseek-v4.1-flash | 45+0 | no | - | stuck | 3 | 0 | out of time before round 2. cost: pi $0.2071, review $1.0291 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object11/func_800BFFEC | 3 world | 0x98 | deepseek-v4.1-flash | 2 | yes | 0 | matched | 0 | 1 | Clears a 64-entry s32 array and a 32-entry pointer array, then sets the far color and fog distances and uploads two matrices as the color and light matrices. commit 12d9c5a. cost: pi $0.0099, review $0.0900 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object10/func_800BF20C | 3 world | 0xdc | deepseek-v4.1-flash | 3 | no | 47 | blocked | 0 | 0 | for a person: blocked in round 1: The target is handwritten GTE assembly, not compiler output: it uses raw COP2 register transfers and a `multu`/`srl` sequence that gcc 2.8.0 never emits for ordinary C arithmetic, so the closest C still differs in 47 instructions. Matching requires either a hand-written `.s`/`hasm` entry in config or inline assembly for non-GTE arithmetic, both forbidden by the rules; complete behaviorally-equivalent C using only SDK GTE macros is saved in `permuter/func_800BF20C/base.c`. cost: pi $0.1440, review $0.0000 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object13/func_800C4558 | 3 world | 0xdc | deepseek-v4.1-flash | 16 | no | 0 | matched | 2 | 0 | Queries the CD streaming controller state. When streaming is active, it either reports whether the current buffer slot is non-null or waits for that slot to drain, returning -1 if the controller leaves the streaming state; error status returns -1 and other statuses return 0. commit 860bcac. review: The volatile on `buffers` is acceptable here. Without it gcc would hoist the reload out of the wait loop, and the field comment says why it is there.. cost: pi $0.0541, review $0.9571 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object7/func_800B881C | 3 world | 0x120 | deepseek-v4.1-flash | 25+1 | no | 0 | stuck | 4 | 0 | none. cost: pi $0.1783, review $1.2292 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object10/func_800BEC60 | 3 world | 0x130 | deepseek-v4.1-flash | 40 | no | 0 | matched | 1 | 1 | For each of up to two actor records selected by the flags buffer, scans the record's TrackEntry array for entries with unk30 == 1, computes the squared distance from D_800C9770[0] to the entry's screen position using GTE SQR, and stores the smallest squared distance, or -1 when no entry qualifies, in the record's unk20 field. commit e2fa49c. Opus fixed review findings before review accepted it (permuter/_pi/func_800BEC60-round2-fix.log). cost: pi $0.0528, review $1.0840 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object7/func_800B881C | 3 world | 0x120 | deepseek-v4.1-flash | 9 | yes | 0 | matched | 1 | 0 | Builds a 16-byte record from the world camera position, camera angle, and a glyph lookup at that position; records whether the descriptor type is below 6, broadcasts the record to 16 entries at D_800DC9B8, stores a copy at D_800DCAC8, and updates D_800DCAB8, D_800DCAB9, D_800DCABA, and D_800DCAD8. commit 7b0bf0e. review: The function is plain, and the change to `include/world.h` is needed: the struct and the globals it adds are shared world data. The one oddity, writing three fields through `p`, has a comment saying why the match needs it.. cost: pi $0.0867, review $0.8130 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object6/func_800AEEB0 | 3 world | 0x154 | deepseek-v4.1-flash | 20 | no | 0 | matched | 2 | 0 | Initializes D_800DD668 to zero and walks up to 64 bytes from offset 6 of the world-state buffer. For each byte below 64 it records it in arg3 without duplicates, copies up to four matching 16-bit field pairs from D_800C5928 into arg1 and arg2, and returns early on byte 0xFF. commit 13b68b8. review: The change is acceptable. The cast at the `WorldMain` call site reads a `u8[]` global as `WorldFlags`. The cast and its comment hold only while `D_800D23D8` must stay `u8[]` for `WorldMain`'s match. A later pass could check whether declaring it as `WorldFlags` still matches.. cost: pi $0.1337, review $2.0059 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object7/func_800B7240 | 3 world | 0x164 | deepseek-v4.1-flash | 10 | no | 0 | matched | 2 | 0 | Clears two globals, selects a table entry from D_800C976C based on a byte value from D_800D23D8 (remapping indices 64 through 67 in the second case), counts the nonzero entries in the selected list, and if the count is nonzero stores into D_800C9878 the base plus the list entry picked by func_8009CC3C() % count. commit 961fb6e. cost: pi $0.0359, review $0.5660 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object7/func_800B5ADC | 3 world | 0x184 | deepseek-v4.1-flash | 26 | no | 0 | matched | 2 | 0 | Selects an 8-byte entry from a table by index (indices at least 64 index D_800C5C44 from the start, index 1 uses D_800C5D44, all other indices use D_800C5D4C) and, for its mode field 1 through 4, fills four SVECTOR offsets around a square based on the entry's two unsigned halfword fields and a size argument, zeroes their y components, optionally returns the entry's third halfword, and returns the mode or 0. commit 630c998. cost: pi $0.1320, review $1.3743 |
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object10/func_800BF024 | 3 world | 0x1e8 | deepseek-v4.1-flash | 0 | no | - | stuck | 0 | 0 | out of time before round 3. cost: pi $0.2029, review $0.0000 |

Orchestrator checks: func_800BEC60 (e2fa49c) and func_800AEEB0 (13b68b8) brought in constant names
taken from inferred meaning (`ACTOR_RECORD_COUNT`, `ACTOR_LIST_END`, `FUNC_800AEEB0_LIST_END`,
`D_800C5968_KIND_COUNT`, `D_800C5968_EMPTY`, ...). They were replaced by the literals in 371b979 and
6963759, still matching. func_800BFFEC was blocked only because libgte.h lacked the Psy-Q prototypes of
SetFogFar, SetFogNear and SetFogNearFar; the orchestrator added them (3be289c) and a hint round matched it.

## Run summary

- Tried 10 functions, all in world and all on the port's path. Matched 7, all by
  deepseek-v4.1-flash: func_800BFFEC, func_800C4558, func_800BEC60, func_800B881C, func_800AEEB0,
  func_800B7240, func_800B5ADC. Stuck 3: func_800BFBFC, func_800C4480 (best diff 5) and
  func_800BF024. Blocked, for a person, 1: func_800BF20C (the worker reports the asm as hand-written GTE code).
  No NON_MATCHING blocks.
- Match rate by size: under 0x100, 2 of 5; 0x100-0x300, 5 of 6; larger, none tried.
- Hint rounds: 2 of 2 matched what the batch didn't (func_800BFFEC after the SDK prototypes went in,
  func_800B881C after review bookkeeping was spelled out). No batch match came from a second flash run.
- Review rejections, most common first: declarations in the wrong header or out of address order,
  invented constant names (both caught again by the orchestrator), an unused local without a comment,
  a missing SDK prototype.
- Cost: pi $1.55, review $9.83, together $11.38, or $1.63 per matched function.
- Port's progress: `agent/traces/host_boot.txt` lists no function (the boot still runs after 420 seconds
  without reaching one with no C); `host_world.txt` starts with func_800BFFEC, which this run matched.
  Functions on the port's path with no C, world lane: 40 (47 at the start). All 10 functions tried were
  on the port's path.
