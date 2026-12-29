/**
 * @file effect_092_6A28.c
 * @brief Angelo Search
 */
#include "common.h"
#include "effect/effect_092_6A28.h"
#include "effect/lib/func_801A0370.h"

void func_801A6A28(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_6A28", func_801A6B2C);
