# Agent run agent-burst-effects-20261215-1734

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-15 | asm/ovl/effect_187/nonmatchings/effect_187/func_8019B7CC | 9 effect | 0x15c | fable | 0 | no | 0 | matched | 0 | 0 | Writes a position for a battle effect slot into the SVECTOR passed as the fourth argument. If the slot's flag 0x02 is clear it copies the slot's own position and returns -1; otherwise it picks a joint of the slot's skeleton (indices from 0xF0 up are looked up in a table in the skeleton, where bit 0x80 forces the scale argument to ONE), transforms a vector with z = the joint's unk002 scaled by the third argument through the joint's matrix using a temporary buffer from func_800B3698, and returns 0. commit 221d9d0. cost: pi $0.4590, review $0.0909 |
