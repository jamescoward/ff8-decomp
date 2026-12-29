/**
 * @file effect_178.c
 * @brief 10,000 Needles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"

extern MATRIX D_801A1498;

extern u8 D_801A1308[];
extern EffectAnimSet *D_801A14B8;
extern s32 D_801A14BC;
extern func_800B2A84_List D_801A22F8;
extern u8 D_801A2308[2][0x10000];
extern u8 *D_801C2308;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x24 - 0x18];
} func_801A0E84_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A0FBC_arg0;

s32 func_801A03D4(func_801A0E84_arg0 *arg0);
static s32 func_801A0E84(func_801A0E84_arg0 *arg0);
static s32 func_801A0FBC(func_801A0FBC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_178/nonmatchings/effect_178", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_178/nonmatchings/effect_178", func_801A0114);

static MATRIX *func_801A0318(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801A1498.m[2][2] = arg1;
    D_801A1498.m[1][1] = arg1;
    D_801A1498.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801A1498.t[0] = sxy.vx - 160;
    D_801A1498.t[1] = sxy.vy - 108;
    D_801A1498.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A1498);
    return &D_801A1498;
}

INCLUDE_ASM("asm/ovl/effect_178/nonmatchings/effect_178", func_801A03D4);

static s32 func_801A0E84(func_801A0E84_arg0 *arg0) {
    func_801A0E84_arg0 *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801A14BC], FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK1000, &arg0->unk10);
    }
    if (arg0->unkC == 36) {
        task = func_800B2A84(&D_801A22F8, func_801A03D4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 85) {
        func_800BFE1C(D_801A14B8->anims->parts);
    }
    if (arg0->unkC == 36) {
        func_800C4764(D_801A1308, 0, 0x80);
    }
    arg0->unkC++;
    return arg0->unkC > 90 ? 2 : 0;
}

static s32 func_801A0FBC(func_801A0FBC_arg0 *arg0) {
    s32 done;

    D_801C2308 = (arg0->unkC & 1) ? D_801A2308[1] : D_801A2308[0];
    done = func_800B2B68(&D_801A22F8) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
