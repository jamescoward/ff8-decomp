/**
 * @file effect_043_8DDC.c
 * @brief Melting Bubble
 */
#include "common.h"
#include "effect/effect_043_8DDC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

void func_801A8DDC(EffectDrawScript *script);

void func_801A9524(EffectEntity *entity);

static void func_801A949C(EffectEntity *entity);

static void func_801A9468(EffectEntity *entity);

static void func_801A9410(EffectEntity *entity);

void func_801A9368(EffectEntity *entity);

static void func_801A9320(EffectEntity *entity);

void func_801A92C4(EffectEntity *entity);

s32 func_801A9370(EffectEntity *entity);

s32 func_801A9084(EffectEntity *entity);
s32 func_801A952C(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A8DDC);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9084);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9230);

void func_801A92C4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8DDC(script);
        func_801A9084(entity);
        entity->pc++;
    }
}

static void func_801A9320(EffectEntity *entity) {
    if (func_801A9084(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9368(EffectEntity *entity) {
}

s32 func_801A9370(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A92C4, func_801A9320, func_801A9368 };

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

static void func_801A9410(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9370, &D_801AAC84, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A9468(EffectEntity *entity) {
    if (entity->unk024 == 60) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A949C(EffectEntity *entity) {
    if (entity->unk024 >= 60) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9524(EffectEntity *entity) {
}

s32 func_801A952C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9410, func_801A9468, func_801A949C,
                                  func_801A9524 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A9A48, 0, 0x80);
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

static void func_801A9608(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A961C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9630);

static void func_801A96A4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D929C, func_801A952C, 0x58, entity);
    entity->pc++;
}

static void func_801A96FC(EffectEntity *entity) {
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

static void func_801A975C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9770(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9798(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A97AC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A97C0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A97DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A97E4);
