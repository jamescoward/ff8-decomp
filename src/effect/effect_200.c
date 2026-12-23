/**
 * @file effect_200.c
 * @brief No Mercy
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A41D0_arg0;

s32 func_801A41D0(func_801A41D0_arg0 *arg0);

extern s32 D_801B7358;

extern func_800B2A84_List D_801B52A4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801B52A4_Node;

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0268);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0770);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0D70);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A12B8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A1920);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A1BB8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A1E90);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A21C0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2554);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2944);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2DA0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A32F0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A3800);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A3E10);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A4054);

void func_801A4088(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B7358;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A40D8(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A41D0);

void func_801A50B0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A41D0_arg0 *task;

    task = func_800B2A84(&D_801B52A4, func_801A41D0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801B7358 = 1;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5120);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A52A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A53E0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5A1C);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5E90);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A62D4);

static void func_801A63A0(s32 (*arg0)(D_801B52A4_Node *)) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A63CC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A66D8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A69D8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A6D68);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A6E20);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A6EEC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7558);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A75A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7760);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7804);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A79A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7ADC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7EFC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A81A0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8400);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8928);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8AB4);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8B04);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8D24);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9128);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A95F8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9778);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9908);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9E4C);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA3F4);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA598);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA800);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA8CC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AAE7C);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AAEE0);
