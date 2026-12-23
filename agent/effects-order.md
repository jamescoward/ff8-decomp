# Which effects to decompile first

Made by `python3 tools/agent/effects_order.py`; run it again when effects have gained C. How the order
comes about is at the top of the script. An effect that isn't here is finished, or nothing in a battle's
data uses it. The battles that missed it are from a run of the port (`agent/effects-seen.txt`).

| Effect | Battles that missed it | Battles with a monster that uses it | Player, disc 1 | Player, any | Functions with no C |
|---|---|---|---|---|---|
| 207 | 0 | 3 |  |  | 37 |
| 116 | 0 | 0 | yes | GF | 70 |
| 185 | 0 | 0 | yes | GF | 85 |
| 201 | 0 | 0 | yes | GF | 91 |
| 315 | 0 | 2 |  |  | 34 |
| 20 | 0 | 1 |  |  | 37 |
| 303 | 0 | 1 |  |  | 26 |
| 144 | 4 | 16 | yes | magic | 12 |
| 15 | 0 | 13 |  | item | 19 |
| 141 | 0 | 0 |  |  | 14 |
| 160 | 0 | 0 |  |  | 14 |
| 259 | 0 | 0 |  |  | 14 |
| 332 | 0 | 0 |  |  | 15 |
| 333 | 0 | 0 |  |  | 15 |
| 163 | 0 | 0 | yes | Renzokuken | 39 |
| 123 | 13 | 63 | yes | magic | 1 |
| 145 | 25 | 85 | yes | magic | 6 |
| 273 | 0 | 0 | yes | command | 1 |
| 281 | 31 | 38 |  |  | 9 |
| 24 | 0 | 51 | yes | magic | 4 |
| 108 | 22 | 96 | yes | magic | 15 |
| 115 | 0 | 8 | yes | magic | 4 |
| 292 | 0 | 0 | yes | item | 4 |
| 293 | 0 | 0 | yes | item | 4 |
| 294 | 0 | 0 | yes | item | 4 |
| 296 | 0 | 0 | yes | item | 4 |
| 118 | 2 | 60 | yes | magic | 6 |
| 57 | 0 | 0 | yes | command | 5 |
| 67 | 0 | 0 | yes | item | 5 |
| 295 | 0 | 0 | yes | item | 6 |
| 102 | 1 | 130 | yes | magic | 11 |
| 111 | 4 | 35 |  | item, magic | 6 |
| 105 | 20 | 170 |  | magic | 25 |
| 183 | 0 | 0 | yes | command | 11 |
| 114 | 0 | 22 | yes | magic | 12 |
| 12 | 14 | 26 |  |  | 17 |
| 284 | 8 | 24 |  |  | 10 |
| 103 | 9 | 61 | yes | magic | 31 |
| 33 | 4 | 76 | yes | item, magic | 24 |
| 32 | 2 | 88 | yes | item, magic | 21 |
| 226 | 5 | 8 |  |  | 8 |
| 107 | 10 | 104 |  | magic | 24 |
| 117 | 0 | 17 | yes | magic | 19 |
| 184 | 0 | 0 | yes | Blue Magic | 19 |
| 309 | 0 | 0 |  | item | 4 |
| 22 | 14 | 77 | yes | magic | 50 |
| 188 | 0 | 0 | yes | Shot | 20 |
| 131 | 7 | 7 |  |  | 14 |
| 5 | 0 | 0 | yes | item | 21 |
| 125 | 0 | 18 |  | magic | 5 |
| 35 | 0 | 0 | yes | magic | 22 |
| 148 | 5 | 36 |  | magic | 18 |
| 192 | 0 | 0 | yes | Shot | 25 |
| 130 | 3 | 7 |  |  | 7 |
| 71 | 0 | 0 | yes | Blue Magic | 26 |
| 120 | 2 | 22 |  |  | 5 |
| 10 | 5 | 6 |  |  | 13 |
| 179 | 3 | 35 |  |  | 9 |
| 193 | 0 | 0 | yes | Shot | 30 |
| 53 | 0 | 0 |  | item | 7 |
| 58 | 0 | 0 |  | item | 7 |
| 31 | 11 | 13 |  |  | 34 |
| 59 | 0 | 0 |  | item | 8 |
| 288 | 0 | 0 |  | magic | 8 |
| 124 | 0 | 34 |  | item, magic | 10 |
| 280 | 0 | 0 |  | magic | 9 |
| 297 | 0 | 0 |  | Blue Magic | 9 |
| 133 | 2 | 25 |  |  | 8 |
| 151 | 5 | 24 |  |  | 20 |
| 299 | 0 | 0 |  | Blue Magic | 10 |
| 46 | 5 | 8 |  |  | 21 |
| 168 | 3 | 16 |  |  | 13 |
| 106 | 1 | 118 |  | magic | 21 |
| 278 | 0 | 0 | yes | GF | 47 |
| 302 | 2 | 6 |  |  | 9 |
| 181 | 0 | 0 |  | command | 12 |
| 34 | 0 | 13 |  | magic | 13 |
| 169 | 4 | 16 |  |  | 21 |
| 112 | 0 | 0 |  | Duel | 13 |
| 200 | 0 | 0 | yes | guest limit break | 58 |
| 73 | 0 | 0 |  | Blue Magic | 14 |
| 274 | 0 | 0 | yes | Duel | 59 |
| 307 | 0 | 0 |  | Blue Magic | 14 |
| 310 | 0 | 0 |  | item | 14 |
| 119 | 0 | 62 |  | magic | 18 |
| 177 | 1 | 14 |  |  | 6 |
| 132 | 3 | 7 |  |  | 18 |
| 175 | 2 | 65 |  | item, magic | 33 |
| 136 | 3 | 5 |  |  | 19 |
| 7 | 0 | 0 |  | item | 16 |
| 300 | 0 | 0 |  | Blue Magic | 16 |
| 101 | 1 | 1 |  |  | 6 |
| 93 | 0 | 0 | yes | other GF | 75 |
| 196 | 0 | 0 |  | Shot | 18 |
| 104 | 3 | 75 |  | magic | 46 |
| 222 | 0 | 2 | yes | magic | 81 |
| 325 | 0 | 0 | yes | GF | 81 |
| 271 | 0 | 0 |  | command | 20 |
| 91 | 0 | 0 | yes | other GF | 88 |
| 113 | 1 | 46 |  |  | 12 |
| 275 | 0 | 0 |  | Blue Magic | 22 |
| 317 | 0 | 0 |  | Blue Magic | 22 |
| 272 | 0 | 0 |  | command | 23 |
| 205 | 0 | 0 | yes | GF | 102 |
| 26 | 4 | 6 |  |  | 40 |
| 62 | 0 | 0 |  | command | 25 |
| 176 | 1 | 8 |  |  | 10 |
| 149 | 0 | 7 |  | item, magic | 26 |
| 195 | 0 | 0 |  | Shot | 26 |
| 92 | 0 | 0 | yes | other GF | 108 |
| 338 | 0 | 0 |  | other GF | 28 |
| 197 | 0 | 0 |  | Shot | 31 |
| 162 | 0 | 0 |  | Renzokuken | 32 |
| 40 | 0 | 0 | yes | magic | 135 |
| 189 | 0 | 0 |  | magic | 33 |
| 194 | 0 | 0 |  | Shot | 33 |
| 306 | 0 | 0 |  | Blue Magic | 33 |
| 199 | 0 | 0 |  | GF | 35 |
| 38 | 2 | 50 |  | magic | 71 |
| 86 | 0 | 0 | yes | Combine | 150 |
| 198 | 0 | 0 |  | Shot | 39 |
| 21 | 1 | 2 |  | magic | 56 |
| 223 | 2 | 118 |  | item, magic | 91 |
| 8 | 0 | 2 | yes | command | 165 |
| 16 | 0 | 0 |  | command | 41 |
| 61 | 0 | 0 |  | command | 41 |
| 260 | 0 | 0 |  | Blue Magic | 42 |
| 156 | 1 | 24 |  |  | 20 |
| 55 | 4 | 6 |  |  | 70 |
| 14 | 1 | 93 |  | item, magic | 78 |
| 286 | 1 | 0 |  |  | 17 |
| 140 | 0 | 0 |  | other GF | 46 |
| 87 | 0 | 0 | yes | Combine | 190 |
| 311 | 1 | 1 |  |  | 18 |
| 4 | 0 | 2 |  | magic | 48 |
| 45 | 2 | 8 |  |  | 40 |
| 212 | 0 | 0 |  | Duel | 50 |
| 215 | 0 | 0 |  | Duel | 52 |
| 126 | 1 | 11 |  |  | 22 |
| 239 | 4 | 8 |  |  | 85 |
| 232 | 4 | 21 |  |  | 88 |
| 279 | 1 | 1 |  |  | 21 |
| 322 | 1 | 2 |  |  | 22 |
| 216 | 0 | 0 |  | Duel | 58 |
| 81 | 0 | 184 |  |  | 42 |
| 173 | 1 | 10 |  |  | 25 |
| 89 | 0 | 0 |  | Combine | 62 |
| 82 | 0 | 184 |  |  | 45 |
| 291 | 0 | 0 |  | GF | 64 |
| 129 | 1 | 17 |  |  | 29 |
| 95 | 0 | 0 | yes | GF | 269 |
| 167 | 1 | 1 |  |  | 26 |
| 320 | 1 | 1 |  |  | 26 |
| 318 | 1 | 1 |  |  | 27 |
| 72 | 0 | 0 |  | Blue Magic | 70 |
| 164 | 0 | 0 |  | Renzokuken | 74 |
| 94 | 0 | 0 |  | other GF | 75 |
| 187 | 0 | 0 |  | other GF | 80 |
| 74 | 0 | 0 |  | Blue Magic | 81 |
| 230 | 0 | 0 |  | Blue Magic | 81 |
| 228 | 0 | 0 |  | guest limit break | 82 |
| 263 | 0 | 0 |  | guest limit break | 82 |
| 262 | 0 | 0 |  | guest limit break | 83 |
| 229 | 0 | 0 |  | Blue Magic | 85 |
| 165 | 0 | 0 |  | Renzokuken | 89 |
| 191 | 0 | 0 |  | GF | 91 |
| 256 | 2 | 8 |  |  | 76 |
| 204 | 0 | 0 |  | GF | 98 |
| 221 | 0 | 2 |  | magic | 102 |
| 180 | 0 | 35 |  |  | 13 |
| 203 | 0 | 0 |  | GF | 104 |
| 261 | 0 | 0 |  | guest limit break | 104 |
| 202 | 0 | 0 |  | GF | 106 |
| 327 | 0 | 0 |  | other GF | 107 |
| 328 | 0 | 0 |  | other GF | 107 |
| 329 | 0 | 0 |  | other GF | 107 |
| 330 | 0 | 0 |  | other GF | 107 |
| 6 | 0 | 0 |  | GF | 108 |
| 29 | 0 | 23 |  |  | 9 |
| 127 | 0 | 11 |  |  | 4 |
| 84 | 0 | 0 |  | Combine | 133 |
| 304 | 0 | 17 |  |  | 8 |
| 98 | 0 | 0 |  | other GF | 138 |
| 97 | 0 | 0 |  | other GF | 139 |
| 206 | 0 | 0 |  | GF | 139 |
| 83 | 0 | 187 |  |  | 102 |
| 96 | 0 | 0 |  | other GF | 144 |
| 313 | 0 | 24 |  |  | 13 |
| 85 | 0 | 0 |  | magic | 155 |
| 345 | 1 | 23 |  |  | 81 |
| 90 | 0 | 0 |  | GF | 174 |
| 155 | 0 | 13 |  |  | 8 |
| 100 | 0 | 0 |  | other GF | 185 |
| 186 | 0 | 22 |  |  | 15 |
| 241 | 1 | 1 |  |  | 75 |
| 249 | 1 | 1 |  |  | 75 |
| 236 | 1 | 7 |  |  | 81 |
| 78 | 0 | 32 |  |  | 24 |
| 88 | 0 | 0 |  | Combine | 202 |
| 99 | 0 | 0 |  | other GF | 203 |
| 253 | 1 | 1 |  |  | 84 |
| 277 | 0 | 13 |  |  | 10 |
| 128 | 0 | 25 |  |  | 21 |
| 19 | 1 | 6 |  |  | 95 |
| 43 | 0 | 15 |  |  | 13 |
| 172 | 0 | 16 |  |  | 15 |
| 47 | 1 | 8 |  |  | 110 |
| 154 | 0 | 19 |  |  | 19 |
| 152 | 0 | 14 |  |  | 15 |
| 171 | 0 | 10 |  |  | 12 |
| 153 | 0 | 19 |  |  | 24 |
| 134 | 0 | 7 |  |  | 9 |
| 135 | 0 | 7 |  |  | 10 |
| 11 | 0 | 11 |  |  | 19 |
| 213 | 0 | 11 |  |  | 19 |
| 235 | 0 | 46 |  |  | 86 |
| 30 | 0 | 11 |  |  | 22 |
| 170 | 0 | 10 |  |  | 20 |
| 138 | 0 | 8 |  |  | 18 |
| 41 | 0 | 13 |  |  | 32 |
| 190 | 0 | 6 |  |  | 15 |
| 234 | 0 | 33 |  |  | 90 |
| 13 | 0 | 17 |  |  | 48 |
| 42 | 0 | 13 |  |  | 48 |
| 139 | 0 | 5 |  |  | 19 |
| 231 | 0 | 21 |  |  | 86 |
| 174 | 0 | 8 |  |  | 33 |
| 137 | 0 | 5 |  |  | 21 |
| 178 | 0 | 1 |  |  | 4 |
| 289 | 0 | 3 |  |  | 14 |
| 323 | 0 | 2 |  |  | 9 |
| 276 | 0 | 6 |  |  | 33 |
| 37 | 0 | 8 |  |  | 48 |
| 238 | 0 | 13 |  |  | 80 |
| 214 | 0 | 3 |  |  | 18 |
| 227 | 0 | 2 |  |  | 13 |
| 217 | 0 | 1 |  |  | 7 |
| 233 | 0 | 7 |  |  | 79 |
| 240 | 0 | 8 |  |  | 95 |
| 237 | 0 | 7 |  |  | 85 |
| 48 | 0 | 1 |  |  | 12 |
| 319 | 0 | 1 |  |  | 14 |
| 283 | 0 | 1 |  |  | 17 |
| 63 | 0 | 1 |  |  | 20 |
| 316 | 0 | 1 |  |  | 22 |
| 285 | 0 | 1 |  |  | 24 |
| 287 | 0 | 1 |  |  | 31 |
| 64 | 0 | 1 |  |  | 35 |
| 69 | 0 | 1 |  |  | 37 |
| 220 | 0 | 2 |  |  | 80 |
| 209 | 0 | 1 |  |  | 40 |
| 70 | 0 | 1 |  |  | 41 |
| 258 | 0 | 2 |  |  | 83 |
| 75 | 0 | 2 |  |  | 87 |
| 166 | 0 | 1 |  |  | 45 |
| 312 | 0 | 1 |  |  | 45 |
| 308 | 0 | 1 |  |  | 47 |
| 80 | 0 | 3 |  |  | 145 |
| 251 | 0 | 1 |  |  | 48 |
| 290 | 0 | 1 |  |  | 48 |
| 298 | 0 | 1 |  |  | 50 |
| 314 | 0 | 1 |  |  | 50 |
| 270 | 0 | 2 |  |  | 116 |
| 210 | 0 | 1 |  |  | 58 |
| 77 | 0 | 2 |  |  | 125 |
| 23 | 0 | 1 |  |  | 64 |
| 66 | 0 | 1 |  |  | 64 |
| 60 | 0 | 1 |  |  | 66 |
| 49 | 0 | 1 |  |  | 68 |
| 243 | 0 | 1 |  |  | 74 |
| 244 | 0 | 1 |  |  | 74 |
| 245 | 0 | 1 |  |  | 74 |
| 246 | 0 | 1 |  |  | 74 |
| 252 | 0 | 1 |  |  | 76 |
| 247 | 0 | 1 |  |  | 77 |
| 65 | 0 | 1 |  |  | 79 |
| 331 | 0 | 1 |  |  | 79 |
| 242 | 0 | 1 |  |  | 80 |
| 257 | 0 | 1 |  |  | 80 |
| 254 | 0 | 1 |  |  | 84 |
| 255 | 0 | 1 |  |  | 84 |
| 250 | 0 | 1 |  |  | 87 |
| 219 | 0 | 1 |  |  | 100 |
| 265 | 0 | 1 |  |  | 101 |
| 266 | 0 | 1 |  |  | 116 |
| 267 | 0 | 1 |  |  | 116 |
| 268 | 0 | 1 |  |  | 116 |
| 264 | 0 | 1 |  |  | 117 |
| 211 | 0 | 1 |  |  | 122 |
| 68 | 0 | 1 |  |  | 136 |
| 79 | 0 | 1 |  |  | 146 |
| 142 | 0 | 186 | yes | magic | not split |
| 143 | 0 | 90 |  | magic | not split |
| 147 | 0 | 50 |  | magic | not split |
| 150 | 0 | 24 |  |  | not split |
| 157 | 0 | 7 |  |  | not split |
| 158 | 0 | 7 |  |  | not split |
| 159 | 0 | 0 |  |  | 18 |
| 161 | 0 | 0 |  |  | 16 |
| 182 | 0 | 0 | yes | command | not split |
| 305 | 0 | 0 |  | Blue Magic | not split |
| 321 | 0 | 1 |  |  | not split |
| 334 | 0 | 0 |  |  | 19 |
| 335 | 0 | 0 |  |  | 17 |
| 336 | 0 | 0 |  |  | 20 |
| 337 | 0 | 0 |  |  | 21 |
| 339 | 0 | 0 |  |  | 19 |
| 340 | 0 | 0 |  |  | 22 |
| 341 | 0 | 0 |  |  | 18 |
| 342 | 0 | 0 |  |  | 18 |
| 343 | 0 | 0 |  |  | 17 |
| 344 | 0 | 1 |  |  | not split |

Notes:

- **207:** the final battle calls `func_801A86B0`. A plain copy of effect 273's `func_801A146C` fails there, so it needs a worker.
- **116:** Quezacotl's summon. A new game gets Quezacotl in the classroom, and a run from NEW GAME stopped here first: `func_80190000`.
- **185:** Shiva's summon. A new game gets Shiva together with Quezacotl.
- **201:** Ifrit's summon. Ifrit is the first GF won in a battle, in the Fire Cavern.
- **315:** battle 104, the Fake President on disc 1, and 832. Its end also brings in his second form, with `func_800AB11C`.
- **20:** battle 63, NORG on disc 2. Its end also brings in his second form, with `func_800AB11C`.
- **303:** battle 363, Sphinxaur. Its end also brings in the second form, with `func_800AB11C`.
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
