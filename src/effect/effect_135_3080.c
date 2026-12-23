/**
 * @file effect_135_3080.c
 * @brief Reflect Beam
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_135_3080.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3F78_arg0;

extern u8 D_801AC198[];
extern func_800B2A84_List D_801AC2F4;
extern u8 D_801AC32C[];
extern EffectAnimSet *D_801DF290;
extern BattleEffectSlot *D_801DF294;
extern func_801A3F78_arg0 D_801DF2A0;
extern u8 *D_801DF2B8;

s32 func_801A3F78(func_801A3F78_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3080);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3128);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A31D0);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A32D8);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A33A8);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3624);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3AB0);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3F78);

func_800B2A84_List *func_801A434C(EffectAnimSet *arg0) {
    func_801A3F78_arg0 *task;

    func_800BB084(D_801AC32C);
    D_801DF2B8 = D_801AC32C;
    D_801DF290 = arg0;
    D_801DF294 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC2F4, &D_801DF2A0, sizeof(D_801DF2A0), 1);
    task = func_800B2A84(&D_801AC2F4, func_801A3F78);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC198);
    return &D_801AC2F4;
}
