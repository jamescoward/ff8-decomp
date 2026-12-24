/**
 * @file effect_227_3080.c
 * @brief Ultimecia First Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_227_3080.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A4120_arg0;

extern u8 D_801A46A0[];
extern EffectAnimSet *D_801A941C;
extern BattleEffectSlot *D_801A9420;
extern func_800B2A84_List D_801A9444;
extern func_801A4120_arg0 D_801A9454;
extern u8 *D_801A9474;
extern u8 D_801A9478[];

s32 func_801A4120(func_801A4120_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3080);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A30B8);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3530);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3708);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3788);

void func_801A3808(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A9420->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A9420->unk060);
    CompMatrix(&D_801A9420->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A38FC);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A39C0);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3BC4);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A4120);

func_800B2A84_List *func_801A42CC(EffectAnimSet *arg0) {
    func_801A4120_arg0 *task;

    func_800BB084(D_801A9478);
    D_801A9474 = D_801A9478;
    D_801A941C = arg0;
    D_801A9420 = &D_800EF2D0[arg0->slot];
    D_801A9420->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A9444, &D_801A9454, sizeof(D_801A9454), 1);
    task = func_800B2A84(&D_801A9444, func_801A4120);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    func_800C3BE0(D_801A46A0);
    return &D_801A9444;
}
