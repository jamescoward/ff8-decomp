/**
 * @file effect_053_8D4C.c
 * @brief Mega-Potion
 */
#include "common.h"
#include "effect/effect_053_8D4C.h"
#include "effect.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"

void func_801A9650(EffectEntity *entity);

static void func_801A95C8(EffectEntity *entity);

static void func_801A9594(EffectEntity *entity);

static void func_801A953C(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

#define EFFECT_TINT_MAX 0x400

void func_801A9494(EffectEntity *entity);

static void func_801A944C(EffectEntity *entity);

void func_801A93F0(EffectEntity *entity);

void func_801A9348(EffectEntity *entity);

void func_801A92EC(EffectEntity *entity);

void func_801A92D4(EffectEntity *entity);

void func_801A922C(EffectEntity *entity);

void func_801A91C4(EffectEntity *entity);

static void func_801A9178(EffectEntity *entity);

s32 func_801A9350(EffectEntity *entity);

s32 func_801A9658(EffectEntity *entity);

s32 func_801A949C(EffectEntity *entity);

s32 func_801A8FBC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A8D4C);

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A8FBC);

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A90E4);

static void func_801A9178(EffectEntity *entity) {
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

void func_801A91C4(EffectEntity *entity) {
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

void func_801A922C(EffectEntity *entity) {
}

static s32 func_801A9234(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9178, func_801A91C4, func_801A922C };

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

void func_801A92D4(EffectEntity *entity) {
    entity->pos.vx = 0x400;
    entity->pc++;
}

void func_801A92EC(EffectEntity *entity) {
    // The match needs a pointer walk here: indexing D_800EF738 builds its address too late.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= 0x100;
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

void func_801A9348(EffectEntity *entity) {
}

s32 func_801A9350(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A92D4, func_801A92EC, func_801A9348 };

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

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A93F0);

static void func_801A944C(EffectEntity *entity) {
    if (func_801A8FBC(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9494(EffectEntity *entity) {
}

s32 func_801A949C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A93F0, func_801A944C, func_801A9494 };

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

static void func_801A953C(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A949C, &D_801AAA68, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A9594(EffectEntity *entity) {
    if (entity->unk024 == 10) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A95C8(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9650(EffectEntity *entity) {
}

s32 func_801A9658(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A953C, func_801A9594, func_801A95C8,
                                  func_801A9650 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A9C18, 0, 0x80);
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

static void func_801A9734(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9748(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A975C);

static void func_801A97EC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D6308, func_801A9658, 0x58, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A9844);

static void func_801A98A8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D55D8, func_801A9350, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A9910(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9938(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A994C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9960(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A997C(void) {
}

INCLUDE_ASM("asm/ovl/effect_053/nonmatchings/effect_053_8D4C", func_801A9984);
