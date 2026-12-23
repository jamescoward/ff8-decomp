/**
 * @file effect_216_5D24.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_5D24", func_801A5D24);

void func_801A5E48(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801A5ED8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_5D24", func_801A5FDC);
