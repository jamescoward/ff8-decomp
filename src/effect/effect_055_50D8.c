/**
 * @file effect_055_50D8.c
 * @brief Aqua Breath
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/effect_055_50D8.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/rotz.h"

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} func_801A50D8_arg1;

void func_801A50D8(s32 *arg0, func_801A50D8_arg1 *arg1) {
    SVECTOR *vert;
    s32 count;
    s32 i;

    arg0++;
    count = *arg0++;
    vert = (SVECTOR *)arg0;
    arg1->unk0 = arg1->unk2 = arg1->unk4 = 0x7000;
    arg1->unk6 = arg1->unk8 = arg1->unkA = -0x7000;
    for (i = 0; i < count; vert++, i++) {
        if (arg1->unk0 > vert->vx) {
            arg1->unk0 = vert->vx;
        }
        if (arg1->unk6 < vert->vx) {
            arg1->unk6 = vert->vx;
        }
        if (arg1->unk2 > vert->vy) {
            arg1->unk2 = vert->vy;
        }
        if (arg1->unk8 < vert->vy) {
            arg1->unk8 = vert->vy;
        }
        if (arg1->unk4 > vert->vz) {
            arg1->unk4 = vert->vz;
        }
        if (arg1->unkA < vert->vz) {
            arg1->unkA = vert->vz;
        }
    }
}

void func_801A51EC(func_801A51EC_arg0 *arg0) {
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = arg0->unk4C;
    *(CVECTOR *)&prim->unk8 = arg0->unk40;
    prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unkC = arg0->unk50;
    prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->unk18 = arg0->unk5E;
    prim->unk1A = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    prim->unk24.y = prim->unk24.x = 0;
    prim->unk24.w = 128;
    prim->unk24.h = 256;
    prim->unk10 = arg0->unk52;
    D_800FA5F0 = (s32)func_801A4EC0(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}
