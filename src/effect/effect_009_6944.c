/**
 * @file effect_009_6944.c
 * @brief Doom Activation
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"
#include "effect/effect_009_6944.h"

void func_801A6944(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rz;
    MATRIX ry;
    MATRIX rx;
    MATRIX zy;

    effectMatrixSetRotZ(arg0->vz, &rz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&rz, &ry, &zy);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&zy, &rx, arg1);
}

void func_801A69D4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_6944", func_801A6AD8);
