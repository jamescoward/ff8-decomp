/**
 * @file effect_033_8DDC.c
 * @brief Shell
 */
#include "common.h"
#include "effect/effect_033_8DDC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/particle.h"

void func_801A8DDC(EffectDrawScript *script);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A9570(EffectEntity *entity);

static void func_801A9528(EffectEntity *entity);

void func_801A94CC(EffectEntity *entity);

void func_801A9308(EffectEntity *entity);

void func_801A92A0(EffectEntity *entity);

static void func_801A9254(EffectEntity *entity);

void func_801A9424(EffectEntity *entity);

void func_801A93C8(EffectEntity *entity);

void func_801A93B0(EffectEntity *entity);

s32 func_801A9098(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8DDC", func_801A8DDC);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8DDC", func_801A9098);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8DDC", func_801A91C0);

static void func_801A9254(EffectEntity *entity) {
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

void func_801A92A0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A9308(EffectEntity *entity) {
}

s32 func_801A9310(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9254, func_801A92A0, func_801A9308 };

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

void func_801A93B0(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A93C8(EffectEntity *entity) {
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

void func_801A9424(EffectEntity *entity) {
}

s32 func_801A942C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A93B0, func_801A93C8, func_801A9424 };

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

void func_801A94CC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8DDC(script);
        func_801A9098(entity);
        entity->pc++;
    }
}

static void func_801A9528(EffectEntity *entity) {
    if (func_801A9098(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9570(EffectEntity *entity) {
}

s32 func_801A9578(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A94CC, func_801A9528, func_801A9570 };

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
