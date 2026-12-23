/**
 * @file effect_127_3028.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_127_3028.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3254_arg0;

extern u8 D_801AD204[];
extern func_800B2A84_List D_801AD478;
extern u8 D_801AD488[];
extern EffectAnimSet *D_801DDD30;
extern BattleEffectSlot *D_801DDD34;
extern func_801A3254_arg0 D_801DDD3C;
extern u8 *D_801DDD54;

s32 func_801A3254(func_801A3254_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127_3028", func_801A3028);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127_3028", func_801A3254);

func_800B2A84_List *func_801A3444(EffectAnimSet *arg0) {
    func_801A3254_arg0 *task;

    func_800BB084(D_801AD488);
    D_801DDD54 = D_801AD488;
    D_801DDD30 = arg0;
    D_801DDD34 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AD478, &D_801DDD3C, sizeof(D_801DDD3C), 1);
    task = func_800B2A84(&D_801AD478, func_801A3254);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AD204);
    return &D_801AD478;
}
