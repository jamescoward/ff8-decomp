/**
 * @file effect_310.c
 * @brief Holy War-trial/Holy War
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_310_3128.h"
#include "effect/effect_310.h"

extern EffectAnimSet *D_801A4CA4;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3778(arg0);
}

void func_801A0020(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A4CA4->anims->unk010; i++) {
        if (D_801A4CA4->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A4CA4->anims->parts[i]);
        }
    }
}
