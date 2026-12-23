/**
 * @file effect_271_3DF4.c
 * @brief LV Up
 */
#include "common.h"
#include "effect/effect_271_3DF4.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A96FC_data;

extern D_801A96FC_data *D_801C9BEC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A41B4_arg0;

extern func_801A41B4_arg0 D_801C9BD8;

extern BattleEffectSlot *D_801C9BD0;

extern EffectAnimSet *D_801C9BCC;

extern D_801A96FC_data D_801A96FC;

extern func_800B2A84_List D_801A96EC;

extern u8 D_801A8D2C[];

s32 func_801A41B4(func_801A41B4_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_3DF4", func_801A3DF4);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_3DF4", func_801A4004);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_3DF4", func_801A40C4);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271_3DF4", func_801A41B4);

func_800B2A84_List *func_801A43F8(EffectAnimSet *arg0) {
    func_801A41B4_arg0 *task;

    func_800BB084(&D_801A96FC);
    D_801C9BEC = &D_801A96FC;
    D_801C9BCC = arg0;
    D_801C9BD0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A96EC, &D_801C9BD8, sizeof(D_801C9BD8), 1);
    task = func_800B2A84(&D_801A96EC, func_801A41B4);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A8D2C);
    return &D_801A96EC;
}
