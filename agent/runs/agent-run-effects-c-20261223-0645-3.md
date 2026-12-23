# Agent run agent-run-effects-c-20261223-0645-3

Second follow-up to agent-run-effects-c-20261223-0645, for the functions of effect_146 that waited for
the game's own GTE macros. Their guarded NON_MATCHING blocks became matches.

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-23 | asm/ovl/effect_146/nonmatchings/effect_146/func_801A187C | 9 effect | 0x8c8 | opus | - | no | 0 | matched | 0 | 0 | Draws one mesh part: it walks a list of triangles and then a list of quads, projects their vertices with the GTE, and links a packet for each into an ordering table. When the average of the vertices' pad values isn't 0 it writes a gouraud textured polygon faded per corner by its pad; otherwise a flat textured one, skipped when it is off screen. commit c7001c7. cost: review $0.2288 |
| 2026-12-23 | asm/ovl/effect_146/nonmatchings/effect_146/func_801A2144 | 9 effect | 0x324 | opus | - | no | 0 | matched | 0 | 0 | For each part of a mesh it moves the part's vertices by their joint matrices into a buffer, calls func_801A14B0 for each vertex inside a box around unkB8, and passes the part to func_801A187C to be drawn. func_801A2468 calls it. commit c7001c7. cost: review $0.2301 |
