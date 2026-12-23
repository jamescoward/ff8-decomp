# Which effects to decompile first

Made by `python3 tools/agent/effects_order.py`; run it again when effects have gained C. How the order
comes about is at the top of the script. An effect that isn't here is finished, or nothing in a battle's
data uses it. The battles that missed it are from a run of the port (`agent/effects-seen.txt`).

| Effect | Battles that missed it | Battles with a monster that uses it | Player, disc 1 | Player, any | Functions with no C |
|---|---|---|---|---|---|
| 207 | 0 | 3 |  |  | 36 |
| 116 | 0 | 0 | yes | GF | 59 |
| 185 | 0 | 0 | yes | GF | 82 |
| 201 | 0 | 0 | yes | GF | 49 |
| 315 | 0 | 2 |  |  | 34 |
| 20 | 0 | 1 |  |  | 29 |
| 303 | 0 | 1 |  |  | 26 |
| 17 | 0 | 0 |  |  | 2 |
| 18 | 0 | 0 |  |  | 78 |
| 110 | 0 | 0 |  |  | 18 |
| 11 | 0 | 11 |  |  | 18 |
| 144 | 4 | 16 | yes | magic | 11 |
| 15 | 0 | 13 |  | item | 19 |
| 141 | 0 | 0 |  |  | 4 |
| 160 | 0 | 0 |  |  | 6 |
| 259 | 0 | 0 |  |  | 6 |
| 332 | 0 | 0 |  |  | 7 |
| 333 | 0 | 0 |  |  | 7 |
| 163 | 0 | 0 | yes | Renzokuken | 36 |
| 123 | 13 | 63 | yes | magic | 1 |
| 145 | 25 | 85 | yes | magic | 6 |
| 57 | 0 | 0 | yes | command | 1 |
| 67 | 0 | 0 | yes | item | 1 |
| 273 | 0 | 0 | yes | command | 1 |
| 281 | 31 | 38 |  |  | 9 |
| 108 | 22 | 96 | yes | magic | 15 |
| 115 | 0 | 8 | yes | magic | 4 |
| 292 | 0 | 0 | yes | item | 4 |
| 293 | 0 | 0 | yes | item | 4 |
| 294 | 0 | 0 | yes | item | 4 |
| 296 | 0 | 0 | yes | item | 4 |
| 118 | 2 | 60 | yes | magic | 6 |
| 295 | 0 | 0 | yes | item | 6 |
| 111 | 4 | 35 |  | item, magic | 5 |
| 102 | 1 | 130 | yes | magic | 10 |
| 105 | 20 | 170 |  | magic | 23 |
| 183 | 0 | 0 | yes | command | 11 |
| 107 | 10 | 104 |  | magic | 15 |
| 12 | 14 | 26 |  |  | 16 |
| 114 | 0 | 22 | yes | magic | 12 |
| 32 | 2 | 88 | yes | item, magic | 16 |
| 284 | 8 | 24 |  |  | 10 |
| 103 | 9 | 61 | yes | magic | 30 |
| 33 | 4 | 76 | yes | item, magic | 24 |
| 117 | 0 | 17 | yes | magic | 17 |
| 226 | 5 | 8 |  |  | 8 |
| 125 | 0 | 18 |  | magic | 4 |
| 188 | 0 | 0 | yes | Shot | 18 |
| 184 | 0 | 0 | yes | Blue Magic | 19 |
| 309 | 0 | 0 |  | item | 4 |
| 22 | 14 | 77 | yes | magic | 50 |
| 35 | 0 | 0 | yes | magic | 20 |
| 131 | 7 | 7 |  |  | 14 |
| 5 | 0 | 0 | yes | item | 21 |
| 192 | 0 | 0 | yes | Shot | 23 |
| 310 | 0 | 0 |  | item | 5 |
| 148 | 5 | 36 |  | magic | 18 |
| 130 | 3 | 7 |  |  | 7 |
| 71 | 0 | 0 | yes | Blue Magic | 26 |
| 120 | 2 | 22 |  |  | 5 |
| 53 | 0 | 0 |  | item | 6 |
| 58 | 0 | 0 |  | item | 6 |
| 10 | 5 | 6 |  |  | 13 |
| 193 | 0 | 0 | yes | Shot | 28 |
| 31 | 11 | 13 |  |  | 31 |
| 179 | 3 | 35 |  |  | 9 |
| 7 | 0 | 0 |  | item | 7 |
| 59 | 0 | 0 |  | item | 7 |
| 288 | 0 | 0 |  | magic | 8 |
| 124 | 0 | 34 |  | item, magic | 10 |
| 222 | 0 | 2 | yes | magic | 39 |
| 73 | 0 | 0 |  | Blue Magic | 9 |
| 280 | 0 | 0 |  | magic | 9 |
| 297 | 0 | 0 |  | Blue Magic | 9 |
| 46 | 5 | 8 |  |  | 19 |
| 133 | 2 | 25 |  |  | 8 |
| 151 | 5 | 24 |  |  | 20 |
| 271 | 0 | 0 |  | command | 10 |
| 299 | 0 | 0 |  | Blue Magic | 10 |
| 106 | 1 | 118 |  | magic | 20 |
| 168 | 3 | 16 |  |  | 13 |
| 169 | 4 | 16 |  |  | 18 |
| 274 | 0 | 0 | yes | Duel | 47 |
| 278 | 0 | 0 | yes | GF | 47 |
| 34 | 0 | 13 |  | magic | 12 |
| 302 | 2 | 6 |  |  | 9 |
| 93 | 0 | 0 | yes | other GF | 50 |
| 181 | 0 | 0 |  | command | 12 |
| 200 | 0 | 0 | yes | guest limit break | 51 |
| 177 | 1 | 14 |  |  | 5 |
| 112 | 0 | 0 |  | Duel | 13 |
| 272 | 0 | 0 |  | command | 13 |
| 92 | 0 | 0 | yes | other GF | 59 |
| 307 | 0 | 0 |  | Blue Magic | 14 |
| 119 | 0 | 62 |  | magic | 18 |
| 132 | 3 | 7 |  |  | 18 |
| 205 | 0 | 0 | yes | GF | 63 |
| 91 | 0 | 0 | yes | other GF | 64 |
| 175 | 2 | 65 |  | item, magic | 33 |
| 136 | 3 | 5 |  |  | 19 |
| 196 | 0 | 0 |  | Shot | 16 |
| 300 | 0 | 0 |  | Blue Magic | 16 |
| 101 | 1 | 1 |  |  | 6 |
| 104 | 3 | 75 |  | magic | 46 |
| 325 | 0 | 0 | yes | GF | 79 |
| 16 | 0 | 0 |  | command | 20 |
| 223 | 2 | 118 |  | item, magic | 48 |
| 317 | 0 | 0 |  | Blue Magic | 21 |
| 113 | 1 | 46 |  |  | 12 |
| 275 | 0 | 0 |  | Blue Magic | 22 |
| 61 | 0 | 0 |  | command | 23 |
| 195 | 0 | 0 |  | Shot | 24 |
| 26 | 4 | 6 |  |  | 40 |
| 62 | 0 | 0 |  | command | 25 |
| 176 | 1 | 8 |  |  | 10 |
| 149 | 0 | 7 |  | item, magic | 26 |
| 239 | 4 | 8 |  |  | 42 |
| 232 | 4 | 21 |  |  | 45 |
| 162 | 0 | 0 |  | Renzokuken | 28 |
| 338 | 0 | 0 |  | other GF | 28 |
| 197 | 0 | 0 |  | Shot | 29 |
| 8 | 0 | 2 | yes | command | 122 |
| 86 | 0 | 0 | yes | Combine | 125 |
| 194 | 0 | 0 |  | Shot | 31 |
| 199 | 0 | 0 |  | GF | 31 |
| 55 | 4 | 6 |  |  | 50 |
| 306 | 0 | 0 |  | Blue Magic | 32 |
| 40 | 0 | 0 | yes | magic | 135 |
| 189 | 0 | 0 |  | magic | 33 |
| 87 | 0 | 0 | yes | Combine | 136 |
| 38 | 2 | 50 |  | magic | 67 |
| 81 | 0 | 184 |  |  | 24 |
| 82 | 0 | 184 |  |  | 24 |
| 322 | 1 | 2 |  |  | 13 |
| 198 | 0 | 0 |  | Shot | 37 |
| 230 | 0 | 0 |  | Blue Magic | 38 |
| 14 | 1 | 93 |  | item, magic | 68 |
| 228 | 0 | 0 |  | guest limit break | 39 |
| 263 | 0 | 0 |  | guest limit break | 39 |
| 45 | 2 | 8 |  |  | 32 |
| 21 | 1 | 2 |  | magic | 56 |
| 262 | 0 | 0 |  | guest limit break | 40 |
| 256 | 2 | 8 |  |  | 33 |
| 229 | 0 | 0 |  | Blue Magic | 42 |
| 260 | 0 | 0 |  | Blue Magic | 42 |
| 156 | 1 | 24 |  |  | 20 |
| 140 | 0 | 0 |  | other GF | 44 |
| 286 | 1 | 0 |  |  | 17 |
| 212 | 0 | 0 |  | Duel | 47 |
| 311 | 1 | 1 |  |  | 18 |
| 318 | 1 | 1 |  |  | 18 |
| 4 | 0 | 2 |  | magic | 48 |
| 72 | 0 | 0 |  | Blue Magic | 50 |
| 94 | 0 | 0 |  | other GF | 51 |
| 215 | 0 | 0 |  | Duel | 52 |
| 126 | 1 | 11 |  |  | 22 |
| 95 | 0 | 0 | yes | GF | 217 |
| 279 | 1 | 1 |  |  | 21 |
| 216 | 0 | 0 |  | Duel | 55 |
| 204 | 0 | 0 |  | GF | 57 |
| 221 | 0 | 2 |  | magic | 59 |
| 173 | 1 | 10 |  |  | 25 |
| 89 | 0 | 0 |  | Combine | 62 |
| 203 | 0 | 0 |  | GF | 63 |
| 261 | 0 | 0 |  | guest limit break | 63 |
| 291 | 0 | 0 |  | GF | 63 |
| 129 | 1 | 17 |  |  | 29 |
| 167 | 1 | 1 |  |  | 25 |
| 202 | 0 | 0 |  | GF | 66 |
| 320 | 1 | 1 |  |  | 26 |
| 6 | 0 | 0 |  | GF | 68 |
| 164 | 0 | 0 |  | Renzokuken | 68 |
| 74 | 0 | 0 |  | Blue Magic | 71 |
| 83 | 0 | 187 |  |  | 54 |
| 187 | 0 | 0 |  | other GF | 75 |
| 165 | 0 | 0 |  | Renzokuken | 82 |
| 241 | 1 | 1 |  |  | 32 |
| 249 | 1 | 1 |  |  | 32 |
| 191 | 0 | 0 |  | GF | 87 |
| 236 | 1 | 7 |  |  | 38 |
| 180 | 0 | 35 |  |  | 12 |
| 206 | 0 | 0 |  | GF | 99 |
| 327 | 0 | 0 |  | other GF | 100 |
| 328 | 0 | 0 |  | other GF | 100 |
| 329 | 0 | 0 |  | other GF | 100 |
| 330 | 0 | 0 |  | other GF | 100 |
| 253 | 1 | 1 |  |  | 41 |
| 96 | 0 | 0 |  | other GF | 109 |
| 29 | 0 | 23 |  |  | 9 |
| 97 | 0 | 0 |  | other GF | 114 |
| 98 | 0 | 0 |  | other GF | 114 |
| 127 | 0 | 11 |  |  | 4 |
| 84 | 0 | 0 |  | Combine | 119 |
| 19 | 1 | 6 |  |  | 49 |
| 85 | 0 | 0 |  | magic | 131 |
| 304 | 0 | 17 |  |  | 8 |
| 90 | 0 | 0 |  | GF | 139 |
| 313 | 0 | 24 |  |  | 13 |
| 345 | 1 | 23 |  |  | 71 |
| 88 | 0 | 0 |  | Combine | 158 |
| 100 | 0 | 0 |  | other GF | 158 |
| 78 | 0 | 32 |  |  | 19 |
| 99 | 0 | 0 |  | other GF | 162 |
| 47 | 1 | 8 |  |  | 69 |
| 155 | 0 | 13 |  |  | 8 |
| 186 | 0 | 22 |  |  | 15 |
| 128 | 0 | 25 |  |  | 20 |
| 277 | 0 | 13 |  |  | 10 |
| 43 | 0 | 15 |  |  | 13 |
| 172 | 0 | 16 |  |  | 14 |
| 235 | 0 | 46 |  |  | 43 |
| 154 | 0 | 19 |  |  | 19 |
| 152 | 0 | 14 |  |  | 15 |
| 171 | 0 | 10 |  |  | 11 |
| 153 | 0 | 19 |  |  | 24 |
| 134 | 0 | 7 |  |  | 9 |
| 234 | 0 | 33 |  |  | 47 |
| 135 | 0 | 7 |  |  | 10 |
| 213 | 0 | 11 |  |  | 18 |
| 170 | 0 | 10 |  |  | 18 |
| 30 | 0 | 11 |  |  | 22 |
| 231 | 0 | 21 |  |  | 43 |
| 138 | 0 | 8 |  |  | 18 |
| 13 | 0 | 17 |  |  | 41 |
| 41 | 0 | 13 |  |  | 32 |
| 137 | 0 | 5 |  |  | 12 |
| 190 | 0 | 6 |  |  | 15 |
| 238 | 0 | 13 |  |  | 37 |
| 42 | 0 | 13 |  |  | 48 |
| 139 | 0 | 5 |  |  | 19 |
| 174 | 0 | 8 |  |  | 32 |
| 37 | 0 | 8 |  |  | 38 |
| 178 | 0 | 1 |  |  | 4 |
| 289 | 0 | 3 |  |  | 14 |
| 323 | 0 | 2 |  |  | 9 |
| 233 | 0 | 7 |  |  | 36 |
| 276 | 0 | 6 |  |  | 33 |
| 237 | 0 | 7 |  |  | 42 |
| 214 | 0 | 3 |  |  | 18 |
| 240 | 0 | 8 |  |  | 52 |
| 227 | 0 | 2 |  |  | 13 |
| 217 | 0 | 1 |  |  | 7 |
| 48 | 0 | 1 |  |  | 12 |
| 319 | 0 | 1 |  |  | 14 |
| 283 | 0 | 1 |  |  | 17 |
| 220 | 0 | 2 |  |  | 37 |
| 258 | 0 | 2 |  |  | 40 |
| 63 | 0 | 1 |  |  | 20 |
| 75 | 0 | 2 |  |  | 44 |
| 316 | 0 | 1 |  |  | 22 |
| 285 | 0 | 1 |  |  | 24 |
| 243 | 0 | 1 |  |  | 31 |
| 244 | 0 | 1 |  |  | 31 |
| 245 | 0 | 1 |  |  | 31 |
| 246 | 0 | 1 |  |  | 31 |
| 287 | 0 | 1 |  |  | 31 |
| 252 | 0 | 1 |  |  | 33 |
| 247 | 0 | 1 |  |  | 34 |
| 80 | 0 | 3 |  |  | 106 |
| 64 | 0 | 1 |  |  | 35 |
| 270 | 0 | 2 |  |  | 73 |
| 331 | 0 | 1 |  |  | 36 |
| 69 | 0 | 1 |  |  | 37 |
| 242 | 0 | 1 |  |  | 37 |
| 257 | 0 | 1 |  |  | 37 |
| 308 | 0 | 1 |  |  | 38 |
| 209 | 0 | 1 |  |  | 39 |
| 290 | 0 | 1 |  |  | 39 |
| 23 | 0 | 1 |  |  | 40 |
| 70 | 0 | 1 |  |  | 41 |
| 254 | 0 | 1 |  |  | 41 |
| 255 | 0 | 1 |  |  | 41 |
| 298 | 0 | 1 |  |  | 41 |
| 314 | 0 | 1 |  |  | 41 |
| 77 | 0 | 2 |  |  | 84 |
| 60 | 0 | 1 |  |  | 42 |
| 250 | 0 | 1 |  |  | 44 |
| 166 | 0 | 1 |  |  | 45 |
| 251 | 0 | 1 |  |  | 45 |
| 312 | 0 | 1 |  |  | 45 |
| 49 | 0 | 1 |  |  | 52 |
| 210 | 0 | 1 |  |  | 55 |
| 66 | 0 | 1 |  |  | 57 |
| 265 | 0 | 1 |  |  | 58 |
| 219 | 0 | 1 |  |  | 59 |
| 266 | 0 | 1 |  |  | 73 |
| 267 | 0 | 1 |  |  | 73 |
| 268 | 0 | 1 |  |  | 73 |
| 264 | 0 | 1 |  |  | 75 |
| 65 | 0 | 1 |  |  | 79 |
| 211 | 0 | 1 |  |  | 79 |
| 79 | 0 | 1 |  |  | 119 |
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
| 334 | 0 | 0 |  |  | 11 |
| 335 | 0 | 0 |  |  | 9 |
| 336 | 0 | 0 |  |  | 12 |
| 337 | 0 | 0 |  |  | 13 |
| 339 | 0 | 0 |  |  | 11 |
| 340 | 0 | 0 |  |  | 14 |
| 341 | 0 | 0 |  |  | 10 |
| 342 | 0 | 0 |  |  | 10 |
| 343 | 0 | 0 |  |  | 9 |
| 344 | 0 | 1 |  |  | not split |

Notes:

- **207:** the final battle calls `func_801A86B0`. A plain copy of effect 273's `func_801A146C` fails there, so it needs a worker.
- **116:** Quezacotl's summon. A new game gets Quezacotl in the classroom, and a run from NEW GAME stopped here first: `func_80190000`.
- **185:** Shiva's summon. A new game gets Shiva together with Quezacotl.
- **201:** Ifrit's summon. Ifrit is the first GF won in a battle, in the Fire Cavern.
- **315:** battle 104, the Fake President on disc 1, and 832. Its end also brings in his second form, with `func_800AB11C`.
- **20:** battle 63, NORG on disc 2. Its end also brings in his second form, with `func_800AB11C`.
- **303:** battle 363, Sphinxaur. Its end also brings in the second form, with `func_800AB11C`.
- **17:** Elvoret's entrance in the Dollet tower on disc 1. Without it the boss can't be seen in the whole fight.
- **18:** Elvoret's death in the Dollet tower on disc 1.
- **110:** runs just before 17 in the Dollet tower.
- **11:** one of Elvoret's attacks in the Dollet tower.
- **144:** Blizzard. Fire, Thunder and Cure have all their C.
- **15:** drawing magic to stock it: `src/battle/bc_object3.c` gives command 6 this number. Drawing to cast uses the spell's own effect.
- **141:** Renzokuken. The target's file gives the effect, by how badly hurt Squall is and a random number: 160, 141, 259, 332 or 333 for nearly every monster. `func_801A2BB0`, `func_801A2F44`, `func_801A3558`, `func_801A3610`, `func_801A36DC`, `func_801A3ED0` and `func_801A4148` are the same in all 16 Renzokuken effects, the single monsters' ones too, so match these first.
- **160:** Renzokuken, see 141.
- **259:** Renzokuken, see 141.
- **332:** Renzokuken, see 141.
- **333:** Renzokuken, see 141.
- **163:** Rough Divide, the first finishing move of Renzokuken.
- **145:** `func_801A0ED0`, `func_801A174C`, `func_801A1FCC` and `func_801A296C` need a worker. `func_801A119C` is hand-written throughout and no approved macro fits, so it goes straight to guarded NON_MATCHING C with `equiv.py` agreeing. `func_801A0138` can be tried as a real match with the macro for loading IR0 from #341.
- **281:** split, and not handwritten: the functions the split marks that way only move GTE registers or blend vertices.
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
