/**
 * @file effect_015_9458.c
 * @brief Draw
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_015_9458.h"

void func_801A94FC(EffectEntity *entity);

void func_801A94B4(EffectEntity *entity);

static void func_801A9458(EffectEntity *entity);

static void func_801A9458(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A94B4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94FC(EffectEntity *entity) {
}

s32 func_801A9504(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9458, func_801A94B4, func_801A94FC };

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
