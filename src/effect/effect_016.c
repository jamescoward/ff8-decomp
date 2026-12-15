/**
 * @file effect_016.c
 * @brief Recover
 */
#include "common.h"
#include "effect/effect_016.h"

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0228);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A026C);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A02F0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0310);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0330);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0364);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A03A4);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0404);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0460);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A04C8);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A052C);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A058C);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A05E8);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0658);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A06C4);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0734);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A07A0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A08F0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A099C);

void func_801A09BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A09C4);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", func_801A0AC0);

void effectMatrixIdentity(MATRIX *m) {
    m->m[0][0] = ONE;
    m->m[1][0] = 0;
    m->m[2][0] = 0;
    m->m[0][1] = 0;
    m->m[1][1] = ONE;
    m->m[2][1] = 0;
    m->m[0][2] = 0;
    m->m[1][2] = 0;
    m->m[2][2] = ONE;
    m->t[0] = 0;
    m->t[1] = 0;
    m->t[2] = 0;
}

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", effectMatrixRotX);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016", effectMatrixRotY);
