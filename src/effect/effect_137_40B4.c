/**
 * @file effect_137_40B4.c
 * @brief Oil Blast
 */
#include "common.h"
#include "effect/effect_137_40B4.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801ADEAC_data;

extern D_801ADEAC_data *D_801D6EF4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4908_arg0;

extern func_801A4908_arg0 D_801D6EDC;

extern BattleEffectSlot *D_801D6ED0;

extern EffectAnimSet *D_801D6ECC;

extern D_801ADEAC_data D_801ADEAC;

extern func_800B2A84_List D_801ABE78;

extern u8 D_801ABAF8[];

s32 func_801A4908(func_801A4908_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137_40B4", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137_40B4", func_801A4908);

func_800B2A84_List *func_801A4AC0(EffectAnimSet *arg0) {
    func_801A4908_arg0 *task;

    func_800BB084(&D_801ADEAC);
    D_801D6EF4 = &D_801ADEAC;
    D_801D6ECC = arg0;
    D_801D6ED0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABE78, &D_801D6EDC, sizeof(D_801D6EDC), 1);
    task = func_800B2A84(&D_801ABE78, func_801A4908);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801ABAF8);
    return &D_801ABE78;
}
