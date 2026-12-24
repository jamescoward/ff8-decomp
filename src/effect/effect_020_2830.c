/**
 * @file effect_020_2830.c
 * @brief NORG Pod Opening
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_020_2830.h"

void func_801A2C00(EffectEntity *entity);
void func_801A2830(EffectEntity *entity);
void func_801A2878(EffectEntity *entity);
void func_801A2EBC(EffectEntity *entity);
static void func_801A2F14(EffectEntity *entity);

void func_801A2830(EffectEntity *entity) {
    if (D_801D0300 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A2878);

static void func_801A2B34(EffectEntity *entity) {
}

s32 func_801A2B3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2830, func_801A2878, func_801A2B34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A2C00);

void func_801A2EBC(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2C00(entity);
        entity->pc++;
    }
}

static void func_801A2F14(EffectEntity *entity) {
    func_801A2C00(entity);
}

static void func_801A2F34(EffectEntity *entity) {
}

s32 func_801A2F3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2EBC, func_801A2F14, func_801A2F34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
        entity->unk038.vz++;
    }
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
