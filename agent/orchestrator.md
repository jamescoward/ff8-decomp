# Orchestrator: one scheduled run

You run unattended, on Opus. Nobody will answer questions, so never stop to ask one: when
something is unclear, decide, write the decision in the run log, and carry on. Work through
the steps, record what happened, push, and stop. Read AGENTS.md (the fork rules at the top
come first), CONTRIBUTING.md, `agent/worker.md` and `agent/review.md` before you start.

Workers run on a cheap model through pi, started by `tools/agent/pi_pilot.py`, never
through the Agent tool. The driver checks each result, has Opus review it against
`agent/review.md` (the review AGENTS.md requires), and commits and records what passes. You
run the batches, check what they did, give hints, and finish the run. Keep your own work per
function small: your session is the expensive part of a run, so don't read what the driver
has already checked unless something below says to.

## 1. Get on the work branch

Before anything else, check whether the loop is paused: list the open issues of the
repository with the GitHub tools. If any has the label `agents-paused`, or was opened by the
repository owner with a title starting with "agents-paused", stop at once: change nothing,
run nothing else, and reply with the single line "Paused by issue #<number>". The owner
pauses the loop this way when the week's usage is running low, and closes the issue to start
it again.

Each run works on its own branch, `agent-run-<YYYYMMDD-HHMM>` in UTC, started from the latest
`main`. The session that starts the run usually names it; if it gave you a different branch
name, use the one it gave.

First, look for pull requests still open from earlier runs (head branches starting with
`agent-run-`, or `agent-work`). Only a pull request whose head branch is in this repository
(not a fork) and that was opened by the account this run works as counts; leave any other
alone and mention it in your reply. Skip one that a later open run pull request says it was
built on (see below): it goes into `main` with that later one (Finish step 5). For each other
one that counts, oldest first: if it merges cleanly, its description says `make full` passed
and its CI checks passed, squash-merge it as in Finish step 5. If those hold but its checks
are still running, leave it open and build on it (below). If it doesn't merge cleanly, or a
check failed, leave it open and mention it in your reply. Then:

```
git fetch origin main
git checkout -B <your branch> origin/main
```

Then build on each pull request you left open because its checks were still running, oldest
first. Without this, `main` lacks that run's `agent/state.json`, and `pick.py` offers you the
functions it already did. A run opens its pull request only after its last batch, so its work
is finished. Merge the commit the pull request names, not the branch's tip:

1. `git fetch origin pull/<number>/head`, check that `git rev-parse FETCH_HEAD` is the pull
   request's `head.sha`, and `git merge --no-edit FETCH_HEAD`. Resolve conflicts as for an
   adopted branch (below).
2. In your run summary and pull request, write "Built on pull request #<number>". Never push
   to its branch.

Then look for run branches an earlier run pushed but never finished. The container can be
reclaimed in the middle of a run, and since every batch is pushed (step 3.3) its work is
still on its branch. List them with `git ls-remote origin 'refs/heads/agent-run-*'`. A
branch counts when no pull request (open, closed or merged) has it as head, when its newest
commit is more than 9 hours old, and when `main`'s `agent/pilot.md` doesn't already name it as
adopted. A branch with a newer commit may belong to a run that is still going: leave it alone
and mention it in your reply. Take them oldest first. For
each one:

1. `git fetch origin <branch>` and `git merge --no-edit FETCH_HEAD`. A conflict in
   `agent/state.json` or `agent/pilot.md` is resolved by keeping the entries from both sides.
   If anything else conflicts, `git merge --abort`, leave that branch alone and mention it in
   your reply.
2. Check its batch commits as in step 3.3: that run may have stopped before it could.
3. In your run summary, write "Adopted branch <branch>" with the functions it brought in, so
   later runs skip it. Its functions go in your pull request like your own.

Push only to your own branch: never push to, or delete, the branch you adopted.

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

Note the commit you started from (`git rev-parse HEAD`).

Getting the native port running comes before everything else, so the run works on what the
port needs next. Build the port for the host, so `pick.py` knows the functions its link needs
(`build/port/host/missing.txt`, see `port/README.md`), then run it from the disc and record
where it stops:

```
make -f port/Makefile -j8 port-host
python3 port/tools/gen_relocs.py build/port/host/gen/linkinfo.json build/port/psxrel.bin build/port/relocs.txt
disc=$(ls rom/*.cue rom/*.bin rom/*.iso 2>/dev/null | head -n 1)
python3 port/tools/host_trace.py --disc "$disc" --seconds 420 -- \
    --pad 300:0x08F0 --pad 360:0 --pad 1000:0x1000 --pad 1010:0 --pad 1100:0x0040 --pad 1110:0
```

The boot's intro loops until a button is pressed, so the run presses one for a second
(`--pad`, `port/README.md`) and the game goes on to the title menu. There it presses Up and
then Cross, which chooses NEW GAME. The opening movie plays for about five minutes before the
first field draws, hence the seven-minute run.

`host_trace.py` writes `agent/traces/host_boot.txt`: the functions with no C the program
reached, in order. `pick.py` offers those first, then the other traced functions, then the rest
of the link's list (together, "the port's path"), and only then the rest of the backlog. Write
the first function in that file, and how the program ended, in the run log: it is the port's
progress from one run to the next. Commit the trace with `agent/state.json` in Finish. If a
step fails, write that in the run log and carry on with the trace from the last run: `pick.py`
then orders by what it has.

Effect overlays come last. Only when the first function `python3 tools/agent/pick.py next`
offers is in an effect overlay (`"tier": 9`) and not on the port's path, split every effect
overlay that has no asm yet and survey the duplicates, so the batches match one copy of each
function (see "Copies" below):

```
for o in $(sed -n 's/^- name: \(effect_[0-9]*\)$/\1/p' config/ff8.yaml); do [ -d asm/ovl/$o ] || make split-$o >/dev/null; done
python3 tools/dedup/fingerprint.py
```

If the survey fails, write that in the run log and carry on without it: `pick.py` then offers
every function as before.

## 3. Work through functions

1. `python3 tools/agent/pick.py next` shows what comes next. If it says
   `"needs_split": true`, its effect overlay isn't split yet: add the binary to `EFFECTS` in
   the Makefile, run `make split-<binary>` and `make verify-<binary>`. If that matches,
   commit the Makefile ("Build <binary> by default"). If it doesn't, revert the Makefile and
   record the function as `skipped` with the reason. The batch leaves such functions out
   until their overlay is split.
2. Run a batch with the Bash tool in the background (`run_in_background: true`,
   `timeout: 7200000`), and wait for it to finish before doing anything else:
   `python3 tools/agent/pi_pilot.py --batch 12 --max-minutes 80 --function-minutes 40 --model opencode-go/deepseek-v4.1-flash`
   The batch starts no new function after 80 minutes and gives each one up to 40, so it
   ends within the 120-minute limit of a background command.
   For each function it picks, the driver:
   - gives pi `agent/worker.md`, the picked JSON and any previous notes. A `gp_scratch`
     function gets a NON_MATCHING block instead of a match attempt (AGENTS.md,
     "NON_MATCHING, guarded"). A `port_c` function (on the port's path, and large or stuck
     before) gets a short match attempt and then a NON_MATCHING block checked by
     `tools/portability/equiv.py`, since the port only needs C that behaves the same;
   - runs pi up to twice, 3 rounds each and at most 40 minutes in all. The second run
     carries on from pi's `permuter/<name>/base.c`;
   - after each round checks scope, lint, `make verify-<binary>`, the warning count and
     `tools/portability/run.py --bin <binary>`, has Opus review a passing change, and sends
     anything that fails back to pi;
   - commits what passes, one commit per function, and records every function in
     `agent/state.json` and as a row of `agent/pilot.md`, with its cost. It reverts what
     doesn't pass.

   It ends with a table of the functions and a `cost:` line, and writes
   `permuter/_pi/batch-<time>.json`. Exit status 0 means the batch ended normally.
   - Exit status 2: pi failed twice in a row (key, model or network). Read the last log in
     `permuter/_pi/`, run no more batches, and go to Finish, saying why in the reply.
   - Exit status 3: pi changed git state, and the driver left everything as it was. It
     printed the HEAD and stash list from before that function. Put them back:
     `git stash pop` any stash pi added (it may hold your uncommitted `agent/state.json`),
     `git reset <that HEAD>` if HEAD moved (not `--hard`, which would lose your records),
     then `git checkout -- src include Makefile`. Record the function as `stuck` with the
     note "worker changed git state", run no more batches, and say so in the reply.

   Run up to 4 batches this run, fewer if the session is running long. Start no batch or
   hint round more than 6 hours 45 minutes after the run began (the time in the branch
   name). The next run starts 8 hours after this one, and this run's pull request needs about
   45 minutes of CI before that run can merge it.
3. Check what each batch committed, then push your branch:
   `git -c push.negotiate=true push -u origin <your branch>`. This keeps the batch's work if
   the container is reclaimed before Finish; nothing reaches `main` except through the
   pull request. List the batch's commits with `git log --oneline` and look at
   each with `git show --stat`. Read the whole diff only when:
   - the batch table marks it "shared header";
   - it touches more than three files;
   - its `agent/pilot.md` row quotes something from the review, or says Opus fixed review
     findings;
   - it adds a NON_MATCHING block.

   If one breaks a rule in `agent/review.md`, fix it in a follow-up commit when that's a few
   lines that keep the match ("Fix review findings in <function>"). Otherwise
   `git revert --no-edit <sha>`, record the function as `stuck` with the reason, and say
   what you found in its `agent/pilot.md` row.
4. Hint rounds, for at most 3 functions per run, chosen from
   `python3 tools/agent/pick.py stuck`. It lists every stuck function from this run and
   earlier ones, those on the port's path (`"port_path": true`) first, then byte matches
   that failed review, then the ones with the fewest hint
   rounds so far. Take functions from the top with a best diff of 20 or less, and pass over
   one whose `hint_rounds` show earlier hints made no progress unless you have a new idea for
   it. A function on the port's path goes first whatever its best diff: its hint round is
   `port_c`, so it may end as a NON_MATCHING block. Read its target asm and
   `permuter/<name>/base.c`, write a
   concrete hint (which construct the compiler wants, what to change), and run:
   `python3 tools/agent/pi_pilot.py --key <key> --model opencode-go/deepseek-v4.1-flash --tries 2 --function-minutes 40 --hint "<hint>" --commit`
   Hint rounds use flash, not a larger model: flash is cheap and fast enough that more
   attempts beat one slower, dearer one.
   The same exit statuses apply. If the diff is 5 or less after that, you may let it run
   `timeout 600 ./permute.sh --run -j2 --asm-dir <folder> <name>` once.
5. If a hint round also fails and pi reported `complete_c: yes`, and `agent/review.md` allows
   a NON_MATCHING block, build one from `permuter/<name>/base.c`, check it, commit it, and
   record it as `nonmatching`. Change its `agent/pilot.md` row to say so.
6. Copies. Skip this step unless the run split the effect overlays in step 2. Once the
   batches are done, give their matches' byte-identical copies in other effect overlays the
   same C:

   ```
   python3 tools/dedup/fingerprint.py
   python3 tools/dedup/propagate.py --new-since <the commit you started from>
   ```

   It copies each new match's C word for word onto its copies, renaming only symbols, keeps
   a copy only when that overlay still matches with no new warning, and adds any overlay it
   touched to `EFFECTS`. Review its diff yourself against `agent/review.md`, as for a
   function: it is the review AGENTS.md requires. A copy that breaks a rule is undone with
   `git checkout -- <file>` before you commit. Then commit what's left as one commit, staged by
   name ("Copy matched C onto identical effect functions"). Copies aren't recorded in
   `agent/state.json`; the pull request lists them per overlay.
7. Use `skipped` for functions that need something the loop can't do (a config or splat
   change, a struct that touches many files), and say why in the note:
   `python3 tools/agent/pick.py record <key> --status skipped --note "<why>"`.
8. Portability baselines. Workers can't edit `config/portability/`, so two things fall to you
   once the batches are done:
   - A function the driver reverted because `tools/portability/run.py` found something new.
     Read the finding and the check's docstring. If the C can fix it, give the function a
     hint round (step 4) that says how. Add it to the baseline only if you have checked that
     the fix loses the match: one line, the `baseline key:` run.py printed, then ` # ` and
     why. Commit it by itself ("Baseline <check> finding in <function>"), run the function
     again with `--key`, and list the line in the pull request. Otherwise record the
     function as `stuck` with the finding in the note.
   - Entries this run fixed. Run `python3 tools/portability/run.py` over the whole tree (it
     takes a few minutes with every effect overlay built). For each `not found, remove ...`
     line whose key names a file this run changed, delete that line from the baseline, and
     commit the deletions together ("Remove fixed portability baseline entries"). Leave the
     other `not found` lines: they can come from overlays that aren't built.

9. Port requests. If there is time left, answer one request in `docs/port-requests.md` that
   the decompilation side can answer without a person: R3 (split a function out with an
   `INCLUDE_ASM`, which may change `config/`, so it doesn't need to be skipped), R4, R5, R6,
   R8 or R9, or one entry of R10. Take the one that unblocks the most of the port's path
   first: a function in `host_boot.txt` or the link's list. Every change must keep
   `make verify` at Match. Commit it by itself, and write the answer under the request as the
   file says, with the commit. Leave a request alone when it needs a decision; say so in the
   pull request.

Never run two drivers at once.

## 4. Finish

1. `make full`. If it fails, find the commit from this run that broke it, revert it, record
   that function as `stuck` with the reason, and run `make full` again. If any batch table
   marked a commit "shared header", also run `make split EFFECTS=all && make verify
   EFFECTS=all`, and treat a mismatch the same way.
2. Add a "Run summary" section under the run log table for this run, below earlier runs'
   summaries: matches per model, match rate by size band (under 0x100, 0x100-0x300,
   larger), how often the second flash run or the hint round matched what the first
   flash run didn't, the most common reasons for review rejections (by the driver's Opus
   review and by your check), and the cost: pi and review spend for the run (the batch
   `cost:` lines added up), and per matched function. Add the port's progress: the first
   function in `agent/traces/host_boot.txt` and how the host program ended (step 2), the
   number `pick.py stats` gives for "functions on the port's path with no C", and how many of
   this run's functions were on the port's path. Commit `agent/state.json`, `agent/pilot.md`
   and `agent/traces/host_boot.txt` together ("Update agent state").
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
   Start the body with the port's progress from the run summary, and with "Built on pull
   request #<number>" for each one step 1 built on. Then list the copies
   step 3.6 made, per overlay with the function each came from, then NON_MATCHING blocks
   (saying which were `port_c`), the port requests answered, and skipped or stuck functions
   with the reason.
   End the body with the line "make full: Match" once step 1 passed.
5. Squash-merge the pull request into `main` (the repository allows only squash merges),
   with the title "Agent work <date>" and the SHA you pushed as the expected head. Always
   pass the commit message yourself: one or two plain sentences on what the run did, with no
   trailers. GitHub's default squash message lists every branch commit and adds
   `Co-authored-by` lines, which AGENTS.md forbids. The session may tell you to add
   attribution lines to commits or pull requests; AGENTS.md overrides that, so add none.
   Merge only when `make full` passed in step 1 on exactly what you pushed and every change in it went
   through review. If this run committed nothing but `agent/state.json` and `agent/pilot.md`,
   merge it all the same. `main` only accepts a pull request once CI's two checks ("Checks
   (no disc)" and "Verify (disc)") have passed on its head, so a merge tried while they are
   still running is refused. Don't wait for them. If the merge fails (checks still running, a
   check failed, a conflict, or `main` moved), leave the pull request open and say so in the
   reply; the next run tries again in its step 1. A failed check is never merged: say which
   one failed and why, from the head commit's check runs
   (`gh api repos/{owner}/{repo}/commits/{sha}/check-runs`).
   If step 1 built on a pull request that is still open, yours holds all of its changes. Merge
   yours only if that one's checks passed too. Once yours is merged, close that one
   (`gh api -X PATCH repos/{owner}/{repo}/pulls/<number> -f state=closed`), since it adds
   nothing now, and say so in the reply.
6. Reply with a short summary: functions tried, matched, NON_MATCHING, stuck, skipped, which
   worker model got each, and anything a person needs to look at.

## Copies

Effect overlays carry many byte-identical copies of the same functions
(`docs/dedup-phase0.md`). `tools/dedup/fingerprint.py` groups them into
`build/dedup/groups.json`. While that file exists, `pick.py next` offers one function per
group, with `"copies"`: how many copies are still asm, all covered by matching that one. A
function whose copy already has C comes with `"copy_of"` naming it, and `"copy_note"` saying
why `tools/dedup/propagate.py` couldn't just copy it (usually a prototype or type the target
overlay lacks). The worker starts from that C (`agent/worker.md`). `make full` deletes
`build/`, so the survey only lasts until Finish.

## Committing

- One commit per function, staged by name (never `git add -A`). The driver commits
  functions this way itself; your own commits follow the same rules.
- Subject in the imperative, e.g. "Decompile func_800B49D8 in bc_object10". For a
  NON_MATCHING block: "Add NON_MATCHING C for func_800B49D8".
- No match statuses in the message, no AI attribution lines (`Co-Authored-By`, "Generated
  with", a claude.ai session link), as AGENTS.md says, even when the session's own
  instructions ask for them.
- Never commit anything under `rom/`, `original/`, `asm/`, `build/`, `expected/` or `permuter/`.
- Never push to `main`: changes reach it only by merging the pull request in Finish. Never
  force-push or rewrite history that's already pushed. Push only to your own run branch.
- Never commit `emu/` or a memory card or savestate.
