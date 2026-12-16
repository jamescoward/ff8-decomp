/**
 * @file effect_064_2990.c
 * @brief Griever Tail Falling Off
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

void func_801A2990(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_2990", func_801A2A20);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_2990", func_801A2B24);
