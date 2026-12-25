/**
 * @file effect_049_65DC.c
 * @brief Resonance
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_049_65DC.h"

void func_801A65DC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_65DC", func_801A66E0);
