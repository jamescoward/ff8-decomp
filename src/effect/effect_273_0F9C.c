/**
 * @file effect_273_0F9C.c
 * @brief Mad Rush
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_273_0F9C.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A1230_arg0;

extern u8 D_801A4114[];
extern func_800B2A84_List D_801A4284;
extern u8 D_801A4294[];
extern EffectAnimSet *D_801C54E8;
extern BattleEffectSlot *D_801C54EC;
extern func_801A1230_arg0 D_801C54F4;
extern u8 *D_801C5508;

s32 func_801A1230(func_801A1230_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_273/nonmatchings/effect_273_0F9C", func_801A0F9C);

INCLUDE_ASM("asm/ovl/effect_273/nonmatchings/effect_273_0F9C", func_801A1074);

INCLUDE_ASM("asm/ovl/effect_273/nonmatchings/effect_273_0F9C", func_801A1230);

void *func_801A146C(EffectAnimSet *arg0) {
    func_801A1230_arg0 *task;

    func_800BB084(D_801A4294);
    D_801C5508 = D_801A4294;
    D_801C54E8 = arg0;
    D_801C54EC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4284, &D_801C54F4, sizeof(D_801C54F4), 1);
    task = func_800B2A84(&D_801A4284, func_801A1230);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A4114);
    return &D_801A4284;
}
