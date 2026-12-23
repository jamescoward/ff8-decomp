/**
 * @file effect_286_3824.c
 * @brief Mini Pulse Cannon
 */
#include "common.h"
#include "effect/effect_286_3824.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B061C_data;

extern D_801B061C_data D_801B061C;

extern D_801B061C_data *D_801B0618;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A401C_arg0;

extern func_801A401C_arg0 D_801B05F8;

extern func_800B2A84_List D_801B05E8;

extern BattleEffectSlot *D_801B05C4;

extern EffectAnimSet *D_801B05C0;

extern u8 D_801B0294[];

s32 func_801A401C(func_801A401C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3824);

static void func_801A38B4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A393C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3A2C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3B0C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A401C);

func_800B2A84_List *func_801A424C(EffectAnimSet *arg0) {
    func_801A401C_arg0 *task;

    func_800BB084(&D_801B061C);
    D_801B0618 = &D_801B061C;
    D_801B05C0 = arg0;
    D_801B05C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B05E8, &D_801B05F8, sizeof(D_801B05F8), 1);
    task = func_800B2A84(&D_801B05E8, func_801A401C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801B0294);
    return &D_801B05E8;
}
