/**
 * @file effect_299_2F18.c
 * @brief Micro Missiles (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_299_2F18.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A3A00_arg0;

extern u8 D_801AAD54[];
extern EffectAnimSet *D_801AB28C;
extern BattleEffectSlot *D_801AB290;
extern func_800B2A84_List D_801AB2C4;
extern func_801A3A00_arg0 D_801AB2D4;
extern u8 *D_801AB30C;
extern u8 D_801AB310[];

s32 func_801A3A00(func_801A3A00_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A2F18);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A2FA8);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A3030);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A309C);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A318C);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A3290);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A33B0);

INCLUDE_ASM("asm/ovl/effect_299/nonmatchings/effect_299_2F18", func_801A3A00);

func_800B2A84_List *func_801A3E3C(EffectAnimSet *arg0) {
    func_801A3A00_arg0 *task;

    func_800BB084(D_801AB310);
    D_801AB30C = D_801AB310;
    D_801AB28C = arg0;
    D_801AB290 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB2C4, &D_801AB2D4, sizeof(D_801AB2D4), 1);
    task = func_800B2A84(&D_801AB2C4, func_801A3A00);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AAD54);
    return &D_801AB2C4;
}
