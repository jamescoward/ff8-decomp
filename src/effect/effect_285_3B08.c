/**
 * @file effect_285_3B08.c
 * @brief Thunder Summon
 */
#include "common.h"
#include "effect/effect_285_3B08.h"
#include "battle.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801AFF9C_Struct;

extern D_801AFF9C_Struct *D_801AFF9C;

void func_801A3C48(void);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3B08);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3B40);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3C10);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3C48);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3CF4);

s32 func_801A3D7C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

s32 func_801A3E10(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3EA4);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3F78);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A40C8);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4100);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A41A8);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4264);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4308);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A49E8);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4C60);
