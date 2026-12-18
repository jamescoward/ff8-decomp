#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object10.h"
#include "world/we_object9.h"
#include "world/we_object7.h"
#include "world/we_object5.h"
#include "psxsdk/libc.h"

#define SCRIPT_OP_FF01 0xFF01
#define SCRIPT_OP_FF04 0xFF04
#define SCRIPT_OP_FF05 0xFF05
#define SCRIPT_OP_FF0A 0xFF0A
#define SCRIPT_OP_FF0B 0xFF0B
#define SCRIPT_OP_FF0C 0xFF0C
#define SCRIPT_OP_FF0D 0xFF0D
#define SCRIPT_OP_FF0E 0xFF0E
#define SCRIPT_OP_FF16 0xFF16

#define FUNC_800AF004_STATE_0 0
#define FUNC_800AF004_STATE_1 1
#define FUNC_800AF004_STATE_2 2
#define FUNC_800AF004_MODE_1 1
#define FUNC_800AF004_MODE_2 2
#define FUNC_800AF004_MODE_3 3
#define FUNC_800AF004_MODE_4 4
#define FUNC_800AF004_MODE_5 5
#define FUNC_800AF004_MODE_6 6

#define FUNC_800AE0C8_UNK_5C 0x5C
#define FUNC_800AE0C8_UNK_5E 0x5E
#define FUNC_800B164C_UNK_3E 0x3E
#define FUNC_800B164C_UNK_1 1
#define FUNC_800B164C_UNK_2 2
#define FUNC_800B164C_UNK_3 3
#define FUNC_800B164C_UNK_4 4

#define FUNC_800B01A0_STATUS_UNSET -1 // the cell distance test passed, the screen test still decides
#define FUNC_800B01A0_MAX_CELL_DIST 6
#define FUNC_800B01A0_SCREEN_MIN_X -199
#define FUNC_800B01A0_SCREEN_MAX_X 520
#define FUNC_800B01A0_SCREEN_MIN_Y -29

#define FUNC_800AE31C_ACTOR_COUNT 2
#define FUNC_800AE31C_MODE_NONE 0xFF

typedef union {
    u8 byte;
    u32 word;
} func_800AE31C_word;

typedef struct {
    /** 0x000 */ func_800AE31C_word unk00[3];
    /** 0x00C */ u8 unk0C[0x800 - 0x0C];
} func_800AE31C_block;

extern SlotEntry D_800C5B5C[];
extern u8 D_800D243F;

void func_800ACC68(MATRIX *outMat, SVECTOR *angles, SVECTOR *rotBuf, SVECTOR *offset) {
    MATRIX m;
    VECTOR t;
    s32 flag;

    RotMatrixYXZ(angles, &m);
    SetRotMatrix(&m);
    t.vx = rotBuf->vx;
    t.vy = rotBuf->vy;
    t.vz = rotBuf->vz;
    TransMatrix(&m, &t);
    SetTransMatrix(&m);
    RotTrans(offset, (VECTOR *)m.t, &flag);
    TransposeMatrix(&m, outMat);
    ApplyMatrixLV(outMat, (VECTOR *)m.t, (VECTOR *)outMat->t);
    outMat->t[0] = -outMat->t[0];
    outMat->t[1] = -outMat->t[1];
    outMat->t[2] = -outMat->t[2];
}

/**
 * @brief Snapshot @c D_800D2390.tail with an angle-adjusted @c angle
 *        halfword, then forward to @c func_800ACC68.
 *
 * Steps:
 *  1. Compute @c delta = @c getAngleDelta(@c D_800C977A,
 *     @c D_800D2390.tail.vy) @c >> @c 1 — half the signed result.
 *  2. Snapshot @c D_800D2390.tail into a local SVECTOR via
 *     @c memcpy. The source is cast to @c (u8 @c *) so the compiler
 *     emits @c lwl / @c lwr (matching the target's byte-granular 8-byte
 *     copy).
 *  3. Add @c delta to the @c angle of the local copy.
 *  4. Forward @c (arg, @c &buf, @c D_800C97F8, @c &D_800D2390) to
 *     @c func_800ACC68.
 *
 * @note Purpose uncertain — appears to apply an angle correction to a
 *       cached transform/rotation payload before dispatching world-render
 *       work.
 *
 * @param outMat Destination matrix, forwarded to @c func_800ACC68.
 */
void func_800ACD38(MATRIX *outMat) {
    SVECTOR buf;
    s32 delta;

    delta = getAngleDelta(D_800C977A, D_800D2390.tail.vy) >> 1;

    memcpy(&buf, (u8 *)&D_800D2390.tail, sizeof(buf));

    buf.vy += delta;

    func_800ACC68(outMat, &buf, D_800C97F8, &D_800D2390.head);
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800ACDC4);

void func_800AD688(void) {
}

void func_800AD690(void) {
}

void func_800AD698(SceneState *st, WorldObjList *worldObjList) {
    VECTOR vec;
    SVECTOR svec;
    s32 i;
    u32 vehicle;
    for (i = 0; i < 2; i++) {
        worldObjList->unk2[i] = -1;
    }
    for (i = 0; i < 64; i++) {
        worldObjList->ids[i] = -1;
    }
    D_800C5C18 = -1;
    D_800C5C1C = -1;
    D_800C5C20 = -1;
    D_800C5C24 = -1;
    D_800C5C28 = -1;
    D_800C5C2C = -1;
    D_800C5C30 = -1;
    D_800C5C34 = -1;
    func_800BD918(worldObjList);
    func_800ADE24(worldObjList, &D_800DBFB8[D_800C5B50], D_800D226C);
    func_800AE0C8(worldObjList, &D_800DBFB8[D_800C5B50], D_800D226C, st);
    func_800B83B4(worldObjList);
    for (i = 0; i < 3; i++) {
        if (D_800D23D8[102] >> i & 1) {
            s32 rot_z;
            vec = *(VECTOR *)&D_800D2128[i + 31];
            svec.vy = D_800D2128[i + 31].rot_y;
            rot_z = D_800D2128[i + 31].rot_z;
            svec.vz = rot_z;
            svec.vx = 0;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], 79, 0, &svec, &vec);
            D_800C5B50++;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], 80, 4, &svec, &vec);
            D_800C5B50++;
        }
    }
    vehicle = (u8)st->vehicle;
    if (vehicle < 10 || vehicle == 128) {
        D_800C5C18 = func_800BD6EC(st->vehicle);
    } else {
        for (i = 0; i < D_800C5B50; i++) {
            if (
                (func_800B00D8(D_800DBFB8[i].marker) >= 0 && func_800B00D8(D_800DBFB8[i].marker) < 10)
                || func_800B00D8(D_800DBFB8[i].marker) == 128
            ) {
                D_800C5C18 = i;
                break;
            }
        }
    }
    D_800C5C1C = func_800BD754(2);
    D_800C5C20 = func_800BD754(3);
    D_800C5C24 = func_800BD754(1);
    D_800C5C2C = func_800BD754(64);
    D_800C5C30 = func_800BD754(65);
    if (st->mode == 0) {
        if ((u8)st->vehicle - 16 < 7U && (u8)st->param.entrance.entranceIndex - 64 < 4U) {
            worldObjList->header[0] = 3;
            for (i = 0; i < D_800C5B50; i++) {
                if (
                    (func_800B00D8(D_800DBFB8[i].marker) >= 0 && func_800B00D8(D_800DBFB8[i].marker) < 10) 
                    || func_800B00D8(D_800DBFB8[i].marker) == 128
                ) {
                    worldObjList->header[1] = func_800B00D8(D_800DBFB8[i].marker);
                    D_800C5C18 = i;
                    break;
                }
            }
            worldObjList->unk2[0] = (u8)st->param.entrance.entranceIndex - 64 >= 2U;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex & 1 ? -1 : 1;
            worldObjList->unk2[1] = D_800D243F & 1 ? -1 : worldObjList->unk2[0] == 0;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else if (
            st->mode == 0 && (
                ((u8)st->vehicle - 64 < 3U || (u8)st->vehicle - 32 < 9U || (u8)st->vehicle == 132)
                && st->param.entrance.entranceIndex != -1
                && st->param.entrance.facingDirection != -1
            )
        ) {
            worldObjList->header[0] = 1;
            worldObjList->header[1] = st->vehicle;
            worldObjList->unk2[0] = st->param.entrance.entranceIndex % 14;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex >= 14 ? -1 : 1;
            worldObjList->unk2[1] = -1;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else if (
            st->mode == 0
            && (u8)st->vehicle - 16 < 7U
            && st->param.entrance.entranceIndex != -1
            && st->param.entrance.facingDirection != -1
        ) {
            worldObjList->header[0] = 2;
            worldObjList->header[1] = st->vehicle;
            worldObjList->unk2[0] = st->param.entrance.entranceIndex % 14;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex >= 14 ? -1 : 1;
            worldObjList->unk2[1] = -1;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else {
            worldObjList->header[0] = 0;
            worldObjList->header[1] = st->vehicle;
            if (!(D_800D243F & 1)) {
                worldObjList->unk2[0] = 0;
                worldObjList->unk2[1] = 1;
            }
        }
    } else {
        worldObjList->header[0] = 0;
        worldObjList->header[1] = st->vehicle;
        if (!(D_800D243F & 1)) {
            worldObjList->unk2[0] = 0;
            worldObjList->unk2[1] = 1;
        }
    }
    if (worldObjList->header[0] == 1) {
        if (worldObjList->header[1] - 64 < 3U) {
            worldObjList++; worldObjList--;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], func_800B0010(worldObjList->header[1]), 0, NULL, NULL);
            D_800C5B50++;
        }
        D_800C5C18 = func_800BD6EC(st->vehicle);
    } else {
        for (i = 0; worldObjList->unk2[i] != 255 && i < 2; i++) {
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0, 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk1, 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk1, 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0, 0, NULL, NULL);
        }
    }
    for (i = 0; i < D_800C5B58; i++) {
        func_800BD82C(worldObjList, &D_800C5B5C[i], D_800C5B5C[i].marker, -1, NULL, NULL);
    }
    func_800BD540(worldObjList);
}

/**
 * @brief Walk the placement script and emit slot entries for FF13/FF14 ops.
 *
 * Reads the script returned by @c func_800AF004 (base @c D_800D2288) and
 * dispatches each FF13/FF14 placement opcode to @c func_800BD82C, building
 * the rotation/translation pair from one of:
 *   - @c ctx track A (low byte 0x01)
 *   - @c ctx track B (low byte 0x40 / 0x41)
 *   - @c D_800D2128 entry indexed by the high byte (when high byte >= 0)
 *   - all-zero defaults (when high byte < 0)
 *
 * @param actor Opaque marker buffer with a 0x40-byte slot table at offset 6.
 * @param slot  First @c SlotEntry; advances by one entry per emitted slot.
 * @param ctx   Slot context holding two transform tracks at +0x18 and +0x24.
 * @return 1 if at least one slot was emitted, 0 otherwise.
 */
s32 func_800ADE24(u8 *actor, SlotEntry *slot, Slot *ctx) {
    SVECTOR rot;
    s32 didWork;
    VECTOR trans;
    ScriptOp *p;

    didWork = 0;
    p = func_800AF004(D_800D2288, 0);
    if (p == 0) return didWork;

    while (1) {
        u16 op = p->op;
        if (op == 0xFF05) break;

        if (op == 0xFF0E) {
            p = (ScriptOp *)(D_800D2288 + p->param);
            continue;
        }

        if (op == 0xFF13 || op == 0xFF14) {
            u16 paramVal = p->param;
            s32 lowByte = *(u8 *)&p->param;
            s32 highByte = paramVal >> 8;

            if (lowByte != 3 || func_800BEFC4() != 0) {
                if (lowByte == 1) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[2].rot_y;
                    trans.vx = ctx->tracks[2].trans_x;
                    trans.vy = ctx->tracks[2].trans_y;
                    trans.vz = -ctx->tracks[2].trans_z;
                    func_800BD82C(actor, slot, 1, 0, &rot, &trans);
                } else if (lowByte == 0x40) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[3].rot_y;
                    trans.vx = ctx->tracks[3].trans_x;
                    trans.vy = ctx->tracks[3].trans_y;
                    trans.vz = -ctx->tracks[3].trans_z;
                    func_800BD82C(actor, slot, 0x40, 0, &rot, &trans);
                } else if (lowByte == 0x41) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[3].rot_y;
                    trans.vx = ctx->tracks[3].trans_x;
                    trans.vy = ctx->tracks[3].trans_y;
                    trans.vz = -ctx->tracks[3].trans_z;
                    func_800BD82C(actor, slot, 0x41, 2, &rot, &trans);
                } else if ((s8)highByte >= 0) {
                    s32 rz;
                    trans = *(VECTOR *)&D_800D2128[(s8)highByte];
                    rot.vy = D_800D2128[(s8)highByte].rot_y;
                    rz = D_800D2128[(s8)highByte].rot_z;
                    rot.vz = rz;
                    rot.vx = 0;
                    func_800BD82C(actor, slot, lowByte, (lowByte == 0x50) ? 4 : 0, &rot, &trans);
                } else {
                    rot.vz = 0;
                    rot.vy = 0;
                    rot.vx = 0;
                    func_800BD82C(actor, slot, lowByte, 0, &rot, NULL);
                }

                slot++;
                D_800C5B50++;
                didWork = 1;
            }
        }

        p++;
    }

    return didWork;
}

void func_800AE0C8(WorldObjList *worldObjList, SlotEntry *slot, Slot *ctx, SceneState *st) {
    GameState *gs;
    SVECTOR rot;
    VECTOR trans;
    u8 vehicle;
    s8 marker;
    Track *track;
    u8 trackIdx; // indexing the array with the ternary directly doesn't match

    gs = &g_gameState;

    if (func_800BD754(FUNC_800AE0C8_UNK_5C) >= 0) {
        if (D_800C971C != 0) {
            ctx->unk63 = -1;
        } else {
            ctx->unk62 = -1;
        }
    } else if (st->mode == 0) {
        vehicle = st->vehicle;
        if ((vehicle >= VEHICLE_CAR && vehicle <= VEHICLE_UNK28) || vehicle == VEHICLE_UNK84) {
            if (D_800C971C != 0) {
                ctx->unk63 = func_800B0010(st->vehicle);
            } else {
                ctx->unk62 = func_800B0010(st->vehicle);
            }
        }
    }

    marker = D_800C971C != 0 ? ctx->unk63 : ctx->unk62;

    if ((func_800B00D8(marker) >= VEHICLE_CAR && func_800B00D8(marker) <= VEHICLE_UNK28) || func_800B00D8(marker) == VEHICLE_UNK84) {
        trackIdx = D_800C971C != 0 ? 5 : 4;
        track = &ctx->tracks[trackIdx];
        rot.vz = 0;
        rot.vx = 0;
        rot.vy = track->rot_y;
        trans.vx = track->trans_x;
        trans.vy = track->trans_y;
        trans.vz = -track->trans_z;
        func_800BD82C(worldObjList, slot, marker, 0, &rot, &trans);
        D_800C5C28 = D_800C5B50++;
    }

    if (!(gs->gfs[13].exists & GF_EXISTS)) {
        func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], FUNC_800AE0C8_UNK_5E, 0, NULL, &D_800C5C08);
        D_800C5C34 = D_800C5B50++;
    }
}

void func_800AE31C(WorldFlags *flags) {
    TrackEntry *entry;
    ActorRecord *actor;
    func_800AE31C_word *header;
    s32 i;
    s32 j;

    entry = D_800DD6F0;
    for (i = 0, actor = D_800DD6A8; i < FUNC_800AE31C_ACTOR_COUNT; i++, actor++) {
        if (flags->actorMode[i] == FUNC_800AE31C_MODE_NONE) {
            continue;
        }
        // Stepping a byte pointer by whole blocks, rather than indexing a block array, is what keeps the header reads walking for the match.
        header = (func_800AE31C_word *)(D_800C9E74 + i * sizeof(func_800AE31C_block));
        actor->unk01 = header->byte;
        actor->unk00 = header++->word >> 8;
        actor->unk04 = header++->word;
        actor->unk08 = header++->word;
        actor->unk0C = (u8 *)header; // the data that follows the header, taken from the walked pointer because the match needs it
        actor->unk18 = entry;
        if (flags->opParam == 1) {
            actor->unk10 = 80;
        } else {
            actor->unk10 = 100;
        }
        actor->unk1C = 30;
        actor->unk14 = 0;
        actor->unk1F = 0;
        actor->unk20 = -1;
        if (flags->opParam >= 1 && flags->opParam <= 4) {
            actor->flag1E = flags->actorMode[3];
        } else {
            actor->flag1E = 1;
        }
        if (flags->opParam == 1) {
            actor->unk02 = 3;
        } else {
            actor->unk02 = 5;
        }
        for (j = 0; j < actor->unk02; j++, entry++) {
            if (flags->opParam == 1) {
                if (j == 1) {
                    entry->targetIdx = (actor->flag1E == j) ? 1 : -1;
                } else {
                    entry->targetIdx = 0;
                }
            } else if (j == 2) {
                entry->targetIdx = 0;
            } else if (j < 2) {
                entry->targetIdx = 1;
            } else {
                entry->targetIdx = -1;
            }
            entry->unk28 = 0;
            entry->unk20 = func_800B7080(i, j);
            func_800AEB58(entry, actor);
        }
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800AE518);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800AEB58);

void func_800AEEB0(WorldFlags *arg0, D_800D2290_Struct *arg1, D_800D2130_Struct *arg2, s8 *arg3) {
    s32 i;
    s32 j;
    s32 outIndex;
    u8 kind;
    s32 signedKind;

    D_800DD668 = 0;
    outIndex = 0;
    for (i = 0; i < 64; i++) {
        kind = arg0->unk6[i];
        if (kind == 0xFF) {
            return;
        }
        if (kind < 64) {
            arg3[D_800DD668] = kind;
            signedKind = (s8)kind; // The signed copy is only for the match; kind is below 64.
            for (j = 0; j < D_800DD668; j++) {
                if (arg3[j] == signedKind) {
                    // A goto matches here; a found flag or a second test of j does not.
                    goto next;
                }
            }
            for (j = 0; j < 4; j++) {
                if (D_800C5968[signedKind][j] == -1) {
                    break;
                }
                arg1[outIndex].half.unk0 = D_800C5928[D_800C5968[signedKind][j]].unk0;
                arg1[outIndex].half.unk2 = D_800C5928[D_800C5968[signedKind][j]].unk2;
                arg2[outIndex].half.unk0 = D_800C5928[D_800C5968[signedKind][j]].unk4;
                arg2[outIndex].half.unk2 = D_800C5928[D_800C5968[signedKind][j]].unk6;
                outIndex++;
            }
        next:
            D_800DD668++;
        }
    }
}

ScriptOp *func_800AF004(u8 *arg0, s32 arg1) {
    ScriptOp *p;
    ScriptOp *result;
    s32 i;
    u32 *table; // byte offsets from arg0, ending with a zero
    u32 start;
    s32 state;
    s32 mode;
    u16 op;
    s32 r;

    result = NULL;
    table = (u32 *)arg0;
    for (i = 0; (start = table[i]) != 0; i++) {
        p = (ScriptOp *)(arg0 + start);
        state = FUNC_800AF004_STATE_0;
        // result is always NULL here; the test is only there for the match.
        while (result == NULL) {
            op = p->op;
            if (op == SCRIPT_OP_FF01) {
                state = FUNC_800AF004_STATE_1;
            } else if (op == SCRIPT_OP_FF04) {
                state = FUNC_800AF004_STATE_2;
                mode = FUNC_800AF004_MODE_3;
            } else if (state == FUNC_800AF004_STATE_0) {
                // Nothing counts before the first marker.
            } else if (state == FUNC_800AF004_STATE_1) {
                r = func_800AF28C(p);
                if (r < 0) {
                    break;
                }
                if (r == 0 && p->op == SCRIPT_OP_FF0E) {
                    p = (ScriptOp *)(arg0 + p->param);
                    continue;
                }
            } else if (state == FUNC_800AF004_STATE_2) {
                if (op == SCRIPT_OP_FF16) {
                    if (arg1 != 0) {
                        break;
                    }
                    return result;
                } else if (op == SCRIPT_OP_FF05) {
                    if (mode != FUNC_800AF004_MODE_2 && mode != FUNC_800AF004_MODE_5) {
                        break;
                    }
                } else if (op == SCRIPT_OP_FF0A) {
                    mode = FUNC_800AF004_MODE_1;
                } else if (op == SCRIPT_OP_FF0B) {
                    if (mode == FUNC_800AF004_MODE_1) {
                        state = FUNC_800AF004_STATE_2;
                        mode = FUNC_800AF004_MODE_3;
                    } else if (mode == FUNC_800AF004_MODE_4) {
                        mode = FUNC_800AF004_MODE_3;
                    }
                } else if (op == SCRIPT_OP_FF0C) {
                    if (mode == FUNC_800AF004_MODE_2 || mode == FUNC_800AF004_MODE_5) {
                        mode = FUNC_800AF004_MODE_4;
                    }
                } else if (op == SCRIPT_OP_FF0D) {
                    if (mode == FUNC_800AF004_MODE_2 || mode == FUNC_800AF004_MODE_5) {
                        mode = FUNC_800AF004_MODE_6;
                    }
                } else if (mode == FUNC_800AF004_MODE_1 || mode == FUNC_800AF004_MODE_4) {
                    r = func_800AF28C(p);
                    if (r < 0) {
                        if (mode == FUNC_800AF004_MODE_1) {
                            mode = FUNC_800AF004_MODE_2;
                        } else if (mode == FUNC_800AF004_MODE_4) {
                            mode = FUNC_800AF004_MODE_5;
                        }
                    } else if (r == 0 && p->op == SCRIPT_OP_FF0E) {
                        p = (ScriptOp *)(arg0 + p->param);
                        continue;
                    }
                } else if (mode == FUNC_800AF004_MODE_3 || mode == FUNC_800AF004_MODE_6) {
                    if (p->op == SCRIPT_OP_FF0E) {
                        p = (ScriptOp *)(arg0 + p->param);
                        continue;
                    }
                    result = p;
                    goto done; // returning p here instead breaks the match
                }
            }
            p++;
        }
    }
done:
    return result;
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800AF28C);

/**
 * @brief Inverse of @c func_800B00D8 — map a marker code back to raw kind.
 *
 * Accepts @p kind in @c [0, 0x84); returns the compact marker byte used
 * by surrounding slot code. Out-of-range or unmapped kinds return @c -1.
 */
s32 func_800B0010(u32 kind) {
    s32 out = -1;
    if (kind < 0x84) {
        switch (kind) {
            case 0x01: out = 4;    break;
            case 0x02: out = 5;    break;
            case 0x06: out = 6;    break;
            case 0x00:
            case 0x03:
            case 0x04:
            case 0x05:
            case 0x07:
            case 0x08:
            case 0x09: out = 0;    break;
            case 0x83: out = 0x46; break;
            case 0x22: out = 0x51; break;
            case 0x23: out = 0x52; break;
            case 0x24: out = 0x53; break;
            case 0x25: out = 0x54; break;
            case 0x26: out = 0x55; break;
            case 0x27: out = 0x56; break;
            case 0x28: out = 0x57; break;
            case 0x20: out = 0x4A; break;
            case 0x30: out = 0x40; break;
            case 0x31: out = 2;    break;
            case 0x32: out = 1;    break;
            case 0x41: out = 0x4D; break;
            case 0x42: out = 0x4E; break;
            case 0x21: out = 0x49; break;
        }
    }
    return out;
}

/**
 * @brief Remap a raw slot-kind byte into a compact marker code.
 *
 * Lookup helper used by world-engine slot classifiers. Accepts an 8-bit
 * @p kind; returns @c -1 for values >= @c 0x58 or for cases left blank in
 * the table. Covered cases (partial): menu items @c 0x00-0x06, level
 * markers @c 0x40/0x41, string groups @c 0x49-0x4E, and the @c 0x51-0x57
 * command row.
 */
s32 func_800B00D8(u32 kind) {
    s32 out = -1;
    if (kind < 0x58) {
        switch (kind) {
            case 0x00: out = 0;    break;
            case 0x04: out = 1;    break;
            case 0x05: out = 2;    break;
            case 0x06: out = 6;    break;
            case 0x46: out = 0x83; break;
            case 0x51: out = 0x22; break;
            case 0x52: out = 0x23; break;
            case 0x53: out = 0x24; break;
            case 0x54: out = 0x25; break;
            case 0x55: out = 0x26; break;
            case 0x56: out = 0x27; break;
            case 0x57: out = 0x28; break;
            case 0x4A:
            case 0x4B: out = 0x20; break;
            case 0x40:
            case 0x41: out = 0x30; break;
            case 0x02:
            case 0x03: out = 0x31; break;
            case 0x01: out = 0x32; break;
            case 0x4D: out = 0x41; break;
            case 0x4E: out = 0x42; break;
            case 0x49: out = 0x21; break;
        }
    }
    return out;
}

s32 func_800B01A0(s16 arg0, s16 arg1, VECTOR *arg2, SVECTOR *arg3, s8 *arg4, s16 *arg5) {
    SVECTOR vec;
    DVECTOR scr;
    SVECTOR cell;
    SVECTOR delta;
    VECTOR savedTrans;
    s32 depth;
    s16 cellId;
    s32 status;

    status = FUNC_800B01A0_STATUS_UNSET;
    gte_sttr(&savedTrans);
    gte_ldtr(0, 0, 0);

    cellId = worldPosToCell(arg2, &cell);
    // ABS from common.h tests x <= 0 and doesn't match, the original tests x > 0
    if (!((func_800A4700(cellId, arg1) > 0 ? func_800A4700(cellId, arg1) : -func_800A4700(cellId, arg1)) < FUNC_800B01A0_MAX_CELL_DIST &&
          (func_800A475C(cellId, arg1) > 0 ? func_800A475C(cellId, arg1) : -func_800A475C(cellId, arg1)) < FUNC_800B01A0_MAX_CELL_DIST)) {
        status = 0;
        if (arg4 != NULL) {
            *arg4 = 0;
        }
    } else {
        if (arg4 != NULL) {
            *arg4 = 1;
        }
    }

    func_800AC9F4(&delta, arg0, cellId);
    vec.vx = D_800DB0E8.vx + delta.vx + cell.vx;
    vec.vy = D_800DB0E8.vy + delta.vy + cell.vy;
    vec.vz = D_800DB0E8.vz + delta.vz + cell.vz;

    gte_ldv0(&vec);
    gte_rtps();
    gte_stsz(&depth);
    depth = (depth >> 2) - D_800C4D30;
    if (depth >= 0) {
        s16 tmp = cell.vy * (ONE - depth) / ONE;
        depth >>= 6;
        cell.vy = tmp + depth * depth;
    }

    if (status == FUNC_800B01A0_STATUS_UNSET) {
        vec.vy = D_800DB0E8.vy + delta.vy + cell.vy;
        gte_ldv0(&vec);
        gte_rtps();
        gte_stsxy(&scr);
        status = 0;
        if (scr.vx >= FUNC_800B01A0_SCREEN_MIN_X && scr.vx < FUNC_800B01A0_SCREEN_MAX_X) {
            status = scr.vy >= FUNC_800B01A0_SCREEN_MIN_Y;
        }
    }

    if (arg5 != NULL) {
        *arg5 = cellId;
    }
    arg3->vx = delta.vx + cell.vx;
    arg3->vy = delta.vy + cell.vy;
    arg3->vz = delta.vz + cell.vz;

    gte_SetTransVector(&savedTrans);
    return status;
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B04CC);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B0EAC);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B1174);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B13B8);

void func_800B164C(SceneState *arg0, Slot *arg1, u8 *arg2, VECTOR *arg3) {
    D_800C4D38 = arg0->vehicle;
    if (g_worldTransfer.mode == WORLD_ENTER_FROM_BATTLE || g_worldTransfer.mode == WORLD_ENTER_FROM_MENU ||
        g_worldTransfer.mode == WORLD_ENTER_FROM_LOAD ||
        (g_worldTransfer.mode == WORLD_ENTER_FROM_FIELD &&
            g_worldTransfer.param.entrance.entranceIndex == FUNC_800B164C_UNK_3E)) {
        func_800B438C(D_800D226C, arg0->mode);
    } else if (arg2[0] == FUNC_800B164C_UNK_1) {
        func_800BC51C(&D_800DD6C0->vecA, arg3);
    } else if (arg2[0] == FUNC_800B164C_UNK_2 || arg2[0] == FUNC_800B164C_UNK_3) {
        func_800BC51C(&D_800DD6C0->vecB, arg3);
    } else if (D_800D23D8[0] == FUNC_800B164C_UNK_4) {
        func_800BC51C(&D_800DD6E4->vecB, arg3);
    } else if (arg0->mode == 0) {
        arg3->vx = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk0;
        arg3->vy = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk4;
        arg3->vz = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk8;
        D_800D239A = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unkA << 4;
        // The match needs z cleared before x, and y stored last.
        D_800C9770[1].vz = 0;
        D_800C9770[1].vx = 0;
        D_800C9770[1].vy = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unkB << 4;
    } else if (D_800C5C18 >= 0) {
        SlotEntry *entry = &D_800DBFB8[D_800C5C18];
        arg3->vx = entry->position.vx;
        arg3->vy = -entry->position.vz;
        arg3->vz = entry->position.vy;
    }
    func_800B18B8(arg2, arg3, D_800C9770);
    D_800C4D44 = func_800BD998(D_800C4D38);
    D_800C4D28 = arg1->unk6C.bytes.unk6E;
}

void func_800B18B8(u8 *arg0, VECTOR *arg1, SVECTOR *arg2) {
    SlotEntry *slot;
    if (D_800C5C18 >= 0) {
        slot = &D_800DBFB8[D_800C5C18];
        func_800BC544(arg1, &slot->position);
        slot->vec = arg2[1];
    }
    if (D_800C5C1C >= 0) {
        if (D_800C4D38 == VEHICLE_CHOCOBO && D_800C5BFC == 0) {
            slot = &D_800DBFB8[D_800C5C1C];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C20 >= 0) {
        if (D_800C5BFC == 0) {
            slot = &D_800DBFB8[D_800C5C20];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C28 >= 0) {
        if ((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) {
            slot = &D_800DBFB8[D_800C5C28];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C24 >= 0) {
        if (D_800C4D38 == VEHICLE_RAGNAROK) {
            slot = &D_800DBFB8[D_800C5C24];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C2C >= 0) {
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
            slot = &D_800DBFB8[D_800C5C2C];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C30 >= 0) {
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
            slot = &D_800DBFB8[D_800C5C30];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B1BCC);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B1FD0);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B20E4);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B21EC);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B28C8);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B2B6C);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B2D94);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B2F5C);
