/**
 * @file effect_089_2990.c
 * @brief Wishing Star
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A2990(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_2990", func_801A2A94);
