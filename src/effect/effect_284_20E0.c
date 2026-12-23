/**
 * @file effect_284_20E0.c
 * @brief Micro Missiles
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A20E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_20E0", func_801A21E4);
