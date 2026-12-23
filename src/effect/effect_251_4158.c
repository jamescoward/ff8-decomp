/**
 * @file effect_251_4158.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_251_4158.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4158);

void func_801A427C(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A430C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4410);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4924);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4AA4);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4B0C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4D80);

static void func_801A53A0(void) {
    func_800C5338(0x1);
}

void func_801A53C0(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A53E0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A54F0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5528);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A55D4);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A568C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A574C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A57E0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A584C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A58F8);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A592C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A595C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5A18);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5B28);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5C20);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5E0C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A603C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A6D88);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A716C);
