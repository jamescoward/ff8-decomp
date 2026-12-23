/**
 * @file effect_302_3008.c
 * @brief Snipe Laser
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_302_3008.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3BFC_arg0;

extern u8 D_801AB664[];
extern func_800B2A84_List D_801ABA30;
extern u8 D_801ABA50[];
extern EffectAnimSet *D_801D4670;
extern BattleEffectSlot *D_801D4674;
extern func_801A3BFC_arg0 D_801D4680;
extern u8 *D_801D4698;

s32 func_801A3BFC(func_801A3BFC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3008);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3070);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3190);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3238);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3398);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A346C);

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A3BFC);

func_800B2A84_List *func_801A3EF0(EffectAnimSet *arg0) {
    func_801A3BFC_arg0 *task;

    func_800BB084(D_801ABA50);
    D_801D4698 = D_801ABA50;
    D_801D4670 = arg0;
    D_801D4674 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABA30, &D_801D4680, sizeof(D_801D4680), 1);
    task = func_800B2A84(&D_801ABA30, func_801A3BFC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB664);
    return &D_801ABA30;
}
