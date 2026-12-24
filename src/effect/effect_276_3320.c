/**
 * @file effect_276_3320.c
 * @brief X-ATM092 Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_276_3320.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A70CC_arg0;

extern u8 D_801A9068[];
extern func_800B2A84_List D_801A974C;
extern u8 D_801AE304[];
extern EffectAnimSet *D_801D6B24;
extern BattleEffectSlot *D_801D6B28;
extern func_801A70CC_arg0 D_801D6B34;
extern s32 D_801D6B4C;
extern u8 *D_801D6B50;

s32 func_801A70CC(func_801A70CC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3320);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3854);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3A78);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3BC0);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3D5C);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3E54);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3F4C);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A3FE8);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A407C);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A41CC);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4460);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4674);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A48BC);

s32 func_801A4C64(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4C90);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A5240);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A54F8);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A5924);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A596C);

s32 func_801A59D4(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A5A00);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6384);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6590);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6618);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6880);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A693C);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A70CC);

func_800B2A84_List *func_801A73AC(EffectAnimSet *arg0) {
    func_801A70CC_arg0 *task;

    func_800BB084(D_801AE304);
    D_801D6B50 = D_801AE304;
    D_801D6B4C = 0;
    D_801D6B24 = arg0;
    D_801D6B28 = &D_800EF2D0[arg0->slot];
    D_801D6B28->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A974C, &D_801D6B34, sizeof(D_801D6B34), 1);
    task = func_800B2A84(&D_801A974C, func_801A70CC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9068);
    return &D_801A974C;
}
