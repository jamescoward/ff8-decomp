/**
 * @file effect_120_3028.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_120_3028.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3254_arg0;

extern u8 D_801A98F8[];
extern func_800B2A84_List D_801A9BA8;
extern u8 D_801A9BB8[];
extern EffectAnimSet *D_801DA214;
extern BattleEffectSlot *D_801DA218;
extern func_801A3254_arg0 D_801DA220;
extern u8 *D_801DA238;

s32 func_801A3254(func_801A3254_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_120/nonmatchings/effect_120_3028", func_801A3028);

INCLUDE_ASM("asm/ovl/effect_120/nonmatchings/effect_120_3028", func_801A3254);

func_800B2A84_List *func_801A3444(EffectAnimSet *arg0) {
    func_801A3254_arg0 *task;

    func_800BB084(D_801A9BB8);
    D_801DA238 = D_801A9BB8;
    D_801DA214 = arg0;
    D_801DA218 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9BA8, &D_801DA220, sizeof(D_801DA220), 1);
    task = func_800B2A84(&D_801A9BA8, func_801A3254);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A98F8);
    return &D_801A9BA8;
}
