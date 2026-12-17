/**
 * @file effect_212_3704.c
 * @brief Burning Rave (Zell's Finisher)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_3704", func_801A3704);

void func_801A3828(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_3704", func_801A38B8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_3704", func_801A39BC);
