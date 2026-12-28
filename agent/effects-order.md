# Which effects to decompile first

Made by `python3 tools/agent/effects_order.py`; run it again when effects have gained C. How the order
comes about is at the top of the script. An effect that isn't here is finished, or nothing in a battle's
data uses it. The battles that missed it are from a run of the port (`agent/effects-seen.txt`).

| Effect | Battles that missed it | Battles with a monster that uses it | Player, disc 1 | Player, any | Functions with no C |
|---|---|---|---|---|---|
| 201 | 0 | 0 | yes | GF | 1 |
| 13 | 0 | 17 |  |  | 18 |
| 273 | 0 | 0 | yes | command | 1 |
| 33 | 4 | 76 | yes | item, magic | 16 |
| 141 | 0 | 0 |  |  | 1 |
| 160 | 0 | 0 |  |  | 1 |
| 259 | 0 | 0 |  |  | 1 |
| 332 | 0 | 0 |  |  | 2 |
| 333 | 0 | 0 |  |  | 2 |
| 163 | 0 | 0 | yes | Renzokuken | 21 |
| 71 | 0 | 0 | yes | Blue Magic | 20 |
| 184 | 0 | 0 | yes | Blue Magic | 12 |
| 274 | 0 | 0 | yes | Duel | 30 |
| 200 | 0 | 0 | yes | guest limit break | 38 |
| 5 | 0 | 0 | yes | item | 21 |
| 40 | 0 | 0 | yes | magic | 123 |
| 19 | 1 | 6 |  |  | 26 |
| 207 | 0 | 3 |  |  | 1 |
| 315 | 0 | 2 |  |  | 16 |
| 303 | 0 | 1 |  |  | 2 |
| 145 | 25 | 85 | yes | magic | 2 |
| 123 | 13 | 63 | yes | magic | 1 |
| 118 | 2 | 60 | yes | magic | 1 |
| 108 | 22 | 96 | yes | magic | 12 |
| 169 | 4 | 16 |  |  | 1 |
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
| 22 | 14 | 77 | yes | magic | 46 |
| 279 | 1 | 1 |  |  | 1 |
| 311 | 1 | 1 |  |  | 1 |
| 35 | 0 | 0 | yes | magic | 20 |
| 31 | 11 | 13 |  |  | 23 |
| 192 | 0 | 0 | yes | Shot | 22 |
| 193 | 0 | 0 | yes | Shot | 22 |
| 53 | 0 | 0 |  | item | 5 |
| 58 | 0 | 0 |  | item | 5 |
| 151 | 5 | 24 |  |  | 12 |
| 239 | 4 | 8 |  |  | 10 |
| 59 | 0 | 0 |  | item | 6 |
| 223 | 2 | 118 |  | item, magic | 16 |
| 93 | 0 | 0 | yes | other GF | 30 |
| 232 | 4 | 21 |  |  | 12 |
| 7 | 0 | 0 |  | item | 7 |
| 129 | 1 | 17 |  |  | 3 |
| 73 | 0 | 0 |  | Blue Magic | 8 |
| 92 | 0 | 0 | yes | other GF | 35 |
| 271 | 0 | 0 |  | command | 8 |
| 46 | 5 | 8 |  |  | 18 |
| 286 | 1 | 0 |  |  | 3 |
| 91 | 0 | 0 | yes | other GF | 41 |
| 325 | 0 | 0 | yes | GF | 41 |
| 307 | 0 | 0 |  | Blue Magic | 10 |
| 256 | 2 | 8 |  |  | 8 |
| 34 | 0 | 13 |  | magic | 11 |
| 16 | 0 | 0 |  | command | 11 |
| 112 | 0 | 0 |  | Duel | 11 |
| 272 | 0 | 0 |  | command | 11 |
| 300 | 0 | 0 |  | Blue Magic | 11 |
| 119 | 0 | 62 |  | magic | 15 |
| 181 | 0 | 0 |  | command | 12 |
| 229 | 0 | 0 |  | Blue Magic | 12 |
| 262 | 0 | 0 |  | guest limit break | 12 |
| 132 | 3 | 7 |  |  | 15 |
| 177 | 1 | 14 |  |  | 5 |
| 61 | 0 | 0 |  | command | 13 |
| 230 | 0 | 0 |  | Blue Magic | 13 |
| 175 | 2 | 65 |  | item, magic | 29 |
| 228 | 0 | 0 |  | guest limit break | 14 |
| 263 | 0 | 0 |  | guest limit break | 14 |
| 322 | 1 | 2 |  |  | 5 |
| 202 | 0 | 0 |  | GF | 15 |
| 204 | 0 | 0 |  | GF | 15 |
| 235 | 0 | 46 |  |  | 2 |
| 221 | 0 | 2 |  | magic | 16 |
| 6 | 0 | 0 |  | GF | 16 |
| 196 | 0 | 0 |  | Shot | 16 |
| 261 | 0 | 0 |  | guest limit break | 16 |
| 104 | 3 | 75 |  | magic | 43 |
| 82 | 0 | 184 |  |  | 12 |
| 140 | 0 | 0 |  | other GF | 18 |
| 189 | 0 | 0 |  | magic | 18 |
| 206 | 0 | 0 |  | GF | 18 |
| 81 | 0 | 184 |  |  | 13 |
| 275 | 0 | 0 |  | Blue Magic | 19 |
| 317 | 0 | 0 |  | Blue Magic | 19 |
| 318 | 1 | 1 |  |  | 7 |
| 86 | 0 | 0 | yes | Combine | 82 |
| 203 | 0 | 0 |  | GF | 20 |
| 149 | 0 | 7 |  | item, magic | 21 |
| 8 | 0 | 2 | yes | command | 85 |
| 62 | 0 | 0 |  | command | 21 |
| 55 | 4 | 6 |  |  | 35 |
| 234 | 0 | 33 |  |  | 2 |
| 87 | 0 | 0 | yes | Combine | 94 |
| 195 | 0 | 0 |  | Shot | 24 |
| 199 | 0 | 0 |  | GF | 24 |
| 194 | 0 | 0 |  | Shot | 25 |
| 176 | 1 | 8 |  |  | 10 |
| 14 | 1 | 93 |  | item, magic | 46 |
| 156 | 1 | 24 |  |  | 12 |
| 241 | 1 | 1 |  |  | 10 |
| 249 | 1 | 1 |  |  | 10 |
| 197 | 0 | 0 |  | Shot | 27 |
| 198 | 0 | 0 |  | Shot | 27 |
| 162 | 0 | 0 |  | Renzokuken | 28 |
| 304 | 0 | 17 |  |  | 1 |
| 94 | 0 | 0 |  | other GF | 30 |
| 212 | 0 | 0 |  | Duel | 30 |
| 306 | 0 | 0 |  | Blue Magic | 30 |
| 236 | 1 | 7 |  |  | 12 |
| 253 | 1 | 1 |  |  | 12 |
| 45 | 2 | 8 |  |  | 26 |
| 38 | 2 | 50 |  | magic | 66 |
| 72 | 0 | 0 |  | Blue Magic | 35 |
| 89 | 0 | 0 |  | Combine | 37 |
| 216 | 0 | 0 |  | Duel | 37 |
| 291 | 0 | 0 |  | GF | 37 |
| 21 | 1 | 2 |  | magic | 53 |
| 153 | 0 | 19 |  |  | 2 |
| 320 | 1 | 1 |  |  | 15 |
| 95 | 0 | 0 | yes | GF | 169 |
| 83 | 0 | 187 |  |  | 31 |
| 126 | 1 | 11 |  |  | 19 |
| 215 | 0 | 0 |  | Duel | 46 |
| 4 | 0 | 2 |  | magic | 47 |
| 173 | 1 | 10 |  |  | 20 |
| 167 | 1 | 1 |  |  | 19 |
| 74 | 0 | 0 |  | Blue Magic | 50 |
| 187 | 0 | 0 |  | other GF | 57 |
| 164 | 0 | 0 |  | Renzokuken | 59 |
| 165 | 0 | 0 |  | Renzokuken | 63 |
| 213 | 0 | 11 |  |  | 2 |
| 191 | 0 | 0 |  | GF | 75 |
| 96 | 0 | 0 |  | other GF | 76 |
| 327 | 0 | 0 |  | other GF | 76 |
| 328 | 0 | 0 |  | other GF | 76 |
| 329 | 0 | 0 |  | other GF | 76 |
| 330 | 0 | 0 |  | other GF | 76 |
| 84 | 0 | 0 |  | Combine | 83 |
| 97 | 0 | 0 |  | other GF | 85 |
| 98 | 0 | 0 |  | other GF | 85 |
| 85 | 0 | 0 |  | magic | 90 |
| 29 | 0 | 23 |  |  | 8 |
| 47 | 1 | 8 |  |  | 42 |
| 345 | 1 | 23 |  |  | 50 |
| 90 | 0 | 0 |  | GF | 109 |
| 88 | 0 | 0 |  | Combine | 113 |
| 100 | 0 | 0 |  | other GF | 124 |
| 99 | 0 | 0 |  | other GF | 125 |
| 313 | 0 | 24 |  |  | 12 |
| 78 | 0 | 32 |  |  | 17 |
| 231 | 0 | 21 |  |  | 11 |
| 139 | 0 | 5 |  |  | 2 |
| 186 | 0 | 22 |  |  | 13 |
| 214 | 0 | 3 |  |  | 1 |
| 155 | 0 | 13 |  |  | 8 |
| 128 | 0 | 25 |  |  | 19 |
| 43 | 0 | 15 |  |  | 12 |
| 172 | 0 | 16 |  |  | 13 |
| 323 | 0 | 2 |  |  | 1 |
| 238 | 0 | 13 |  |  | 13 |
| 171 | 0 | 10 |  |  | 11 |
| 170 | 0 | 10 |  |  | 13 |
| 233 | 0 | 7 |  |  | 10 |
| 240 | 0 | 8 |  |  | 12 |
| 30 | 0 | 11 |  |  | 20 |
| 237 | 0 | 7 |  |  | 13 |
| 137 | 0 | 5 |  |  | 10 |
| 41 | 0 | 13 |  |  | 30 |
| 190 | 0 | 6 |  |  | 15 |
| 42 | 0 | 13 |  |  | 42 |
| 37 | 0 | 8 |  |  | 29 |
| 174 | 0 | 8 |  |  | 30 |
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
| 48 | 0 | 1 |  |  | 10 |
| 287 | 0 | 1 |  |  | 10 |
| 331 | 0 | 1 |  |  | 10 |
| 252 | 0 | 1 |  |  | 11 |
| 247 | 0 | 1 |  |  | 12 |
| 254 | 0 | 1 |  |  | 12 |
| 255 | 0 | 1 |  |  | 12 |
| 242 | 0 | 1 |  |  | 14 |
| 257 | 0 | 1 |  |  | 14 |
| 250 | 0 | 1 |  |  | 15 |
| 211 | 0 | 1 |  |  | 16 |
| 219 | 0 | 1 |  |  | 16 |
| 264 | 0 | 1 |  |  | 16 |
| 265 | 0 | 1 |  |  | 16 |
| 266 | 0 | 1 |  |  | 16 |
| 267 | 0 | 1 |  |  | 16 |
| 268 | 0 | 1 |  |  | 16 |
| 251 | 0 | 1 |  |  | 19 |
| 316 | 0 | 1 |  |  | 19 |
| 80 | 0 | 3 |  |  | 72 |
| 64 | 0 | 1 |  |  | 24 |
| 69 | 0 | 1 |  |  | 25 |
| 60 | 0 | 1 |  |  | 26 |
| 23 | 0 | 1 |  |  | 27 |
| 210 | 0 | 1 |  |  | 28 |
| 308 | 0 | 1 |  |  | 29 |
| 290 | 0 | 1 |  |  | 31 |
| 298 | 0 | 1 |  |  | 32 |
| 314 | 0 | 1 |  |  | 32 |
| 209 | 0 | 1 |  |  | 33 |
| 49 | 0 | 1 |  |  | 37 |
| 166 | 0 | 1 |  |  | 37 |
| 312 | 0 | 1 |  |  | 37 |
| 65 | 0 | 1 |  |  | 47 |
| 66 | 0 | 1 |  |  | 53 |
| 79 | 0 | 1 |  |  | 80 |
| 68 | 0 | 1 |  |  | 124 |
| 18 | 0 | 0 |  |  | 2 |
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
- **13:** Anacondaur, on the hill at Dollet.
- **33:** the elite soldiers at Dollet.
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
- **145:** Sleep. Leave the two functions that are left: they match in #562, which waits for the owner to allow its GTE macros.
- **169:** Grat, in the training centre. Leave `func_801A347C`: it matches in #571, which waits for the owner.
- **12:** split, and not handwritten: the functions the split marks that way only move GTE registers.
- **103:** split, and not handwritten: the functions the split marks that way only move GTE registers.
- **235:** Bomb, in the Fire Cavern. Leave the two functions that are left: nothing calls `func_801A22E8`, and `func_801ACD34` waits for the owner (R39 in docs/port-requests.md).
- **234:** Bite Bug, around Balamb. Leave the two functions that are left: nothing calls `func_801A22E8`, and `func_801AD0D0` waits for the owner (R39 in docs/port-requests.md).
- **153:** Caterchipillar, around Balamb. Leave the two functions that are left: they match in #551, which waits for the owner.
- **69:** the PS1 emulator crashes in it, in battles 509 and 511, with a read from 0xFFAEFF04 right after it has read another stage's model from the disc (it calls `func_8013ECA8` and `func_8013ECDC` of the stage). The port leaves the effect out, so it doesn't show there. Find out why before comparing this effect with the emulator.
- **18:** Elvoret's death. Plays to its end. Leave the two functions that are left: nothing calls `func_801A22E8`, and `func_801B0E04` waits for the owner (R39 in docs/port-requests.md).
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
