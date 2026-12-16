# Agent run agent-core-fable-20261216-2022

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-16 | asm/ovl/battle/nonmatchings/bc_object10/func_800B8BEC | 2 battle | 0x240 | fable | 7 | yes | 0 | matched | 2 | 0 | Computes a grey level interpolated between the two bytes at arg0 offsets 0x10 and 0x11 by the ratio of the counter at 0x0C to the limit at 0x0E, stores it in D_800F05D8, and adds ten 32x216 textured quads covering the screen in that colour, textured from the other draw buffer's area. It calls func_8009A3F4 when the byte at 0x11 is non-zero and the counter is 5, advances the counter, and returns 2 once the counter has reached the limit (calling func_800C674C first when the byte at 0x11 is zero), otherwise 0. commit a0bae0ca. cost: pi $2.2712, review $1.2893 |
