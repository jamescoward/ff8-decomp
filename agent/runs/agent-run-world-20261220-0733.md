# Agent run agent-run-world-20261220-0733

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-20 | asm/ovl/world/nonmatchings/we_object11/func_800C02D8 | 3 world | 0x9cc | fable, opus | 43+0 | no | - | stuck | 0 | 0 | out of time before round 2. cost: pi $5.7454, review $0.0000 |
| 2026-12-20 | asm/ovl/world/nonmatchings/we_object8/func_800B9D38 | 3 world | 0xb38 | opus | 25 | yes | 0 | blocked | 1 | 0 | for a person: blocked in round 3: The C in src/world/we_object8.c matches (make verify: every binary Match, including world.ovl, field.ovl and SLUS_008.92), but review point 3 can't be met without losing the match. The original sets v0 = 0 on one early exit (`j .L800BA848` with `addu v0,zero,zero` in the delay slot) and reaches the same epilogue without setting v0 on every other path. A void function can't produce that instruction, and a defined return on every path adds instructions before the shared epilogue, so the match needs `s32` with `return 0` on that one path and the other paths falling off the end. That trips the modern compiler's -Wreturn-type check. The only caller (we_object0.c:309) ignores the result, so in C the fall-off is undefined only if a caller used the value, which none does. A person has to choose: keep the matched s32 form and allow the warning, or use a void NON_MATCHING block that drops the one instruction. cost: pi $4.4523, review $1.6672 |

## Run summary

- Step 1: no open pull requests and no unfinished branches of the world lane. Nothing built on, nothing adopted.
- Baseline: `make verify` matched at 86a4032. The host port built (`port/psyz` had to be fetched as a submodule first).
- Batch 1 (`pick.py next --lane world` offered one function): func_800C02D8 (0x9CC), already a guarded NON_MATCHING block, got a real-match attempt. Opus ran 3 rounds, then Fable, and took it from 232 to 114 differing instructions without a match. The driver marked it `stuck`; I set it back to `nonmatching`, because its block in src/ is unchanged.
- Stale records: the upstream merge (pull request #184) brought in matching C for eight world functions the state still listed as `skipped` or `nonmatching`: func_800997E8, func_8009AEE4, func_8009B954 (we_object1), func_8009E5C8 (we_object2), func_800A50A0 (we_object3), func_800ACDC4, func_800B04CC, func_800B21EC (we_object6). Each has C in src/ with no INCLUDE_ASM or NON_MATCHING block, and world matches. I recorded them as `matched` with the upstream commit, and removed the four `config/portability/equiv.txt` weak-evidence lines that belonged to the old NON_MATCHING blocks (50e4f7f). `run.py --bin world` and `--check-equiv-options` stay clean.
- Hint round: func_800B9D38 (0xB38, on the port's link list) had been skipped with only equiv.py's weak rating against it. I reopened it as `stuck` and gave it a round on the session's ladder (Opus, then Fable) with the earlier run's notes as the hint. Opus reached a byte match (every binary Match), but the driver kept it out: the original sets v0 = 0 on one early exit and falls through to the shared epilogue without setting v0 on every other path. The matching C therefore has to be `s32` with `return 0` on that one path and no return elsewhere, which fails mechanical check 7 (`clang -Wreturn-type`). The only caller (we_object0.c:309) ignores the result. The worker reported it blocked and the driver recorded it as `skipped` for a person. The decision: keep the matched `s32` form and allow the warning, or use a `void` NON_MATCHING block that drops that one instruction. The function's matched C is below, so that decision doesn't need another round.
- Matches per model: none committed. Opus reached one byte match that the rules kept out (func_800B9D38). Fable ran once (func_800C02D8) and didn't improve on Opus. Fable fell back to Opus 0 times. Flash wasn't used: both functions were 0x240 bytes or more.
- Match rate by size: under 0x100 and 0x100-0x300, none tried; larger, 0 of 2 committed.
- Review rejections: 1 by the driver's Opus review (func_800B9D38, round 2: invented parameter names in new prototypes, flags named after the function, the unset return value, a goto, a pointer temporary and a duplicated store kept for the match, unnamed game values, a `283B0.h` return-type change). Round 3 fixed all of them except the return value. My checks: none, since nothing was committed.
- Cost: pi $10.20 (batch $5.75, hint round $4.45), review $1.67, total $11.86. Nothing was matched or added as NON_MATCHING.
- Port: the world lane doesn't trace. `agent/traces/host_world.txt` still starts with func_800C02D8 (a NON_MATCHING block); that trace's host program exited with status -11. `pick.py stats --lane world` gives 10 functions on the port's path with no C. Both of this run's functions were on the port's path.
- Still for a person: func_800B9D38 (the return-type decision above); the hand-written we_object10/we_object11 functions (func_800BF20C, func_800BF2E8, func_800BF80C, func_800C3278, func_800C3674, func_800C3714, func_800C3918, func_800C3B74, func_800C3CE4); func_800C17E4 and func_800B4AA0 (undefined-register reads); func_800B76F8 and func_800B7C70 (D_800DCB54 needs splitting into two s16 symbols in config); func_800B8C70 (equiv.py counts the __gnu_compiled_c label as a function). No world function is left that the loop can take without one of these decisions.

### func_800B9D38, matched C (not committed)

This compiles against header changes that the driver reverted with it. Those changes are prototypes with `argN` parameters for the we_object9/we_object10 callees, `D_800DBF80_FLAG_40` and `D_800DBF80_FLAG_80` next to `D_800DBF80` in `we_object8.h`, `GAMESTATE_BATTLE_PARTY_UNK_FF` (0xFF) in `gamestate.h`, and `lookupFieldTable` returning `s32` in `283B0.h`/`283B0.c` (opHandler_DRAWPOINT in fe_object7.c uses its full int). Round 3 reported every binary Match with them.

<details><summary>C</summary>

```c
s32 func_800B9D38(void) {
    GameState *gs = &g_gameState;
    s32 i;
    s32 j;
    s32 n;
    s32 result;
    u8 count;
    u8 *countp;

    if (D_800C4D9C == 0
        && (D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
        && (D_800C4D38 < 10 || D_800C4D38 == VEHICLE_UNK80)
        && D_800C4D7C == -1 && D_800C4DBC == 0 && D_800D23D8.header[0] == 0) {
        // The polygon records start one word into the section.
        D_800DBF74 = func_800BCF84(D_800D212C, D_800C4D64 - (WorldBlockPolygon *) (D_800C97A0 + 1));
        if (D_800DBF74 < 0) {
            // The original sets a return value on this path only, so the others fall off the end.
            return 0;
        }
        D_800DBF74 += 128;
        D_800D23D8.header[0] = 10;
        D_800C4DBC = 1;
        result = getPackedField2Bit(D_800DBF74);
        if (result == 3) {
            D_800C4D9C = 3;
        } else if (result == 2) {
            D_800C4D9C = 3;
        } else {
            if (result == 0 || result == 1) {
                D_800C4D9C = 2;
                func_80099EDC(10);
                D_800DBF80 = lookupFieldTable(D_800DBF74);
                D_800DBF81 = (D_800DBF80 & D_800DBF80_FLAG_80) ? 6 : 2;
                D_800DBF81 = D_800DBF81 * (func_8009CC3C() + 128) / 512 + 1;
                D_800DBF78 = (D_800DBF80 & D_800DBF80_FLAG_40) ? 2 : 3;
                D_800DBF80 &= ~(D_800DBF80_FLAG_80 | D_800DBF80_FLAG_40);
                func_800BC8B8(D_800DCC78, D_800DBF80);
                func_800BCC70(D_800DCB78, 3, D_800DCC78, NULL, NULL, NULL);
                func_8009B358(3, -2, D_800DCB78);
            }
            for (i = 0; i < 3; i++) {
                D_800DBF94[i] = gs->battleParty[i];
                if (D_800DBF94[i] == GAMESTATE_BATTLE_PARTY_UNK_FF) {
                    D_800DBF88[i] = 5;
                    continue;
                }
                for (j = 0; j < CHARACTER_COUNT; j++) {
                    if (gs->chars[j].characterId == D_800DBF94[i]) {
                        D_800DBF58[i] = j;
                        break;
                    }
                }
                D_800DBF88[i] = 0;
                for (j = 0; j < 3; j++) {
                    if (gs->chars[D_800DBF58[i]].commands[j] == ABILITY_DRAW) {
                        D_800DBF88[i] = 1;
                        break;
                    }
                }
                if (D_800DBF88[i] == 0) {
                    continue;
                }
                // A found flag or a break with a check after the loop adds instructions; only the goto matches.
                for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
                    if (D_800DBF80 == gs->chars[D_800DBF58[i]].magic[j].magicId) {
                        n = 100 - gs->chars[D_800DBF58[i]].magic[j].quantity;
                        D_800DBF68[i] = j;
                        // The match needs this store in both branches; hoisting it changes the register allocation.
                        if (n <= 0) {
                            D_800DBF98[i] = n;
                            D_800DBF88[i] = 2;
                        } else {
                            D_800DBF98[i] = n;
                            D_800DBF88[i] = 3;
                        }
                        goto next;
                    }
                }
                for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
                    if (gs->chars[D_800DBF58[i]].magic[j].quantity == 0) {
                        D_800DBF68[i] = j;
                        D_800DBF88[i] = 4;
                        D_800DBF98[i] = 100;
                        goto next;
                    }
                }
                D_800DBF88[i] = 2;
            next:;
            }
            if ((D_800DBF88[0] == 0 || D_800DBF88[0] == 5)
                && (D_800DBF88[1] == 0 || D_800DBF88[1] == 5)
                && (D_800DBF88[2] == 0 || D_800DBF88[2] == 5)) {
                D_800C4D9C = 1;
            }
        }
    } else if (D_800C4D9C == 3) {
        func_8009B358(3, 19, NULL);
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(3)) {
            func_8009D8A8(3);
            D_800C4D9C = 0;
            D_800D23D8.header[0] = 0;
        }
    } else if (D_800C4D9C == 1) {
        func_8009B358(3, 18, NULL);
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(3)) {
            func_8009D8A8(3);
            D_800C4D9C = 0;
            D_800D23D8.header[0] = 0;
        }
    } else if (D_800C4D9C == 2) {
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(3)) {
            D_800C5D6C = 0;
            func_8009D8A8(3);
            D_800C4D9C = 4;
            func_800BCC70(D_800DCD78, 1, NULL, NULL, NULL, NULL);
            for (i = 0; i < 3; i++) {
                if (D_800DBF94[i] != GAMESTATE_BATTLE_PARTY_UNK_FF) {
                    if (D_800DBF88[i] == 0 || D_800DBF88[i] == 2) {
                        func_800BC6E8(D_800DCC78, 42);
                    } else {
                        func_800BC6E8(D_800DCC78, 41);
                    }
                    func_800BC7D0(D_800DCCF8, D_800DBF94[i]);
                    if (hasJunctionedAbility(func_800BD7E4(i), D_800DBF80)) {
                        func_800BC6E8(D_800DCDF8, 47);
                    } else {
                        func_800BC6E8(D_800DCDF8, 48);
                    }
                    func_800BCA74(D_800DCD78, 2, D_800DCC78, D_800DCCF8, D_800DCDF8, NULL);
                    D_800C5D6C++;
                }
            }
            func_8009B550(4, -2, D_800DCD78, 1, D_800C5D6C + 1, 2, 1);
        }
    } else if (D_800C4D9C == 4) {
        D_800DBF7C = func_8009D864(4);
        if (D_800DBF7C >= 0) {
            if (D_800DBF7C == 0) {
                func_8009D8A8(4);
                D_800C4D9C = 0;
                D_800D23D8.header[0] = 0;
            } else if (D_800DBF88[D_800DBF7C - 1] == 2) {
                D_800C4D9C = 5;
                func_8009B358(D_800DBF7C + 4, 22, NULL);
            } else if (D_800DBF88[D_800DBF7C - 1] == 0) {
                D_800C4D9C = 6;
                func_8009B358(D_800DBF7C + 4, 23, NULL);
            } else if (D_800DBF88[D_800DBF7C - 1] == 3 || D_800DBF88[D_800DBF7C - 1] == 4) {
                func_8009D8A8(4);
                // The match needs the address of D_800DBF81 kept in a register for the store below.
                countp = &D_800DBF81;
                if (*countp != 0) {
                    if (D_800DBF98[D_800DBF7C - 1] < *countp) {
                        count = D_800DBF98[D_800DBF7C - 1];
                    } else {
                        count = *countp;
                    }
                } else {
                    count = 1;
                }
                *countp = count;
                func_800BC7D0(D_800DCC78, D_800DBF94[D_800DBF7C - 1]);
                func_800BC8B8(D_800DCCF8, D_800DBF80);
                func_800BCA54(D_800DCD78, D_800DBF81);
                func_800BCC70(D_800DCB78, 4, D_800DCC78, D_800DCCF8, D_800DCD78, NULL);
                if (D_800DBF88[D_800DBF7C - 1] == 3) {
                    gs->chars[D_800DBF58[D_800DBF7C - 1]].magic[D_800DBF68[D_800DBF7C - 1]].quantity += D_800DBF81;
                } else if (D_800DBF88[D_800DBF7C - 1] == 4) {
                    gs->chars[D_800DBF58[D_800DBF7C - 1]].magic[D_800DBF68[D_800DBF7C - 1]].magicId = D_800DBF80;
                    gs->chars[D_800DBF58[D_800DBF7C - 1]].magic[D_800DBF68[D_800DBF7C - 1]].quantity = D_800DBF81;
                }
                func_800383B8(D_800DBF74, D_800DBF78);
                D_800C4D9C = 7;
                func_800BE63C(1);
                func_80099EDC(11);
            }
        }
    } else if (D_800C4D9C == 5) {
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(D_800DBF7C + 4)) {
            func_8009D8A8(D_800DBF7C + 4);
            D_800C4D9C = 4;
            func_8009B550(4, -2, D_800DCD78, 1, D_800C5D6C + 1, 2, 1);
        }
    } else if (D_800C4D9C == 6) {
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(D_800DBF7C + 4)) {
            func_8009D8A8(D_800DBF7C + 4);
            D_800C4D9C = 4;
            func_8009B550(4, -2, D_800DCD78, 1, D_800C5D6C + 1, 2, 1);
        }
    } else if (D_800C4D9C == 7) {
        if (func_800BE63C(0)) {
            func_8009B358(3, -2, D_800DCB78);
            D_800C4D9C = 8;
        }
    } else if (D_800C4D9C == 8) {
        if ((D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown)
            && func_8009D9C8(3)) {
            func_8009D8A8(3);
            D_800C4D9C = 0;
            D_800D23D8.header[0] = 0;
        }
    }
}
```

</details>
