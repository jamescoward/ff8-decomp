/**
 * @file effect_295_20E0.c
 * @brief Echo Screen
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_295/nonmatchings/effect_295_20E0", func_801A20E0);

INCLUDE_ASM("asm/ovl/effect_295/nonmatchings/effect_295_20E0", func_801A2204);

void func_801A2294(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_295/nonmatchings/effect_295_20E0", func_801A2398);
