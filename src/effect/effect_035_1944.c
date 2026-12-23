/**
 * @file effect_035_1944.c
 * @brief Life
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_035_1944.h"
#include "effect/lib/sprite.h"

void func_801A2190(EffectEntity *entity);

static void func_801A2134(EffectEntity *entity);

static void func_801A2120(EffectEntity *entity);

s32 func_801A26AC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A1944);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A19D0);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A1BBC);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A1DFC);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A1EEC);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A1FF0);

static void func_801A2120(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2134(EffectEntity *entity) {
    entity->pos.vy += entity->unk05A;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2190(EffectEntity *entity) {
}

static s32 func_801A2198(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2120, func_801A2134, func_801A2190 };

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

static void func_801A2240(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2254);

void func_801A235C(void) {
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2364);

static void func_801A2424(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2438(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2480(void) {
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2488);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2548);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2588);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A25C4);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A2618);

void func_801A26A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A26AC);

static void func_801A27C8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A27DC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C46A4, func_801A26AC, 0x64, entity);
    entity->pc++;
}

static void func_801A2834(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A2884(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A28B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035_1944", func_801A28BC);
