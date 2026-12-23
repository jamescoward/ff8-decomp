/**
 * @file effect_283_3AAC.c
 * @brief Magic Summon
 */
#include "common.h"
#include "effect/effect_283_3AAC.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AEA50_data;

extern D_801AEA50_data D_801AEA50;

extern D_801AEA50_data *D_801A962C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4B28_arg0;

extern func_801A4B28_arg0 D_801A95F4;

extern func_800B2A84_List D_801A95E4;

extern BattleEffectSlot *D_801A95D0;

extern EffectAnimSet *D_801A95CC;

extern u8 D_801A4DE8[];

s32 func_801A4B28(func_801A4B28_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A3AAC);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A4120);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A42E4);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A4574);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A4780);

INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A4B28);

func_800B2A84_List *func_801A4D18(EffectAnimSet *arg0) {
    func_801A4B28_arg0 *task;

    func_800BB084(&D_801AEA50);
    D_801A962C = &D_801AEA50;
    D_801A95CC = arg0;
    D_801A95D0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A95E4, &D_801A95F4, sizeof(D_801A95F4), 1);
    task = func_800B2A84(&D_801A95E4, func_801A4B28);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4DE8);
    return &D_801A95E4;
}
