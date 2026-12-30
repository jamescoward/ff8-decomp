Working notes of the session that compared the last 78 effects. Not for main.

Done on 30 December 2026: #679 (merged) has the results and the list of what couldn't be played with both builds. #683 has the turn of a monster that was hit.

Open:

- What the PS1 does when a monster shoots with 188, 192, 194, 195 or 197. In the port they read the weapon through NULL (`func_801A033C`).
- `unset_check.py` on 162, 164 and 165 (Squall needs the Lion Heart and few HP), 274, 196, 198, 69 (needs its stage), 66 (stops in battle 40, not looked into),
  and 79, 84 to 90 and 95 to 100 once they have their C.
- The same check on rooms, menus, the world map and whole fights, with fixtures.
- #683: the interpreter's first call in `func_800C26B0` (a script beside the first) has something else in `$s0` on the PS1.

Tools here: `probe.py FIXTURE LUA` plays a fixture in the emulator with a second Lua script and prints its PROBE lines (`p309.lua`, `reads.lua` and `acc.lua` are
examples), `an.py` and `sum.sh` measure films and make sheets, `big.py` lists the large polygons of a captured frame.
