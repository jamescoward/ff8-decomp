/**
 * @file effect_281_2F00.c
 * @brief Shotgun
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_281_2F00.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3678_arg0;

extern u8 D_801A8198[];
extern EffectAnimSet *D_801A8378;
extern BattleEffectSlot *D_801A837C;
extern func_800B2A84_List D_801A83B0;
extern func_801A3678_arg0 D_801A83C0;
extern u8 *D_801A8420;
extern u8 D_801A8424[];

s32 func_801A3678(func_801A3678_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A2F00);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A2F90);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A3018);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A3108);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A3210);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A3298);

INCLUDE_ASM("asm/ovl/effect_281/nonmatchings/effect_281_2F00", func_801A3678);

func_800B2A84_List *func_801A38D4(EffectAnimSet *arg0) {
    func_801A3678_arg0 *task;

    func_800BB084(D_801A8424);
    D_801A8420 = D_801A8424;
    D_801A8378 = arg0;
    D_801A837C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A83B0, &D_801A83C0, sizeof(D_801A83C0), 1);
    task = func_800B2A84(&D_801A83B0, func_801A3678);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8198);
    return &D_801A83B0;
}
