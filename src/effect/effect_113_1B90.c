/**
 * @file effect_113_1B90.c
 * @brief Bad Breath
 */
#include "common.h"
#include "effect/effect_113_1B90.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A5D00_data;

extern D_801A5D00_data *D_801CA950;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A25F0_arg0;

extern func_801A25F0_arg0 D_801CA938;

extern BattleEffectSlot *D_801CA92C;

extern EffectAnimSet *D_801CA928;

extern D_801A5D00_data D_801A5D00;

extern func_800B2A84_List D_801A3CE8;

extern u8 D_801A3B98[];

s32 func_801A25F0(func_801A25F0_arg0 *arg0);

static void func_801A1F30(SVECTOR *arg0, SVECTOR *arg1);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113_1B90", func_801A1B90);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113_1B90", func_801A1CE4);

static void func_801A1F30(SVECTOR *arg0, SVECTOR *arg1) {
    s32 cosA;
    s32 sinA;
    s32 sinB;
    s32 cosB;
    s32 temp;

    cosA = rcos(arg0->vx);
    sinA = -rsin(arg0->vx);
    temp = (-rsin(arg0->vz) * sinA) >> 12;
    arg1->vy = (rcos(arg0->vz) * sinA) >> 12;
    sinB = -rsin(arg0->vy);
    cosB = -rcos(arg0->vy);
    arg1->vx = ((cosB * temp) + (sinB * cosA)) >> 12;
    arg1->vz = ((cosB * cosA) - (sinB * temp)) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113_1B90", func_801A202C);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113_1B90", func_801A25F0);

func_800B2A84_List *func_801A277C(EffectAnimSet *arg0) {
    func_801A25F0_arg0 *task;

    func_800BB084(&D_801A5D00);
    D_801CA950 = &D_801A5D00;
    D_801CA928 = arg0;
    D_801CA92C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A3CE8, &D_801CA938, sizeof(D_801CA938), 1);
    task = func_800B2A84(&D_801A3CE8, func_801A25F0);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A3B98);
    return &D_801A3CE8;
}
