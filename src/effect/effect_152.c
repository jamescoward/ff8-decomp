/**
 * @file effect_152.c
 * @brief Ultrasonic Waves
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

extern s32 D_801D4F44;

extern u8 *D_801D4F40;

extern func_800B2A84_List D_801D4F30;

extern func_800B2A84_List D_801D4110;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D4110_Node;

s32 func_801A2B6C(D_801D4110_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0888);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0D98);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A13A8);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A152C);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A1660);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A198C);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A1C70);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A1F98);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A22B0);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A25D8);

s32 func_801A2B6C(D_801D4110_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D4F40, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A2BC4(D_801D4110_Node *arg0) {
    D_801D4110_Node *task;
    s32 count;

    D_801D4F44 = (s32)((arg0->unkC & 1) ? D_801D4F40 + 0x8000 : D_801D4F40);
    count = func_800B2B68(&D_801D4F30);
    if (count == 0) {
        task = func_800B2A84(&D_801D4110, func_801A2B6C);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
