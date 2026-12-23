/**
 * @file effect_140_2990.c
 * @brief Phoenix Pinion (Rebirth Flame)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80192990);

void func_80192AB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192B44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80192C48);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801930EC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019326C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801932D4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019333C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193548);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193B68);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193BE4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193C14);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193C74);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193D6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801942F8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801944A8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801946B4);

static void func_8019478C(void) {
    func_800C5338(0x1);
}

void func_801947AC(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801947CC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019480C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194930);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194968);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194A14);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194ACC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194B8C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194C20);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194CD8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194DFC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194F6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195064);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801953D4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195830);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195868);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195970);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195B5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195BB0);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80196D5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80197050);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801973F4);
