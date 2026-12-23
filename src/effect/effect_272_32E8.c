/**
 * @file effect_272_32E8.c
 * @brief LV Down
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_32E8", func_801A32E8);

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_32E8", func_801A340C);

void func_801A349C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_272/nonmatchings/effect_272_32E8", func_801A35A0);
