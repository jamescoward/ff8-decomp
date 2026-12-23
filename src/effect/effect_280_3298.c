/**
 * @file effect_280_3298.c
 * @brief Full Cure
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_280_3298.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3678_arg0;

extern u8 D_801A6FF4[];
extern EffectAnimSet *D_801A7288;
extern BattleEffectSlot *D_801A728C;
extern func_800B2A84_List D_801A72C0;
extern func_801A3678_arg0 D_801A72D0;
extern s32 D_801A72E8;
extern u8 *D_801A72F0;
extern u8 D_801A7314[];

s32 func_801A3678(func_801A3678_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_280/nonmatchings/effect_280_3298", func_801A3298);

INCLUDE_ASM("asm/ovl/effect_280/nonmatchings/effect_280_3298", func_801A3368);

INCLUDE_ASM("asm/ovl/effect_280/nonmatchings/effect_280_3298", func_801A340C);

INCLUDE_ASM("asm/ovl/effect_280/nonmatchings/effect_280_3298", func_801A3524);

INCLUDE_ASM("asm/ovl/effect_280/nonmatchings/effect_280_3298", func_801A3678);

func_800B2A84_List *func_801A38A8(EffectAnimSet *arg0) {
    func_801A3678_arg0 *task;

    func_800BB084(D_801A7314);
    D_801A72F0 = D_801A7314;
    D_801A72E8 = rand();
    D_801A7288 = arg0;
    D_801A728C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A72C0, &D_801A72D0, sizeof(D_801A72D0), 1);
    task = func_800B2A84(&D_801A72C0, func_801A3678);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6FF4);
    return &D_801A72C0;
}
