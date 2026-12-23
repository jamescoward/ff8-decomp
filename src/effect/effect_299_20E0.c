/**
 * @file effect_299_20E0.c
 * @brief Micro Missiles (Quistis)
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A20E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_20E0", func_801A21E4);
