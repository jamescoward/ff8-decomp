/**
 * @file effect_295_3224.c
 * @brief Echo Screen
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
#include "effect/effect_295_20E0.h"
#include "effect/effect_295_3224.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[627];
} func_801A3224_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A32B4_arg0;

typedef struct {
    /** 0x000 */ func_801A3224_arg0 unk0;
    /** 0x9E0 */ u8 unk9E0[2][0x10000];
} D_801A67D8_Struct;

extern EffectPoseModel D_801A3514;
extern u8 D_801A6694[];
extern EffectAnimSet *D_801A6774;
extern BattleEffectSlot *D_801A6778;
extern func_800B2A84_List D_801A677C;
extern func_800B2A84_List D_801A678C;
extern func_801A32B4_arg0 D_801A679C;
extern D_801A67D8_Struct *D_801A67B4;
extern D_801A67D8_Struct D_801A67D8;

s32 func_801A3224(func_801A3224_arg0 *arg0);
s32 func_801A32B4(func_801A32B4_arg0 *arg0);

s32 func_801A3224(func_801A3224_arg0 *arg0) {
    func_801A2398_arg2 req;

    req.unk0 = arg0->unkC;
    req.unk8 = -0x80;
    // This effect has no list of vertices of its own; the address is where its primitives start.
    req.unkC = (SVECTOR *)D_801A67B4->unk9E0[0];
    if (effectPoseWalk(arg0->unk14, func_801A2398, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801A6774->anims->parts);
        return 2;
    }
    return 0;
}

s32 func_801A32B4(func_801A32B4_arg0 *arg0) {
    func_801A3224_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A67B0 = D_801A67B4->unk9E0[0];
    } else {
        arg0->unk10 = 1;
        D_801A67B0 = D_801A67B4->unk9E0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A677C, &D_801A67B4->unk0, sizeof(D_801A67B4->unk0), 1);
            task = func_800B2A84(&D_801A677C, func_801A3224);
            func_800C6DEC(&D_800EF2D0[D_801A6774->anims->parts->half[0].unk0], &task->unkC);
            effectPoseInit(&D_801A3514, task->unk14, sizeof(task->unk14));
        }
    }
    if (arg0->unkF != 0) {
        func_801A20E0(&D_800F02C8, &D_801A67B8);
        running = func_800B2B68(&D_801A677C);
        if (arg0->unkC == 1) {
            func_800C4764(D_801A6694, 0, 128);
        }
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3450(EffectAnimSet *arg0) {
    func_801A32B4_arg0 *task;

    func_800BB084(&D_801A67D8);
    D_801A67B4 = &D_801A67D8;
    D_801A6774 = arg0;
    D_801A6778 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A678C, &D_801A679C, sizeof(D_801A679C), 1);
    task = func_800B2A84(&D_801A678C, func_801A32B4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A678C;
}
