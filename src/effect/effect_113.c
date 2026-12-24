/**
 * @file effect_113.c
 * @brief Bad Breath
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_113_1B90.h"
#include "effect/effect_113.h"

extern EffectAnimSet *D_801CA928;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A277C(arg0);
}

void func_801A0020(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801CA928->anims->unk010; i++) {
        if (D_801CA928->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801CA928->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A00F0);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A0624);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A07E4);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A09B8);
