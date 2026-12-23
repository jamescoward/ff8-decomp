/**
 * @file effect_134_2F48.c
 * @brief Beam Laser
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object14.h"
#include "effect/effect_134_2F48.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3A6C_arg0;

extern u8 D_801A977C[];
extern func_800B2A84_List D_801A98E4;
extern u8 D_801A98F4[];
extern EffectAnimSet *D_801D2514;
extern BattleEffectSlot *D_801D2518;
extern func_801A3A6C_arg0 D_801D2524;
extern s32 D_801D253C;
extern u8 *D_801D2540;

s32 func_801A3A6C(func_801A3A6C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A2F48);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A2FB0);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A3088);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A3130);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A32AC);

INCLUDE_ASM("asm/ovl/effect_134/nonmatchings/effect_134_2F48", func_801A3A6C);

func_800B2A84_List *func_801A3DB0(EffectAnimSet *arg0) {
    func_801A3A6C_arg0 *task;

    func_800BB084(D_801A98F4);
    D_801D2540 = D_801A98F4;
    D_801D2514 = arg0;
    D_801D2518 = &D_800EF2D0[arg0->slot];
    D_801D253C = D_801D2518->flags;
    D_801D2518->flags |= BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801A98E4, &D_801D2524, sizeof(D_801D2524), 1);
    task = func_800B2A84(&D_801A98E4, func_801A3A6C);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A977C);
    return &D_801A98E4;
}
