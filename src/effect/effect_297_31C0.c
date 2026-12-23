/**
 * @file effect_297_31C0.c
 * @brief White Wind (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12b.h"
#include "effect/effect_297_31C0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3818_arg0;

typedef struct {
    /** 0x000 */ u8 pad0[0xEAC];
    /** 0xEAC */ EffectMesh unkEAC;
} D_801A8E5C_Struct;

extern func_800B3B54_arg2 D_801A3A58;
extern u8 D_801A8AFC[];
extern EffectAnimSet *D_801A8DE8;
extern BattleEffectSlot *D_801A8DEC;
extern func_800B2A84_List D_801A8E00;
extern func_801A3818_arg0 D_801A8E20;
extern D_801A8E5C_Struct *D_801A8E38;
extern D_801A8E5C_Struct D_801A8E5C;

s32 func_801A3818(func_801A3818_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_297/nonmatchings/effect_297_31C0", func_801A31C0);

INCLUDE_ASM("asm/ovl/effect_297/nonmatchings/effect_297_31C0", func_801A3290);

INCLUDE_ASM("asm/ovl/effect_297/nonmatchings/effect_297_31C0", func_801A333C);

INCLUDE_ASM("asm/ovl/effect_297/nonmatchings/effect_297_31C0", func_801A33D0);

INCLUDE_ASM("asm/ovl/effect_297/nonmatchings/effect_297_31C0", func_801A3818);

func_800B2A84_List *func_801A3974(EffectAnimSet *arg0) {
    func_801A3818_arg0 *task;

    func_800BB084(&D_801A8E5C);
    D_801A8E38 = &D_801A8E5C;
    D_801A8DE8 = arg0;
    D_801A8DEC = &D_800EF2D0[arg0->slot];
    func_800B3B54(D_801A8DEC, &D_801A8E5C.unkEAC, &D_801A3A58);
    func_800C2AB0(D_801A8DEC, 1);
    func_800B2A00(&D_801A8E00, &D_801A8E20, sizeof(D_801A8E20), 1);
    task = func_800B2A84(&D_801A8E00, func_801A3818);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8AFC);
    return &D_801A8E00;
}
