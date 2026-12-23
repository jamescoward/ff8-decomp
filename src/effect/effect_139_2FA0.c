/**
 * @file effect_139_2FA0.c
 * @brief Sonic Wave
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_139_2FA0.h"
#include "psxsdk/inline_c.h"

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

void func_801A3170(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D1658->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D1658->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A3244(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801D1654->anims->unk010; i++) {
        if (D_801D1654->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801D1654->anims->parts[i]);
        }
    }
}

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
