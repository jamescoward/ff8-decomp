# ff8-decomp: things to talk about

Raw notes, not prose. Numbers as of 2026-12-16.

## Context
- Matching decomp of Final Fantasy VIII (PS1, USA). C must compile back to the original bytes.
- Fork with an extra goal: a native port, New 3DS first.
- Work started 2026-11-27. About 120 pull requests in three weeks.
- All of it done from a phone so far. No desktop.

## How the work gets done
- Agents do the matching. I set the rules, design the gates, decide what runs and on what model.
- Unattended loop: orchestrator picks a function, a worker model tries to match it, gates check it, a reviewer reads it, it merges.
- Lanes (core, world, menu, effects) run in parallel on separate branches, every 6 hours.
- Model per job: cheap model (deepseek flash) first, Fable when it fails, Opus as fallback when Fable's quota runs out. Opus reviews.
- Fable and Opus have separate usage limits, so the loop keeps going when one runs out.
- A sweeper merges green agent pull requests. A digest pushes to my phone every few days.
- One-off burst: spent the rest of a week's quota in 20 hours. About 200 functions. Measured cost per match per model from it.

## Gates (why agent output can be trusted)
- Byte-exact: every commit must rebuild every binary to the original SHA1. CI checks with the real disc.
- Lint for project rules, scope check (worker can only touch what it should), compiler warning check, portability checks.
- equiv.py: runs the original asm and the C side by side in a small MIPS interpreter from random states, compares calls, stores and return values. Used for code that doesn't match byte for byte.
- Mutation testing on equiv.py: planted bugs in C, measured how many it caught. 59% to 81% after fixes.
- Adversarial review: separate agents told to find what the gates miss. Found real bugs that had passed, and holes in the gates. Fixed both.

## Numbers
- Agent state: 346 functions matched, 70 in guarded NON_MATCHING form, 30 stuck, 145 skipped.
- Effect overlays: about 31,500 asm functions, mostly copies. About 5,000 distinct after grouping identical code.
- Dedup: fingerprint identical functions across 343 overlays, match one, copy the C to the rest.
- Burst: deepseek flash matched effect functions for a few cents each; Fable $0.50 to $1.50; worker + review spend about $160 for the burst.

## Lessons
- Most lost matches weren't model failures. The C matched; a gate or review rejected it for something unrelated. Fixing the pipeline beat upgrading the model.
- Opus did worse than Fable as a worker on hard functions.
- Copying matched C to identical functions is worth more than any model choice for the effect overlays.
- A tool missing one input (the survey file) made the loop give the same function to twelve workers. Found it from the run logs.
- Some functions can't be C at all (hand-written asm, data the build config owns). Detect and skip them.

## The port
- Builds the decomp natively for 32-bit Linux and the 3DS (devkitARM). Both in CI.
- PSY-Z replaces the PS1 SDK.
- Host program boots to the title screen and plays NEW GAME into a field.
- Fixtures start the port straight in a field, the world map or a battle.
- RAM comparison: run the same fixture in the port and in an emulator, diff main RAM at the same frame. Every difference must be explained. Found real port bugs on the first run.
- 3DS build boots to the title menu in the Azahar emulator.
- Functions the port reaches with no C are traced and fed back to the matching loop as top priority.

## Licensing
- Decomp and tools CC0. Port GPL-3.0-or-later so it can reuse ff9-3ds code. Code only moves CC0 to GPL, never back.
- No game data in the repo. Checked in CI.

## Next
- Core binaries to 100% C. World map and battle running on the host.
- 3DS renderer, then hardware testing after Christmas.
- Naming loop: emulator evidence (trace, knock a function out, compare screenshots), a person accepts names in batches.
