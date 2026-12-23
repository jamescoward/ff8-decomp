/**
 * @file effect_284_2F00.c
 * @brief Micro Missiles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_284_2F00.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3984_arg0;

extern u8 D_801A9168[];
extern EffectAnimSet *D_801A9500;
extern BattleEffectSlot *D_801A9504;
extern func_800B2A84_List D_801A9538;
extern func_801A3984_arg0 D_801A9548;
extern u8 *D_801A9580;
extern u8 D_801A9584[];

s32 func_801A3984(func_801A3984_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A2F00);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A2F90);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3018);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3084);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3278);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3398);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3984);

func_800B2A84_List *func_801A3DC4(EffectAnimSet *arg0) {
    func_801A3984_arg0 *task;

    func_800BB084(D_801A9584);
    D_801A9580 = D_801A9584;
    D_801A9500 = arg0;
    D_801A9504 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9538, &D_801A9548, sizeof(D_801A9548), 1);
    task = func_800B2A84(&D_801A9538, func_801A3984);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9168);
    return &D_801A9538;
}
