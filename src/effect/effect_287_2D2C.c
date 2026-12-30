/**
 * @file effect_287_2D2C.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "effect/effect_287_2D2C.h"
#include "effect/lib/func_801A0370.h"

void func_801A2D2C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_2D2C", func_801A2E30);
