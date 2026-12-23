/**
 * @file effect_133_2EF0.c
 * @brief Hypnotize
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_133_2EF0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3720_arg0;

extern u8 D_801AECC8[];
extern func_800B2A84_List D_801AEED4;
extern u8 D_801AEF24[];
extern EffectAnimSet *D_801D7744;
extern BattleEffectSlot *D_801D7748;
extern func_801A3720_arg0 D_801D7754;
extern u8 *D_801D776C;

s32 func_801A3720(func_801A3720_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A2EF0);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A2FC4);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A306C);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A3188);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A3340);

INCLUDE_ASM("asm/ovl/effect_133/nonmatchings/effect_133_2EF0", func_801A3720);

func_800B2A84_List *func_801A3980(EffectAnimSet *arg0) {
    func_801A3720_arg0 *task;

    func_800BB084(D_801AEF24);
    D_801D776C = D_801AEF24;
    D_801D7744 = arg0;
    D_801D7748 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AEED4, &D_801D7754, sizeof(D_801D7754), 1);
    task = func_800B2A84(&D_801AEED4, func_801A3720);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AECC8);
    return &D_801AEED4;
}
