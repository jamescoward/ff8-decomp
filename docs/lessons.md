# Lessons for the next decompilation

Notes for starting a similar project from scratch (FF7 next). Written while the FF8 work is
still running, so they will change. Each point says what happened here and what to do
differently.

## Setup order

- Get the compiler, splat config and `make verify` working before any agent touches C. Every
  later tool assumes a build that matches.
- Write the gates (lint, review, portability checks, equivalence checks) before the loop runs at
  any scale. Here they were added piece by piece, and each new gate rejected work the agents
  had already done.
- Set up the licence split in the first commit: the decompilation and tools under one licence,
  the port under another, and a rule that code only moves one way.
- Get a host build of the port and one fixture running early. Once the port can report which
  function it stopped at, the picker can work on what the port needs first instead of what is
  easiest.
- Model realistic start states in the equivalence checker from the start. Here most false
  failures came from states the game never has: constant tables read as random bytes, pointers
  that weren't aligned, and mode arguments no caller passes.

## The loop

- Survey duplicates before matching. The effect overlays had groups of up to 348 identical
  copies. Match one copy, then copy the C onto the rest with a tool. Without the survey the
  picker gave twelve workers the same function at once.
- After a match, leave the rest of its group out of the queue until the copies are filled.
- Check what "stuck" means. Most core functions marked stuck had C that matched but was
  rejected by a gate, often for patterns the older code already used. Log which gate rejected
  what, and keep the matching C so a person can look at it.
- Keep hand-written asm away from workers. Trapping `add` and `sub`, or code marked
  handwritten, will never match. Record it for a person straight away.
- One session per area of the code. Two sessions changing the same tool at once (here
  `propagate.py`) cost a revert.
- Agents should not merge their own work without CI. With it, let the session that did the work follow its
  pull request and merge it: a sweeper that merged for everybody got stuck on pull requests that build on each other,
  and was stopped more often to ask for permission. Keep one only for what a stopped session left behind.

## Models

- Log the model of every attempt, every round, not only the one that finished. Without that you
  can't compare models.
- Compare models on the same kind of function. Here Opus got the small effect functions and
  Fable got the large core ones, so their match rates said nothing about which was better.
  Alternate models on the same queue from the start.
- A cheap model first (flash) is worth it for small functions: about half of small core
  functions and most small effect functions matched at a few cents each.
- What counts is cost per match, not cost per attempt.

## Comparing a port with the original

- "It's only random" has to be shown. Give both sides the same seed at the same moment, log who calls `rand`, and compare
  the lists. Shiva's ice shards looked like chance. The lists agreed for 2,536 calls and then parted, at a real fault.
- The same goes for a camera or an enemy's choice. Give both sides the same history first, such as how often each fighter has
  acted. Then what still differs is a fault. The camera after Shiva agreed as soon as the enemy had attacked as often.
- Memory that a program doesn't set is part of what it does. Where the original clears memory "up to the stack pointer",
  measure where that is, and don't stop at a round number.
- A check that skips a case can hide a mistake. When a tool learns to look at something it skipped, run it again on what
  had passed.

## Quota

- Set a daily budget per lane. The weekly allowance ran out early because one lane (the core
  run on large stuck functions) spent several dollars per attempt.
- The orchestrators, reviews and wake-ups also spend the allowance. If it runs out, the whole
  loop stops, not only matching.
- Know how each model's allowance is counted before planning around it.

## Things outside the project that broke

- A model provider's sign-in failed for an evening (503) and stopped every cheap worker. The
  driver should tell a provider outage from a bad key and retry later.
- Docker Hub refused image pulls for a few hours and failed one CI job on every branch. Pin or
  mirror build images, and teach the sweeper to re-run a job that failed for that reason.

## Working from a phone

- Everything so far was run from a phone. What made that work: pull requests written in plain
  English, a sweeper for green PRs, a digest every few days with a push notification, and
  notes in one place (`HANDOFF.md`) so a new session can pick up the work.
- Put anything you'll want later in the repository or a shared doc, not only in a chat.

## Aim for the next one: a mostly mechanical pipeline

The goal after FF8: start a new repository with a disc image and the subscription plan, and
have the pipeline estimate the job and then work through it until it is done or close to it.

- Setup is the part to automate first: find the compiler and flags by trying each Psy-Q gcc on
  a few small functions, write the splat config, find the overlays, and get `make verify` to
  match. FF8 inherited this from upstream, so FF7 is the real test.
- The estimate needs only what can be measured after the split: how many functions and how
  big, how many are duplicates, expected matches per model per size band (FF8's run logs and
  the Fable vs Opus comparison), cost per match, and the plan's limits. Replace the guesses
  with the first day's real hit rates.
- The loop is mostly generic already. Move what is specific to a game (lanes, paths,
  fixtures) into one config file.
- Build FF7 as the first run of the generic pipeline, not as a one-off. Log every time a person
  had to step in; at the end that log is the list of what still isn't mechanical.
- What stays manual: the native port, and a tail of handwritten assembly, stuck functions and
  naming.
