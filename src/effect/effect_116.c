/**
 * @file effect_116.c
 * @brief Quezacotl Summon (Thunder Storm)
 */
#include "common.h"
#include "battle/bc_object14.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B364C_Struct;

extern D_801B364C_Struct *D_801B364C;

void func_801901F8(void);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80190000);

static void func_80190020(void) {
    func_800C5338(0x1);
}

void func_80190040(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80190060);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801900A0);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801901C0);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801901F8);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801902A4);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_8019035C);

s32 func_8019041C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B364C->unk4 && D_801B364C->unk2 != 0 && D_801B364C->unk1 == 0) || arg0 + 1 < D_801B364C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801901F8();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801904B0);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_8019054C);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801905E8);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80190A80);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80190FC0);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80191030);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80191318);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80191658);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801919E4);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80191DC8);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801920EC);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80192490);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80192850);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80192C98);
