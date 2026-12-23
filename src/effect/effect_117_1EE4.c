/**
 * @file effect_117_1EE4.c
 * @brief Break
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117_1EE4", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117_1EE4", func_801A2008);

#ifdef NON_MATCHING
void func_801A2098(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}
#else
INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117_1EE4", func_801A2098);
#endif

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117_1EE4", func_801A219C);
