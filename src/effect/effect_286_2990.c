/**
 * @file effect_286_2990.c
 * @brief Mini Pulse Cannon
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A2990(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_2990", func_801A2A94);
