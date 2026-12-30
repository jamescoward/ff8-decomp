/**
 * @file effect_304_3080.c
 * @brief Boomerang Sword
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
#include "effect/effect_304_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/rot.h"
#include "effect/effect_304_3080.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3150_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[115];
} func_801A3264_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A32CC_arg0;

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
    /** 0x44 */ SVECTOR unk44[9];
    /** 0x8C */ SVECTOR unk8C;
    /** 0x94 */ SVECTOR unk94;
    /** 0x9C */ SVECTOR unk9C;
    /** 0xA4 */ u8 padA4[0x8];
} func_801A3404_arg0;

typedef struct {
    /** 0x000 */ func_801A3404_arg0 unk0;
    /** 0x0AC */ func_801A32CC_arg0 unkAC[32];
    /** 0x6AC */ func_801A3264_arg0 unk6AC[3];
    /** 0xC58 */ func_801A3150_arg0 unkC58[64];
    /** 0x1558 */ SVECTOR unk1558[51];
    /** 0x16F0 */ u8 unk16F0[2][0x10000];
} D_801A7078_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3EE0_arg0;

extern BattleSpriteAnim D_801A4398;
extern s32 D_801A44E4[];
extern s32 D_801A4D00[];
extern EffectPoseModel D_801A4ED8;
extern u8 D_801A6D14[];
extern u8 D_801A6EC4[];
extern func_800B2A84_List D_801A7028;
extern func_800B2A84_List D_801A7038;
extern func_800B2A84_List D_801A7048;
extern func_800B2A84_List D_801A7058;
extern func_800B2A84_List D_801A7068;
extern D_801A7078_Struct D_801A7078;
extern EffectAnimSet *D_801D0898;
extern BattleEffectSlot *D_801D089C;
extern func_801A3EE0_arg0 D_801D08A8;
extern D_801A7078_Struct *D_801D08C0;

s32 func_801A3150(func_801A3150_arg0 *arg0);
s32 func_801A3264(func_801A3264_arg0 *arg0);
s32 func_801A32CC(func_801A32CC_arg0 *arg0);
s32 func_801A3404(func_801A3404_arg0 *arg0);
s32 func_801A3EE0(func_801A3EE0_arg0 *arg0);

void func_801A3080(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801D0898->anims->unk010; i++) {
        if (D_801D0898->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801D0898->anims->parts[i]);
        }
    }
}

s32 func_801A3150(func_801A3150_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D08BC;
    prim->anim = &D_801A4398;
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

s32 func_801A3264(func_801A3264_arg0 *arg0) {
    func_801A2274_arg2 req;

    req.unk0 = arg0->unk10;
    req.unk8 = -0x80;
    req.unkC = D_801D08C0->unk1558;
    return effectPoseWalk(arg0->unk18, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A32CC(func_801A32CC_arg0 *arg0) {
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
    prim->flags = 0xC0;
    prim->dispatch = D_801A4D00;
    prim->unk08.cv.b = level;
    prim->depth = prim->depth; // the original reads the depth again here
    D_801D08BC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D08BC);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC >= 8 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A3404(func_801A3404_arg0 *arg0) {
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
    SVECTOR offset;
    SVECTOR *point;
    BattleEffectSlot *target;
    BattleEffectPrim *prim;
    func_801A32CC_arg0 *trail;
    func_801A3264_arg0 *hit;
    func_801A3150_arg0 *spark;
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

    if (arg0->unkC == 4) {
        func_800B3960(D_801D089C, 0x17, 0, &arg0->unk94);
        arg0->unk9C = arg0->unk94;
    }
    time = arg0->unkC - 5;
    if (time < 20) {
        if (time == 0) {
            func_800B3960(D_801D089C, 0x17, 0, &arg0->unk8C);
            arg0->unk44[0] = arg0->unk8C;
            arg0->unk44[1] = arg0->unk8C;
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
            point->vx = arg0->unk12 - 1000;
            point->vy = arg0->unk16 - 3000;
            point->vz = arg0->unk18;
            point++;
            point->vx = arg0->unk12 - 1000;
            point->vy = arg0->unk16 - 3000;
            point->vz = arg0->unk18;
        }
        segment = 0;
        arg0->unk1C += 51;
        weight = (time << 12) / 20 + 102;
    } else if (time = arg0->unkC - 25, time < 15) {
        arg0->unk1C = 0x400;
        path = ((time * (arg0->unkE + 1)) << 12) / 15 + 136;
        segment = (path >> 12) + 1;
        weight = path & 0xFFF;
    } else if (time = arg0->unkC - 40, time < 20) {
        segment = arg0->unkE + 2;
        arg0->unk1C -= 51;
        weight = (time << 12) / 20 + 102;
    }
    time = arg0->unkC - 5;
    if (time < 60) {
        // The curve between two points, with the ones before and after them giving its direction.
        point = &arg0->unk44[segment];
        squares.vx = point[1].vx - point[2].vx;
        squares.vy = point[1].vy - point[2].vy;
        squares.vz = point[1].vz - point[2].vz;
        gte_ldlvl(&squares);
        gte_SQR(0);
        gte_stlvnl(&squares);
        span = SquareRoot0(squares.vx + squares.vy + squares.vz);
        before.vx = point[1].vx - point[0].vx;
        before.vy = point[1].vy - point[0].vy;
        before.vz = point[1].vz - point[0].vz;
        gte_ldsv(&before);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (length > 0) {
            before.vx = point[1].vx + before.vx * span / length;
            before.vy = point[1].vy + before.vy * span / length;
            before.vz = point[1].vz + before.vz * span / length;
            LoadAverageShort12(&point[1], &before, ONE - weight, weight, &before);
        } else {
            before = point[1];
        }
        after.vx = point[2].vx - point[3].vx;
        after.vy = point[2].vy - point[3].vy;
        after.vz = point[2].vz - point[3].vz;
        gte_ldsv(&after);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (length > 0) {
            after.vx = point[2].vx + after.vx * span / length;
            after.vy = point[2].vy + after.vy * span / length;
            after.vz = point[2].vz + after.vz * span / length;
            LoadAverageShort12(&point[2], &after, weight, ONE - weight, &after);
        } else {
            after = point[2];
        }
        LoadAverageShort12(&before, &after, ONE - weight, weight, &pos);
        if (arg0->unk94.vx != pos.vx || arg0->unk94.vy != pos.vy || arg0->unk94.vz != pos.vz) {
            arg0->unk9C = arg0->unk94;
        }
        arg0->unk94 = pos;
        arg0->unk1A += 0x400;
        D_801D089C->unk07C &= ~2;
        dir.vx = arg0->unk9C.vx - pos.vx;
        dir.vy = 0;
        dir.vz = pos.vz - arg0->unk9C.vz;
        effectMatrixSetRotX(arg0->unk1A, &m);
        effectMatrixSetRotZ(arg0->unk1C, &roll);
        func_800B51F8(&dir, &heading);
        MulMatrix2(&roll, &m);
        MulMatrix2(&heading, &m);
        offset.vx = offset.vy = 0;
        offset.vz = 160;
        ApplyMatrix(&m, &offset, (VECTOR *)m.t);
        m.t[0] += pos.vx;
        m.t[1] += pos.vy;
        m.t[2] += pos.vz;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        CompMatrix(&D_800F02C8, &m, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        prim->flags = 0;
        prim->dispatch = D_801A44E4;
        D_801D08BC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D08BC);
        func_800B36B8(sizeof(BattleEffectPrim));
        trail = func_800B2A84(&D_801A7048, func_801A32CC);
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
            } else if (time < 45) {
                trail->unkE = ONE;
            } else {
                trail->unkE = (60 - time) << 8;
            }
        }
        if ((u32)(arg0->unkC - 25) < 15 && arg0->unk10 < arg0->unkE) {
            target = arg0->unk20[arg0->unk10];
            if (pos.vx < target->pos.vx) {
                hit = func_800B2A84(&D_801A7038, func_801A3264);
                func_801A3080(target);
                if (hit != NULL) {
                    hit->unkC = target;
                    func_800C6DEC(target, &hit->unk10);
                    effectPoseInit(&D_801A4ED8, hit->unk18, sizeof(hit->unk18));
                }
                func_800B51F8(&dir, &spread);
                pos.pad = 0;
                angle = 0;
                for (i = 0; i < 21; i++) {
                    spark = func_800B2A84(&D_801A7028, func_801A3150);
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
    if (arg0->unkC == 5) {
        func_800C4764(D_801A6D14, 0, 128);
    }
    arg0->unkC++;
    return arg0->unkC >= 59 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A3404);
#endif

s32 func_801A3EE0(func_801A3EE0_arg0 *arg0) {
    func_801A3404_arg0 *task;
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
        D_801D08BC = D_801D08C0->unk16F0[0];
    } else {
        arg0->unk10 = 1;
        D_801D08BC = D_801D08C0->unk16F0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A7058, &D_801D08C0->unk0, sizeof(D_801D08C0->unk0), 1);
            func_800B2A00(&D_801A7048, D_801D08C0->unkAC, sizeof(D_801D08C0->unkAC[0]), 32);
            func_800B2A00(&D_801A7038, D_801D08C0->unk6AC, sizeof(D_801D08C0->unk6AC[0]), 3);
            func_800B2A00(&D_801A7028, D_801D08C0->unkC58, sizeof(D_801D08C0->unkC58[0]), 64);
            task = func_800B2A84(&D_801A7058, func_801A3404);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3404_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = D_801D0898->anims->unk010;
                for (i = 0; i < task->unkE; i++) {
                    task->unk20[i] = &D_800EF2D0[D_801D0898->anims->parts[i].half[0].unk0];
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
                task->unk12 -= 500;
                task->unk14 += 500;
                task->unk16 /= task->unkE;
                task->unk18 = task->unk18 / task->unkE - 1000;
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A7058);
        balls = func_800B2B68(&D_801A7048);
        rings = func_800B2B68(&D_801A7038);
        func_800B2B68(&D_801A7028);
        if (arg0->unkF != 0 && running == 0 && balls == 0 && rings == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A42C8(EffectAnimSet *arg0) {
    func_801A3EE0_arg0 *task;

    func_800BB084(&D_801A7078);
    D_801D08C0 = &D_801A7078;
    D_801D0898 = arg0;
    D_801D089C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A7068, &D_801D08A8, sizeof(D_801D08A8), 1);
    task = func_800B2A84(&D_801A7068, func_801A3EE0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6EC4);
    return &D_801A7068;
}
