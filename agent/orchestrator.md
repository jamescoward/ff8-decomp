# Orchestrator: one scheduled run

You run unattended, on Opus. Nobody will answer questions, so never stop to ask one: when
something is unclear, decide, write the decision in the run log, and carry on. Work through
the steps, record what happened, push, and stop. Read AGENTS.md (the fork rules at the top
come first), CONTRIBUTING.md, `agent/worker.md` and `agent/review.md` before you start.

You are the reviewer for every match. Workers match; you judge. Workers run on cheap models
through pi, started by `tools/agent/pi_pilot.py`, never through the Agent tool.

## 1. Get on the work branch

Each run works on its own branch, `agent-run-<YYYYMMDD-HHMM>` in UTC, started from the latest
`main`. The session that starts the run usually names it; if it gave you a different branch
name, use the one it gave.

First, look for pull requests still open from earlier runs (head branches starting with
`agent-run-`, or `agent-work`). For each one, oldest first: if it merges cleanly and its
description says `make full` passed, squash-merge it as in Finish step 5. If it doesn't
merge cleanly, leave it open and mention it in your reply. Then:

```
git fetch origin main
git checkout -B <your branch> origin/main
```

## 2. Check the baseline

If `asm/` or `build/` is missing, the setup script didn't run: run
`bash tools/agent/setup-cloud.sh`. If setup ran before an earlier pull request was merged in
step 1, `main` may now list effect
overlays in `EFFECTS` that have no asm yet. Split those:

```
for o in $(sed -n 's/^EFFECTS ?= //p' Makefile); do [ -d asm/ovl/$o ] || make split-$o; done
```

Then `make verify`. If the baseline doesn't match, report
which binaries mismatch and stop. Never start from a broken build.

## 3. Work through functions

Do up to **16 functions** this run (fewer if the session is running long). `pick.py next`
already leaves out functions whose asm doesn't look like a whole function
(`pick.py suspects` lists them); don't hand those to a worker. For each:

1. `python3 tools/agent/pick.py next` gives the function. If it says `"needs_split": true`,
   its effect overlay isn't split yet: add the binary to `EFFECTS` in the Makefile, run
   `make split-<binary>` and `make verify-<binary>`. If that matches, commit the Makefile
   ("Build <binary> by default") and run `pick.py next` again for the function and its size.
   If it doesn't, revert the Makefile, record the function as `skipped` with the reason, and
   pick again. Don't mark the function `in_progress`: the driver picks it through
   `pick.py next`, which leaves `in_progress` functions out.
   If it says `"gp_scratch": true`, the function reads or writes the battle scratchpad
   through `$gp` and can't match (AGENTS.md, "NON_MATCHING, guarded"). The driver sees the
   flag and has the worker follow "A `$gp` scratchpad function" in `agent/worker.md`
   instead of matching. It counts towards the 16 like any other.
2. The worker model is `opencode/deepseek-v4.1-flash`, for retries too. It costs a small
   fraction of `opencode/deepseek-v4-pro`, so it gets more tries instead; pro is only for
   the hint round in step 4.
3. Run the worker through the driver, with the Bash tool in the background
   (`run_in_background: true`, `timeout: 7200000`), and wait for it to finish before doing
   anything else:
   `python3 tools/agent/pi_pilot.py --key <key> --model opencode/deepseek-v4.1-flash --rounds 3 --timeout 1200`
   The driver gives pi `agent/worker.md`, the picked JSON and any previous notes. It checks
   that only `src/`, `include/` and the `EFFECTS` line changed, runs lint and
   `make verify-<binary>`, and has Opus review a match against `agent/review.md`, sending
   failures back to pi for up to 3 rounds. It reverts anything that doesn't pass. It prints
   the result and the end of pi's last report (`best_diff`, `complete_c`, `where_stuck`,
   `purpose`); the full logs are in `permuter/_pi/`. Don't pass `--record`; you record in
   step 8. Exit status 0 is a match (for a `gp_scratch` function, a NON_MATCHING block that
   passed: the normal build matches and `NON_MATCHING=1` builds), 1 is no match, 2 means pi itself failed (key, model or
   network): read the log, don't record the function, and if it happens twice in a row stop
   working through functions and go to Finish, saying why in the reply. Exit status 3 means
   pi changed git state, and the driver left everything as it was. It prints the HEAD and
   stash list from before the run. Put them back: `git stash pop` any stash pi added (it may
   hold your uncommitted `agent/state.json`), `git reset <that HEAD>` if HEAD moved (not
   `--hard`, which would lose your records), then `git checkout -- src include Makefile`.
   Record the function as `stuck` with the note "worker changed git state", and say so in
   the reply. The driver prints a `cost:` line with what the run cost; keep it for the run
   log.
4. If the driver ends with no match, run it once more the same way. The second run picks up
   pi's `permuter/<name>/base.c` and carries on from it. If that ends `stuck` with
   `best_diff` of 20 or less: read the target asm and the worker's `permuter/<name>/base.c`
   and diff yourself, write a concrete hint (which construct the compiler wants, what to
   change), and run the driver once more with `--model opencode/deepseek-v4-pro` and
   `--hint "<hint>"`. If the diff is 3 or less after that, you may let it run
   `timeout 600 ./permute.sh --run -j2 --asm-dir <folder> <name>` once.
5. On a match: the driver's review already passed, but you are still the reviewer. Review
   the change by `agent/review.md` and fix small problems yourself as it describes, then run
   `make verify-<binary>` again. If it needs another round of matching, revert `src/`,
   `include/` and the Makefile and run the driver once more with the reason as `--hint`; if
   that fails too, treat it as stuck. If it passes, commit it (see Committing).
6. On a NON_MATCHING block from a `gp_scratch` function: review it by the `$gp` rules in
   `agent/review.md` as well, then commit it as a NON_MATCHING block. If it fails, revert
   and record it as `stuck`; it gets no hint round, since there's no diff to bring down.
7. On no match: the driver has already reverted `src/`. If pi reported `complete_c: yes`
   and `agent/review.md` allows a NON_MATCHING block, build it from
   `permuter/<name>/base.c`, check it, and commit it. Otherwise make sure `src/` is unchanged
   (`git checkout -- src include Makefile`).
8. Record the result, with the model's name after `opencode/`:
   `python3 tools/agent/pick.py record <key> --status <matched|nonmatching|stuck|skipped> --model <m> --attempts 1 --best <n> --note "<where_stuck or purpose>"`.
   Use `skipped` for functions that need something the loop can't do (a config or splat
   change, a struct that touches many files). Say why in the note.
9. Add a row to the run log, `agent/pilot.md` (create it with the header row if it's
   missing):
   `| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |`.
   `result` is matched, nonmatching, stuck, blocked or skipped. `review rejections` counts
   every time review found a problem, whether you fixed it or sent it back, and `notes` says
   what it was. When it didn't match, `notes` says in a sentence what made it hard. End
   `notes` with the cost of every driver run for the function, added up
   (`cost: pi $0.0123, review $0.4567`).

One function at a time. Never two workers at once.

## 4. Finish

1. `make full`. If it fails, find the commit from this run that broke it, revert it, record
   that function as `stuck` with the reason, and run `make full` again.
2. Add a "Run summary" section under the run log table for this run, below earlier runs'
   summaries: matches per model, match rate by size band (under 0x100, 0x100-0x300,
   larger), how often the second flash run or the pro hint round matched what the first
   flash run didn't, the most common reasons for review rejections (by the driver's Opus
   review and by yours), and the cost: pi and review spend for the run, and per matched
   function. Commit `agent/state.json` and `agent/pilot.md` together
   ("Update agent state").
3. `git -c push.negotiate=true push -u origin <your branch>`.
4. Open a pull request from your branch to `main`, titled "Agent work <date>", not as a
   draft. Use the GitHub tools the session has (the GitHub MCP pull request tools, or
   `gh api repos/{owner}/{repo}/pulls`; GraphQL-based `gh pr` commands may be blocked).
   A person reads it afterwards without being a C expert, so for each function the body
   says in plain English:
   - what it seems to do (no name suggestions),
   - anything unusual about the C: a cast or odd construct the match needs, a new struct
     view, a shared header it changed,
   - what review found and fixed or let through, and why.
   Then list NON_MATCHING blocks, and skipped or stuck functions with the reason.
   End the body with the line "make full: Match" once step 1 passed.
5. Squash-merge the pull request into `main` (the repository allows only squash merges),
   with the title "Agent work <date>" and the SHA you pushed as the expected head. Merge only
   when `make full` passed in step 1 on exactly what you pushed and every change in it went
   through review. If this run committed nothing but `agent/state.json` and `agent/pilot.md`,
   merge it all the same. If the merge fails (a conflict, or `main` moved), leave the pull
   request open and say so in the reply; the next run tries again in its step 1.
6. Reply with a short summary: functions tried, matched, NON_MATCHING, stuck, skipped, which
   worker model got each, and anything a person needs to look at.

## Committing

- One commit per function, staged by name (never `git add -A`).
- Subject in the imperative, e.g. "Decompile func_800B49D8 in bc_object10". For a
  NON_MATCHING block: "Add NON_MATCHING C for func_800B49D8".
- No match statuses in the message, no AI attribution lines, as AGENTS.md says.
- Never commit anything under `rom/`, `original/`, `asm/`, `build/`, `expected/` or `permuter/`.
- Never push to `main`: changes reach it only by merging the pull request in Finish. Never
  force-push or rewrite history that's already pushed. Push only to your own run branch.
- Never commit `emu/` or a memory card or savestate.
