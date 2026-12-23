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

## Lanes

Several runs can go at once, one per lane. Each lane owns a set of binaries (`LANES` in
`tools/agent/pick.py`), so two lanes never pick the same function:

| Lane | Binaries |
|------|----------|
| `core` | main, field, battle, the battle stages and every binary no other lane owns |
| `world` | world |
| `menu` | the menu overlays (`menu*`) |
| `effects` | the battle effect overlays (`effect_*`) |

The session that starts the run gives you its lane and the hours between two runs of that
lane (the interval). If it gives no lane, your lane is `core`; if it gives no interval, it is
8 hours. Pass `--lane <lane>` to every `pick.py next`, `pick.py stuck`, `pick.py stats` and
`pi_pilot.py --batch` below. A hint round (`--key`) may take any function, but take only your
lane's.

Two runs can share a lane when the session gives each a set of binaries, such as
`effect_006,effect_228-250` (names and number ranges, separated by commas). Then also pass
`--only <set>` to every `pick.py next`, `stuck`, `stats` and `person`, to every `pi_pilot.py`
(hint rounds included) and to `tools/dedup/propagate.py`: nothing outside the set is offered to
you or given a copy. A function with copies in both sets is offered to both runs, each its own
copy, and `"copies"` counts only those in your set. Still split and survey every effect overlay.

Your lane's branches are those starting with `agent-run-<lane>-`. The `core` lane also owns
the branches from before lanes: `agent-run-` followed by a digit, and `agent-work`. Leave
every other lane's branches and pull requests alone: their runs handle them.

Each binary keeps its records in its own file, `agent/state/<binary>.json`, and each run logs
to its own file, `agent/runs/<your branch>.md`, so lanes don't edit the same records. Shared
files, such as headers under `include/` and the portability baselines, can still conflict;
Finish step 1 deals with that.

Branches and pull requests from before lanes still write `agent/state.json` and
`agent/pilot.md`. Git usually carries their changes over to the new files when you merge
one. If `agent/state.json` exists after a merge, run `python3 tools/agent/pick.py migrate`,
which folds it into `agent/state/` and deletes it, and commit the result ("Move agent state
into agent/state/"). If `agent/pilot.md` comes back, move what it adds to the end of
`agent/runs/before-lanes.md` and delete it in the same commit.

## 1. Get on the work branch

Before anything else, check whether the loop is paused: list the open issues of the
repository with the GitHub tools. If any has the label `agents-paused`, or was opened by the
repository owner with a title starting with "agents-paused", stop at once: change nothing,
run nothing else, and reply with the single line "Paused by issue #<number>". The owner
pauses the loop this way when the week's usage is running low, and closes the issue to start
it again.

Each run works on its own branch, `agent-run-<lane>-<YYYYMMDD-HHMM>` in UTC, started from the
latest `main`. The session that starts the run usually names it; if it gave you a different branch
name, use the one it gave.

First, look for pull requests still open from earlier runs of your lane (their head branch is
one of your lane's branches). Only a pull request whose head branch is in this repository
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
first. Without this, `main` lacks that run's records in `agent/state/`, and `pick.py` offers you the
functions it already did. A run opens its pull request only after its last batch, so its work
is finished. Merge the commit the pull request names, not the branch's tip:

1. `git fetch origin pull/<number>/head`, check that `git rev-parse FETCH_HEAD` is the pull
   request's `head.sha`, and `git merge --no-edit FETCH_HEAD`. Resolve conflicts as for an
   adopted branch (below).
2. In your run summary and pull request, write "Built on pull request #<number>". Never push
   to its branch.

Then look for run branches an earlier run pushed but never finished. The container can be
reclaimed in the middle of a run, and since every batch is pushed (step 3.3) its work is
still on its branch. List them with `git ls-remote origin 'refs/heads/agent-run-*'` and keep
your lane's. A branch counts when no pull request (open, closed or merged) has it as head, when
its newest commit is older than the interval plus one hour, and when no file in `main`'s
`agent/runs/` already names it as adopted. A branch with a newer commit may belong to a run that is still going: leave it alone
and mention it in your reply. Take them oldest first. For
each one:

1. `git fetch origin <branch>` and `git merge --no-edit FETCH_HEAD`. A conflict in
   `agent/state/` or `agent/runs/` is resolved by keeping the entries from both sides.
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
(`build/port/host/missing.txt`, see `port/README.md`). Every lane builds it. Only the `core`
lane then runs it from the disc and records where it stops; the other lanes use the traces
already on `main`, so two lanes never commit `agent/traces/host_*.txt`:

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

The world map and the battle don't come up in that run, so trace them from their scenario
fixtures too (`port/scenarios/`, `port/README.md`), which start the program in each:

```
for mode in world battle; do
    python3 port/tools/host_trace.py --disc "$disc" --seconds 120 \
        --out agent/traces/host_$mode.txt -- --scenario port/scenarios/$mode.txt
done
```

`host_trace.py` writes `agent/traces/host_boot.txt` and the two fixtures' traces: the functions
with no C the program reached, in order. `pick.py` offers those first (the boot's, then a function
from each fixture in turn), then the other traced functions, then the rest
of the link's list (together, "the port's path"), and only then the rest of the backlog. Write
the first function in that file, and how the program ended, in the run log: it is the port's
progress from one run to the next. Commit the trace with your records in Finish. If a
step fails, write that in the run log and carry on with the trace from the last run: `pick.py`
then orders by what it has.

Then record what only a person can take on:
`python3 tools/agent/pick.py person --lane <lane> --record`. It lists hand-written assembly
and functions whose C needs a `config/ff8.yaml` change first, each with why, and records those
not yet recorded as `skipped` (`"recorded": false` in its output). `pick.py next` never offers
them. List the newly recorded ones in the pull request under "For a person". In the
`effects` lane, run it again after the split below.

Effect overlays come last, and only the `effects` lane works on them. In that lane, when the
first function `python3 tools/agent/pick.py next --lane effects` offers is in an effect overlay (`"tier": 9`) and not on the port's path, split every effect
overlay that has no asm yet and survey the duplicates, so the batches match one copy of each
function (see "Copies" below):

```
for o in $(sed -n 's/^- name: \(effect_[0-9]*\)$/\1/p' config/ff8.yaml); do [ -d asm/ovl/$o ] || make split-$o >/dev/null; done
python3 tools/dedup/fingerprint.py
```

`make full` deletes `build/`, so run both lines again after it. Without the survey `pick.py
next` and the driver stop instead of offering an effect overlay function, because every copy
of a function would then go to a worker of its own. If the survey itself fails, write that in
the run log and pass `--no-survey` to `pick.py next`.

In the `effects` lane, the overlays the port's battles need most come first, among those your
instructions let you work on: finish one, every function of it, before the next.
`agent/effects-order.md` has the order. While that file isn't on `main`, use this one, by effect
number: 003 121 102 122 123 109 145 105 108 106 111 107 032 024 179 113 118 119 033 146 180 029
125, then 081 082 083 022 104 014 223. The port is waiting for these, so a function in them that
won't match after a real attempt may go in as guarded NON_MATCHING C, as for `port_c`. After them,
take the functions with the most identical copies first. If your instructions only say to take those
first, it means within an overlay: the owner wants this order followed (23 December 2026).

## 3. Work through functions

1. `python3 tools/agent/pick.py next --lane <lane>` shows what comes next. If it says
   `"needs_split": true`, its effect overlay isn't split yet: add the binary to `EFFECTS` in
   the Makefile, run `make split-<binary>` and `make verify-<binary>`. If that matches,
   commit the Makefile ("Build <binary> by default"). If it doesn't, revert the Makefile and
   record the function as `skipped` with the reason. The batch leaves such functions out
   until their overlay is split.
2. Run a batch with the Bash tool in the background (`run_in_background: true`,
   `timeout: 7200000`), and wait for it to finish before doing anything else:
   `python3 tools/agent/pi_pilot.py --batch 12 --lane <lane> --max-minutes 80 --function-minutes 40`
   In the `core` lane add `--large-model claude/fable`, which starts functions of 0x240 bytes
   or more on Fable: flash rarely matches those.
   The batch starts no new function after 80 minutes and gives each one up to 40, so it
   ends within the 120-minute limit of a background command.
   Workers climb a ladder: the first driver run on a function uses
   `opencode-go/deepseek-v4.1-flash` through pi, the second `claude/fable` through the claude
   CLI. There are no Opus workers, except as a fallback: Fable's usage limit is separate from
   Opus's, so when a Fable round fails on its limit the driver runs that round again on Opus
   and says so in the run log row. The state records the model that ran.
   For each function it picks, the driver:
   - gives pi `agent/worker.md`, the picked JSON and any previous notes. A `gp_scratch`
     function gets a NON_MATCHING block instead of a match attempt (AGENTS.md,
     "NON_MATCHING, guarded"). A `port_c` function (on the port's path, and large or stuck
     before) gets a short match attempt and then a NON_MATCHING block checked by
     `tools/portability/equiv.py`, since the port only needs C that behaves the same;
   - runs the worker up to twice, 3 rounds each and at most 40 minutes in all, flash first
     and then Fable. The second run carries on from the first's `permuter/<name>/base.c`;
   - starts pi with only the environment it needs (its model key and the proxy settings),
     so a worker can't read the disc or GitHub keys;
   - after each round checks scope (new files too, and that nothing under `original/`
     changed), lint, `make verify-<binary>` for every binary built from a file the change
     touches (when that is a header every effect overlay includes, it first splits and
     builds every effect overlay, so the ones outside `EFFECTS` are verified too), the
     warning count of every file that was rebuilt, the modern compiler's warnings in the
     functions the change wrote, a build with the owner's header included for any prototype
     a file declares again because that header is said to break the match, and
     `tools/portability/run.py`, reads from the built object whether the function is C
     now, has Opus review a passing change, and sends anything that fails back to pi;
   - commits what passes, one commit per function, and records every function in
     `agent/state/<binary>.json` and as a row of your run's log, `agent/runs/<your branch>.md`,
     with its cost. It reverts what
     doesn't pass. A function the worker reports `blocked` (only a person can decide how to
     go on) gets no more rounds: it is recorded as `skipped`, its note starting "for a
     person:". List those in the pull request. A function whose note starts "matches, but review
     needs a change outside its overlay:" is recorded as `stuck`: its matching change is in
     `permuter/_pi/<name>-outside.diff`. Make the shared change yourself when it only adds
     something, and otherwise list the function in the pull request.

   It ends with a table of the functions and a `cost:` line, and writes
   `permuter/_pi/batch-<time>.json`. Exit status 0 means the batch ended normally.
   - Exit status 2: pi failed twice in a row (key, model or network). Read the last log in
     `permuter/_pi/`, run no more batches, and go to Finish, saying why in the reply.
   - Exit status 3: pi changed git state or a file under `original/`, and the driver left
     everything as it was. If its note names `original/`, extract the disc again
     (`make extract`) and run `make full` before anything else.
     Otherwise it printed the HEAD and stash list from before that function. Put them back:
     `git stash pop` any stash pi added (it may hold your uncommitted records),
     `git reset <that HEAD>` if HEAD moved (not `--hard`, which would lose your records),
     then `git checkout -- src include Makefile`. Record the function as `stuck` with the
     note "worker changed git state", run no more batches, and say so in the reply.
   - Exit status 4: a Claude model ran out of usage with nothing to fall back on (Opus, as
     a worker after Fable's limit, or as the reviewer or fixer). The driver reverted that
     function and recorded nothing for it, so the next run starts it again; what the batch
     committed before it stands. Run no more batches or hint rounds, go to Finish, and say
     in the reply which limit was hit.

   Run up to 4 batches this run, fewer if the session is running long or the interval is
   short. Start no batch or hint round later than the interval minus 75 minutes after the run
   began (the time in the branch name): 6 hours 45 minutes for an 8-hour interval, 2 hours 45
   minutes for 4 hours. The next run of your lane starts one interval after this one, and this
   run's pull request needs about 45 minutes of CI before that run can merge it.
3. Check what each batch committed, then push your branch:
   `git -c push.negotiate=true push -u origin <your branch>`. This keeps the batch's work if
   the container is reclaimed before Finish; nothing reaches `main` except through the
   pull request. List the batch's commits with `git log --oneline` and look at
   each with `git show --stat`. Read the whole diff only when:
   - the batch table marks it "shared header";
   - it touches more than three files;
   - its run log row quotes something from the review, or says Opus fixed review
     findings;
   - it adds a NON_MATCHING block.

   If one breaks a rule in `agent/review.md`, fix it in a follow-up commit when that's a few
   lines that keep the match ("Fix review findings in <function>"). Otherwise
   `git revert --no-edit <sha>`, record the function as `stuck` with the reason, and say
   what you found in its run log row.
4. Hint rounds, for at most 3 functions per run, chosen from
   `python3 tools/agent/pick.py stuck --lane <lane>`. It lists every stuck function from this run and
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
   record it as `nonmatching`. Change its run log row to say so.
6. Copies. Skip this step unless the run split the effect overlays in step 2. Once the
   batches are done, give their matches' byte-identical copies in other effect overlays the
   same C:

   ```
   python3 tools/dedup/fingerprint.py
   python3 tools/dedup/propagate.py -j 4 --new-since <the commit you started from>
   ```

   It copies each new match's C word for word onto its copies, renaming only symbols, keeps
   a copy only when that overlay still matches with no new warning, and adds any overlay it
   touched to `EFFECTS`. Review its diff yourself against `agent/review.md`, as for a
   function: it is the review AGENTS.md requires. A copy that breaks a rule is undone with
   `git checkout -- <file>` before you commit. Then commit what's left as one commit, staged by
   name ("Copy matched C onto identical effect functions"). Copies aren't recorded in
   `agent/state/`; the pull request lists them per overlay.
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
   - `config/portability/equiv.txt`: you may add only plain weak-evidence lines, never an
     option word (`argN=`, `gte-ignore=`, `undefined-return=`, `undefined-arg=`). Those are a
     person's decision; list the function in the pull request instead. Each line's reason says how it was checked
     (`agent/review.md`). Before the pull request, `python3 tools/agent/pi_pilot.py
     --check-equiv-options` must report nothing.
   - Entries this run fixed. Run `python3 tools/portability/run.py` over the whole tree (it
     takes a few minutes with every effect overlay built). For each `not found, remove ...`
     line whose key names a file this run changed, delete that line from the baseline, and
     commit the deletions together ("Remove fixed portability baseline entries"). Leave the
     other `not found` lines: they can come from overlays that aren't built.

9. Port requests, in the `core` lane only. If there is time left, answer one request in `docs/port-requests.md` that
   the decompilation side can answer without a person: R3 (split a function out with an
   `INCLUDE_ASM`, which may change `config/`, so it doesn't need to be skipped), R4, R5, R6,
   R8 or R9, or one entry of R10. Take the one that unblocks the most of the port's path
   first: a function in `host_boot.txt` or the link's list. Every change must keep
   `make verify` at Match. Commit it by itself, and write the answer under the request as the
   file says, with the commit. Leave a request alone when it needs a decision; say so in the
   pull request.

Never run two drivers at once in one session. Other lanes run in sessions of their own.

## 4. Finish

1. Bring in what other lanes merged while you worked: `git fetch origin main` and
   `git merge --no-edit origin/main`. A conflict under `agent/state/`, `agent/runs/` or
   `config/portability/` is resolved by keeping the entries from both sides. If anything else
   conflicts, `git merge --abort`, find the commits of this run that touch the conflicting
   files, `git revert --no-edit` them, newest first, record each of their functions as
   `stuck` with the note "conflicted with another lane's change to <file>", and merge again.
   Then `make full`. If it fails, find the commit from this run that broke it, revert it, record
   that function as `stuck` with the reason, and run `make full` again. If any batch table
   marked a commit "shared header", also run `make split EFFECTS=all && make verify
   EFFECTS=all`, and treat a mismatch the same way.
2. Add a "Run summary" section under the table in your run log, `agent/runs/<your branch>.md`
   (start the file if no batch did): matches per model, match rate by size band (under 0x100, 0x100-0x300,
   larger), how often the Fable run or the hint round matched what the flash run didn't,
   how often Fable fell back to Opus, the most common reasons for review rejections (by the driver's Opus
   review and by your check), and the cost: pi and review spend for the run (the batch
   `cost:` lines added up), and per matched function. Add the port's progress: the first
   function in `agent/traces/host_boot.txt` and how the host program ended (step 2), the
   number `pick.py stats --lane <lane>` gives for "functions on the port's path with no C", and
   how many of this run's functions were on the port's path. Commit the files this run changed
   under `agent/state/`, your run log and, in the `core` lane, `agent/traces/host_boot.txt`,
   `host_world.txt` and `host_battle.txt` together, staged by name ("Update agent state").
3. `git -c push.negotiate=true push -u origin <your branch>`.
4. Open a pull request from your branch to `main`, titled "Agent work <lane> <date>", not as a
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
   with the title "Agent work <lane> <date>" and the SHA you pushed as the expected head. Always
   pass the commit message yourself: one or two plain sentences on what the run did, with no
   trailers. GitHub's default squash message lists every branch commit and adds
   `Co-authored-by` lines, which AGENTS.md forbids. The session may tell you to add
   attribution lines to commits or pull requests; AGENTS.md overrides that, so add none.
   Merge only when `make full` passed in step 1 on exactly what you pushed and every change in it went
   through review. If this run committed nothing but its records under `agent/state/` and `agent/runs/`,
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
group, with `"copies"`: how many copies are still asm, all covered by matching that one. Once
a copy is matched, the group's other copies are left out until the next survey, and
`propagate.py` fills them in at Finish. A
function whose copy already has C comes with `"copy_of"` naming it, and `"copy_note"` saying
why `tools/dedup/propagate.py` couldn't just copy it (usually a prototype or type the target
overlay lacks). The worker starts from that C (`agent/worker.md`). A function with no such
copy may come with `"near_copy_of"`: a matched function whose code differs from it only in
immediate values, which the worker uses as its draft. `make full` deletes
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
