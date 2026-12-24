/**
 * @file effect_030_9AE0.c
 * @brief Counter Laser-Eye
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_030_9AE0.h"
#include "effect/effect_030_9500.h"
#include "effect/lib/sprite.h"
#include "effect/lib/tables.h"

s32 func_801AA09C(EffectEntity *entity);

void func_801A9C4C(EffectEntity *entity);

void func_801A9B54(EffectEntity *entity);

void func_801A9AE0(EffectEntity *entity);

void func_801AA684(EffectEntity *entity);

static void func_801AA5FC(EffectEntity *entity);

static void func_801AA5C8(EffectEntity *entity);

void func_801AA554(EffectEntity *entity);

s32 func_801AA68C(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9AE0);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9B54);

void func_801A9C4C(EffectEntity *entity) {
}

static s32 func_801A9C54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9AE0, func_801A9B54, func_801A9C4C };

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

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9CFC);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9EAC);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9F0C);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9F6C);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9FD4);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA02C);

void func_801AA094(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA09C);

void func_801AA554(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9824, &D_801D74F4, 0, 45, 0);
    effectSpawnTask(&D_801D5E34, func_801AA09C, 144, entity);
    entity->pc++;
}

static void func_801AA5C8(EffectEntity *entity) {
    if (entity->unk024 == 10) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA5FC(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA684(EffectEntity *entity) {
}

s32 func_801AA68C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA554, func_801AA5C8, func_801AA5FC,
                                  func_801AA684 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AAC9C, 0, 0x80);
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

static void func_801AA768(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA77C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA790);

static void func_801AA81C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D5884, func_801AA68C, 0x58, entity);
    entity->pc++;
}

static void func_801AA874(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 20;
            entity->pc++;
        }
    }
}

static void func_801AA8D8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D4DF4, func_801A96D8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA940(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA968(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA97C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA990(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA9AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA9B4);
