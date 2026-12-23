/**
 * @file effect_271_2B74.c
 * @brief LV Up
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_2B74", func_801A2B74);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_2B74", func_801A2C98);

void func_801A2D28(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_2B74", func_801A2E2C);
