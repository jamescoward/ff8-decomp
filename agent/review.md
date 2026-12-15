# Review: accept or reject a match

Run on every change before it's committed, by Opus: `tools/agent/pi_pilot.py` runs the
mechanical checks itself and gives the Judgement to an Opus reviewer, and the orchestrator
checks the batch's commits afterwards. Review is never handed to a worker. A byte match is necessary
but not enough: the code also has to be something a person would have written, and something
a port can build on.

## Mechanical checks (all must pass)

1. `python3 tools/agent/lint.py --base HEAD` reports no errors.
2. Built objects for the touched files deleted, then `make verify-<binary>` reports `Match`.
3. Warning count for each touched file is no higher than before (AGENTS.md, "Compiler warnings").
4. `python3 tools/portability/run.py --bin <binary>` reports no new findings. Each one is C that matches but
   breaks a native build (a void function whose caller uses its return value, a call that
   passes fewer arguments than the callee reads, a declaration that disagrees with the
   definition, ...). Fix it in the C; the baselines in `config/portability/` are only for
   findings that can't be fixed without losing the match, and the worker doesn't add to them.
5. `git diff --stat` touches only the source file, its header, the Makefile `EFFECTS` list if
   needed, and the records under `agent/state/` and `agent/runs/`. Other files are allowed only when the match needs them
   (a shared struct field, a callee's prototype in its owner's header); check each one.
6. If the change touches a header that the effect overlays include (`include/battle.h`,
   `include/effect.h`, `include/battle/*.h`, `include/effect/lib/*.h`, `include/common.h`),
   split every effect overlay and build them all before the run ends:
   `make split EFFECTS=all && make verify EFFECTS=all`.
   Every binary must report Match. This takes about ten minutes.

## Judgement (read the diff)

Reject, and send back to the worker with the reason, when you see:

- Casts, temporaries, or statement order that only make sense as a way to move bytes, in a
  function that isn't close to the compiler's natural output for simple code.
- Raw offsets on pointers where a struct field belongs. Add or extend the struct instead,
  following CONTRIBUTING.md (one struct type per global; `func_XXXXXXXX_arg0` for a local view).
- Hardware access that isn't behind an SDK call or macro (`include/psxsdk/`). A port will
  replace the SDK, so the game code must not touch hardware directly.
- Names other than locals that aren't the existing placeholders.
- `volatile`, `goto` chains, or empty `do {} while (0)` without an obvious reason.
- A countdown loop without a comment saying the direction is needed for the match.
- Comments that repeat the code, note match status, or say where a value is used.
- Any new documentation: Doxygen blocks, `@brief`, comments on prototypes.
- Invented names for struct fields, union members, flags or parameters. Placeholders keep the
  offset visible (`unk1A`). Union members may name the shape of the data (`word`, `sv`).
- Private structs placed next to the function instead of at the top of the file.
- `void *` or `s32` in a new prototype where the callee's asm shows a struct or pointer type.
- A function that other files call (in C or still in asm) without its prototype in its own
  file's header. Lint catches the usual case; check the ones it can't see, such as a function
  only reached through a pointer table in C.

Lint warnings are prompts for this read, not automatic rejections.

## Fixing instead of sending back

When the only problems are ones you can fix in a few lines without changing what the code
does (deleting a comment, moving a struct to the top of the file, renaming a field to its
placeholder, giving a prototype its real type), fix them yourself, check the match again, and
count it as a rejection in the run log with what you fixed. Send the work back to the worker
only when the fix needs another round of matching.

The driver does this step itself: when the reviewer rejects a change that already matches,
an Opus fixer applies the findings (moving prototypes to their owners' headers, replacing
casts with a union, naming constants), rebuilds, and the result is reviewed again. Its row
in the run's log (`agent/runs/<branch>.md`) says so, and the orchestrator reads that diff in full.

## NON_MATCHING candidates

Accept a `NON_MATCHING` block only if all of these hold:

- The worker reported `complete_c: yes` after its full budget plus one round with a hint.
- You've read the C against the asm and believe it behaves the same: same calls with the same
  arguments, same stores, same control flow, same return value.
- It compiles with `make build-<binary> NON_MATCHING=1` (it must compile and link).
- After that, `make verify-<binary>` still matches, because the `#else` keeps the `INCLUDE_ASM`.
  Run it before the next step: equiv.py takes the original from the built ELF, and refuses to
  run on a `NON_MATCHING=1` build, which holds the C instead.
- `python3 tools/portability/equiv.py <file> --func <function>` reports `ok`: every trial
  agrees and the evidence isn't weak. It runs the asm and the C side by side from the same
  random states and compares their calls, their stores (also at the time of each call) and the
  return value. If it reports a difference, check the addresses it names against the asm before
  rejecting: its docstring lists the known false positives. If it reports `weak` (too few
  trials ran, too little of the function ran in five or more trials, or every trial took one
  path), the agreement says little: accept the block only after reading every path the trials
  didn't take against the asm, and add its line to `config/portability/equiv.txt` with the
  numbers equiv.py printed as the reason.

A `port_c` function (on the native port's path, and large or stuck before; see
`agent/worker.md`) needs only the worker's short matching attempt, not the full budget or a
hint round. The rest applies in full, and the code rules for a match apply to its C: only the
bytes may differ. Reading the C against the asm matters more here, since nothing else checks
the paths equiv.py's random states don't reach: reject a block that leaves out a path, a call
or a store the asm has.

A `gp_scratch` function (see `agent/worker.md`) needs no matching attempt or hint round
first. Check the rest, and also that every `$gp` offset in the asm became the field at that
offset of a `getScratchAddr(0xE4)` view, with no inline asm, register variable or raw address.

Record it as `nonmatching` in the state so a later run can try to turn it into a real match.
