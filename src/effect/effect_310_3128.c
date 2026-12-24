/**
 * @file effect_310_3128.c
 * @brief Holy War-trial/Holy War
 */
#include "common.h"
#include "effect/effect_310_3128.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[232];
} func_801A3038_arg0;

typedef struct {
    /** 0x000 */ func_801A3038_arg0 unk0;
    /** 0x3B4 */ SVECTOR unk3B4[101];
    /** 0x6DC */ u8 unk6DC[2][0x10000];
} D_801A4CE8_Struct;

extern D_801A4CE8_Struct D_801A4CE8;

extern D_801A4CE8_Struct *D_801A4CE4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A34C8_arg0;

extern func_801A34C8_arg0 D_801A4CCC;

extern func_800B2A84_List D_801A4CBC;

extern BattleEffectSlot *D_801A4CA8;

extern EffectAnimSet *D_801A4CA4;

s32 func_801A34C8(func_801A34C8_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_310/nonmatchings/effect_310_3128", func_801A3128);

INCLUDE_ASM("asm/ovl/effect_310/nonmatchings/effect_310_3128", func_801A34C8);

func_800B2A84_List *func_801A3778(EffectAnimSet *arg0) {
    func_801A34C8_arg0 *task;

    func_800BB084(&D_801A4CE8);
    D_801A4CE4 = &D_801A4CE8;
    D_801A4CA4 = arg0;
    D_801A4CA8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4CBC, &D_801A4CCC, sizeof(D_801A4CCC), 1);
    task = func_800B2A84(&D_801A4CBC, func_801A34C8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801A4CBC;
}
