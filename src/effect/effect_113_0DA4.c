/**
 * @file effect_113_0DA4.c
 * @brief Bad Breath
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A0DA4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113_0DA4", func_801A0EA8);
