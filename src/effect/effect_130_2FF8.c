/**
 * @file effect_130_2FF8.c
 * @brief Eerie Sound Wave
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_130_2FF8.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A35BC_arg0;

extern u8 D_801A6954[];
extern func_800B2A84_List D_801A6A24;
extern u8 D_801A6A34[];
extern EffectAnimSet *D_801BEE54;
extern BattleEffectSlot *D_801BEE58;
extern func_801A35BC_arg0 D_801BEE64;
extern u8 *D_801BEE7C;

s32 func_801A35BC(func_801A35BC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130_2FF8", func_801A2FF8);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130_2FF8", func_801A30C8);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130_2FF8", func_801A319C);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130_2FF8", func_801A3344);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130_2FF8", func_801A35BC);

func_800B2A84_List *func_801A3894(EffectAnimSet *arg0) {
    func_801A35BC_arg0 *task;

    func_800BB084(D_801A6A34);
    D_801BEE7C = D_801A6A34;
    D_801BEE54 = arg0;
    D_801BEE58 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A6A24, &D_801BEE64, sizeof(D_801BEE64), 1);
    task = func_800B2A84(&D_801A6A24, func_801A35BC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6954);
    return &D_801A6A24;
}
