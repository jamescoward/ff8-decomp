/**
 * @file effect_323_3134.c
 * @brief Metsu
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_323_3134.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4084_arg0;

extern u8 D_801A453C[];
extern EffectAnimSet *D_801A7918;
extern BattleEffectSlot *D_801A791C;
extern func_800B2A84_List D_801A7960;
extern func_801A4084_arg0 D_801A7970;
extern u8 *D_801A7988;
extern u8 D_801A798C[];

s32 func_801A4084(func_801A4084_arg0 *arg0);

void func_801A3134(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A7918->anims->unk010; i++) {
        if (D_801A7918->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A7918->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A3204);

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A3318);

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A3380);

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A34B8);

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A4084);

func_800B2A84_List *func_801A446C(EffectAnimSet *arg0) {
    func_801A4084_arg0 *task;

    func_800BB084(D_801A798C);
    D_801A7988 = D_801A798C;
    D_801A7918 = arg0;
    D_801A791C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A7960, &D_801A7970, sizeof(D_801A7970), 1);
    task = func_800B2A84(&D_801A7960, func_801A4084);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A453C);
    return &D_801A7960;
}
