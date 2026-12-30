/**
 * @file effect_323_3134.c
 * @brief Metsu
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_323_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/rot.h"
#include "effect/effect_323_3134.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3204_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[156];
} func_801A3318_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A3380_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x2];
    /** 0x20 */ BattleEffectSlot *unk20[3];
    /** 0x2C */ SVECTOR unk2C[3];
    /** 0x44 */ SVECTOR unk44[11];
    /** 0x9C */ SVECTOR unk9C;
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ SVECTOR unkAC;
    /** 0xB4 */ u8 padB4[0x8];
} func_801A34B8_arg0;

typedef struct {
    /** 0x000 */ func_801A34B8_arg0 unk0;
    /** 0x0BC */ func_801A3380_arg0 unkBC[32];
    /** 0x6BC */ func_801A3318_arg0 unk6BC[3];
    /** 0xE54 */ func_801A3204_arg0 unkE54[64];
    /** 0x1754 */ SVECTOR unk1754[26];
    /** 0x1824 */ u8 unk1824[2][0x10000];
} D_801A798C_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4084_arg0;

extern u8 D_801A453C[];
extern u8 D_801A4820[];
extern BattleSpriteAnim D_801A4930;
extern s32 D_801A4A68[];
extern s32 D_801A5FF0[];
extern EffectPoseModel D_801A6260;
extern EffectAnimSet *D_801A7918;
extern BattleEffectSlot *D_801A791C;
extern func_800B2A84_List D_801A7920;
extern func_800B2A84_List D_801A7930;
extern func_800B2A84_List D_801A7940;
extern func_800B2A84_List D_801A7950;
extern func_800B2A84_List D_801A7960;
extern func_801A4084_arg0 D_801A7970;
extern D_801A798C_Struct *D_801A7988;
extern D_801A798C_Struct D_801A798C;

s32 func_801A3204(func_801A3204_arg0 *arg0);
s32 func_801A3318(func_801A3318_arg0 *arg0);
s32 func_801A3380(func_801A3380_arg0 *arg0);
s32 func_801A34B8(func_801A34B8_arg0 *arg0);
s32 func_801A4084(func_801A4084_arg0 *arg0);

void func_801A3134(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A7918->anims->unk010; i++) {
        if (D_801A7918->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A7918->anims->parts[i]);
        }
    }
}

s32 func_801A3204(func_801A3204_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A7984;
    prim->anim = &D_801A4930;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 10) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

s32 func_801A3318(func_801A3318_arg0 *arg0) {
    func_801A2304_arg2 req;

    req.unk0 = arg0->unk10;
    req.unk8 = -0x80;
    req.unkC = D_801A7988->unk1754;
    return effectPoseWalk(arg0->unk18, func_801A2304, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3380(func_801A3380_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 level;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    CompMatrix(&D_800F02C8, &arg0->unk10, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->depth = rsin((arg0->unkC << 10) / 8);
    if (arg0->unkE < ONE) {
        prim->depth = ONE - ((arg0->unkE * (ONE - prim->depth)) >> 12);
    }
    prim->unk08.cv.r = prim->unk08.cv.g = 0;
    level = (ONE - prim->depth) >> 4;
    if (level >= 0x100) {
        level = 0xFF;
    }
    prim->flags = 0xF0;
    prim->dispatch = D_801A5FF0;
    prim->unk08.cv.b = level;
    prim->depth = prim->depth; // the original reads the depth again here
    D_801A7984 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7984);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC >= 8 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A34B8(func_801A34B8_arg0 *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR squares;
    MATRIX m;
    MATRIX screen;
    MATRIX heading;
    MATRIX roll;
    MATRIX spread;
    SVECTOR before;
    SVECTOR after;
    SVECTOR spot;
    SVECTOR *point;
    SVECTOR *from;
    SVECTOR *to;
    BattleEffectSlot *target;
    BattleEffectPrim *prim;
    func_801A3380_arg0 *trail;
    func_801A3318_arg0 *hit;
    func_801A3204_arg0 *spark;
    u32 time;
    u32 path;
    s32 segment;
    s32 weight;
    s32 span;
    s32 length;
    s32 speed;
    s32 angle;
    s32 i;
    s32 j;

    if (arg0->unkC == 11) {
        func_800B3960(D_801A791C, 0x18, 0x800, &arg0->unkA4);
        arg0->unkAC = arg0->unkA4;
        arg0->unk1C = 0x400;
    }
    time = arg0->unkC - 12;
    if (time < 15) {
        if (time == 0) {
            func_800B3960(D_801A791C, 0x18, 0x800, &arg0->unk9C);
            arg0->unk44[0] = arg0->unk9C;
            arg0->unk44[0].vz -= 500;
            arg0->unk44[1] = arg0->unk9C;
            point = &arg0->unk44[2];
            point->vx = arg0->unk14;
            point->vy = arg0->unk16 - 1000;
            point->vz = arg0->unk18;
            point++;
            for (i = 0; i < arg0->unkE; i++) {
                *point++ = arg0->unk2C[i];
            }
            point->vx = arg0->unk12;
            point->vy = arg0->unk16;
            point->vz = arg0->unk18;
            point++;
            point->vx = (arg0->unk12 + arg0->unk9C.vx) / 2;
            point->vy = arg0->unk16 - 1500;
            point->vz = (arg0->unk18 + arg0->unk9C.vz) / 2;
            point++;
            point[0] = arg0->unk9C;
            point[1] = arg0->unk9C;
        }
        segment = 0;
        weight = (time << 12) / 15 + 136;
    } else {
        time = arg0->unkC - 27;
        if (time < 27) {
            segment = 1;
            weight = (time << 12) / 8 + 256;
        }
        time = arg0->unkC - 35;
        if (time < 10) {
            path = ((time * arg0->unkE) << 12) / 10 + 204;
            segment = ((s32)path >> 12) + 2;
            weight = path & 0xFFF;
        } else {
            time = arg0->unkC - 45;
            if (time < 20) {
                path = (time << 13) / 20 + 204;
                segment = arg0->unkE + (((s32)path >> 12) + 2);
                weight = path & 0xFFF;
            }
        }
    }
    time = arg0->unkC - 12;
    if (time < 65) {
        arg0->unk1C += 77;
        // The curve between two points, with the ones before and after them giving its direction.
        from = &arg0->unk44[segment + 1];
        to = from + 1;
        squares.vx = from->vx - to->vx;
        squares.vy = from->vy - to->vy;
        squares.vz = from->vz - to->vz;
        gte_ldlvl(&squares);
        gte_SQR(0);
        gte_stlvnl(&squares);
        span = SquareRoot0(squares.vx + squares.vy + squares.vz);
        from = &arg0->unk44[segment];
        to = from + 1;
        before.vx = to->vx - from->vx;
        before.vy = to->vy - from->vy;
        before.vz = to->vz - from->vz;
        gte_ldsv(&before);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (length > 0) {
            before.vx = to->vx + before.vx * span / length;
            before.vy = to->vy + before.vy * span / length;
            before.vz = to->vz + before.vz * span / length;
            LoadAverageShort12(to, &before, ONE - weight, weight, &before);
        } else {
            before = *to;
        }
        from = &arg0->unk44[segment + 2];
        to = from + 1;
        after.vx = from->vx - to->vx;
        after.vy = from->vy - to->vy;
        after.vz = from->vz - to->vz;
        gte_ldsv(&after);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (length > 0) {
            after.vx = from->vx + after.vx * span / length;
            after.vy = from->vy + after.vy * span / length;
            after.vz = from->vz + after.vz * span / length;
            LoadAverageShort12(from, &after, weight, ONE - weight, &after);
        } else {
            after = *from;
        }
        LoadAverageShort12(&before, &after, ONE - weight, weight, &pos);
        if (arg0->unkA4.vx != pos.vx || arg0->unkA4.vy != pos.vy || arg0->unkA4.vz != pos.vz) {
            arg0->unkAC = arg0->unkA4;
        }
        arg0->unkA4 = pos;
        arg0->unk1A += 0x400;
        D_801A791C->unk07C &= ~2;
        dir.vx = arg0->unkAC.vx - pos.vx;
        dir.vy = 0;
        dir.vz = pos.vz - arg0->unkAC.vz;
        effectMatrixSetRotX(arg0->unk1A, &m);
        effectMatrixSetRotZ(arg0->unk1C, &roll);
        func_800B51F8(&dir, &heading);
        MulMatrix2(&roll, &m);
        MulMatrix2(&heading, &m);
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        CompMatrix(&D_800F02C8, &m, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        prim->flags = 0;
        prim->dispatch = D_801A4A68;
        D_801A7984 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7984);
        func_800B36B8(sizeof(BattleEffectPrim));
        trail = func_800B2A84(&D_801A7940, func_801A3380);
        if (trail != NULL) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    trail->unk10.m[i][j] = m.m[i][j];
                }
                trail->unk10.t[i] = m.t[i];
            }
            trail->unkC = 0;
            if (time < 16) {
                trail->unkE = time << 8;
            } else if (time < 50) {
                trail->unkE = ONE;
            } else {
                trail->unkE = (65 - time) << 8;
            }
        }
        if ((u32)(arg0->unkC - 35) < 10 && arg0->unk10 < arg0->unkE) {
            target = arg0->unk20[arg0->unk10];
            if (pos.vx < target->pos.vx) {
                hit = func_800B2A84(&D_801A7930, func_801A3318);
                func_801A3134(target);
                if (hit != NULL) {
                    hit->unkC = target;
                    func_800C6DEC(target, &hit->unk10);
                    effectPoseInit(&D_801A6260, hit->unk18, sizeof(hit->unk18));
                }
                func_800B51F8(&dir, &spread);
                pos.pad = 0;
                angle = 0;
                for (i = 0; i < 21; i++) {
                    spark = func_800B2A84(&D_801A7920, func_801A3204);
                    if (spark != NULL) {
                        spark->unkC = pos;
                        speed = (rand() & 0x3F) + 64;
                        spark->unk14.vx = rsin(angle) * speed / ONE;
                        spark->unk14.vy = rcos(angle) * speed / ONE;
                        spark->unk14.vz = (rand() & 0x3F) + 64;
                        ApplyMatrixSV(&spread, &spark->unk14, &spark->unk14);
                        spark->unk1C.vx = -spark->unk14.vx / 12;
                        spark->unk1C.vy = -spark->unk14.vy / 12;
                        spark->unk1C.vz = -spark->unk14.vz / 12;
                        angle += 195;
                    }
                }
                arg0->unk10++;
            }
        }
    }
    if (arg0->unkC == 12) {
        func_800C4764(D_801A4820, 0, 128);
    }
    if (arg0->unkC == 29) {
        point = &arg0->unk44[arg0->unkE + 5];
        func_800B3960(D_801A791C, 0x18, 0x800, &spot);
        point[0] = spot;
        point[1] = spot;
        point[1].vz -= 1000;
    }
    arg0->unkC++;
    if (arg0->unkC >= 64) {
        D_801A791C->unk07C |= 2;
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A34B8);
#endif

s32 func_801A4084(func_801A4084_arg0 *arg0) {
    func_801A34B8_arg0 *task;
    BattleEffectSlot *swap;
    s32 running;
    s32 balls;
    s32 rings;
    s32 i;
    s32 j;
    s16 x;
    s32 unused[4]; // the original reserves this stack space

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A7984 = D_801A7988->unk1824[0];
    } else {
        arg0->unk10 = 1;
        D_801A7984 = D_801A7988->unk1824[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A7950, &D_801A7988->unk0, sizeof(D_801A7988->unk0), 1);
            func_800B2A00(&D_801A7940, D_801A7988->unkBC, sizeof(D_801A7988->unkBC[0]), 32);
            func_800B2A00(&D_801A7930, D_801A7988->unk6BC, sizeof(D_801A7988->unk6BC[0]), 3);
            func_800B2A00(&D_801A7920, D_801A7988->unkE54, sizeof(D_801A7988->unkE54[0]), 64);
            task = func_800B2A84(&D_801A7950, func_801A34B8);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A34B8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = D_801A7918->anims->unk010;
                for (i = 0; i < task->unkE; i++) {
                    task->unk20[i] = &D_800EF2D0[D_801A7918->anims->parts[i].half[0].unk0];
                }
                for (i = 0; i < task->unkE - 1; i++) {
                    for (j = i + 1; j < task->unkE; j++) {
                        if (task->unk20[i]->pos.vx < task->unk20[j]->pos.vx) {
                            swap = task->unk20[i];
                            task->unk20[i] = task->unk20[j];
                            task->unk20[j] = swap;
                        }
                    }
                }
                task->unk12 = -1000;
                task->unk14 = 1000;
                task->unk16 = task->unk18 = 0;
                for (i = 0; i < task->unkE; i++) {
                    func_800C6DEC(task->unk20[i], &task->unk2C[i]);
                    task->unk16 += task->unk2C[i].vy;
                    task->unk18 += task->unk2C[i].vz;
                    x = task->unk2C[i].vx;
                    if (task->unk12 > x) {
                        task->unk12 = x;
                    }
                    if (task->unk14 < x) {
                        task->unk14 = x;
                    }
                }
                task->unk12 -= 1000;
                task->unk14 += 1000;
                task->unk16 /= task->unkE;
                task->unk18 = task->unk18 / task->unkE - 1000;
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A7950);
        balls = func_800B2B68(&D_801A7940);
        rings = func_800B2B68(&D_801A7930);
        func_800B2B68(&D_801A7920);
        if (arg0->unkF != 0 && running == 0 && balls == 0 && rings == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A446C(EffectAnimSet *arg0) {
    func_801A4084_arg0 *task;

    func_800BB084(&D_801A798C);
    D_801A7988 = &D_801A798C;
    D_801A7918 = arg0;
    D_801A791C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A7960, &D_801A7970, sizeof(D_801A7970), 1);
    task = func_800B2A84(&D_801A7960, func_801A4084);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A453C);
    return &D_801A7960;
}
