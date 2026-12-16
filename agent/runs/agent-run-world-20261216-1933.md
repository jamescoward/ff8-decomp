# Agent run agent-run-world-20261216-1933

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-16 | asm/ovl/world/nonmatchings/we_object6/func_800AE31C | 3 world | 0x1fc | deepseek-v4.1-flash, fable | 50+2 | no | 0 | stuck | 2 | 2 | Not stuck. The earlier base.c used types that did not exist; once it used the real ActorRecord and TrackEntry types it matched, and `make verify-world` reports MATCH. cost: pi $1.2777, review $1.4112 |

## Run summary

Merged pull request #128 (the previous world run) in step 1 before starting.

One batch ran. It stopped with exit status 2 after its third function: the opencode provider answered `503 Account authentication is unavailable` twice in a row, so the flash workers could not run. No further batches or hint rounds were started, because hint rounds also use flash.

- Functions tried: 3. Matched and committed: 0. NON_MATCHING: 0. Stuck: 1. Errors (not recorded, the next run starts them again): 2 (func_800B83B4 and func_800AE0C8, both lost to the provider failure).
- Matches per model: none. Match rate by size band: under 0x100 none tried; 0x100-0x300 0 of 3; larger none tried.
- Fable run matched what flash didn't: once in bytes (func_800AE31C, best diff 0), but its round failed lint and the function's 40 minutes ran out before another round. Flash's own byte match of it was rejected by review twice (the second time after the Opus fixer), so it stays `stuck` for a hint round in a later run. Fable did not fall back to Opus.
- Review rejections: 2 on func_800AE31C, both for the type changes around `ActorRecord` and `TrackEntry` in `include/world.h` and `include/world/we_object10.h`; lint failed twice on the same function.
- Recorded four hand-written functions in we_object11 (func_800C3278, func_800C3674, func_800C3714, func_800C3918) as skipped for a person.
- Cost: pi $1.3698, review $1.4112, $2.78 in all, with no match to divide it by.
- Port's progress: the world fixture's trace on `main` still starts with func_800BFFEC (already matched; the world lane doesn't trace). The host build linked and `gen_relocs.py` ran. Functions on the port's path with no C in the world lane: 40 (40 at the start). All three functions tried were on the port's path.
