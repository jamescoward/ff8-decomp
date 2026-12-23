/**
 * @file effect_042.c
 * @brief Shoot
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_042.h"

void func_801ADBFC(EffectEntity *entity);

static void func_801ADBE0(EffectEntity *entity);

void func_801ADB40(EffectEntity *entity);

void func_801AD9E8(EffectEntity *entity);

void func_801ADD58(EffectEntity *entity);

void func_801ADCE0(EffectEntity *entity);

void func_801ADC9C(EffectEntity *entity);

s32 func_801ADFE0(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AD6C8);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AD740);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AD864);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AD984);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AD9E8);

void func_801ADB40(EffectEntity *entity) {
}

static s32 func_801ADB48(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801AD9E8, func_801ADB40 };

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

static void func_801ADBE0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ADBFC(EffectEntity *entity) {
}

static s32 func_801ADC04(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801ADBE0, func_801ADBFC };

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

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801ADC9C);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801ADCE0);

void func_801ADD58(EffectEntity *entity) {
}

s32 func_801ADD60(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADC9C, func_801ADCE0, func_801ADD58 };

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

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801ADE00);

static void func_801ADEC0(EffectEntity *entity) {
    if (entity->unk024 == 125) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801ADEF4);

void func_801ADFD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801ADFE0);

static void func_801AE0BC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE0D0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AE0E4);

static void func_801AE150(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DD030, func_801ADFE0, 0x58, entity);
    entity->pc++;
}

static void func_801AE1A8(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801AE208(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE21C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AE244(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE258(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE26C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE288(void) {
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042", func_801AE290);
