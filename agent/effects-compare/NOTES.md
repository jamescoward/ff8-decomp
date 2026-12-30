Working notes of the session that compares the 78 effects nobody has compared. Not for main: drop this folder before a pull request.

State at 17:40 UTC on 30 December 2026. Nothing in src/ or port/ has changed.

- 311 of 343 effects have all their C, 230 were compared before, 78 are this session's (`lists.py` has both lists).
- Looked at, same as the PS1 in every frame, battle 40: 1, 24, 25, 27, 28, 50, 51, 52, 67, 280, 292, 293, 294.
- Filmed, numbers near 0, pictures not looked at yet: 295, 296, 121, 122, 2, 3, 104, 105, and what the batch adds.
- The batch (`run.sh b40 3 "--battle 40" ...`) writes build/port/fx/b40 and build/port/fx-b40.log, some 35 seconds an effect with three at once.
  Its order after those: 109 114 115 120 124 146 36 39 31 49 54 56 57 101 127 130 133 134 135 136 138 11 15 17 70 217 226 227 251 277 281 282
  284 288 289 297 299 302 309 310 319 338 303 20 76 209 278 141 160 259 332 333 260 112 163 192 193
- If the container is gone: tools (setup-cloud.sh's apt line and ffmpeg), all submodules recursively, fetch_disc.sh, emu/setup.sh, `build.sh`.
- `an.py DIR N...` gives the share of differing squares in each frame, `an.py zoom DIR N FRAME...` full size pairs with the difference,
  `pair.sh DIR OUT.png A B` a sheet of two effects, PS1 left and port right in each cell.

The ones that need their own fight (found in the port alone, still to be filmed with --natural --fixture):

- 163 Rough Divide: `mkpad.py 23 2 2 3 2` (also 160), `mkpad.py 147 1 2 3 2` (also 332). It can't replace another action: the
  battle only calls 0x801B0000 for command 250, and the port says "one the port doesn't have, left out".
- 192 Scatter Shot: `mkshot.py 9 5 1 3 2` or `147 1 1 3 2`. 193 Dark Shot: `mkshot.py 431 5 2 3 2`.
- 101: any `mkshot.py 431 ...` fight, Trauma's own attack.
- Other finishers' hits 141, 259 and 333: other monsters or seeds. The limit break shows only while Right is held.
- Real battles for the bosses' effects are in build/effects-list.csv (tools/effects_list.py): 11 and 17 in 29, 20 in 63, 76, 70 and 227 in 508
  or 511, 209 in 813, 217 in 796, 251 in 119, 303 in 363, 289 in 104, 319 in 372.
