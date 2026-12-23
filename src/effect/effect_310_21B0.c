/**
 * @file effect_310_21B0.c
 * @brief Holy War-trial/Holy War
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A21B0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_310/nonmatchings/effect_310_21B0", func_801A22B4);
