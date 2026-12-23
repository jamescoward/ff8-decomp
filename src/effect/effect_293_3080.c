/**
 * @file effect_293_3080.c
 * @brief Eye Drops
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object11.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_293_20E0.h"
#include "effect/effect_293_3080.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[308];
} func_801A3080_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3110_arg0;

typedef struct {
    /** 0x000 */ func_801A3080_arg0 unk0;
    /** 0x4E4 */ u8 unk4E4[2][0x10000];
} D_801A4DF4_Struct;

extern EffectPoseModel D_801A335C;
extern u8 D_801A4CE0[];
extern EffectAnimSet *D_801A4DB0;
extern BattleEffectSlot *D_801A4DB4;
extern func_800B2A84_List D_801A4DB8;
extern func_800B2A84_List D_801A4DC8;
extern func_801A3110_arg0 D_801A4DD8;
extern D_801A4DF4_Struct *D_801A4DF0;
extern D_801A4DF4_Struct D_801A4DF4;

s32 func_801A3080(func_801A3080_arg0 *arg0);
s32 func_801A3110(func_801A3110_arg0 *arg0);

s32 func_801A3080(func_801A3080_arg0 *arg0) {
    func_801A2274_arg2 req;

    req.unk0 = arg0->unkC;
    req.unk8 = -0x80;
    // This effect has no list of vertices of its own; the address is where its primitives start.
    req.unkC = (SVECTOR *)D_801A4DF0->unk4E4[0];
    if (effectPoseWalk(arg0->unk14, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801A4DB0->anims->parts);
        return 2;
    }
    return 0;
}

s32 func_801A3110(func_801A3110_arg0 *arg0) {
    func_801A3080_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A4DEC = D_801A4DF0->unk4E4[0];
    } else {
        arg0->unk10 = 1;
        D_801A4DEC = D_801A4DF0->unk4E4[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A4DB8, &D_801A4DF0->unk0, sizeof(D_801A4DF0->unk0), 1);
            task = func_800B2A84(&D_801A4DB8, func_801A3080);
            func_800B3960(&D_800EF2D0[D_801A4DB0->anims->parts->half[0].unk0], EFFECT_SKELETON_UNK_F0, 0, &task->unkC);
            effectPoseInit(&D_801A335C, task->unk14, sizeof(task->unk14));
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A4DB8);
        if (arg0->unkC == 1) {
            func_800C4764(D_801A4CE0, 0, 128);
        }
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3298(EffectAnimSet *arg0) {
    func_801A3110_arg0 *task;

    func_800BB084(&D_801A4DF4);
    D_801A4DF0 = &D_801A4DF4;
    D_801A4DB0 = arg0;
    D_801A4DB4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4DC8, &D_801A4DD8, sizeof(D_801A4DD8), 1);
    task = func_800B2A84(&D_801A4DC8, func_801A3110);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A4DC8;
}
