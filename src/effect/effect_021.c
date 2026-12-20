/**
 * @file effect_021.c
 * @brief Triple
 */
#include "common.h"
#include "effect/effect_021.h"

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0280);

void func_801A037C(MATRIX *m) {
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

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A03B4);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0544);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A06D0);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A071C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0768);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0804);
