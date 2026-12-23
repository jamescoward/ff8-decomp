/**
 * @file effect_129_2FF8.c
 * @brief Breath
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_129_2FF8.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6930_arg0;

extern u8 D_801AC884[];
extern func_800B2A84_List D_801ACB68;
extern u8 D_801B5928[];
extern EffectAnimSet *D_801DE54C;
extern BattleEffectSlot *D_801DE550;
extern func_801A6930_arg0 D_801DE558;
extern u8 *D_801DE5B8;

s32 func_801A6930(func_801A6930_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A2FF8);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A3600);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A3638);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A36EC);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A38CC);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A391C);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A3B30);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A3EF0);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4140);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A422C);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4260);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4474);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A46BC);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4A64);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4D10);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5328);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5440);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5658);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5930);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5C30);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5DC8);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5E98);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5FC0);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A60A4);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A682C);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A68B0);

INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A6930);

func_800B2A84_List *func_801A6EA8(EffectAnimSet *arg0) {
    func_801A6930_arg0 *task;

    func_800BB084(D_801B5928);
    D_801DE5B8 = D_801B5928;
    D_801DE54C = arg0;
    D_801DE550 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ACB68, &D_801DE558, sizeof(D_801DE558), 1);
    task = func_800B2A84(&D_801ACB68, func_801A6930);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC884);
    return &D_801ACB68;
}
