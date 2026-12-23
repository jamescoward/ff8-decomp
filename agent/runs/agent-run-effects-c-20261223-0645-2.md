# Agent run agent-run-effects-c-20261223-0645-2

Follow-up to agent-run-effects-c-20261223-0645, for the functions of effect_146 that waited for the
game's own GTE macros. The matching was done in that run; here the stand-in macro became the approved one.

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-23 | asm/ovl/effect_146/nonmatchings/effect_146/func_801A0774 | 9 effect | 0x104 | opus | - | no | 0 | matched | 0 | 0 | Prepares a scratch record for the two lit triangle drawers: it finds the vertex and triangle lists from the offset in the data block, picks the ordering table at unk4064 and a shift of 6, loads a straight-up light direction with 150 as the red back colour into the GTE, and calls func_801A00DC and func_801A041C on the lists that aren't empty. func_801A3060 calls it for models below the limit in D_801CBD38. commit 4518db5. cost: review $0.2043 |
