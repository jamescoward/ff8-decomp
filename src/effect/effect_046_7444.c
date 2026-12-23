/**
 * @file effect_046_7444.c
 * @brief Sigh
 */
#include "common.h"
#include "effect/effect_046_7444.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A7760(EffectEntity *entity);

void func_801A7718(EffectEntity *entity);

static void func_801A76BC(EffectEntity *entity);

void func_801A7614(EffectEntity *entity);

void func_801A75B8(EffectEntity *entity);

void func_801A75A0(EffectEntity *entity);

void func_801A74F8(EffectEntity *entity);

static void func_801A7490(EffectEntity *entity);

static void func_801A7444(EffectEntity *entity);

static void func_801A7444(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

static void func_801A7490(EffectEntity *entity) {
    BattleTint *tint = D_800EF738; // indexing D_800EF738 in the loop doesn't match, the pointer walk does
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x400) {
        entity->pos.vx = 0x400;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A74F8(EffectEntity *entity) {
}

s32 func_801A7500(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7444, func_801A7490, func_801A74F8 };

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

void func_801A75A0(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A75B8(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A7614(EffectEntity *entity) {
}

s32 func_801A761C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A75A0, func_801A75B8, func_801A7614 };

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

static void func_801A76BC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A7718(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7760(EffectEntity *entity) {
}

s32 func_801A7768(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A76BC, func_801A7718, func_801A7760 };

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
