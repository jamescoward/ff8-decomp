/**
 * @file effect_017_1038.c
 * @brief Elvoret Entrance
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/fill.h"
#include "effect/effect_017_1038.h"

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s32 unkC[2];
} func_801A15D4_arg0;

extern u8 D_801A324C[];
extern func_800B2A84_List D_801A3818;
extern u8 D_801A3828[];
extern EffectAnimSet *D_801C5064;
extern BattleEffectSlot *D_801C5068;
extern func_801A15D4_arg0 D_801C5074[1];
extern u8 *D_801C508C;

s32 func_801A15D4(func_801A15D4_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_017/nonmatchings/effect_017_1038", func_801A1038);

INCLUDE_ASM("asm/ovl/effect_017/nonmatchings/effect_017_1038", func_801A111C);

INCLUDE_ASM("asm/ovl/effect_017/nonmatchings/effect_017_1038", func_801A15D4);

func_800B2A84_List *func_801A17A8(EffectAnimSet *arg0) {
    func_801A15D4_arg0 *task;

    func_800BB084(D_801A3828);
    D_801C508C = D_801A3828;
    D_801C5064 = arg0;
    D_801C5068 = &D_800EF2D0[arg0->slot];
    D_801C5068->pos.vy = -5440;
    D_801C5068->flags |= BATTLE_SLOT_FLAG_UNK1000;
    func_800B2A00(&D_801A3818, D_801C5074, sizeof(D_801C5074[0]), 1);
    task = func_800B2A84(&D_801A3818, func_801A15D4);
    effectFillWords(task->unkC, 0, 2);
    func_800C3BE0(D_801A324C);
    return &D_801A3818;
}
