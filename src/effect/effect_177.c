/**
 * @file effect_177.c
 * @brief 1,000 Needles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_177.h"

extern u8 *D_801C2288;

extern u8 D_801A1288[];
extern EffectAnimSet *D_801A1438;
extern s32 D_801A143C;
extern u8 D_801A2288[2][0x10000];

extern func_800B2A84_List D_801A2278;
extern MATRIX D_801A1418;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x24 - 0x18];
} func_801A0E70_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A0FA8_arg0;

#define D_801A1448_COUNT 1
#define D_801A1468_COUNT 100
#define D_801C2298_COUNT 300
#define D_801C3EB8_COUNT 300

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x14];
} D_801C2298_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x34];
} D_801C3EB8_Entry; /* 0x38 */

extern s32 D_801A1440;
extern func_801A0FA8_arg0 D_801A1448[D_801A1448_COUNT];
extern func_800B2A84_List D_801A1458;
extern func_801A0E70_arg0 D_801A1468[D_801A1468_COUNT];
extern D_801C2298_Entry D_801C2298[D_801C2298_COUNT];
extern D_801C3EB8_Entry D_801C3EB8[D_801C3EB8_COUNT];
extern u8 D_801A1014[];
extern u8 D_801A1178[];

s32 func_801A03D4(func_801A0E70_arg0 *arg0);
static s32 func_801A0E70(func_801A0E70_arg0 *arg0);
static s32 func_801A0FA8(func_801A0FA8_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    func_801A0FA8_arg0 *root;
    func_801A0E70_arg0 *task;
    s32 i;

    D_801A1438 = arg0;
    D_801A143C = arg0->anims->parts->half[0].unk0;
    D_801A1440 = arg0->slot;
    func_800B2A00(&D_801A1458, D_801A1448, sizeof(func_801A0FA8_arg0), D_801A1448_COUNT);
    root = func_800B2A84(&D_801A1458, func_801A0FA8);
    root->unkC = 0;
    func_800B2A00(&D_801A2278, D_801A1468, sizeof(func_801A0E70_arg0), D_801A1468_COUNT);
    task = func_800B2A84(&D_801A2278, func_801A0E70);
    task->unkC = 0;
    for (i = 0; i < D_801C2298_COUNT; i++) {
        D_801C2298[i].unk0 = 0;
    }
    for (i = 0; i < D_801C3EB8_COUNT; i++) {
        D_801C3EB8[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1014);
    func_800BB084(D_801A1178);
    return &D_801A1458;
}

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A0114);

static MATRIX *func_801A0318(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801A1418.m[2][2] = arg1;
    D_801A1418.m[1][1] = arg1;
    D_801A1418.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801A1418.t[0] = sxy.vx - 160;
    D_801A1418.t[1] = sxy.vy - 108;
    D_801A1418.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A1418);
    return &D_801A1418;
}

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A03D4);

static s32 func_801A0E70(func_801A0E70_arg0 *arg0) {
    func_801A0E70_arg0 *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801A143C], FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK1000, &arg0->unk10);
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801A2278, func_801A03D4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 50) {
        func_800BFE1C(D_801A1438->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A1288, 0, 0x80);
    }
    arg0->unkC++;
    return arg0->unkC > 55 ? 2 : 0;
}

static s32 func_801A0FA8(func_801A0FA8_arg0 *arg0) {
    s32 done;

    D_801C2288 = (arg0->unkC & 1) ? D_801A2288[1] : D_801A2288[0];
    done = func_800B2B68(&D_801A2278) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
