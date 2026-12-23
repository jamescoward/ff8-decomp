/**
 * @file effect_042_C810.c
 * @brief Shoot
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_C810", func_801AC810);

void func_801AC8A0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_C810", func_801AC9A4);
