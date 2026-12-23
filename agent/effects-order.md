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
| 144 | 3 | 16 | yes | magic | 12 |
| 15 | 0 | 13 |  | item | 19 |
| 141 | 0 | 0 |  |  | not split |
| 160 | 0 | 0 |  |  | not split |
| 259 | 0 | 0 |  |  | not split |
| 332 | 0 | 0 |  |  | not split |
| 333 | 0 | 0 |  |  | not split |
| 163 | 0 | 0 | yes | Renzokuken | 39 |
| 122 | 15 | 133 | yes | magic | 1 |
| 109 | 1 | 136 | yes | magic | 1 |
| 123 | 8 | 63 | yes | magic | 2 |
| 273 | 0 | 0 | yes | command | 1 |
| 145 | 15 | 85 | yes | magic | 6 |
| 24 | 0 | 51 | yes | magic | 4 |
| 281 | 21 | 38 |  |  | 10 |
| 115 | 0 | 8 | yes | magic | 5 |
| 57 | 0 | 0 | yes | command | 5 |
| 67 | 0 | 0 | yes | item | 5 |
| 292 | 0 | 0 | yes | item | 5 |
| 293 | 0 | 0 | yes | item | 5 |
| 294 | 0 | 0 | yes | item | 5 |
| 296 | 0 | 0 | yes | item | 5 |
| 118 | 2 | 60 | yes | magic | 7 |
| 108 | 13 | 96 | yes | magic | 15 |
| 295 | 0 | 0 | yes | item | 7 |
| 102 | 0 | 130 | yes | magic | 11 |
| 183 | 0 | 0 | yes | command | 11 |
| 105 | 16 | 170 |  | magic | 25 |
| 114 | 0 | 22 | yes | magic | 13 |
| 111 | 2 | 35 |  | item, magic | 7 |
| 32 | 2 | 88 | yes | item, magic | 21 |
| 33 | 3 | 76 | yes | item, magic | 25 |
| 103 | 6 | 61 | yes | magic | 31 |
| 117 | 0 | 17 | yes | magic | 19 |
| 284 | 6 | 24 |  |  | 11 |
| 184 | 0 | 0 | yes | Blue Magic | 19 |
| 226 | 5 | 8 |  |  | 9 |
| 188 | 0 | 0 | yes | Shot | 20 |
| 5 | 0 | 0 | yes | item | 21 |
| 107 | 8 | 104 |  | magic | 24 |
| 35 | 0 | 0 | yes | magic | 22 |
| 309 | 0 | 0 |  | item | 5 |
| 12 | 7 | 26 |  |  | 17 |
| 192 | 0 | 0 | yes | Shot | 25 |
| 125 | 0 | 18 |  | magic | 6 |
| 71 | 0 | 0 | yes | Blue Magic | 26 |
| 22 | 7 | 77 | yes | magic | 50 |
| 131 | 5 | 7 |  |  | 14 |
| 179 | 3 | 35 |  |  | 9 |
| 193 | 0 | 0 | yes | Shot | 30 |
| 53 | 0 | 0 |  | item | 7 |
| 58 | 0 | 0 |  | item | 7 |
| 148 | 3 | 36 |  | magic | 18 |
| 59 | 0 | 0 |  | item | 8 |
| 288 | 0 | 0 |  | magic | 9 |
| 124 | 0 | 34 |  | item, magic | 11 |
| 280 | 0 | 0 |  | magic | 10 |
| 297 | 0 | 0 |  | Blue Magic | 10 |
| 46 | 5 | 8 |  |  | 21 |
| 133 | 2 | 25 |  |  | 9 |
| 10 | 3 | 6 |  |  | 13 |
| 106 | 1 | 118 |  | magic | 21 |
| 299 | 0 | 0 |  | Blue Magic | 11 |
| 278 | 0 | 0 | yes | GF | 48 |
| 181 | 0 | 0 |  | command | 12 |
| 34 | 0 | 13 |  | magic | 13 |
| 302 | 2 | 6 |  |  | 10 |
| 112 | 0 | 0 |  | Duel | 13 |
| 31 | 6 | 13 |  |  | 34 |
| 200 | 0 | 0 | yes | guest limit break | 58 |
| 73 | 0 | 0 |  | Blue Magic | 14 |
| 274 | 0 | 0 | yes | Duel | 59 |
| 307 | 0 | 0 |  | Blue Magic | 14 |
| 310 | 0 | 0 |  | item | 14 |
| 119 | 0 | 62 |  | magic | 18 |
| 177 | 1 | 14 |  |  | 6 |
| 151 | 3 | 24 |  |  | 20 |
| 7 | 0 | 0 |  | item | 16 |
| 300 | 0 | 0 |  | Blue Magic | 16 |
| 196 | 0 | 0 |  | Shot | 18 |
| 93 | 0 | 0 | yes | other GF | 76 |
| 101 | 1 | 1 |  |  | 7 |
| 222 | 0 | 2 | yes | magic | 81 |
| 325 | 0 | 0 | yes | GF | 81 |
| 271 | 0 | 0 |  | command | 20 |
| 130 | 1 | 7 |  |  | 8 |
| 91 | 0 | 0 | yes | other GF | 89 |
| 113 | 1 | 46 |  |  | 12 |
| 275 | 0 | 0 |  | Blue Magic | 22 |
| 317 | 0 | 0 |  | Blue Magic | 22 |
| 272 | 0 | 0 |  | command | 23 |
| 205 | 0 | 0 | yes | GF | 102 |
| 62 | 0 | 0 |  | command | 25 |
| 169 | 2 | 16 |  |  | 21 |
| 136 | 2 | 5 |  |  | 20 |
| 149 | 0 | 7 |  | item, magic | 26 |
| 195 | 0 | 0 |  | Shot | 26 |
| 175 | 0 | 65 |  | item, magic | 33 |
| 92 | 0 | 0 | yes | other GF | 108 |
| 104 | 1 | 75 |  | magic | 46 |
| 338 | 0 | 0 |  | other GF | 29 |
| 168 | 1 | 16 |  |  | 13 |
| 197 | 0 | 0 |  | Shot | 31 |
| 162 | 0 | 0 |  | Renzokuken | 32 |
| 40 | 0 | 0 | yes | magic | 135 |
| 189 | 0 | 0 |  | magic | 33 |
| 194 | 0 | 0 |  | Shot | 33 |
| 306 | 0 | 0 |  | Blue Magic | 33 |
| 199 | 0 | 0 |  | GF | 35 |
| 86 | 0 | 0 | yes | Combine | 151 |
| 198 | 0 | 0 |  | Shot | 39 |
| 21 | 1 | 2 |  | magic | 56 |
| 223 | 2 | 118 |  | item, magic | 91 |
| 8 | 0 | 2 | yes | command | 165 |
| 16 | 0 | 0 |  | command | 41 |
| 61 | 0 | 0 |  | command | 41 |
| 156 | 1 | 24 |  |  | 20 |
| 260 | 0 | 0 |  | Blue Magic | 43 |
| 38 | 1 | 50 |  | magic | 71 |
| 132 | 1 | 7 |  |  | 18 |
| 286 | 1 | 0 |  |  | 17 |
| 140 | 0 | 0 |  | other GF | 46 |
| 87 | 0 | 0 | yes | Combine | 190 |
| 4 | 0 | 2 |  | magic | 48 |
| 311 | 1 | 1 |  |  | 19 |
| 26 | 2 | 6 |  |  | 40 |
| 212 | 0 | 0 |  | Duel | 50 |
| 215 | 0 | 0 |  | Duel | 52 |
| 14 | 0 | 93 |  | item, magic | 78 |
| 279 | 1 | 1 |  |  | 22 |
| 216 | 0 | 0 |  | Duel | 58 |
| 81 | 0 | 184 |  |  | 42 |
| 322 | 1 | 2 |  |  | 23 |
| 82 | 0 | 184 |  |  | 45 |
| 89 | 0 | 0 |  | Combine | 63 |
| 291 | 0 | 0 |  | GF | 64 |
| 95 | 0 | 0 | yes | GF | 269 |
| 129 | 1 | 17 |  |  | 30 |
| 167 | 1 | 1 |  |  | 26 |
| 320 | 1 | 1 |  |  | 26 |
| 72 | 0 | 0 |  | Blue Magic | 70 |
| 239 | 3 | 8 |  |  | 85 |
| 318 | 1 | 1 |  |  | 28 |
| 164 | 0 | 0 |  | Renzokuken | 74 |
| 94 | 0 | 0 |  | other GF | 76 |
| 187 | 0 | 0 |  | other GF | 80 |
| 120 | 0 | 22 |  |  | 6 |
| 74 | 0 | 0 |  | Blue Magic | 81 |
| 230 | 0 | 0 |  | Blue Magic | 81 |
| 228 | 0 | 0 |  | guest limit break | 82 |
| 263 | 0 | 0 |  | guest limit break | 82 |
| 262 | 0 | 0 |  | guest limit break | 83 |
| 229 | 0 | 0 |  | Blue Magic | 85 |
| 55 | 2 | 6 |  |  | 70 |
| 165 | 0 | 0 |  | Renzokuken | 89 |
| 191 | 0 | 0 |  | GF | 91 |
| 204 | 0 | 0 |  | GF | 98 |
| 45 | 1 | 8 |  |  | 41 |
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
| 84 | 0 | 0 |  | Combine | 134 |
| 98 | 0 | 0 |  | other GF | 138 |
| 127 | 0 | 11 |  |  | 5 |
| 97 | 0 | 0 |  | other GF | 139 |
| 206 | 0 | 0 |  | GF | 139 |
| 83 | 0 | 187 |  |  | 102 |
| 96 | 0 | 0 |  | other GF | 144 |
| 313 | 0 | 24 |  |  | 13 |
| 304 | 0 | 17 |  |  | 9 |
| 85 | 0 | 0 |  | magic | 156 |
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
| 128 | 0 | 25 |  |  | 21 |
| 19 | 1 | 6 |  |  | 95 |
| 277 | 0 | 13 |  |  | 11 |
| 43 | 0 | 15 |  |  | 13 |
| 172 | 0 | 16 |  |  | 15 |
| 154 | 0 | 19 |  |  | 19 |
| 152 | 0 | 14 |  |  | 15 |
| 171 | 0 | 10 |  |  | 12 |
| 153 | 0 | 19 |  |  | 24 |
| 176 | 0 | 8 |  |  | 10 |
| 134 | 0 | 7 |  |  | 10 |
| 135 | 0 | 7 |  |  | 11 |
| 11 | 0 | 11 |  |  | 19 |
| 213 | 0 | 11 |  |  | 19 |
| 235 | 0 | 46 |  |  | 86 |
| 30 | 0 | 11 |  |  | 22 |
| 126 | 0 | 11 |  |  | 22 |
| 170 | 0 | 10 |  |  | 20 |
| 138 | 0 | 8 |  |  | 19 |
| 41 | 0 | 13 |  |  | 32 |
| 173 | 0 | 10 |  |  | 25 |
| 190 | 0 | 6 |  |  | 15 |
| 234 | 0 | 33 |  |  | 90 |
| 13 | 0 | 17 |  |  | 48 |
| 42 | 0 | 13 |  |  | 48 |
| 231 | 0 | 21 |  |  | 86 |
| 139 | 0 | 5 |  |  | 20 |
| 232 | 0 | 21 |  |  | 88 |
| 174 | 0 | 8 |  |  | 33 |
| 137 | 0 | 5 |  |  | 21 |
| 178 | 0 | 1 |  |  | 4 |
| 289 | 0 | 3 |  |  | 15 |
| 323 | 0 | 2 |  |  | 10 |
| 276 | 0 | 6 |  |  | 34 |
| 37 | 0 | 8 |  |  | 48 |
| 238 | 0 | 13 |  |  | 80 |
| 214 | 0 | 3 |  |  | 19 |
| 227 | 0 | 2 |  |  | 14 |
| 217 | 0 | 1 |  |  | 8 |
| 256 | 0 | 8 |  |  | 76 |
| 233 | 0 | 7 |  |  | 79 |
| 240 | 0 | 8 |  |  | 95 |
| 237 | 0 | 7 |  |  | 85 |
| 48 | 0 | 1 |  |  | 12 |
| 47 | 0 | 8 |  |  | 110 |
| 319 | 0 | 1 |  |  | 15 |
| 315 | 0 | 2 |  |  | 34 |
| 283 | 0 | 1 |  |  | 18 |
| 63 | 0 | 1 |  |  | 20 |
| 316 | 0 | 1 |  |  | 22 |
| 285 | 0 | 1 |  |  | 25 |
| 303 | 0 | 1 |  |  | 27 |
| 287 | 0 | 1 |  |  | 32 |
| 64 | 0 | 1 |  |  | 35 |
| 20 | 0 | 1 |  |  | 37 |
| 69 | 0 | 1 |  |  | 38 |
| 220 | 0 | 2 |  |  | 80 |
| 209 | 0 | 1 |  |  | 40 |
| 258 | 0 | 2 |  |  | 83 |
| 70 | 0 | 1 |  |  | 42 |
| 75 | 0 | 2 |  |  | 87 |
| 166 | 0 | 1 |  |  | 45 |
| 312 | 0 | 1 |  |  | 45 |
| 80 | 0 | 3 |  |  | 145 |
| 251 | 0 | 1 |  |  | 48 |
| 308 | 0 | 1 |  |  | 48 |
| 290 | 0 | 1 |  |  | 49 |
| 298 | 0 | 1 |  |  | 51 |
| 314 | 0 | 1 |  |  | 51 |
| 270 | 0 | 2 |  |  | 116 |
| 210 | 0 | 1 |  |  | 58 |
| 77 | 0 | 2 |  |  | 125 |
| 66 | 0 | 1 |  |  | 64 |
| 23 | 0 | 1 |  |  | 65 |
| 60 | 0 | 1 |  |  | 67 |
| 49 | 0 | 1 |  |  | 69 |
| 243 | 0 | 1 |  |  | 74 |
| 244 | 0 | 1 |  |  | 74 |
| 245 | 0 | 1 |  |  | 74 |
| 246 | 0 | 1 |  |  | 74 |
| 252 | 0 | 1 |  |  | 76 |
| 247 | 0 | 1 |  |  | 77 |
| 331 | 0 | 1 |  |  | 79 |
| 65 | 0 | 1 |  |  | 80 |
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
| 79 | 0 | 1 |  |  | 147 |
| 142 | 0 | 186 | yes | magic | not split |
| 143 | 0 | 90 |  | magic | not split |
| 147 | 0 | 50 |  | magic | not split |
| 150 | 0 | 24 |  |  | not split |
| 157 | 0 | 7 |  |  | not split |
| 158 | 0 | 7 |  |  | not split |
| 182 | 0 | 0 | yes | command | not split |
| 305 | 0 | 0 |  | Blue Magic | not split |
| 321 | 0 | 1 |  |  | not split |
| 344 | 0 | 1 |  |  | not split |

Notes:

- **207:** the final battle calls `func_801A86B0`. A plain copy of effect 273's `func_801A146C` fails there, so it needs a worker.
- **116:** Quezacotl's summon. A new game gets Quezacotl in the classroom, and a run from NEW GAME stopped here first: `func_80190000`.
- **185:** Shiva's summon. A new game gets Shiva together with Quezacotl.
- **201:** Ifrit's summon. Ifrit is the first GF won in a battle, in the Fire Cavern.
- **144:** Blizzard. Fire, Thunder and Cure have all their C.
- **15:** drawing magic to stock it: `src/battle/bc_object3.c` gives command 6 this number. Drawing to cast uses the spell's own effect.
- **141:** Renzokuken. The target's file gives the effect, by how badly hurt Squall is and a random number: 160, 141, 259, 332 or 333 for nearly every monster.
- **160:** Renzokuken, see 141.
- **259:** Renzokuken, see 141.
- **332:** Renzokuken, see 141.
- **333:** Renzokuken, see 141.
- **163:** Rough Divide, the first finishing move of Renzokuken.
- **145:** `func_801A0ED0`, `func_801A174C`, `func_801A1FCC` and `func_801A296C` need a worker. `func_801A119C` is hand-written throughout and no approved macro fits, so it goes straight to guarded NON_MATCHING C with `equiv.py` agreeing. `func_801A0138` can be tried as a real match with the macro for loading IR0 from #341.
- **281:** split, and not handwritten: the functions the split marks that way only move GTE registers or blend vertices.
- **103:** split, and not handwritten: the functions the split marks that way only move GTE registers.
- **12:** split, and not handwritten: the functions the split marks that way only move GTE registers.
