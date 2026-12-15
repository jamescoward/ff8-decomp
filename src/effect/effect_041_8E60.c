/**
 * @file effect_041_8E60.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"

s32 func_801A9108(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A8E60);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A9108);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A93E0);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A9474);

static void func_801A94D0(EffectEntity *entity) {
    if (func_801A9108(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9518(void) {
}

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A9520);
