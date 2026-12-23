/**
 * @file effect_029_7FF0.c
 * @brief Wind Blast
 */
#include "common.h"
#include "effect/effect_029_7FF0.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"

void func_801A82B0(EffectEntity *entity);

void func_801A81CC(EffectEntity *entity);

static void func_801A8198(EffectEntity *entity);

void func_801A813C(EffectEntity *entity);

void func_801A804C(EffectEntity *entity);
// Not static yet: gcc warns about a static function with no C body, and this one is still asm.
s32 func_801A82B8(EffectEntity *entity);

static void func_801A7FF0(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A804C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A8094(EffectEntity *entity) {
}

static s32 func_801A809C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7FF0, func_801A804C, func_801A8094 };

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

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A813C);

static void func_801A8198(EffectEntity *entity) {
    if (entity->unk024 == 41) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A81CC);

void func_801A82B0(EffectEntity *entity) {
}

s32 func_801A82B8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A813C, func_801A8198, func_801A81CC,
                                  func_801A82B0 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A87D0, 0, 0x80);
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

static void func_801A8394(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A83A8(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A83BC);

static void func_801A842C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D1EDC, func_801A82B8, 88, entity);
    entity->pc++;
}

static void func_801A8484(EffectEntity *entity) {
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

static void func_801A84E4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A84F8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8520(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8534(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8548(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8564(void) {
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A856C);
