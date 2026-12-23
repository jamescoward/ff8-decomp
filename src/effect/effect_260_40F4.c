/**
 * @file effect_260_40F4.c
 * @brief Shockwave Pulsar (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_40F4", func_801A40F4);

void func_801A4218(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_40F4", func_801A42A8);

void func_801A4338(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_40F4", func_801A443C);
