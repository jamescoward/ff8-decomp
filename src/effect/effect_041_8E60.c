/**
 * @file effect_041_8E60.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_041_8E60.h"
#include "effect/lib/particle.h"

void func_801A8E60(EffectDrawScript *script);

void func_801A9518(EffectEntity *entity);

static void func_801A94D0(EffectEntity *entity);

void func_801A9474(EffectEntity *entity);

s32 func_801A9108(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A8E60);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_8E60", func_801A9108);

void func_801A93E0(s16 slot) {
    BattleEffectSlot *entry = &D_800EF2D0[slot];

    s16 span = (s16)((u16)entry->unk03C - entry->unk036) * 3;

    if (span > 0x4000) {
        span = 0x4000;
    } else if (span < 0x400) {
        span = 0x400;
    }
    g_effectDrawList->unk21C = span;
    g_effectDrawList->unk218 = span;
    g_effectDrawList->unk214 = span;
}

void func_801A9474(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8E60(script);
        func_801A9108(entity);
        entity->pc++;
    }
}

static void func_801A94D0(EffectEntity *entity) {
    if (func_801A9108(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9518(EffectEntity *entity) {
}

s32 func_801A9520(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9474, func_801A94D0, func_801A9518 };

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
