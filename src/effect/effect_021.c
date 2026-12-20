/**
 * @file effect_021.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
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

void func_801A03B4(MATRIX *m, s32 angle) {
    EffectRotScratch *rot = func_800B3698(sizeof(EffectRotScratch));

    rot->sin = rsin(angle);
    rot->cos = rsin((angle + 0x400) & 0xFFF);
    rot->m.m[0][0] = ONE;
    rot->m.m[0][1] = 0;
    rot->m.m[0][2] = 0;
    rot->m.m[1][0] = 0;
    rot->m.m[1][1] = rot->cos;
    rot->m.m[1][2] = -rot->sin;
    rot->m.m[2][0] = 0;
    rot->m.m[2][1] = rot->sin;
    rot->m.m[2][2] = rot->cos;
    gte_MulMatrix0(m, &rot->m, m);
    func_800B36B8(sizeof(EffectRotScratch));
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0544);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A06D0);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A071C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0768);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0804);
