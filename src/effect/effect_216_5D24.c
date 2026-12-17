/**
 * @file effect_216_5D24.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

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

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_5D24", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_5D24", func_801A5FDC);
