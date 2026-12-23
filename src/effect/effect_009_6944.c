/**
 * @file effect_009_6944.c
 * @brief Doom Activation
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_6944", func_801A6944);

void func_801A69D4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_6944", func_801A6AD8);
