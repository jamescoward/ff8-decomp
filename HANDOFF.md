# Where the review and follow-up work stands

Written 2026-12-15, part-way through the session, in case it is cut off. This branch
(`claude/session-notes`) holds only this note. Do not merge it.

Everything below was done in private built copies of the tree under the session's scratchpad
(`/tmp/claude-0/s/703253546678/scratchpad/tree-*`). The scratchpad may not survive, so only
what is pushed counts. A fresh container gets a built tree with
`bash tools/agent/setup-cloud.sh`.

## Picking this up in a new session

A new session starts on `main` and will not see this file unless it is told to. Start it with:

> Read `HANDOFF.md` on branch `claude/session-notes` (`git fetch origin claude/session-notes &&
> git show origin/claude/session-notes:HANDOFF.md`) and carry on from "Next, in order".

Then:

1. Run `bash tools/agent/setup-cloud.sh` to get the disc and a verified build (needs the
   environment's R2 variables; about 15 minutes).
2. Look at what landed since this note: `git log --oneline cfc00d4..origin/main`, the open pull
   requests, and `git log origin/main..origin/<branch>` for each branch in the table below.
   Work that was not pushed is gone; redo it from the lists here.
3. Give each job its own copy of the built tree (`cp -a`), so parallel jobs don't share a
   working directory or a build.

What this note does not hold: the reviewers' full reports (the lists below are condensed from
them, with the file and line references kept), and the reports of the two reviews that had not
finished. If those two never reported, run them again: the planted-bug test of
`tools/portability/equiv.py` (mutate NON_MATCHING C and see what the tool passes), and the
review of `config/portability/` (try to fix sampled baseline entries with the match kept, and
look for native-build hazards no checker covers).

`handoff/` on this branch has the reviewers' scratch scripts: `handoff/gates/` reproduces the
lint and driver evasions (they expect a worktree at a path set in each script), and
`handoff/nm-read/equiv2.py` is `equiv.py` with the trial seed mixed into the value an external
call returns, with its results over the 69 functions.

## After the burst (set up 2026-12-16 10:20 UTC)

The decomp burst ran from 13:00 UTC on 2026-12-15 to 09:30 UTC on 2026-12-16 and handed back
correctly: the regular relay (`trig_01TtgK3kwz7dN3TnM3CheExc`, three Opus lanes every 6 hours)
is enabled, and both burst wake-ups (`trig_0165iGeQZFwUonXpDjPsd2aS`,
`trig_01HNiChvuqjDaVR5c9VXFuyT`) are disabled. Its summary is
`agent/runs/agent-burst-core-20261216-0945.md` on main (#114). On main, INCLUDE_ASM went from
32,217 to 32,022: effects 31,680 to 31,489, core 537 to 533, NON_MATCHING 69 to 70. #105 (picker:
one worker per group of copies, survey required) merged during the burst.

Two sessions now run on their own, each woken every 4 hours (minute 22) by its own scheduled task
and turning that task off when finished or blocked:

- "ff8-decomp port plan: C7 and C8" (`session_01NmtTNeQLAjJ1H8GtgUnPtV`, Fable), woken by
  "ff8-decomp port plan wake-up" (`trig_01VzFG4ki8dRPqAdYt4aXzbK`). C7 then C8 of
  docs/port-plan.md, one pull request each, branches `claude/port-plan-<task>`.
- "ff8-decomp agent loop: burst lessons" (`session_01NmtTNg5aMiP3Bniw6objsv`, Opus), woken by
  "ff8-decomp burst lessons wake-up" (`trig_01UoMWtWWejiATPyUiDAfQRd`). Four tooling changes, one
  pull request each, branches `claude/loop-<topic>`: (a) driver/gate fixes that lost functions
  whose C already matched (warning check counts only new warnings, owner-header include breaking
  another function, driver runs EFFECTS=all, check include/effect/lib before adding headers);
  (b) propagate.py declares a copy's symbols and prototypes (about 900 copies waiting) and runs
  on touched overlays only; (c) worker ladder flash, then Fable, then Opus only when Fable hits
  its usage limit (Fable has its own limit, separate from Opus); (d) picker skips handwritten
  and config-blocked functions.

Burst lessons, from its run logs: in core, most "stuck" functions had C that compiled to the
original bytes and lost on the gates, not the match; Fable did better than Opus as a core
worker (small sample); flash matched most effect functions it tried for a few cents, Fable
nearly all at $0.5 to $1.5 each.

The old scheduled task "Port plan next task (old, no repo access: delete)"
(`trig_01FW9knV2Nv32Cs62isRXiJu`) can be deleted by the owner; "Port plan next task"
(`trig_01Pum7zspAvmta8yFF3hoDwG`) is disabled and superseded by the port plan session.

## Work in flight

| Job | Branch | State when this was written |
|-----|--------|-----------------------------|
| Fixes from the reviews | `claude/busy-ritchie-m81n2a` | Three commits pushed, more to come. No pull request yet. |
| Dedup | `claude/dedup-179729463630905` | Nothing pushed yet. Working on step 1 (uncommitted changes to `config/ff8.yaml` and effect symbols files). |
| Planted bugs against `equiv.py` | `claude/equiv-fixes-...` | Review done (see below). Now turning its prototype fix into a pull request. |
| Portability baselines | `claude/baseline-fixes-...` | Review done (see below). Now turning its verified patch into a pull request. |
| Naming | not started | Waits for the fixes to merge. |

Agreed with the owner: each job is its own pull request, squash-merged once CI passes. No AI
attribution in commits or pull requests (AGENTS.md).

### Fixes (`claude/busy-ritchie-m81n2a`)

Pushed so far:

- `4e05009` Keep a stray .s from replacing C, and verify against the pinned sha1 (G2, part of G4)
- `a51b561` Store the result flag in func_800DF16C when func_800DD238 succeeds (C9)
- `6bb64d9` Make lint see new files and close the ways round its rules (G1, G12)

Still to do, in priority order. Check `git log origin/main..origin/claude/busy-ritchie-m81n2a`
first, since more may have landed after this note.

Gates:

- G3: decide "is it C now" in `tools/agent/pi_pilot.py` from the built object, not a regex on
  the file; lint rejects `#if 0` and any `INCLUDE_ASM` not written literally.
- G4: tighten `check_scope` to the item's file and header; deny `*.s`, `*.inc`,
  `include/include_asm.h`, `psxsdk/`; hash `original/` before and after each worker round.
- G5: the Makefile `EFFECTS` exception accepts only added `effect_NNN` tokens.
- G6: verify every binary the change affects (from the `.dep` files) and count warnings over
  every rebuilt object.
- G7: start workers with an explicit environment, without the R2 disc keys.
- G8: refuse `--no-review` with `--commit` or `--batch`.
- G9: `tools/check_no_game_data.sh` also checks the game's own formats (ovl, x, o, elf, dat, lzs).
- G10: put the function's `.s` in the reviewer prompt for NON_MATCHING candidates.
- G11: take the reviewer's verdict from its last line; `tools/portability/run.py` fails a full
  run when nothing is built; lint's prototype check accepts a brace on the next line; the
  `#ifndef NON_MATCHING` prototype at `src/battle/bc_object18.c:51`.
- G13: new lint rules: function-named view cast over a typed global, `getScratchAddr(N)` with
  N other than 0xE4 in battle, duplicate typedef names, duplicate `FUNC_x_<suffix>` defines,
  local prototypes that repeat a header, includes of `port/`, additions to
  `config/reloc_addrs.txt`, Doxygen tags, pointer compared with `0`. Host gcc
  `-Wreturn-type -Wuninitialized` on touched files if it can be made reliable.
  No rule forcing placeholder parameter names (the owner accepts likely names).
- G14: `tools/portability/decl_check.py` compares the struct names of pointer parameters.
- G15: remove the 300-character cut on `agent/state.json` notes.
- G16: rewrite `agent/worker.md` lines 50-61 so a worker extends the shared struct and flag
  family before making a private view; let the loop verify a shared-header change.

Battle code (the match must hold for all of these):

- C1: two typedefs named `D_80103420_Struct` (`include/battle/bc_object17.h:44`,
  `src/battle/bc_object18.c:78`); remove `config/portability/decl_check.txt:548-557`.
- C2: prototypes that disagree with definitions: `func_800D422C`, `func_800D2F14`,
  `func_800A5F24`, `func_800D3044`, `func_800BD1B4`, `func_800D1F70`, `func_800D2044`.
- C3: `src/battle/bc_object17.c:432,474,476` use `getScratchAddr(0xF6/0xFA/0xFF)` to reach
  fields of the block at 0xE4 + 0x48.
- C4: add the missing halfword to `EffectSkeleton` and retire the per-function views of it,
  of `D_800F1AB0` and of `D_800EF2D0`.
- C5: duplicate flag names for bits `include/battle.h` already names.
- C6: missing returns and uninitialised reads that the asm really has (`func_800B8A98`,
  `func_800B6764`, `func_800C8E54`, `func_800D15B4`, `func_800B8564`): comment them and add
  entries to `docs/port-requests.md`.
- C7: small ones: `func_800B8A98_Node.unk4`, `ptr[1] = 0xFF` at `bc_object11.c:1069` and
  `bc_object9.c:1524`, the bare range test at `bc_object10.c:1672`, the wrong comment above
  `func_800B8B60`, the wrong parameter name `angle` in `func_800C96E4`.
- C8: wrong notes in `agent/state.json`: `func_800BD508` (inverted), the notes that call
  `D_800F02E8`, `D_800F02F4`, `D_800F0278` sound state while neighbours call them camera or
  transition state, `func_800C0BB8`, `func_800B59CC`, `func_800B8314`, `func_800B8564`,
  `func_800BB024`, `func_800C6198`, `func_800C5BC8`, `func_800D4630`, `func_800D0EF8`, nine
  notes cut at 300 characters, four entries with no description.

Left for the owner: CODEOWNERS or a required approval for `.github/`, `Makefile`, `tools/`,
`config/portability/`, `config/ff8.yaml`, `agent/*.md` (today a pull request can rewrite the
gate that judges it, and `main` requires 0 approvals); a CI gate job so a fork pull request
can't show the skipped disc verify as green.

### Dedup (`claude/dedup-<topic>-...`, one pull request per step)

1. Unblock the 1,797 copies whose group already has C: `propagate.py` brings callee
   prototypes along (464); `share_lib.py` handles library files with rodata, `lib/particlestep`
   and `lib/list` (392); parameterise `lib/common` and `lib/rot` (529); the 12 already-split
   overlays.
2. Share, don't copy: find runs of groups that appear in the same order in many overlays and
   turn pasted copies into library files. Check groups 6-13 (from effect_008 `0x801AD1E4`)
   and 14-19 (effect_006).
3. Match new shared files, ranked by copies times bytes.
4. Use near-duplicates (same code but for immediates) as hints in `tools/agent/pick.py` and
   in `propagate.py`.
5. Update `docs/dedup-phase0.md`.

## Review results so far

### Agent-matched C (206 functions read from source, no match check)

Covered by the fixes list above. Not yet acted on: 61 struct types are cast over the battle
scratchpad block and disagree on field types at 12 offsets (0x2B, 0x2D, 0x44, 0x46, 0x34,
0x10, 0x14, 0x18 among them); 292 `FUNC_xxxxxxxx_...` defines; older debt across `src/`
(1,576 m2c-style locals in 17 files, 254 raw-offset casts, 9 inline asm sites, 8,697 Doxygen
tags).

### Gates

Covered by the fixes list above. Also found: five C files beside handwritten asm are built
only by the port and never checked against their asm (`src/282EC.c`, `src/cpu.c`,
`src/lzs.c`, `src/field/99B8.c`, `src/field/14BD4.c`).

### The 69 NON_MATCHING functions (all read against their asm)

- One bug, `func_800DF16C`, fixed in `a51b561`.
- `tools/portability/equiv.py` missed it because an external call's return value is hashed
  from the call number, name and arguments without the trial's seed, so a function whose first
  call has constant arguments takes the same path in every trial. Mixing the seed in raised
  that function from 19% to 99% coverage. Not fixed in the tool yet: wait for the planted-bug
  review, then fix both together and add a coverage floor.
- It also compares all four argument registers on an indirect call, which gives a false
  difference for `func_800D5E48`.
- Clean but resting mostly on the hand read (low coverage): `func_800C112C`, `func_800C15EC`,
  `func_800B97D8`, `func_800B724C`, `func_800DC0CC`, `func_800B4BAC`.
- Five functions re-read a field after a call where the asm keeps the earlier value:
  `func_800D568C`, `func_800DBCBC`, `func_800D26C4`, `func_800DADB4`, `func_800C8D0C`. Only
  matters if a callee writes the field; direct callees were checked, not the whole tree.
- Port hazards to add to `docs/port-requests.md` (faithful to the asm, different natively):
  - Division with no zero check: `func_800E173C` (`bc_object22.c:205`), `func_800D1A20`
    (`bc_object17.c:1101,1142`), `func_800B724C`.
  - Shift counts outside 0..31 (ARM gives 0 where MIPS masks): `func_800C15EC`
    (`bc_object12.c:957,959`), `bc_object20.c:367,376,516,539,917,1091,1023,1039`,
    `func_800D13CC` (`bc_object17.c:781`), `func_800B724C` (`bc_object10.c:1377`).
  - Index -1 reads in `func_800B724C`; `entry1` unset in `func_800BA2D0`
    (`bc_object10.c:2455`); pointers kept in `s32` `D_800FA5F0` and `D_800FA4FC`.

### Planted bugs against `equiv.py` (done)

74 planted bugs over 26 functions: the stock tool caught 44 (59%). With the prototype fixes in
`handoff/eq/equiv_fix.diff` it catches 61 (82%) and adds no false differences over the 69 on
two seed ranges. The 13 still missed are rare or dead paths. `handoff/eq/mutants.jsonl` lists
every mutant.

Blind spots, by cause in `tools/portability/equiv.py`:

- An external call's return value ignores the trial seed (line 241). This hid the
  `func_800DF16C` bug. Fix A.
- Calls and stores are compared separately, so a store moved across a call passes. Fix B.
- The stack is opaque: a local passed by pointer, or filled by a callee, is never compared.
  Fixes F (heuristic, least trusted) and G.
- A call through a pointer compares `$a0` only (fix D); arguments past the 8th are dropped
  (fix C); `f()` counts as no arguments and function-pointer parameters over-count (fix P);
  GTE state is never compared (fix E); the return hash uses raw stack pointers, which gives
  false differences (fix H).
- No minimum on evidence: 1 trial of 1 at 19% coverage is "ok". The printed coverage counts a
  block hit once in 200 trials.
- After `make ... NON_MATCHING=1` the tool compares the C with itself, because that build
  overwrites `build/`. `agent/review.md` lists that build before the equiv step.
- There is no seed option, and results move between seed ranges.

The follow-up pull request is to: apply fixes A to E, G, H, P; add `--seed`, evidence
thresholds with a baseline file under `config/portability/`, a guard against a NON_MATCHING
build, sturdier discovery of the blocks; and reorder the steps in `agent/review.md`.

### Portability baselines (done)

Real entry counts: decl_check 554, narrow_args 45, arg_check 32, void_returns 11.

`handoff/baseline/02-all-verified.diff` (53 files) clears 188 entries with every target still
matching (`make verify`, default EFFECTS; compiler output identical for all 5,652 units; not
yet run with `make full` or `EFFECTS=all`). After it: decl_check 385, narrow_args 37,
void_returns 1, arg_check 30. One more entry was already stale.

- void_returns: 10 of 11 fixed by returning the callee's value. World `func_8009D864` can't be
  fixed with the match kept; the port must return -1 when `field00 == -1`.
- decl_check: 336 of the 493 testable implicit calls compile to the same code with the right
  prototype in scope. 172 are in the patch. 164 more are blocked because the owner's header
  holds another declaration that disagrees with a call; the blockers are in `snd_init.h` (45),
  `battle/bc_object4.h` (35), `bc_object3.h` (19), `bc_object1.h` (16), `bc_object6.h` (10),
  `bc_object9.h` (9), `psxsdk/libapi.h` (7). Fixing about 66 bad calls and 90 type warnings
  unblocks them. Not attempted.
- arg_check: 2 fixed, 2 checker false positives (`func_800A62EC`, a jump table it can't find),
  13 are uninitialised locals that sit in an argument register, 10 are calls passing too few
  arguments (`RunMenu`, `sndCmd21`, `PrintDebugText`, `PrintBuildInfo`).
- The SDK prototypes in the patch were written from memory and need checking against the
  Psy-Q reference before merging.

Checker gaps worth closing: nothing checks narrow return types (32 sites, e.g.
`getGfAvailabilityMask`, `getDiscId`); `jalr` calls and calls inside macros are skipped;
`raw_addr.py` never fails anything and skips `include/common.h`; the C beside handwritten asm
is read by no checker; `arg_check --why` crashes for a function in an underlying binary.

Port hazards no checker models, most likely first: uninitialised locals read on some path
(compile the portified tree with `-Wmaybe-uninitialized -Wreturn-type` and baseline it); 36
calls with the wrong argument count hidden by implicit declarations; enum size on 3DS
(`port/Makefile` has no `-fno-short-enums`; unconfirmed); narrow returns seen as `int`.

### Dedup (done for now; #97, #100, #103 merged)

Effect functions still asm: 32886 at the start, 31680 now. Groups with no C anywhere: 5305.
`lib/particlestep`, `lib/list`, `lib/bankclear` and `lib/rot` are linked into the overlays that
carry them. `pick.py` passes a `near_copy_of` hint, and `propagate.py` brings prototypes along
and undoes copies that add portability findings.

For the effects lane: `python3 tools/dedup/runs.py` lists runs of functions that appear in the
same order in many overlays (857 runs, 28211 functions still asm). The biggest are one family
of 47 to 56 overlays based at 0x80190000 (effect_006, 018, 075, 077 and others), about 13500
asm functions with almost no C. The best first target is the run of 23 functions at effect_006
`0x80190000`, carried by 56 overlays: match it in one overlay, move it to a new
`src/effect/lib` file with placeholder names, then spread it with
`python3 tools/dedup/share_lib.py convert`. Six of its functions already matched in scratch
work that was not landed: `handoff/dedup/e006.patch` and `effect_006.c.wip` on this branch
(against the tree before #100).

Left: `propagate.py` was cut off at effect_204 (run it for effect_204 to effect_345);
`lib/common` (263 copies) needs its primitive-cursor symbol split in two before it can be
linked; `lib/pose`, `lib/strands`, `lib/spawn` and `lib/drawscript` have real code variants.

## Next, in order

1. Finish the fixes, open their pull request, merge on green CI.
2. Fix `equiv.py` (seed in the call hash, coverage floor, indirect-call arguments) once the
   planted-bug review reports; run it over all 69 again.
3. Add the port hazards above to `docs/port-requests.md`.
4. Act on the baselines review when it reports.
5. Naming: the owner accepts likely names (the aim is to make modding easier for an agent
   later). Rewrite the naming rules in AGENTS.md and the agent documents for this fork, keep a
   list of which names are unverified so they can be separated before contributing upstream,
   then name from the corrected `agent/state.json` notes. A verified or likely name applies
   to every copy in a dedup group, so rank by group size.
6. Ideas not started: more emulator schedules (`tools/emu/schedules/` has one), a ratchet on
   the symbol hygiene count and on the size of `config/portability/`, one attempt by a
   stronger model before a function settles as NON_MATCHING.

## Decisions

- 2026-12-17: the four hand-written GTE functions in we_object11 (func_800C3278,
  func_800C3674, func_800C3714, func_800C3918) wait until the world fixture reaches them. Then
  they get guarded NON_MATCHING C written with the SDK's GTE macros, checked with
  `tools/emu/nonmatching.py` if `equiv.py` can't run GTE instructions. No hand-written-asm
  section in `config/ff8.yaml`.
