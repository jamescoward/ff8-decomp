/**
 * @file effect_272_45A4.c
 * @brief LV Down
 */
#include "common.h"
#include "effect/effect_272_45A4.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A9F00_data;

extern D_801A9F00_data *D_801CA420;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4968_arg0;

extern func_801A4968_arg0 D_801CA40C;

extern BattleEffectSlot *D_801CA404;

extern EffectAnimSet *D_801CA400;

extern D_801A9F00_data D_801A9F00;

extern func_800B2A84_List D_801A9EF0;

extern u8 D_801A9530[];

s32 func_801A4968(func_801A4968_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_45A4", func_801A45A4);

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_45A4", func_801A47B4);

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_45A4", func_801A4874);

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_45A4", func_801A4968);

func_800B2A84_List *func_801A4BAC(EffectAnimSet *arg0) {
    func_801A4968_arg0 *task;

    func_800BB084(&D_801A9F00);
    D_801CA420 = &D_801A9F00;
    D_801CA400 = arg0;
    D_801CA404 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9EF0, &D_801CA40C, sizeof(D_801CA40C), 1);
    task = func_800B2A84(&D_801A9EF0, func_801A4968);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A9530);
    return &D_801A9EF0;
}
