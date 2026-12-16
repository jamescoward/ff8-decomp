# Agent run agent-burst-core-20261215-2118

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object6/func_800ACF84 | 2 battle | 0x520 | opus | 13+12 | no | 84 | stuck | 0 | 1 | The match is where the last round left it: the instructions are the same, but 84 registers are swapped (arg0 s0/s1, the AI-section pointers s2/s3/s4, the entity pointer s1/s2). This round I fixed the lint error and did not try for the match again. equiv.py still reports a difference, and C cannot remove it (see notes). cost: pi $7.4101, review $0.0000 |
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object12/func_800BF444 | 2 battle | 0x180 | opus | 18+0 | no | - | stuck | 1 | 0 | out of time before round 2. cost: pi $3.0442, review $0.2782 |
| 2026-12-15 | asm/ovl/battle/nonmatchings/bc_object12/func_800BFE1C | 2 battle | 0x2bc | deepseek-v4.1-flash | 3 | no | 0 | stuck | 1 | 0 | Nothing differs; the function matches exactly. cost: pi $0.1926, review $3.0397 |
| 2026-12-16 | asm/ovl/battle/nonmatchings/bc_object12/func_800BFE1C | 2 battle | 0x2bc | deepseek-v4.1-flash | 2 | no | 0 | stuck | 1 | 0 | Nothing differs; the function matches exactly. It was already matched in base.c, then integrated into the source file and verified with make verify-battle. cost: pi $0.1929, review $3.0839 |
| 2026-12-16 | asm/ovl/battle/nonmatchings/bc_object9/func_800B44D8 | 2 battle | 0x448 | deepseek-v4.1-flash | 6+3 | no | 0 | stuck | 1 | 0 | none. cost: pi $0.1458, review $0.8461 |

## Run summary

- Matches per model: none. Three functions tried, all stuck: func_800ACF84 and func_800BF444 on opus, func_800BFE1C and func_800B44D8 on deepseek-v4.1-flash.
- Match rate by size band: under 0x100 none tried; 0x100-0x300 0 of 2; larger 0 of 2.
- Second flash run or hint round: func_800BFE1C and func_800B44D8 each got a second flash try, and neither passed.
- Review rejections: func_800BFE1C and func_800B44D8 both reached a byte match, but review rejected them, and every fix then added a missing-return or uninitialized-variable warning from the modern compiler. func_800BF444 stopped on the same warning. func_800ACF84 is 84 registers off, and equiv.py shows a difference that comes from the original passing uninitialized registers.
- The same failure (the modern compiler's warning check) stopped three functions in a row, so the core lane stopped here.
- Cost: pi $11.13, review $7.24. No function matched.
- Port: the host trace on main was not rerun. `pick.py stats --lane core` gives 87 functions on the port's path with no C. Three of this run's four functions were on the port's path.
