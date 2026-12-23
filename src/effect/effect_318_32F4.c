#include "common.h"
#include "effect/effect_318_32F4.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801ABA34_data;

extern D_801ABA34_data D_801ABA34;

extern D_801ABA34_data *D_801ABA30;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A467C_arg0;

extern func_801A467C_arg0 D_801AB9FC;

extern func_800B2A84_List D_801AB9EC;

extern BattleEffectSlot *D_801AB9B8;

extern EffectAnimSet *D_801AB9B4;

extern u8 D_801A4AD0[];

s32 func_801A467C(func_801A467C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A32F4);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3384);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3410);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A35FC);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A36E0);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3780);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3B90);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3CF4);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3D90);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A467C);

func_800B2A84_List *func_801A48BC(EffectAnimSet *arg0) {
    func_801A467C_arg0 *task;

    func_800BB084(&D_801ABA34);
    D_801ABA30 = &D_801ABA34;
    D_801AB9B4 = arg0;
    D_801AB9B8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB9EC, &D_801AB9FC, sizeof(D_801AB9FC), 1);
    task = func_800B2A84(&D_801AB9EC, func_801A467C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4AD0);
    return &D_801AB9EC;
}
