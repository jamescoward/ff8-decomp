# Agent run agent-run-effects-x-20261224-0733-2

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-24 | asm/ovl/effect_006/nonmatchings/effect_006/func_80195E6C | 9 effect | 0x90 | opus | by hand | no | 0 | matched | 0 | 0 | Allocates a 0x80 byte block for a battle slot, stores the slot in it, runs func_8019602C on it, sets the drawing limits to 320 by 208 with no offset, copies two words from the slot into it, clears its counters and a flag byte, and returns the block. |
| 2026-12-24 | asm/ovl/effect_264/nonmatchings/effect_264/func_801A4B2C | 9 effect | 0x90 | opus | by hand | no | 0 | matched | 0 | 0 | Allocates a 0x80 byte block for a battle slot, stores the slot in it, prepares it with func_801A4CEC, sets the drawing limits to 320 by 208 with no offset, copies two words from the slot into it, clears its counters and a flag byte, and returns the block. Copied from effect_006 func_80195E6C. |
| 2026-12-24 | asm/ovl/effect_018/nonmatchings/effect_018/func_801A6AD8 | 9 effect | 0x1c0 | opus | by hand | no | 0 | matched | 0 | 0 | Takes the next record of a ring of records, marks it used, copies a position into it and fills six values with a base plus a random amount from the entry. When the entry's mode is 6 it replaces x and z with a distance and an angle worked out from them. |
| 2026-12-24 | asm/ovl/effect_223/nonmatchings/effect_223/func_801A57A0 | 9 effect | 0x134 | opus | by hand | no | 0 | matched | 0 | 0 | On the first call reads a number of frames from the script and the number of parts of an animation entry. After that it passes the parts one at a time to func_800BFE1C, spread evenly over those frames. |
| 2026-12-24 | asm/ovl/effect_070/nonmatchings/effect_070_5440/func_801A5964 | 9 effect | 0xd0 | opus | by hand | no | 0 | matched | 0 | 0 | Works out a weight from a frame counter: it rises to 4096 over the first span, stays there for the second and falls over the third. Then it draws a coloured quad with that weight through func_801A58A8 and moves the packet pointer on. |
| 2026-12-24 | asm/ovl/effect_129/nonmatchings/effect_129_2FF8/func_801A5658 | 9 effect | 0x2d8 | opus | by hand | no | 0 | matched | 0 | 0 | Goes through all triangles and quads of a model and has a record written for each with its centre and its corner numbers. It also stores an index with the start of every record. |
| 2026-12-24 | asm/ovl/effect_237/nonmatchings/effect_237/func_801AD8E4 | 9 effect | 0x21c | opus | by hand | no | 0 | matched | 0 | 0 | Measures the distance between two entries along the axes chosen by flags, divides it by a script value and stores the result as a speed in the current entry. It then runs an update function and moves the script on by five values. |
| 2026-12-24 | asm/ovl/effect_206/nonmatchings/effect_206/func_801974C4 | 9 effect | 0xd4c | opus | by hand | no |  | nonmatching | 0 | 0 | Builds a curved grid of points row by row, projects it and draws its lines in both directions, single coloured or shaded depending on a table. Two flags add a second and a third grid of lines, laid flat at a fixed height. |

## Run summary

Effects lane, track x, Opus only. This is the second part of the run that started at 07:33 UTC, after pull request #440.

- 39 functions went from NON_MATCHING or asm to matching C, 33 of them copies, and func_801974C4 (effect_206) got
  NON_MATCHING C. All are the orchestrator's own work; the driver ran nothing in this part, so there is no cost to give.
- By size: func_80195E6C is under 0x100, func_801A6AD8, func_801A57A0, func_801A5964, func_801A5658 and func_801AD8E4
  are from 0x100 to 0x300. Sharing one local between uses that had the same register in the asm gave three of the six.
- Track x has almost nothing left that no run has tried: what remains as asm is hand-written, or needs a macro or another decision
  from a person. The NON_MATCHING functions that aren't held back by a macro are the best place to look next: func_801B224C
  (effect_018, 8 copies), func_801A4FB4 (effect_234) and func_801A343C (effect_301) are a few instructions off.
- Review: one Opus subagent review against agent/review.md; its findings were fixed.
- Port: 0 functions on the port's path have no C, and none of this part's functions is on it. The port's host build was
  skipped, because its submodule is in a repository this session can't read.
