/**
 * @file effect_309_3058.c
 * @brief Hero-trial/Hero
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/pose.h"
#include "effect/effect_309_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect/effect_309_3058.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A3058_arg0_Unk10;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ func_801A3058_arg0_Unk10 unk10[16];
    /** 0x110 */ SVECTOR unk110;
    /** 0x118 */ s32 unk118[79];
    /** 0x254 */ s32 unk254[2][47];
} func_801A3058_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectPrimBuild unk20;
    /** 0x78 */ VECTOR unk78;
} func_801A3058_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3408_arg0;

typedef struct {
    /** 0x000 */ func_801A3058_arg0 unk0;
    /** 0x3CC */ u8 unk3CC[2][0x10000];
} D_801A4BD0_Struct;

extern EffectPoseModel D_801A3724;
extern EffectPoseModel D_801A3FAC;
extern s32 D_801A4768[];
extern u8 D_801A4A20[];
extern EffectAnimSet *D_801A4B8C;
extern BattleEffectSlot *D_801A4B90;
extern func_800B2A84_List D_801A4B94;
extern func_800B2A84_List D_801A4BA4;
extern func_801A3408_arg0 D_801A4BB4;
extern D_801A4BD0_Struct *D_801A4BCC;
extern D_801A4BD0_Struct D_801A4BD0;

s32 func_801A3058(func_801A3058_arg0 *arg0);
s32 func_801A3408(func_801A3408_arg0 *arg0);

s32 func_801A3058(func_801A3058_arg0 *arg0) {
    func_801A21E4_arg2 req;
    func_801A3058_scratch *work;
    func_801A3058_arg0_Unk10 *shard;
    u32 time;
    s32 level;
    s32 angle;
    s32 radius;
    s32 i;
    s32 j; // the match needs a second counter

    time = arg0->unkC;
    if (time < 18) {
        radius = (time << 12) / 18;
        // The match needs the unsigned shift written with a mask.
        angle = (radius >> 1) & 0x7FFFFFFF;
        radius = (ONE - radius) * arg0->unkE / ONE;
        for (i = 0; i < 2; i++) {
            req.unk0.vx = arg0->unk110.vx + radius * rsin(angle) / ONE;
            req.unk0.vz = arg0->unk110.vz + radius * rcos(angle) / ONE;
            req.unk0.vy = arg0->unk110.vy;
            req.unk18 = 0;
            req.unk1C = (SVECTOR *)D_801A4BCC->unk3CC;
            req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
            effectPoseWalk(arg0->unk254[i], func_801A21E4, (EffectDrawRequest *)&req);
            angle += 0x800;
        }
    }
    time = arg0->unkC;
    if (time < 40) {
        req.unk0 = arg0->unk110;
        req.unk18 = -arg0->unkE / 8;
        req.unk1C = (SVECTOR *)D_801A4BCC->unk3CC;
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
        effectPoseWalk(arg0->unk118, func_801A21E4, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 16;
    if (time < 20) {
        level = (time << 12) / 20; // never used, but the match needs it
        work = func_800B3698(sizeof(func_801A3058_scratch));
        work->unk20.stream = D_801A4768;
        *(s32 *)&work->unk20.color = 0;
        if (time < 6) {
            work->unk20.depth = ONE - (time << 12) / 5;
        } else {
            work->unk20.depth = ((time - 5) << 12) / 15;
        }
        work->unk20.flags =
            EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        work->unk20.unk018 = -arg0->unkE / 8;
        for (j = 0; j < 16; j++) {
            shard = &arg0->unk10[j];
            RotMatrix(&shard->unk0, &work->unk0);
            work->unk78.vx = work->unk78.vy = work->unk78.vz = arg0->unkE;
            ScaleMatrix(&work->unk0, &work->unk78);
            work->unk0.t[0] = arg0->unk110.vx;
            work->unk0.t[1] = arg0->unk110.vy;
            work->unk0.t[2] = arg0->unk110.vz;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            D_801A4BC8 = func_801A1C88(&work->unk20, D_800FA5E8->ot, 2, D_801A4BC8);
            shard->unk0.vx += shard->unk8.vx;
            shard->unk0.vy += shard->unk8.vy;
            shard->unk0.vz += shard->unk8.vz;
        }
        func_800B36B8(sizeof(func_801A3058_scratch));
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A4A20, 0, 128);
    }
    if (arg0->unkC == 32) {
        func_800BFE1C(D_801A4B8C->anims->parts);
    }
    arg0->unkC++;
    return arg0->unkC >= 40 ? 2 : 0;
}

s32 func_801A3408(func_801A3408_arg0 *arg0) {
    func_801A3058_arg0 *task;
    func_801A3058_arg0_Unk10 *shard;
    BattleEffectSlot *target;
    s32 running;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A4BC8 = D_801A4BCC->unk3CC[0];
    } else {
        arg0->unk10 = 1;
        D_801A4BC8 = D_801A4BCC->unk3CC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A4B94, &D_801A4BCC->unk0, sizeof(D_801A4BCC->unk0), 1);
            task = func_800B2A84(&D_801A4B94, func_801A3058);
            task->unkC = 0;
            target = &D_800EF2D0[D_801A4B8C->anims->parts->half[0].unk0];
            task->unkE = (target->unk026 >> 1) + 0x400;
            func_800C6DEC(target, &task->unk110);
            task->unk110.vy = target->unk024 + target->unk092 / 2 + target->unk092 / 8;
            effectPoseInit(&D_801A3724, task->unk118, sizeof(task->unk118));
            effectPoseInit(&D_801A3FAC, task->unk254[0], sizeof(task->unk254[0]));
            effectPoseInit(&D_801A3FAC, task->unk254[1], sizeof(task->unk254[1]));
            for (i = 0; i < 16; i++) {
                shard = &task->unk10[i];
                shard->unk0.vx = 0;
                shard->unk0.vy = (rand() & 0x7FF) - 0x400;
                shard->unk0.vz = i << 8;
                shard->unk8.vx = 0;
                shard->unk8.vy = (rand() & 0x3F) - 32;
                shard->unk8.vz = (rand() & 0x3F) - 32;
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A4B94);
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3660(EffectAnimSet *arg0) {
    func_801A3408_arg0 *task;

    func_800BB084(&D_801A4BD0);
    D_801A4BCC = &D_801A4BD0;
    D_801A4B8C = arg0;
    D_801A4B90 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4BA4, &D_801A4BB4, sizeof(D_801A4BB4), 1);
    task = func_800B2A84(&D_801A4BA4, func_801A3408);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A4BA4;
}
