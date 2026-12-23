/**
 * @file effect_292_3038.c
 * @brief Soft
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
#include "effect/effect_292_20E0.h"
#include "effect/effect_292_3038.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[232];
} func_801A3038_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A30C8_arg0;

typedef struct {
    /** 0x000 */ func_801A3038_arg0 unk0;
    /** 0x3B4 */ SVECTOR unk3B4[101];
    /** 0x6DC */ u8 unk6DC[2][0x10000];
} D_801A5710_Struct;

extern EffectPoseModel D_801A3344;
extern u8 D_801A55F4[];
extern EffectAnimSet *D_801A56CC;
extern BattleEffectSlot *D_801A56D0;
extern func_800B2A84_List D_801A56D4;
extern func_800B2A84_List D_801A56E4;
extern func_801A30C8_arg0 D_801A56F4;
extern D_801A5710_Struct *D_801A570C;
extern D_801A5710_Struct D_801A5710;

s32 func_801A3038(func_801A3038_arg0 *arg0);
s32 func_801A30C8(func_801A30C8_arg0 *arg0);

s32 func_801A3038(func_801A3038_arg0 *arg0) {
    func_801A2274_arg2 req;

    req.unk0 = arg0->unkC;
    req.unk8 = -0x80;
    req.unkC = D_801A570C->unk3B4;
    if (effectPoseWalk(arg0->unk14, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801A56CC->anims->parts);
        return 2;
    }
    return 0;
}

s32 func_801A30C8(func_801A30C8_arg0 *arg0) {
    func_801A3038_arg0 *task;
    BattleEffectSlot *target;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A5708 = D_801A570C->unk6DC[0];
    } else {
        arg0->unk10 = 1;
        D_801A5708 = D_801A570C->unk6DC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A56D4, &D_801A570C->unk0, sizeof(D_801A570C->unk0), 1);
            task = func_800B2A84(&D_801A56D4, func_801A3038);
            target = &D_800EF2D0[D_801A56CC->anims->parts->half[0].unk0];
            func_800C6DEC(target, &task->unkC);
            task->unkC.vy = target->unk024 + target->unk092 / 2;
            effectPoseInit(&D_801A3344, task->unk14, sizeof(task->unk14));
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A56D4);
        if (arg0->unkC == 1) {
            func_800C4764(D_801A55F4, 0, 128);
        }
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3280(EffectAnimSet *arg0) {
    func_801A30C8_arg0 *task;

    func_800BB084(&D_801A5710);
    D_801A570C = &D_801A5710;
    D_801A56CC = arg0;
    D_801A56D0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A56E4, &D_801A56F4, sizeof(D_801A56F4), 1);
    task = func_800B2A84(&D_801A56E4, func_801A30C8);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A56E4;
}
