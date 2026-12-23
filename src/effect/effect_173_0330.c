/**
 * @file effect_173_0330.c
 * @brief Ice Breath
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

#define FUNC_801A0968_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A0968_arg1;

#define FUNC_801A0900_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A0900_arg1;

void func_801A0330(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A0434);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A0780);

static void func_801A0900(s32 arg0, func_801A0900_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0900_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801A0968(s32 arg0, func_801A0968_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0968_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A09D0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A0BE0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1210);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1878);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1924);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1C80);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1D2C);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1FC0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A2034);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A20D8);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A25AC);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A277C);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A28B8);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A2E80);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A301C);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3040);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A34D0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3790);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3D48);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3DA0);
