/**
 * @file effect_294_2FA0.c
 * @brief Antidote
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
#include "effect/effect_294_20E0.h"
#include "effect/effect_294_2FA0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[552];
} func_801A2FA0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3030_arg0;

typedef struct {
    /** 0x000 */ func_801A2FA0_arg0 unk0;
    /** 0x8B4 */ SVECTOR unk8B4[48];
    /** 0xA34 */ u8 unkA34[2][0x10000];
} D_801A5F14_Struct;

extern EffectPoseModel D_801A32AC;
extern u8 D_801A5DF8[];
extern EffectAnimSet *D_801A5ED0;
extern BattleEffectSlot *D_801A5ED4;
extern func_800B2A84_List D_801A5ED8;
extern func_800B2A84_List D_801A5EE8;
extern func_801A3030_arg0 D_801A5EF8;
extern D_801A5F14_Struct *D_801A5F10;
extern D_801A5F14_Struct D_801A5F14;

s32 func_801A2FA0(func_801A2FA0_arg0 *arg0);
s32 func_801A3030(func_801A3030_arg0 *arg0);

s32 func_801A2FA0(func_801A2FA0_arg0 *arg0) {
    func_801A2274_arg2 req;

    req.unk0 = arg0->unkC;
    req.unk8 = -0x80;
    req.unkC = D_801A5F10->unk8B4;
    if (effectPoseWalk(arg0->unk14, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801A5ED0->anims->parts);
        return 2;
    }
    return 0;
}

s32 func_801A3030(func_801A3030_arg0 *arg0) {
    func_801A2FA0_arg0 *task;
    BattleEffectSlot *target;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A5F0C = D_801A5F10->unkA34[0];
    } else {
        arg0->unk10 = 1;
        D_801A5F0C = D_801A5F10->unkA34[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A5ED8, &D_801A5F10->unk0, sizeof(D_801A5F10->unk0), 1);
            task = func_800B2A84(&D_801A5ED8, func_801A2FA0);
            target = &D_800EF2D0[D_801A5ED0->anims->parts->half[0].unk0];
            func_800C6DEC(target, &task->unkC);
            task->unkC.vy = target->unk024 + target->unk092 / 2;
            effectPoseInit(&D_801A32AC, task->unk14, sizeof(task->unk14));
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A5ED8);
        if (arg0->unkC == 1) {
            func_800C4764(D_801A5DF8, 0, 128);
        }
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A31E8(EffectAnimSet *arg0) {
    func_801A3030_arg0 *task;

    func_800BB084(&D_801A5F14);
    D_801A5F10 = &D_801A5F14;
    D_801A5ED0 = arg0;
    D_801A5ED4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A5EE8, &D_801A5EF8, sizeof(D_801A5EF8), 1);
    task = func_800B2A84(&D_801A5EE8, func_801A3030);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A5EE8;
}
