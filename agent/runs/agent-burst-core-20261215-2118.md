# Agent run agent-burst-core-20261215-2118

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object6/func_800ACF84 | 2 battle | 0x520 | opus | 13+12 | no | 84 | stuck | 0 | 1 | The match is where the last round left it: the instructions are the same, but 84 registers are swapped (arg0 s0/s1, the AI-section pointers s2/s3/s4, the entity pointer s1/s2). This round I fixed the lint error and did not try for the match again. equiv.py still reports a difference, and C cannot remove it (see notes). cost: pi $7.4101, review $0.0000 |
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object12/func_800BF444 | 2 battle | 0x180 | opus | 18+0 | no | - | stuck | 1 | 0 | out of time before round 2. cost: pi $3.0442, review $0.2782 |
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object12/func_800BFE1C | 2 battle | 0x2bc | deepseek-v4.1-flash | 3 | no | 0 | stuck | 1 | 0 | Nothing differs; the function matches exactly. cost: pi $0.1926, review $3.0397 |
| 2026-12-16 | asm/ovl/battle/nonmatchings/bc_object12/func_800BFE1C | 2 battle | 0x2bc | deepseek-v4.1-flash | 2 | no | 0 | stuck | 1 | 0 | Nothing differs; the function matches exactly. It was already matched in base.c, then integrated into the source file and verified with make verify-battle. cost: pi $0.1929, review $3.0839 |
| 2026-12-16 | asm/ovl/battle/nonmatchings/bc_object9/func_800B44D8 | 2 battle | 0x448 | deepseek-v4.1-flash | 6+3 | no | 0 | stuck | 1 | 0 | none. cost: pi $0.1458, review $0.8461 |
