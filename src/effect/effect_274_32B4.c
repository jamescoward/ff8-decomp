/**
 * @file effect_274_32B4.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801D3A84_Struct;

extern D_801D3A84_Struct *D_801D3A84;

void func_801A44A4(void);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A32B4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A32D4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A33C0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A35C4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3B44);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3D5C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3EA4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A41D4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4260);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4338);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4370);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A446C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A44A4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4550);

s32 func_801A45D8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

s32 func_801A466C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4700);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A472C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4758);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4770);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A47F4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A48AC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4AD0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4C2C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4D68);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5048);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A50EC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5184);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5630);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A576C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5AFC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5D9C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5E98);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A62A0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A65B8);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A6934);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A69E4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A6EF4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A6F2C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7264);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7AC8);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7CA8);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7CE4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7D20);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A8538);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A86F8);
