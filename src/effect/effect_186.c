/**
 * @file effect_186.c
 * @brief Blaster
 */
#include "common.h"
#include "effect.h"

extern s32 D_801DE7D4;

extern func_800B2A84_List D_801DE7C0;

extern func_800B2A84_List D_801DD9A0;

extern u8 *D_801DE7D0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801DD9A0_Node;

static s32 func_801A207C(D_801DD9A0_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0240);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0400);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0544);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A07D0);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0884);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0AC0);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0C44);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A1098);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A11A8);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A1414);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A1A10);

static s32 func_801A207C(D_801DD9A0_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801DE7D0, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A20D4(D_801DD9A0_Node *arg0) {
    D_801DD9A0_Node *task;
    s32 count;

    D_801DE7D4 = (s32)((arg0->unkC & 1) ? D_801DE7D0 + 0xC000 : D_801DE7D0);
    count = func_800B2B68(&D_801DE7C0);
    if (count == 0) {
        task = func_800B2A84(&D_801DD9A0, func_801A207C);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
