/**
 * @file effect_042_script.c
 * @brief Shoot: its own draw-script runner and frame handlers.
 */
#include "common.h"
#include "effect.h"

s32 func_801A9124(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A8E7C);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9124);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9398);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A942C);

static void func_801A9488(EffectEntity *entity) {
    if (func_801A9124(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A94D8);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9578);
