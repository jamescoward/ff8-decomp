/**
 * @file effect_139_2FA0.c
 * @brief Sonic Wave
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_139_2FA0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4B54_arg0;

extern u8 D_801AD288[];
extern func_800B2A84_List D_801AD5A0;
extern u8 D_801AF764[];
extern EffectAnimSet *D_801D1654;
extern BattleEffectSlot *D_801D1658;
extern func_801A4B54_arg0 D_801D1664;
extern u8 *D_801D167C;

s32 func_801A4B54(func_801A4B54_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A2FA0);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A307C);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3170);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3244);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3314);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3560);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3744);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3CC0);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3EE8);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A3F94);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A40F0);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A4180);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A4794);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A493C);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A4980);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A4B10);

INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A4B54);

func_800B2A84_List *func_801A4E2C(EffectAnimSet *arg0) {
    func_801A4B54_arg0 *task;

    func_800BB084(D_801AF764);
    D_801D167C = D_801AF764;
    D_801D1654 = arg0;
    D_801D1658 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AD5A0, &D_801D1664, sizeof(D_801D1664), 1);
    task = func_800B2A84(&D_801AD5A0, func_801A4B54);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AD288);
    return &D_801AD5A0;
}
