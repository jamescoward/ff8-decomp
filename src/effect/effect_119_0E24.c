/**
 * @file effect_119_0E24.c
 * @brief Stop
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"

void func_801A0E24(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A0EB4(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rx;
    MATRIX rz;
    MATRIX ry;
    MATRIX xz;

    effectMatrixSetRotX(arg0->vx, &rx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&rx, &rz, &xz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&xz, &ry, arg1);
}

void func_801A0F44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_0E24", func_801A1048);
