# Brief for the effects sessions, 30 December 2026 to 3 January 2027

The lead session (session_01NmtTNgQinhQyHdxCxpye1v) starts these sessions for the owner, who wants every battle effect to play to its
end, and as many functions as possible matched on the way. Nobody is watching and nobody answers questions: work autonomously within the project's
rules. Your list of effects is in your prompt. If an open issue has the label `agents-paused`, stop and say so.

## Work

1. Read AGENTS.md, CONTRIBUTING.md, `agent/worker.md`, and R35 and both parts called R40 in `docs/port-requests.md`. Look at #616 and #621 for how
   effects were finished before. The disc: `bash tools/fetch_disc.sh`, then `make setup`. It stops at `make expected` (effect 99, a known fault);
   `make verify` is what counts.
2. Before you start on an effect, look for its functions among those that have C already, at other addresses (`tools/dedup`). Copies first,
   whatever their size. Never fill copies into an effect that isn't on your list; name the ones worth it in your report.
3. Then every other function without C, small ones too, unless your prompt leaves those to someone else. The order is by whole effects, so that
   effects get finished. For each function a real but short matching attempt. If it doesn't match, C that behaves the same goes in as
   guarded `NON_MATCHING`, only in the form AGENTS.md gives, with `tools/portability/equiv.py` agreeing. Then move on.
4. An effect that has all its C is compared with the PS1 (`port/tools/effect_compare.py`, as in #616), and **you look at the pictures before it is
   merged as finished**. Eden went in broken because that came last. If the emulator doesn't finish, say so in the pull request.

## Rules

- `make verify` reports Match on every commit. Never skip, weaken or baseline around a check.
- Only the owner adds option words to `config/portability/equiv.txt`, lines to `arg_check.txt`, or new inline asm macros. Where one is needed, first
  see whether guarded C without it works. If not, the function stays `INCLUDE_ASM`: list what it needs, its size, and how it differs from what is
  allowed already. Plain weak-evidence lines in `equiv.txt` are allowed.
- 15 or so files wait for nothing but the known false positive of `func_800C7134` ("coef lives in $a3"). Another session fixes `arg_check.py` itself. Keep
  such a function ready on a branch and add it once that fix is on main.
- Placeholder names only. Nothing is copied from `port/` or PSY-Z into `src/`, `include/`, `config/` or `tools/`. Nothing from the disc is committed.
- Commit as James Coward <coward.james@gmail.com>, with no AI attribution. Stage files by name.
- Changes to shared headers and to `src/effect/lib` stay small and additive: they rebuild every effect, and others work beside you.
- No subagents. Print only the lines you need, run builds in the background, big builds once for each pull request.

## Pull requests

- Based on main, from branches with the prefix in your prompt. Push after every finished function or group of copies, so that nothing is lost if usage runs out.
- Bundle: one for every three or four effects, or two to three hours of work. The disc check runs one after another for everybody.
- You have the owner's permission (26 December 2026: "yes to all three, let sessions merge their own PRs") to squash-merge the ones you opened yourself
  once all four checks have passed. Subscribe, and go on with the next effect or end your turn while they run. Fix what fails. Merge nobody else's, and none labelled `hold`.
- When main moved in files you touch, merge main in; where both have a function, the one that matches wins.

## End

Start nothing new after 8 hours. When your pull requests are merged, send the lead session eight lines at most with `send_message`: effects that now play to
their end and were compared, functions with new C (matched, NON_MATCHING, copies), what is left by effect, what waits for the owner, your cost if you can see it.
If you find that your list is done sooner, report and stop; you will get another.
