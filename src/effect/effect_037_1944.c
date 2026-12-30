/**
 * @file effect_037_1944.c
 * @brief Drink Magic
 */
#include "common.h"
#include "effect/effect_037_1944.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libgte.h"

#ifdef NON_MATCHING
s32 func_801A1944(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    BattleEffectSlot *target;
    s32 i;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 max;

    for (i = 0, max = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
        target = &D_800EF2D0[entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0];
        dx = target->pos.vx - slot->pos.vx;
        dz = target->pos.vz - slot->pos.vz;
        dist = SquareRoot0(dx * dx + dz * dz);
        if (dist > max) {
            max = dist;
        }
    }
    return max;
}
#else
INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_1944", func_801A1944);
#endif
