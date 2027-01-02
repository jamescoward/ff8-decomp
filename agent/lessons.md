# Lessons for the retrospective

Raw notes, collected while they are fresh. The retrospective itself is written after the release.

## Give a cheap model time before giving its work to a dear one

- Until 29 December small functions went to DeepSeek V4.1 Flash and large ones to larger models, because Flash
  "rarely matches big functions". Many of its early misses in `agent/runs/before-lanes.md` say "out of time", at 40
  minutes for all rounds together, not "can't do it".
- On 30 December six large effect functions went to several models. Flash matched 6 of 6 at about 0.32 dollars each,
  with 45 minutes and a second try. Kimi K3.1 Pro matched 5 of 6 at about 1.72 dollars each.
- Not a clean comparison: the early misses were mostly battle code, some of it `$gp` scratchpad code that no C matches,
  and the six were effects. Six functions are few.
- Next time: record "out of time" apart from "stuck", and try more time before a larger model.

## Look for copies first

- About 37,600 functions were finished between 25 November and 1 January. Of the 29,800 that can be traced by name, 5,600
  bodies differ once names are taken out, and 24,200 (81 percent) are copies. Nearly all copies are in the battle effects.
- Counted from the finished C, not from a log: most copies came from `tools/dedup/`, some from agents. The 7,800 functions
  that were renamed since aren't in it.
- By the run logs (about 2,100 matched functions, late December's sessions missing) Flash matched 51 percent of the
  functions, 34 percent by size. Against the 5,600 different bodies its 1,054 are about a fifth.
- Next time: run the fingerprints before anything else, and sort the work by how many copies one match brings.
- Where it came from: upstream shared the effect engine by hand in September (`src/effect/lib`). The survey of every function
  ran on 29 November, from a brief that was probably written by an agent (the chat it came from wasn't found). It asked only to
  measure the effects. 38,308 unfinished effect functions came down to about 5,600 to match, and the copying began about an
  hour later (#20, #21, #23).
- The largest speed-up was a cheap count followed by an ordinary script, not a better model. Measure before building.

## A project without a check, for comparison

- The owner had a web version of Final Fantasy VII under way when this project began. It was less successful. Their own view
  (2 January 2027): it had no good loop that could verify the work, and the agent built what it wanted, so much of it sort of
  works but not quite.
- For the next project: decide what can say no before anything is built, and who decides what gets built.

## A fault from play, and how it was found (2 January 2027)

- The owner saw the picture flash after a battle on Dollet's bridge and filmed five seconds of it. No check had found it.
- Two explanations came first and were both wrong: a fade-in in one buffer, then a picture lost in the last step on the console.
  One test also didn't count at first, because the option it relied on had been ignored.
- About 25 battles in that room showed nothing. A run of the whole story, started to count false alarms of the safety net, hit it.
  A replay from a save then showed it 3 times of 3, and after the mend 0 of 3.
- The cause: a drawing offset past the GPU's 11 bits wraps on the PS1, and didn't in PSY-Z (psyz #74). The battle was a coincidence.
- For next time: work on making it happen before explaining it, go by the player's whole way and not only by the place where it was
  seen, and check that a test really did what it says.

## Starting Final Fantasy VII as an unattended loop (the owner's idea, 2 January 2027)

The owner's four parts:

1. A planning session for features that need little going back and forth, such as the touch menus.
2. A written list of what is tolerated in matching, and when the reviewers accept code that doesn't match.
3. A prompt that sets up the environment, with the variables it needs.
4. A prompt for a lead agent that checks in every five hours, to work around the quota's windows.

To add, from this project:

- Before any matching: the survey of copies, and a first list of which functions the port needs.
- The checks come before the work, and each has been seen to fail once.
- A budget for the week in the lead's prompt, not only for each window, and a rule for when to stop.
- All standing yeses in writing at the start: merging, permitted tools, what never goes public. What a session's own permission check
  refuses still needs the owner in that session, so those steps are found and tried in the first days.
- One list of questions for the owner, each with a recommendation and a default that holds until they answer.
- A build for the console in the first weeks and a run of the story each night, so that play starts early.

Agreed on 2 January 2027, beside the lists above:

- An initial session, with the owner at hand, for what FF8 inherited from upstream: the compiler and its flags, the splat config, the
  overlays, and `make verify` at Match. Nothing runs unattended before that. See "Aim for the next one" in `docs/lessons.md`.
- The planning session also settles what FF8 taught: buttons and their pictures, both screens, widescreen, autosave. What depends on
  feel waits until it can be played.
- The list of what is tolerated has an example of each thing that is allowed and of each that isn't.
- The setup prompt ends with proof: a build, each check run once, and each check seen to fail on a fault put in on purpose.
- The retrospective turns this section into the prompts.

### The emulator loops, to set up again

Each loop is the same: start at a known place, play the same buttons in two versions, compare, and give an agent the first
difference. What differs is what is compared.

| Loop | Compares | Finds | Tools here |
|---|---|---|---|
| Functions that don't match | The PS1 game with the original function and with our C | C that behaves differently | `tools/emu/nonmatching.py` |
| One function alone | Our C and the original code, from random states, without an emulator | Paths that no run of the game reaches | `tools/portability/equiv.py` |
| Port and PS1, memory | The port's memory on a PC and the PS1 game's, at fixed moments | Wrong logic, before it can be seen | `port/tools/ram_compare.py`, `ram_sweep.py` for many rooms |
| Port and PS1, pictures | The same moments as images, with a film for each effect | Wrong drawing, flicker | `port/tools/effect_compare.py`, with `--film` for every picture |
| PC and 3DS | The port on a PC and the 3DS program in Azahar | Faults of the 3DS renderer | `port/tools/render_compare.py`, `azahar.py` |
| The story | Nothing: a player that goes by what the game is doing, not by the clock | Crashes, dead ends, faults on the way | `port/tools/play.py` with its routes |
| The console | Frame times, the log and pictures from the real machine | Speed, and what an emulator hides | `port/tools/hwrun.py` |

What to keep in mind:

- Start states come first: saves and fixtures for many places, so that a check takes a minute and not an hour.
- Some differences don't matter, such as clocks and random numbers. They are listed with a reason, and the list is checked by a person.
- A few compared pictures miss what happens between them. Flicker needs every picture (the flashing bridge, 2 January 2027).
- Going only to the place of a fault can miss what led to it. The whole story, run each night, finds other faults than short checks.
- The emulator is no proof of speed, and it can hide faults of the console's.
