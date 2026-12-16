# Agent run agent-burst-effects-20261216-0135

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-16 | asm/ovl/effect_244/nonmatchings/effect_244/func_801A7178 | 9 effect | 0x18 | deepseek-v4.1-flash | 1 | no | 0 | matched | 0 | 0 | Adds 2 to the s16 pointer D_801CCF7C, advancing it by 4 bytes. commit 592ae71. cost: pi $0.0199, review $0.1018 |
| 2026-12-16 | asm/ovl/effect_054/nonmatchings/effect_054_91BC/func_801A9278 | 9 effect | 0xa0 | deepseek-v4.1-flash | 11 | no | 0 | matched | 1 | 0 | Calls the handler selected by entity->pc from a three-entry table, increments the counter at offset 0x24, and when bit 0 of the flags at offset 0x26 is set returns 0 if the wait field at 0x28 is nonzero, otherwise releases the wait and returns 2. commit 1d40c35. Opus fixed review findings before review accepted it (permuter/_pi/func_801A9278-round2-fix.log). cost: pi $0.0376, review $0.7256 |
| 2026-12-16 | asm/ovl/effect_244/nonmatchings/effect_244/func_801A703C | 9 effect | 0x18 | deepseek-v4.1-flash | 1 | no | 0 | matched | 0 | 0 | Increments the global s16 pointer D_801CCF7C by one element, advancing it two bytes. commit 9c9247d. cost: pi $0.0083, review $0.0726 |
