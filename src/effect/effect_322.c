/**
 * @file effect_322.c
 * @brief Zan
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_322_341C.h"
#include "effect/effect_322.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801A7918_Struct;

extern D_801A7918_Struct *D_801A7918;

void func_801A0160(void);

static void func_801A0000(s32 arg0) {
    func_801A46CC(arg0);
}

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A020C);

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A7918->unk4 && D_801A7918->unk2 != 0 && D_801A7918->unk1 == 0) || arg0 + 1 < D_801A7918->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A7918->unk4 && D_801A7918->unk2 != 0 && D_801A7918->unk1 == 0) || arg0 + 1 < D_801A7918->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A03BC);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A06A4);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A09E4);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A0D70);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A1154);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A1478);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A181C);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A1BDC);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322", func_801A2024);
