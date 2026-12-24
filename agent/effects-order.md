# Which effects to decompile first

Made by `python3 tools/agent/effects_order.py`; run it again when effects have gained C. How the order
comes about is at the top of the script. An effect that isn't here is finished, or nothing in a battle's
data uses it. The battles that missed it are from a run of the port (`agent/effects-seen.txt`).

| Effect | Battles that missed it | Battles with a monster that uses it | Player, disc 1 | Player, any | Functions with no C |
|---|---|---|---|---|---|
| 201 | 0 | 0 | yes | GF | 15 |
| 185 | 0 | 0 | yes | GF | 4 |
| 116 | 0 | 0 | yes | GF | 5 |
| 110 | 0 | 0 |  |  | 5 |
| 18 | 0 | 0 |  |  | 16 |
| 276 | 0 | 6 |  |  | 2 |
| 144 | 4 | 16 | yes | magic | 2 |
| 111 | 4 | 35 |  | item, magic | 4 |
| 145 | 25 | 85 | yes | magic | 6 |
| 154 | 0 | 19 |  |  | 18 |
| 153 | 0 | 19 |  |  | 10 |
| 113 | 1 | 46 |  |  | 9 |
| 234 | 0 | 33 |  |  | 9 |
| 152 | 0 | 14 |  |  | 13 |
| 179 | 3 | 35 |  |  | 9 |
| 180 | 0 | 35 |  |  | 12 |
| 235 | 0 | 46 |  |  | 11 |
| 168 | 3 | 16 |  |  | 13 |
| 169 | 4 | 16 |  |  | 13 |
| 10 | 5 | 6 |  |  | 13 |
| 26 | 4 | 6 |  |  | 40 |
| 13 | 0 | 17 |  |  | 41 |
| 273 | 0 | 0 | yes | command | 1 |
| 33 | 4 | 76 | yes | item, magic | 21 |
| 32 | 2 | 88 | yes | item, magic | 15 |
| 106 | 1 | 118 |  | magic | 14 |
| 148 | 5 | 36 |  | magic | 18 |
| 141 | 0 | 0 |  |  | 1 |
| 160 | 0 | 0 |  |  | 2 |
| 259 | 0 | 0 |  |  | 1 |
| 332 | 0 | 0 |  |  | 2 |
| 333 | 0 | 0 |  |  | 2 |
| 163 | 0 | 0 | yes | Renzokuken | 30 |
| 71 | 0 | 0 | yes | Blue Magic | 25 |
| 184 | 0 | 0 | yes | Blue Magic | 18 |
| 274 | 0 | 0 | yes | Duel | 38 |
| 200 | 0 | 0 | yes | guest limit break | 43 |
| 5 | 0 | 0 | yes | item | 21 |
| 40 | 0 | 0 | yes | magic | 135 |
| 19 | 1 | 6 |  |  | 32 |
| 207 | 0 | 3 |  |  | 1 |
| 315 | 0 | 2 |  |  | 16 |
| 303 | 0 | 1 |  |  | 2 |
| 123 | 13 | 63 | yes | magic | 1 |
| 118 | 2 | 60 | yes | magic | 1 |
| 108 | 22 | 96 | yes | magic | 12 |
| 102 | 1 | 130 | yes | magic | 9 |
| 105 | 20 | 170 |  | magic | 21 |
| 107 | 10 | 104 |  | magic | 13 |
| 12 | 14 | 26 |  |  | 15 |
| 183 | 0 | 0 | yes | command | 11 |
| 310 | 0 | 0 |  | item | 2 |
| 222 | 0 | 2 | yes | magic | 12 |
| 103 | 9 | 61 | yes | magic | 27 |
| 125 | 0 | 18 |  | magic | 3 |
| 205 | 0 | 0 | yes | GF | 14 |
| 117 | 0 | 17 | yes | magic | 15 |
| 131 | 7 | 7 |  |  | 11 |
| 188 | 0 | 0 | yes | Shot | 18 |
| 279 | 1 | 1 |  |  | 1 |
| 311 | 1 | 1 |  |  | 1 |
| 22 | 14 | 77 | yes | magic | 50 |
| 35 | 0 | 0 | yes | magic | 20 |
| 192 | 0 | 0 | yes | Shot | 22 |
| 193 | 0 | 0 | yes | Shot | 22 |
| 53 | 0 | 0 |  | item | 5 |
| 58 | 0 | 0 |  | item | 5 |
| 151 | 5 | 24 |  |  | 12 |
| 31 | 11 | 13 |  |  | 29 |
| 239 | 4 | 8 |  |  | 10 |
| 59 | 0 | 0 |  | item | 6 |
| 232 | 4 | 21 |  |  | 12 |
| 7 | 0 | 0 |  | item | 7 |
| 223 | 2 | 118 |  | item, magic | 18 |
| 129 | 1 | 17 |  |  | 3 |
| 73 | 0 | 0 |  | Blue Magic | 8 |
| 271 | 0 | 0 |  | command | 8 |
| 46 | 5 | 8 |  |  | 18 |
| 286 | 1 | 0 |  |  | 3 |
| 325 | 0 | 0 | yes | GF | 41 |
| 93 | 0 | 0 | yes | other GF | 42 |
| 256 | 2 | 8 |  |  | 8 |
| 112 | 0 | 0 |  | Duel | 11 |
| 272 | 0 | 0 |  | command | 11 |
| 300 | 0 | 0 |  | Blue Magic | 11 |
| 92 | 0 | 0 | yes | other GF | 48 |
| 34 | 0 | 13 |  | magic | 12 |
| 119 | 0 | 62 |  | magic | 15 |
| 181 | 0 | 0 |  | command | 12 |
| 229 | 0 | 0 |  | Blue Magic | 12 |
| 262 | 0 | 0 |  | guest limit break | 12 |
| 132 | 3 | 7 |  |  | 15 |
| 177 | 1 | 14 |  |  | 5 |
| 91 | 0 | 0 | yes | other GF | 53 |
| 230 | 0 | 0 |  | Blue Magic | 13 |
| 16 | 0 | 0 |  | command | 14 |
| 61 | 0 | 0 |  | command | 14 |
| 228 | 0 | 0 |  | guest limit break | 14 |
| 263 | 0 | 0 |  | guest limit break | 14 |
| 307 | 0 | 0 |  | Blue Magic | 14 |
| 322 | 1 | 2 |  |  | 5 |
| 175 | 2 | 65 |  | item, magic | 31 |
| 202 | 0 | 0 |  | GF | 15 |
| 204 | 0 | 0 |  | GF | 15 |
| 221 | 0 | 2 |  | magic | 16 |
| 6 | 0 | 0 |  | GF | 16 |
| 196 | 0 | 0 |  | Shot | 16 |
| 261 | 0 | 0 |  | guest limit break | 16 |
| 104 | 3 | 75 |  | magic | 43 |
| 140 | 0 | 0 |  | other GF | 18 |
| 189 | 0 | 0 |  | magic | 18 |
| 206 | 0 | 0 |  | GF | 19 |
| 275 | 0 | 0 |  | Blue Magic | 19 |
| 317 | 0 | 0 |  | Blue Magic | 19 |
| 318 | 1 | 1 |  |  | 7 |
| 203 | 0 | 0 |  | GF | 20 |
| 81 | 0 | 184 |  |  | 15 |
| 82 | 0 | 184 |  |  | 15 |
| 55 | 4 | 6 |  |  | 36 |
| 149 | 0 | 7 |  | item, magic | 23 |
| 195 | 0 | 0 |  | Shot | 24 |
| 199 | 0 | 0 |  | GF | 24 |
| 8 | 0 | 2 | yes | command | 102 |
| 62 | 0 | 0 |  | command | 25 |
| 194 | 0 | 0 |  | Shot | 25 |
| 176 | 1 | 8 |  |  | 10 |
| 156 | 1 | 24 |  |  | 12 |
| 86 | 0 | 0 | yes | Combine | 110 |
| 241 | 1 | 1 |  |  | 10 |
| 249 | 1 | 1 |  |  | 10 |
| 197 | 0 | 0 |  | Shot | 27 |
| 198 | 0 | 0 |  | Shot | 27 |
| 162 | 0 | 0 |  | Renzokuken | 28 |
| 87 | 0 | 0 | yes | Combine | 118 |
| 304 | 0 | 17 |  |  | 1 |
| 212 | 0 | 0 |  | Duel | 30 |
| 236 | 1 | 7 |  |  | 12 |
| 14 | 1 | 93 |  | item, magic | 56 |
| 253 | 1 | 1 |  |  | 12 |
| 306 | 0 | 0 |  | Blue Magic | 32 |
| 38 | 2 | 50 |  | magic | 67 |
| 45 | 2 | 8 |  |  | 29 |
| 72 | 0 | 0 |  | Blue Magic | 36 |
| 89 | 0 | 0 |  | Combine | 37 |
| 216 | 0 | 0 |  | Duel | 37 |
| 291 | 0 | 0 |  | GF | 37 |
| 320 | 1 | 1 |  |  | 15 |
| 21 | 1 | 2 |  | magic | 56 |
| 94 | 0 | 0 |  | other GF | 42 |
| 126 | 1 | 11 |  |  | 19 |
| 215 | 0 | 0 |  | Duel | 46 |
| 4 | 0 | 2 |  | magic | 48 |
| 173 | 1 | 10 |  |  | 20 |
| 95 | 0 | 0 | yes | GF | 199 |
| 167 | 1 | 1 |  |  | 21 |
| 187 | 0 | 0 |  | other GF | 59 |
| 83 | 0 | 187 |  |  | 43 |
| 74 | 0 | 0 |  | Blue Magic | 60 |
| 164 | 0 | 0 |  | Renzokuken | 61 |
| 165 | 0 | 0 |  | Renzokuken | 66 |
| 213 | 0 | 11 |  |  | 2 |
| 191 | 0 | 0 |  | GF | 77 |
| 327 | 0 | 0 |  | other GF | 78 |
| 328 | 0 | 0 |  | other GF | 78 |
| 329 | 0 | 0 |  | other GF | 78 |
| 330 | 0 | 0 |  | other GF | 78 |
| 96 | 0 | 0 |  | other GF | 95 |
| 29 | 0 | 23 |  |  | 8 |
| 97 | 0 | 0 |  | other GF | 100 |
| 98 | 0 | 0 |  | other GF | 101 |
| 84 | 0 | 0 |  | Combine | 105 |
| 85 | 0 | 0 |  | magic | 113 |
| 47 | 1 | 8 |  |  | 52 |
| 345 | 1 | 23 |  |  | 60 |
| 90 | 0 | 0 |  | GF | 128 |
| 88 | 0 | 0 |  | Combine | 136 |
| 78 | 0 | 32 |  |  | 17 |
| 99 | 0 | 0 |  | other GF | 145 |
| 100 | 0 | 0 |  | other GF | 145 |
| 231 | 0 | 21 |  |  | 11 |
| 313 | 0 | 24 |  |  | 13 |
| 139 | 0 | 5 |  |  | 2 |
| 186 | 0 | 22 |  |  | 13 |
| 214 | 0 | 3 |  |  | 1 |
| 155 | 0 | 13 |  |  | 8 |
| 128 | 0 | 25 |  |  | 19 |
| 43 | 0 | 15 |  |  | 12 |
| 172 | 0 | 16 |  |  | 14 |
| 323 | 0 | 2 |  |  | 1 |
| 238 | 0 | 13 |  |  | 13 |
| 171 | 0 | 10 |  |  | 11 |
| 170 | 0 | 10 |  |  | 13 |
| 233 | 0 | 7 |  |  | 10 |
| 240 | 0 | 8 |  |  | 12 |
| 30 | 0 | 11 |  |  | 20 |
| 237 | 0 | 7 |  |  | 13 |
| 137 | 0 | 5 |  |  | 10 |
| 41 | 0 | 13 |  |  | 31 |
| 190 | 0 | 6 |  |  | 15 |
| 42 | 0 | 13 |  |  | 45 |
| 37 | 0 | 8 |  |  | 30 |
| 174 | 0 | 8 |  |  | 32 |
| 178 | 0 | 1 |  |  | 4 |
| 258 | 0 | 2 |  |  | 10 |
| 75 | 0 | 2 |  |  | 12 |
| 285 | 0 | 1 |  |  | 6 |
| 220 | 0 | 2 |  |  | 14 |
| 77 | 0 | 2 |  |  | 15 |
| 283 | 0 | 1 |  |  | 7 |
| 270 | 0 | 2 |  |  | 16 |
| 63 | 0 | 1 |  |  | 8 |
| 243 | 0 | 1 |  |  | 9 |
| 244 | 0 | 1 |  |  | 9 |
| 245 | 0 | 1 |  |  | 9 |
| 246 | 0 | 1 |  |  | 9 |
| 287 | 0 | 1 |  |  | 10 |
| 331 | 0 | 1 |  |  | 10 |
| 48 | 0 | 1 |  |  | 11 |
| 252 | 0 | 1 |  |  | 11 |
| 247 | 0 | 1 |  |  | 12 |
| 254 | 0 | 1 |  |  | 12 |
| 255 | 0 | 1 |  |  | 12 |
| 242 | 0 | 1 |  |  | 14 |
| 257 | 0 | 1 |  |  | 14 |
| 250 | 0 | 1 |  |  | 15 |
| 219 | 0 | 1 |  |  | 16 |
| 264 | 0 | 1 |  |  | 16 |
| 265 | 0 | 1 |  |  | 16 |
| 266 | 0 | 1 |  |  | 16 |
| 267 | 0 | 1 |  |  | 16 |
| 268 | 0 | 1 |  |  | 16 |
| 211 | 0 | 1 |  |  | 17 |
| 316 | 0 | 1 |  |  | 19 |
| 251 | 0 | 1 |  |  | 21 |
| 64 | 0 | 1 |  |  | 24 |
| 69 | 0 | 1 |  |  | 25 |
| 308 | 0 | 1 |  |  | 29 |
| 80 | 0 | 3 |  |  | 91 |
| 23 | 0 | 1 |  |  | 30 |
| 210 | 0 | 1 |  |  | 30 |
| 60 | 0 | 1 |  |  | 31 |
| 290 | 0 | 1 |  |  | 31 |
| 298 | 0 | 1 |  |  | 32 |
| 314 | 0 | 1 |  |  | 32 |
| 209 | 0 | 1 |  |  | 36 |
| 166 | 0 | 1 |  |  | 37 |
| 312 | 0 | 1 |  |  | 37 |
| 49 | 0 | 1 |  |  | 43 |
| 65 | 0 | 1 |  |  | 49 |
| 66 | 0 | 1 |  |  | 53 |
| 79 | 0 | 1 |  |  | 98 |
| 68 | 0 | 1 |  |  | 136 |
| 142 | 0 | 186 | yes | magic | not split |
| 143 | 0 | 90 |  | magic | not split |
| 147 | 0 | 50 |  | magic | not split |
| 150 | 0 | 24 |  |  | not split |
| 157 | 0 | 7 |  |  | not split |
| 158 | 0 | 7 |  |  | not split |
| 159 | 0 | 0 |  |  | 11 |
| 161 | 0 | 0 |  |  | 9 |
| 182 | 0 | 0 | yes | command | not split |
| 305 | 0 | 0 |  | Blue Magic | not split |
| 321 | 0 | 1 |  |  | not split |
| 334 | 0 | 0 |  |  | 10 |
| 335 | 0 | 0 |  |  | 8 |
| 336 | 0 | 0 |  |  | 11 |
| 337 | 0 | 0 |  |  | 12 |
| 339 | 0 | 0 |  |  | 10 |
| 340 | 0 | 0 |  |  | 13 |
| 341 | 0 | 0 |  |  | 9 |
| 342 | 0 | 0 |  |  | 10 |
| 343 | 0 | 0 |  |  | 8 |
| 344 | 0 | 1 |  |  | not split |

Notes:

- **201:** Ifrit's summon. Ifrit is the first GF won in a battle, in the Fire Cavern.
- **185:** Shiva's summon. A new game gets Shiva together with Quezacotl.
- **116:** Quezacotl's summon. A new game gets Quezacotl in the classroom, and a run from NEW GAME stopped here first: `func_80190000`.
- **110:** runs just before 17 in the Dollet tower.
- **18:** Elvoret's death in the Dollet tower on disc 1.
- **276:** the robot that chases the party down from the Dollet tower: one of its attacks.
- **144:** Blizzard. Fire, Thunder and Cure have all their C.
- **145:** `func_801A0ED0`, `func_801A174C`, `func_801A1FCC` and `func_801A296C` need a worker. `func_801A119C` is hand-written throughout and no approved macro fits, so it goes straight to guarded NON_MATCHING C with `equiv.py` agreeing. `func_801A0138` can be tried as a real match with the macro for loading IR0 from #341.
- **154:** Caterchipillar, around Balamb.
- **153:** Caterchipillar, around Balamb.
- **113:** Geezard, on the hill at Dollet.
- **234:** Bite Bug, around Balamb: the first fights of the game.
- **152:** Red Bat, in the Fire Cavern.
- **179:** Bomb, in the Fire Cavern.
- **180:** Bomb, in the Fire Cavern.
- **235:** Bomb, in the Fire Cavern.
- **168:** Grat, in the training centre.
- **169:** Grat, in the training centre.
- **10:** the robot at Dollet.
- **26:** the robot at Dollet.
- **13:** Anacondaur, on the hill at Dollet.
- **33:** the elite soldiers at Dollet.
- **32:** the elite soldiers at Dollet.
- **106:** the elite soldiers at Dollet.
- **148:** the elite soldiers at Dollet.
- **141:** Renzokuken. The target's file gives the effect, by how badly hurt Squall is and a random number: 160, 141, 259, 332 or 333 for nearly every monster. `func_801A2BB0`, `func_801A2F44`, `func_801A3558`, `func_801A3610`, `func_801A36DC`, `func_801A3ED0` and `func_801A4148` are the same in all 16 Renzokuken effects, the single monsters' ones too, so match these first.
- **160:** Renzokuken, see 141.
- **259:** Renzokuken, see 141.
- **332:** Renzokuken, see 141.
- **333:** Renzokuken, see 141.
- **163:** Rough Divide, the first finishing move of Renzokuken.
- **71:** Quistis's first limit break.
- **184:** Quistis's Blue Magic.
- **274:** Zell's Duel, six of its ten moves.
- **200:** Seifer's limit break, at Dollet.
- **5:** Phoenix Down.
- **40:** Scan.
- **19:** Granaldo, in the training centre.
- **207:** the final battle calls `func_801A86B0`. A plain copy of effect 273's `func_801A146C` fails there, so it needs a worker.
- **315:** battle 104, the Fake President on disc 1, and 832. Its end also brings in his second form, with `func_800AB11C`.
- **303:** battle 363, Sphinxaur. Its end also brings in the second form, with `func_800AB11C`.
- **12:** split, and not handwritten: the functions the split marks that way only move GTE registers.
- **103:** split, and not handwritten: the functions the split marks that way only move GTE registers.
- **69:** the PS1 emulator crashes in it, in battles 509 and 511, with a read from 0xFFAEFF04 right after it has read another stage's model from the disc (it calls `func_8013ECA8` and `func_8013ECDC` of the stage). The port leaves the effect out, so it doesn't show there. Find out why before comparing this effect with the emulator.
- **159:** Renzokuken against X-ATM092, from the monster's file. See 141 for the functions they share.
- **161:** Renzokuken against Elvoret and Elnoyle, from the monster's file. See 141 for the functions they share.
- **334:** Renzokuken against Bahamut, from the monster's file. See 141 for the functions they share.
- **335:** Renzokuken against NORG, from the monster's file. See 141 for the functions they share.
- **336:** Renzokuken against Ultima Weapon, from the monster's file. See 141 for the functions they share.
- **337:** Renzokuken against monster 117, a Sorceress, from the monster's file. See 141 for the functions they share.
- **339:** Renzokuken against Adel, from the monster's file. See 141 for the functions they share.
- **340:** Renzokuken against monster 126, Ultimecia, from the monster's file. See 141 for the functions they share.
- **341:** Renzokuken against Jumbo Cactuar, from the monster's file. See 141 for the functions they share.
- **342:** Renzokuken against monster 124, Ultimecia, from the monster's file. See 141 for the functions they share.
- **343:** Renzokuken against monster 122 (battle 509), from the monster's file. See 141 for the functions they share.
