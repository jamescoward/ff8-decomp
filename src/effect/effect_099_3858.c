/**
 * @file effect_099_3858.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "effect.h"

static void func_80193858(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_3858", func_80193888);
