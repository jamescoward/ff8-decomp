/**
 * @file effect_034_35D4.c
 * @brief Pain
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

#ifdef NON_MATCHING
void func_801A35D4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}
#else
INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_35D4", func_801A35D4);
#endif

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_35D4", func_801A36D8);
