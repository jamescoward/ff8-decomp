/**
 * @file effect_212_48E4.c
 * @brief Burning Rave (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_212_48E4.h"
#include "battle.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801D376C_Struct;

extern D_801D376C_Struct *D_801D376C;

void func_801A4A24(void);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A48E4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A491C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A49EC);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4A24);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4AD0);

s32 func_801A4B58(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

s32 func_801A4BEC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4C80);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4CB8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4CF8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4D58);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4F44);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4F94);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5028);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A51F8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A53B0);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A556C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5590);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A55B4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A55D8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A576C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A58E4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A59F4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5B10);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5C2C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5D84);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5E7C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A62C4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A63BC);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A65E0);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A66D4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A7AF8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A80F4);
