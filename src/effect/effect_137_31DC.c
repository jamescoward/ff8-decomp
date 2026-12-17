/**
 * @file effect_137_31DC.c
 * @brief Oil Blast
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

void func_801A31DC(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137_31DC", func_801A326C);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137_31DC", func_801A3370);
