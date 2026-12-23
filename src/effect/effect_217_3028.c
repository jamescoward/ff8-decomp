/**
 * @file effect_217_3028.c
 * @brief Energy Bomber
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_217_3028.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A39A8_arg0;

extern u8 D_801A3E2C[];
extern EffectAnimSet *D_801AA9F4;
extern BattleEffectSlot *D_801AA9F8;
extern BattleEffectSlot *D_801AA9FC;
extern func_800B2A84_List D_801AAA20;
extern func_801A39A8_arg0 D_801AAA30;
extern u8 *D_801AAA6C;
extern u8 D_801AAA70[];

s32 func_801A39A8(func_801A39A8_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_217/nonmatchings/effect_217_3028", func_801A3028);

void func_801A312C(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_217/nonmatchings/effect_217_3028", func_801A31B4);

INCLUDE_ASM("asm/ovl/effect_217/nonmatchings/effect_217_3028", func_801A39A8);

func_800B2A84_List *func_801A3B1C(EffectAnimSet *arg0) {
    func_801A39A8_arg0 *task;

    func_800BB084(D_801AAA70);
    D_801AAA6C = D_801AAA70;
    D_801AA9F4 = arg0;
    D_801AA9F8 = &D_800EF2D0[arg0->slot];
    D_801AA9FC = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801AAA20, &D_801AAA30, sizeof(D_801AAA30), 1);
    task = func_800B2A84(&D_801AAA20, func_801A39A8);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A3E2C);
    return &D_801AAA20;
}
