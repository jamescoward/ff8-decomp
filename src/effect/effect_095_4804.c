/**
 * @file effect_095_4804.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "effect/effect_095_4804.h"
#include "effect.h"
#include "effect/effect_095_B568.h"
#include "effect/effect_095_C708.h"
#include "effect/lib/rotz.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"

void func_80194804(void) {
    MATRIX mtx;
    SVECTOR pos = D_801C3F10[12];

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x1000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stsv(&D_801C4030);
}

void func_801948E4(func_801948E4_arg0 *arg0) {
    func_801948E4_unk4 *unk4 = arg0->unk4;

    D_801C3F10[0] = unk4->unk0[17];
    D_801C3F10[1] = unk4->unk0[19];
    D_801C3F10[2] = unk4->unk0[21];
    D_801C3F10[3] = unk4->unk0[23];
    D_801C3F10[4] = unk4->unk0[25];
    D_801C3F10[5] = unk4->unk0[27];
    D_801C3F10[6] = unk4->unk0[29];
    D_801C3F10[7] = unk4->unk0[31];
    D_801C3F10[8] = unk4->unk0[33];
    D_801C3F10[9] = unk4->unk0[35];
    D_801C3F10[10] = unk4->unk0[37];
    D_801C3F10[11] = unk4->unk0[39];
    D_801C3F10[12] = unk4->unk0[41];
    D_801C3F10[13] = unk4->unk0[43];
    D_801C3F10[14] = unk4->unk0[45];
    D_801C3F10[15] = unk4->unk0[47];
    D_801C3F10[16] = unk4->unk0[49];
    D_801C3F10[17] = unk4->unk0[51];
    D_801C3F10[18] = unk4->unk0[53];
    D_801C3F10[19] = unk4->unk0[55];
    D_801C3F10[20] = unk4->unk0[57];
    D_801C3F10[21] = unk4->unk0[59];
    D_801C3F10[22] = unk4->unk0[61];
    D_801C3F10[23] = unk4->unk0[63];
    D_801C3F10[24] = unk4->unk0[64];

    func_80194804();
}

void func_80194C34(func_801948E4_arg0 *arg0) {
    func_801948E4_unk4 *unk4 = arg0->unk4;

    D_801C3D10[0] = unk4->unk0[9];
    D_801C3D10[1] = unk4->unk0[11];
    D_801C3D10[2] = unk4->unk0[13];
    D_801C3D10[3] = unk4->unk0[15];
    D_801C3D10[4] = unk4->unk0[17];
    D_801C3D10[5] = unk4->unk0[19];
    D_801C3D10[6] = unk4->unk0[21];
    D_801C3D10[7] = unk4->unk0[23];
    D_801C3D10[8] = unk4->unk0[25];
    D_801C3D10[9] = unk4->unk0[27];
    D_801C3D10[10] = unk4->unk0[29];
    D_801C3D10[11] = unk4->unk0[31];
    D_801C3D10[12] = unk4->unk0[33];
    D_801C3D10[13] = unk4->unk0[35];
    D_801C3D10[14] = unk4->unk0[37];
    D_801C3D10[15] = unk4->unk0[39];
    D_801C3D10[16] = unk4->unk0[0];
    D_801C3E10[0] = unk4->unk0[8];
    D_801C3E10[1] = unk4->unk0[10];
    D_801C3E10[2] = unk4->unk0[12];
    D_801C3E10[3] = unk4->unk0[14];
    D_801C3E10[4] = unk4->unk0[16];
    D_801C3E10[5] = unk4->unk0[18];
    D_801C3E10[6] = unk4->unk0[20];
    D_801C3E10[7] = unk4->unk0[22];
    D_801C3E10[8] = unk4->unk0[24];
    D_801C3E10[9] = unk4->unk0[26];
    D_801C3E10[10] = unk4->unk0[28];
    D_801C3E10[11] = unk4->unk0[30];
    D_801C3E10[12] = unk4->unk0[32];
    D_801C3E10[13] = unk4->unk0[34];
    D_801C3E10[14] = unk4->unk0[36];
    D_801C3E10[15] = unk4->unk0[38];
    D_801C3E10[16] = unk4->unk0[1];
}
