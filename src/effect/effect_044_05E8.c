/**
 * @file effect_044_05E8.c
 * @brief Junk
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A05E8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_05E8", func_801A06EC);
