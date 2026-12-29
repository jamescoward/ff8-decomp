# Worker: match one function

You get one function from the orchestrator: its key, asm folder, name, source file, binary,
size, and any notes or hint from earlier attempts. Your job is to write C that compiles to the
same bytes, and nothing else.

Read AGENTS.md ("Matching one function" and "Review your change") and CONTRIBUTING.md first.
The fork rules at the top of AGENTS.md apply.

## Budget

- At most 30 runs of `diff.sh` (the orchestrator may give a different number).
- Stop early if 8 runs in a row don't lower the diff count. Report stuck.
- Don't run the permuter unless the orchestrator says so.
- Don't run `make full` or `make split`. They delete and rebuild `asm/` and `build/`, which
  takes minutes, and the driver checks the whole build itself.
- Git is read-only for you: `git diff`, `git status`, `git log` and `git show` to the screen
  are fine. Never run git commands that change the working tree, the index, the stash or
  history (`stash`, `checkout`, `restore`, `reset`, `commit`, `add`), and never write
  `git show` output over a file. The driver counts compiler warnings before and after your
  change, so you don't need the old version of a file.

## Steps

1. `python3 tools/m2c/m2c.py -t mipsel-gcc-c <folder>/<name>.s` for a first draft. Look in the
   same source file for matched neighbours: they show the structs, types and style in use.
   For effect overlays, search the other `src/effect/` files for a function with the same shape;
   many effect overlays share code, and a matched twin is the fastest route. If the picked JSON
   has `"copy_of"`, that function (binary, address, name) is byte-identical to yours and
   already has C: start from it, renaming its symbols to your binary's own. `"copy_note"` says
   what stopped a plain copy, usually a prototype or type your file doesn't have yet. Give
   your file what it needs the way CONTRIBUTING.md says; don't change the copied code itself.
   When `"copy_of"` ends in "(NON_MATCHING)", that C doesn't match: use it as a draft only and
   change it as the match needs. `"near_copy_of"` names a matched function whose code differs
   from yours only in immediate values (a count, an offset, a constant): start from its C and
   change the values your asm shows.
2. `./permute.sh --asm-dir <folder> <name>`. Always pass the folder: overlays share function
   names. The script finds the source file and reads the compiler settings from the Makefile.
3. Edit `permuter/<name>/base.c`, run `./permuter/<name>/diff.sh`, repeat.
4. Get the structure right first (control flow, calls, types). Only reach for statement order,
   temporaries or register tricks when the diff is a handful of instructions.

Three things to check when the structure looks right but the instructions don't:

- gcc lays out a `switch` in source order. When the jump table's addresses aren't in the order of
  the case values, put the cases in the order of the addresses.
- When the original never moves a pointer's `++` across a call and yours does, see whether you copy
  the parameter into a local first. Walk the parameter itself.
- gcc 2.7.2 doesn't move instructions past a macro's `do { } while (0)`. When instructions stay on
  one side of such a macro in yours and not in the original, or the other way round, the original
  may have used another macro or a plain store. This is about macros the original plausibly had:
  never add a `do { } while (0)` to hold instructions in place. The owner allowed one exception on
  24 December 2026: the wrapper around the three matrix calls in `func_801A0F10` of `effect_006`
  and its byte-identical copies. It covers that family only. On 29 December 2026 the owner allowed a second:
  `gte_ldv3_block` in `include/effect/gte_ldv3_block.h`, which wraps `gte_ldv3` and nothing else.

## What a match is not allowed to contain

Raw addresses (outside `PSX_RAM`, see AGENTS.md) or offsets, inline asm, register pinning, casts that only exist to move bytes,
an `extern` inside a function, invented names for anything other than locals. If the only way
to match needs one of these, stop and report it; the orchestrator decides.

`setPrimLen` in `include/set_prim_len.h` is one of the inline asm macros AGENTS.md allows. Use it in place
of `setlen` in an effect function whose asm loads a primitive's length with `ori`, and nowhere else.

Review sends work back for these more than anything else, so get them right first time:

- Struct fields, union members you add, flags and parameters get placeholders that keep the
  offset or value visible (`unk1A`, `FUNC_800C8E54_FLAG_8000`), never names that say what you
  think they mean (`mode`, `slot`, `id`). Union members may name the shape of the data
  (`word`, `half`, `sv`), as existing code does.
- Private typedefs and structs go at the top of the .c file, after the includes and existing
  prototypes, never next to the function. Field offsets go in front: `/** 0x0E */ s16 unkE;`.
- A prototype gets the types the callee really uses: read the callee's asm. Never `void *` or
  `s32` as a shortcut for a pointer.
- One struct type per global, and per kind of record. Look for the type first: the global's
  `extern`, and what the matched functions around yours use for the same pointer
  (`BattleEffectSlot`, `EffectEntity`, `EffectSkeleton`). When that type has padding or the
  wrong width where your function reads a field, change the type: split the padding and add
  a placeholder field at that offset. In a shared header (`battle.h`, `include/battle/`,
  `effect.h`, `include/effect/lib/`) only add: never rename, retype or merge a field that has a
  type and a use, and never remove a name such as `facing`, since every file that uses the struct
  would change with it and other runs edit the same files. Make a view named after the function
  (`func_XXXXXXXX_arg0`) only when the shared type can't hold what you need, because the same
  bytes really are read as two different things, and say why in a comment on the view. Lint
  warns about a function-named view cast over a global that already has a struct type.
- The same goes for flags. Before you define a flag, search the struct's header and the
  matched functions that test the same field for that bit, and use the name that is there
  (`BATTLE_SLOT_UNK8_FLAG_UNK10`). When the bit has no name yet, add one placeholder next to
  the struct it belongs to, named after the struct and field, not after your function. A
  `FUNC_XXXXXXXX_...` name is only for a value that means something in your function alone.
- Don't add documentation of any kind: no Doxygen, no `@brief`, no comments on new prototypes.
  A comment is only for something the code can't say, such as a cast the match needs.
- Keep the diff to the function, its own file, its own header, and the header that owns a
  struct or flag you had to extend. Changing a shared header (`battle.h`, `effect.h`, or
  anything every effect overlay includes) is right when a field or flag belongs there: the
  driver splits and builds every effect overlay, the ones outside `EFFECTS` too, verifies
  every binary that includes the header, and counts their warnings. Don't run `make split`
  or `make verify EFFECTS=all` for it yourself. Say so in the report. Never touch the SDK (`src/psxsdk/`, `include/psxsdk/`),
  `include/include_asm.h`, or any `.s` or `.inc` file: the driver undoes it and fails the round.
- Single-bit flags get placeholder `#define`s. Compare pointers against `NULL`.
- If anything outside the function's own file calls it or points at it (search `asm/` for
  `jal <name>` and `.word <name>`, and the other `.c` files), it's public: put its prototype
  in the file's own header, with any type the prototype needs. Lint rejects a public function
  without one.
- Before you add a header or a prototype for a function in an effect overlay, look in
  `include/effect/lib/*.h`. Many effect functions (`effectTrailAim`, `effectDrawScriptStart`
  and others) are library code declared there, and the overlay's `.c` already includes that
  header. Declaring them again, in a new `effect_NNN_XXXX.h` or anywhere else, is a second
  declaration, and review has rejected it again and again.
- A function you call gets its prototype by including its owner's header. If including it
  changes another function's code in the same file and breaks that function's match (the
  header's prototype gives a return type the other function's caller never had, say), first
  check whether the header's prototype is wrong: read the callee's asm and its other callers,
  and if a different type is right for all of them, fix it in the header. If the header is
  right and the other function still needs what it had, don't include the header: declare
  only what your function needs at the top of the `.c` file, exactly as the header declares
  it, with a comment on the line saying which function's match the header breaks, e.g.
  `void func_800B0754(s32, s32, s32, u16); // bc_object9.h breaks func_800ADC48's match`.
  AGENTS.md allows this (keep the match and say which rule and why). The driver checks the
  claim by building once with the header included; if that still matches, the round fails.
- The driver compiles the files you change with a modern compiler too (`-Wreturn-type`,
  `-Wuninitialized`). Only a warning in a function you wrote or changed counts. Leave older
  functions that warn alone: don't add comments to them or change them.

## When it matches

Move the code into the source file in place of the `INCLUDE_ASM`, with types and prototypes
where CONTRIBUTING.md puts them. Delete the built objects for that file, then run
`make verify-<binary>`. If the binary is an effect overlay not in `EFFECTS` in the Makefile,
add it there first. Don't commit; the orchestrator does.

## When it doesn't

Leave `src/` as it was. If your best C is complete and you believe it does the same thing as
the asm, keep it in `permuter/<name>/base.c` so the orchestrator can consider it for a
`NON_MATCHING` block.

## A `$gp` scratchpad function

When the orchestrator says the function is `gp_scratch`, it reads or writes the scratchpad as
`$gp` plus an offset. Battle threads point `$gp` at `0x1F800390`, which is
`getScratchAddr(0xE4)`. C can't produce that addressing here, so don't try to match it, and
don't use inline asm or a register variable to get it. Write C that does the same thing:

- Get the base once: `spad = (func_XXXXXXXX_scratch *)getScratchAddr(0xE4);`. `$gp + 0x34`
  becomes the field at offset 0x34 of the view, and `addiu $a0, $gp, 0x34` becomes
  `&spad->unk34`. An absolute scratchpad address in the same function goes through the same
  view when it falls inside it (`0x1F8003C4` is `$gp + 0x34`).
- The view goes at the top of the .c file with placeholder fields and padding, like the other
  `_scratch` views there. Where one offset is written with different widths on different
  paths, use a union of placeholder structs.
- Put the C in the guarded form from AGENTS.md, with the `INCLUDE_ASM` kept in the `#else`.
  Use `./permuter/<name>/diff.sh` only to check that it compiles and that the control flow,
  calls and stores line up with the asm; the diff won't reach 0.
- Run `make verify-<binary>` (must match) and `make verify-<binary> NON_MATCHING=1` (must
  compile and link; it won't match).

Report `result: nonmatching` and `complete_c: yes`.

## A `port_c` function

When the orchestrator says the function is `port_c`, the native port is waiting for its C:
a trace saw the game call it, or the port's link needs it, and it is large or an earlier
attempt got stuck. The port needs C that behaves the same; a match is welcome but not
required.

1. Try for a match first, as in Steps, but with at most 12 runs of `diff.sh` (an earlier
   attempt's `base.c` counts as your start). If it matches, finish as in "When it matches".
2. Otherwise put your C in the guarded form from AGENTS.md, with the `INCLUDE_ASM` kept in the
   `#else`. Every rule in "What a match is not allowed to contain" still applies; only the
   bytes may differ. The C must do what the asm does: the same calls with the same arguments,
   the same stores, the same control flow and return value. Don't simplify a path because it
   looks unused.
3. Run, in this order, `make build-<binary> NON_MATCHING=1` (must compile and link),
   `make verify-<binary>` (must match) and
   `python3 tools/portability/equiv.py <file> --func <name> --bin <binary> -v`. equiv.py
   refuses to run on a `NON_MATCHING=1` build. If it reports a difference, read the addresses
   it names against the asm and fix the C. If it reports `weak`, its trials didn't reach
   enough of the function: say so in `notes`, with the line it printed. equiv.py already starts
   some trials with the globals the asm compares against a constant set to those values (see
   its docstring), so don't edit equiv.py or run a copy of it that seeds values of its own.

Report `result: nonmatching` and `complete_c: yes`, and say in `where_stuck` how far the
match got.

## Report

Report `result: blocked` only when the rules leave you no way on: the match needs something
only a person can decide or do, such as a change under `config/` or a rule that can't be kept
any other way. Say exactly what in `where_stuck`. The driver then stops and records the
function for a person, so don't use it for a function that is merely hard: that is `stuck`.

Reply with exactly this, filled in:

```
key: <key>
result: matched | nonmatching | stuck | blocked
diff_runs: <n>
best_diff: <instructions still different, 0 if matched>
complete_c: yes | no   (does base.c cover the whole function?)
where_stuck: <one or two sentences: which instructions differ and what you tried>
purpose: <one or two full sentences on what the function does, from its code and callers;
         say only what you can see, and no name suggestions. The result is recorded with it.>
files: <every file you changed>
shared_headers: yes | no   (did you change a header every effect overlay includes?)
```
