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
