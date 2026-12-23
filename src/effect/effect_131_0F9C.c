/**
 * @file effect_131_0F9C.c
 * @brief Bad Breath
 */
#include "common.h"
#include "effect/effect_131_0F9C.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AA598_data;

extern D_801AA598_data *D_801DB530;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A273C_arg0;

extern func_801A273C_arg0 D_801DB4D0;

extern BattleEffectSlot *D_801DB4C4;

extern EffectAnimSet *D_801DB4C0;

extern D_801AA598_data D_801AA598;

extern func_800B2A84_List D_801A6584;

extern u8 D_801A6274[];

s32 func_801A273C(func_801A273C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A0F9C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A14AC);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1AB4);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1B30);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1BF0);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1E38);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1F1C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1FD8);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A208C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A2608);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A268C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A273C);

func_800B2A84_List *func_801A2A48(EffectAnimSet *arg0) {
    func_801A273C_arg0 *task;

    func_800BB084(&D_801AA598);
    D_801DB530 = &D_801AA598;
    D_801DB4C0 = arg0;
    D_801DB4C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A6584, &D_801DB4D0, sizeof(D_801DB4D0), 1);
    task = func_800B2A84(&D_801A6584, func_801A273C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6274);
    return &D_801A6584;
}
