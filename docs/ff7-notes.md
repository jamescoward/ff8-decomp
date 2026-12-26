# Final Fantasy VII: early notes

The owner's plan of 26 December 2026 for after FF8: a matching decompilation of FF7 (PS1), from scratch and in a repository
of its own. It runs in the background while the first tests for FFX are made (see `ffx-notes.md`). Nothing has started, and
no agent starts on it without the owner's word.

## The plan

1. **A short burst of work at the start**, by the stronger model:
   - Split the disc's programs and find the compiler and its settings. Expect the family of PsyQ tools that FF8 used, but
     maybe an older version, and different settings in different parts of the game. This hasn't been checked.
   - Match a few dozen functions in different parts of the game. They prove the settings and are the examples for the loop.
   - Set up the checks, the naming rules and the reviews before the loop starts.
   - Find code that repeats across files first, so that one match fills all its copies.
2. **A loop in the background** on a cheaper model, for the small functions, with a review of every change by the
   stronger one. That review uses some of the weekly quota.
3. **Another burst later**, for the larger functions. In FF8 the cheaper model got slow on those.

## What carries over from FF8

- The split, the comparison with the original byte for byte, `equiv.py`, the choice of the next function, the reviews and
  the schedule. These are CC0. The tools under `port/` are GPL.
- `docs/lessons.md`, and the tools for repeated code in `tools/dedup/`.

## Open questions

1. Which version of the disc?
2. Which compiler versions and settings?
3. Who confirms names, and are they needed at all before a port?
