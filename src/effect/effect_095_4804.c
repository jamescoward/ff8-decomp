/**
 * @file effect_095_4804.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "effect/effect_095_4804.h"

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_4804", func_80194804);

void func_801948E4(func_801948E4_arg0 *arg0) {
    func_801948E4_unk4 *unk4 = arg0->unk4;

    D_801C3F10[0] = unk4->unk88[0];
    D_801C3F10[1] = unk4->unk88[2];
    D_801C3F10[2] = unk4->unk88[4];
    D_801C3F10[3] = unk4->unk88[6];
    D_801C3F10[4] = unk4->unk88[8];
    D_801C3F10[5] = unk4->unk88[10];
    D_801C3F10[6] = unk4->unk88[12];
    D_801C3F10[7] = unk4->unk88[14];
    D_801C3F10[8] = unk4->unk88[16];
    D_801C3F10[9] = unk4->unk88[18];
    D_801C3F10[10] = unk4->unk88[20];
    D_801C3F10[11] = unk4->unk88[22];
    D_801C3F10[12] = unk4->unk88[24];
    D_801C3F10[13] = unk4->unk88[26];
    D_801C3F10[14] = unk4->unk88[28];
    D_801C3F10[15] = unk4->unk88[30];
    D_801C3F10[16] = unk4->unk88[32];
    D_801C3F10[17] = unk4->unk88[34];
    D_801C3F10[18] = unk4->unk88[36];
    D_801C3F10[19] = unk4->unk88[38];
    D_801C3F10[20] = unk4->unk88[40];
    D_801C3F10[21] = unk4->unk88[42];
    D_801C3F10[22] = unk4->unk88[44];
    D_801C3F10[23] = unk4->unk88[46];
    D_801C3F10[24] = unk4->unk88[47];

    func_80194804();
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_4804", func_80194C34);
