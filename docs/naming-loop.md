# Naming loop

A plan for naming functions, globals and struct fields with game evidence, so that a person
only has to review the evidence and accept or change a name.

Nothing here is built yet.

## Why

Most of the decompilation still uses placeholders (`func_800B44D8`, `D_801CCF7C`, `unk24`).
The agents that match functions and debug the port read the same placeholder-heavy code again
and again. Names would make that work faster, and would make the code usable for modding.

AGENTS.md only lets a name in after someone checks it in the running game. That check is the
slow part. The loop below gathers the evidence automatically and leaves only the decision to
a person.

## What the repository already has

- `tools/emu/run.py` plays a schedule in PCSX-Redux without a window and takes screenshots.
- `tools/emu/trace.lua` logs calls to chosen functions, with their arguments, matched by code
  signature since overlays share addresses.
- `tools/emu/replace.lua` runs the game with chosen functions swapped for other code.
  `tools/emu/nonmatching.py` uses it to compare two runs by screenshot and RAM.
- `tools/emu/scenario.lua` and the port's fixtures (`port/scenarios/`) start the game in a
  field, on the world map or in a battle, and write main RAM at chosen frames.
- `port/tools/ram_diff.py` compares two RAM dumps.
- The agent loop's notes in `agent/state/` already say what each matched function appears to
  do, from the code alone.

## The loop

One run takes a batch of targets and produces one proposal per target.

1. **Pick.** Functions first, ordered by how often agents and the port meet them: the
   port's traced functions (`agent/traces/`), then functions with many callers, then the
   rest. Globals and struct fields come after functions, starting with the ones those
   functions touch most. Skip anything already named or already proposed.
2. **Observe.** Run the fixtures (and any schedule that reaches the target) with the target
   traced. Record when it is called (which frames, which mode), its arguments and return
   values, its callers, and a screenshot on the frame it is first called. For a global,
   record the frames where it changes and its values.
3. **Knock out.** Run the same fixture again with the function replaced by an immediate
   return (or with its return value forced), using `replace.lua`. Compare the screenshots
   and RAM against the normal run. What disappears or breaks is usually the clearest
   evidence of what the function is for. For a global, write a different value into it at a
   chosen frame and compare the same way.
4. **Read.** Combine the evidence with the C (or asm) and the existing state note.
5. **Propose.** Write a suggested name in the project's style (PascalCase functions), a
   confidence level, and the evidence: the before and after screenshots, the call summary,
   and a short reason. Low confidence still gets a proposal, marked as such, so the reviewer
   can see what was tried.
6. **Review.** A person goes through the proposals in batches on a page that shows one card
   per target, with the screenshots, the suggestion and the reason, and picks accept, edit
   or reject for each. The page has to work on a phone.
7. **Apply.** Accepted names go into a pull request: the entry in the owning symbols file,
   whole-word renames in `src/` and `include/`, `make split`, and `make full`. Rejected and
   edited names are kept with the proposal, so the next run learns from them.

## Rules

- A name only goes in after a person accepts it. The evidence is what makes the acceptance
  a game check in the sense of AGENTS.md. AGENTS.md needs a short addition saying that this
  counts as verification in this fork.
- The agent never renames anything itself, and never names something without evidence from
  a run. A target no fixture reaches waits until one does.
- One name per address, in its owning symbols file, as AGENTS.md says.
- Screenshots and RAM dumps come from the disc, so they never go in the repository. The
  review page gets them from the run's own storage.
- Proposals go in a file per binary under `agent/names/`, like `agent/state/`, so runs in
  different lanes don't edit the same file.

## Steps to build it

1. **Knock-out runs.** A small tool around `replace.lua` that stubs one function (return
   now, or return a given value) and reports the screenshot and RAM differences against a
   plain run of the same fixture. Try it on a handful of functions whose purpose is already
   known, to see whether the differences point to the right answer.
2. **Proposal format.** The `agent/names/` files, and an agent prompt (`agent/namer.md`) that
   turns one target's evidence into a proposal.
3. **Review page.** A page that lists open proposals with their screenshots and records
   each decision.
4. **Apply step.** A script that turns accepted proposals into a rename pull request and
   checks it with `make full`.
5. **Schedule.** A scheduled run like the matching loop's, a batch every day or two, sized so
   a review takes about ten minutes.

## When to start

After the world map and battle fixtures run their frames on the host. Until then the
fixtures reach only a field, and most functions would have no evidence.
