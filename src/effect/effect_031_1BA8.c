/**
 * @file effect_031_1BA8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_1BA8.h"
#include "effect/lib/sprite.h"

void func_801A2808(EffectEntity *entity);

static void func_801A27EC(EffectEntity *entity);

void func_801A273C(EffectEntity *entity);

void func_801A2694(EffectEntity *entity);

void func_801A2640(EffectEntity *entity);

void func_801A2590(EffectEntity *entity);

static void func_801A2548(EffectEntity *entity);

void func_801A2524(EffectEntity *entity);

void func_801A247C(EffectEntity *entity);

void func_801A2258(EffectEntity *entity);

void func_801A203C(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1BA8);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1D3C);

void func_801A1E68(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1E70);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A203C);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2258);

void func_801A247C(EffectEntity *entity) {
}

s32 func_801A2484(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A203C, func_801A2258, func_801A247C };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2524);

static void func_801A2548(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2590(EffectEntity *entity) {
}

s32 func_801A2598(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2524, func_801A2548, func_801A2590 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2640);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2694);

void func_801A273C(EffectEntity *entity) {
}

s32 func_801A2744(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2640, func_801A2694, func_801A273C };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

static void func_801A27EC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A2808(EffectEntity *entity) {
}

s32 func_801A2810(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A27EC, func_801A2808 };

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
