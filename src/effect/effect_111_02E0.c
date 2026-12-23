/**
 * @file effect_111_02E0.c
 * @brief Aura
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A02E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_111/nonmatchings/effect_111_02E0", func_801A03E4);
