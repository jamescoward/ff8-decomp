/**
 * @file effect_042_script.c
 * @brief Shoot: its own draw-script runner and frame handlers.
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_042_script.h"
#include "effect/lib/particle.h"

void func_801A8E7C(EffectDrawScript *script);

void func_801A94D0(EffectEntity *entity);

static void func_801A9488(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

s32 func_801A9124(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A8E7C);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9124);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9398);

void func_801A942C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8E7C(script);
        func_801A9124(entity);
        entity->pc++;
    }
}

static void func_801A9488(EffectEntity *entity) {
    if (func_801A9124(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A942C, func_801A9488, func_801A94D0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9578);
