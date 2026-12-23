/**
 * @file effect_115_2F44.c
 * @brief Float
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_115_2F44.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3188_arg0;

extern u8 D_801A75BC[];
extern func_800B2A84_List D_801A8110;
extern u8 D_801A8128[];
extern EffectAnimSet *D_801D9280;
extern func_801A3188_arg0 D_801D9290;
extern u8 *D_801D92A8;

s32 func_801A3188(func_801A3188_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_115/nonmatchings/effect_115_2F44", func_801A2F44);

INCLUDE_ASM("asm/ovl/effect_115/nonmatchings/effect_115_2F44", func_801A3188);

func_800B2A84_List *func_801A335C(EffectAnimSet *arg0) {
    func_801A3188_arg0 *task;

    D_801D92A8 = D_801A8128;
    D_801D9280 = arg0;
    func_800B2A00(&D_801A8110, &D_801D9290, sizeof(D_801D9290), 1);
    task = func_800B2A84(&D_801A8110, func_801A3188);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A75BC);
        func_800BB084(D_801A8128);
    }
    return &D_801A8110;
}
