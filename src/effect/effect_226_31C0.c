/**
 * @file effect_226_31C0.c
 * @brief White Wind
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_226_31C0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3890_arg0;

extern u8 D_801A6FEC[];
extern EffectAnimSet *D_801A71E0;
extern BattleEffectSlot *D_801A71E4;
extern func_800B2A84_List D_801A71F8;
extern func_801A3890_arg0 D_801A7218;
extern u8 *D_801A7230;
extern u8 D_801A7254[];

s32 func_801A3890(func_801A3890_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_226/nonmatchings/effect_226_31C0", func_801A31C0);

INCLUDE_ASM("asm/ovl/effect_226/nonmatchings/effect_226_31C0", func_801A3290);

INCLUDE_ASM("asm/ovl/effect_226/nonmatchings/effect_226_31C0", func_801A333C);

INCLUDE_ASM("asm/ovl/effect_226/nonmatchings/effect_226_31C0", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_226/nonmatchings/effect_226_31C0", func_801A3890);

func_800B2A84_List *func_801A39EC(EffectAnimSet *arg0) {
    func_801A3890_arg0 *task;

    func_800BB084(D_801A7254);
    D_801A7230 = D_801A7254;
    D_801A71E0 = arg0;
    D_801A71E4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A71F8, &D_801A7218, sizeof(D_801A7218), 1);
    task = func_800B2A84(&D_801A71F8, func_801A3890);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6FEC);
    return &D_801A71F8;
}
