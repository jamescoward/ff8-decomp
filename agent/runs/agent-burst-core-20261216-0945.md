# Agent run agent-burst-core-20261216-0945

This branch holds only the summary of the decomp burst of 2026-12-15 and 2026-12-16 (13:00 UTC
to 09:30 UTC). Two sessions ran the `core` and `effects` lanes: the first until its usage ran
out around 23:00 UTC, then a stand-in for the rest of the night. Each batch has its own run log
in this directory (agent-burst-core-* and agent-burst-effects-*), with a row per function.

## Burst summary

Pull requests merged: #104, #106, #107, #108 and #109 (first session), #111 and #112
(stand-in), #113 (stand-in, merged at the end), and #110, a separate change that matched
effect_029's script dispatcher and moved its copies' handler tables into `.rodata`.

Counted from the run logs, by each function's last result:

| | core | effects |
|---|---:|---:|
| matched | 4 | 118 |
| NON_MATCHING added | 1 | 0 |
| stuck or skipped | 6 | 9 |

The effects figure does not include #113's 17 matches or #110's dispatcher.

Matched by worker model: fable 57, opus 59, flash 6. NON_MATCHING: 1 (fable, func_800D674C, a
`$gp` scratchpad function). No existing NON_MATCHING block was converted to a match.

Copies filled by `tools/dedup/propagate.py`: 55 (1 in #106, 11 in #108, 43 in #112). #110
moved 160 copies' handler tables of the effect_029 dispatcher into `.rodata`, ready for
propagate.py once it can declare a copy's globals.

Cost recorded in the run logs: workers $126.98, review $33.29.

Port: no function the host program reaches lacks C (the trace ran on 2026-12-15 with NEW GAME
chosen and was still running after 420 seconds). `pick.py stats --lane core` gave 87 functions
on the port's path with no C at the end.

## For a person to look at

- The core lane stalled overnight. Three port functions (func_800ACF84, func_800B44D8,
  func_800BFE1C) compiled to the original bytes, but the modern-compiler warning check (host
  gcc `-Wreturn-type -Wuninitialized` on the touched files) kept rejecting them. The warnings
  come from older functions in the same files that really do return without a value or read an
  unset variable in the original. Pull request #111 has the details. That check needs a way
  to accept a warning the original code really causes, or the core lane will keep losing
  matches in those files.
- About 900 copies of matched effect functions can't be filled by `propagate.py` because each
  overlay must declare its own copy of a global (for example the script cursor `D_801CCF7C`)
  first. Teaching propagate.py to declare it would fill them without a worker each, the 160
  dispatcher copies #110 prepared among them.
- func_801A024C in effect_017 is handwritten assembly (trapping add and sub, raw GTE moves,
  no stack frame). It and its copies, 129 in all, are recorded as skipped (#112).
- effectTrailAim in effect_016_D22C and effect_061_D22C matched but ran out of rounds on
  review; they stay asm and will be offered again.
