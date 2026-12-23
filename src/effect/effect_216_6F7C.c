/**
 * @file effect_216_6F7C.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_216_6F7C.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801C3C48_Struct;

extern D_801C3C48_Struct *D_801C3C48;

void func_801A70BC(void);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A6F7C);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A6FB4);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7084);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A70BC);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7168);

s32 func_801A71F0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

s32 func_801A7284(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7318);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7338);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7424);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7628);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A76E4);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7798);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7898);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A79C8);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7B28);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7C64);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7D10);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7ED0);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7EF4);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7F18);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A80F0);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8194);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8240);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8364);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A845C);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8698);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A9D8C);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A9E84);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801AA2E0);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801AA9C0);
