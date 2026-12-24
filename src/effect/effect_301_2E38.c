#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "effect/effect_301_2E38.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A48B4_arg0;

extern u8 D_801A6BE4[];
extern EffectAnimSet *D_801A6F0C;
extern BattleEffectSlot *D_801A6F10;
extern func_800B2A84_List D_801A6F44;
extern func_801A48B4_arg0 D_801A6F54;
extern s32 D_801A6F6C;
extern s32 D_801A6F70;
extern s32 D_801A6F74;
extern s32 D_801A6F78;
extern u8 *D_801A6F80;
extern u8 D_801A6F88[];

s32 func_801A48B4(func_801A48B4_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A2E38);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3258);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A33A0);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A343C);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3CE0);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3E90);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4094);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4188);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A440C);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A455C);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4660);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A48B4);

func_800B2A84_List *func_801A4B2C(EffectAnimSet *arg0) {
    func_801A48B4_arg0 *task;

    func_800BB084(D_801A6F88);
    D_801A6F80 = D_801A6F88;
    D_801A6F0C = arg0;
    D_801A6F70 = D_800EF2D0[0].flags;
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F74 = D_800EF2D0[1].flags;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F78 = D_800EF2D0[2].flags;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F10 = &D_800EF2D0[arg0->slot];
    D_801A6F6C = D_801A6F10->flags;
    D_801A6F10->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801A6F44, &D_801A6F54, sizeof(D_801A6F54), 1);
    task = func_800B2A84(&D_801A6F44, func_801A48B4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800BD594();
    func_800C3BE0(D_801A6BE4);
    return &D_801A6F44;
}
