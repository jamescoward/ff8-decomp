/**
 * @file effect_274_32B4.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object1.h"

extern s32 D_801D4A8C;

void func_801A4370(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801D3A84_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801D3A84_Entry unk8[0];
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

void func_801A446C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801D3A84_Struct *queue = D_801D3A84;
    D_801D3A84_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A44A4(void) {
    D_801D3A84_Entry *entry;

    if (D_801D3A84->unk0 == 0) {
        if (D_801D3A84->unk4 < D_801D3A84->unk3) {
            entry = &D_801D3A84->unk8[D_801D3A84->unk4];
            if (D_801D3A84->unk1 != 0) {
                D_801D3A84->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A4370);
                D_801D3A84->unk0 = 1;
            }
        } else if (D_801D3A84->unk1 != 0) {
            D_801D3A84->unk1--;
        }
    }
}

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

static s32 func_801A472C(void) {

    D_801D4A8C = (D_801D4A8C * 128 - D_801D4A8C - D_801D4A8C - D_801D4A8C + 14) & 0x7FFF;
    return D_801D4A8C;
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4758);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4770);

void func_801A47F4(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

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
