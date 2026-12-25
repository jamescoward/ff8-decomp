/**
 * @file effect_091_E6BC.c
 * @brief Angelo Rush
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_091_E6BC.h"

void func_801AE6BC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_E6BC", func_801AE7C0);
