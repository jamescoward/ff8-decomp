/**
 * @file effect_291_2990.c
 * @brief Pandemona Summon (Tornado Zone)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_291_2990.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B3C64_Struct;

extern D_801B3C64_Struct *D_801B3C64;

void func_80193BB0(void);

void func_80192990(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192A20(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80192B24);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80192FAC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019312C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193194);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801931FC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193408);

static void func_80193A28(void) {
    func_800C5338(0x1);
}

void func_80193A48(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193A68);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193AA8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193B78);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193BB0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193C5C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193D14);

s32 func_80193DD4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193E68);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019406C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194100);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194130);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194190);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194424);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801944D0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194604);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801946D0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801947A0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194864);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194928);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194A6C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194B88);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194C4C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194FCC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195288);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801952B0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019535C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801955A8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801955B0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195624);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195678);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195A14);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195AD8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195C28);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195D10);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195DC8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801962C4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801968D8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801969A8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196A1C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D18);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D8C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801970D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80197190);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801973D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AAE0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB08);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB2C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019B1B8);
