/**
 * @file effect_137.c
 * @brief Oil Blast
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_137_40B4.h"
#include "effect/effect_137.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A4AC0(arg0);
}

void func_801A0020(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A00A8);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A01B8);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0340);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0798);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0994);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0BF4);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A106C);
