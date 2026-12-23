/**
 * @file effect_128_1268.c
 * @brief Gastric Juice
 */
#include "common.h"
#include "effect/effect_128_1268.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A8C8C_data;

extern D_801A8C8C_data *D_801D16D0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A30A0_arg0;

extern func_801A30A0_arg0 D_801D16BC;

extern BattleEffectSlot *D_801D16B4;

extern EffectAnimSet *D_801D16B0;

extern D_801A8C8C_data D_801A8C8C;

extern func_800B2A84_List D_801A8C7C;

extern u8 D_801A49A0[];

s32 func_801A30A0(func_801A30A0_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1268);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A179C);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A19F4);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1B74);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1BF8);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1D60);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1E38);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1F48);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1FFC);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A20AC);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2188);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2270);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A22EC);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2500);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A26FC);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2A8C);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A30A0);

func_800B2A84_List *func_801A3354(EffectAnimSet *arg0) {
    func_801A30A0_arg0 *task;

    func_800BB084(&D_801A8C8C);
    D_801D16D0 = &D_801A8C8C;
    D_801D16B0 = arg0;
    D_801D16B4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C7C, &D_801D16BC, sizeof(D_801D16BC), 1);
    task = func_800B2A84(&D_801A8C7C, func_801A30A0);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A49A0);
    return &D_801A8C7C;
}
