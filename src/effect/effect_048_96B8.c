/**
 * @file effect_048_96B8.c
 * @brief Magma Breath
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_048_96B8.h"
#include "effect/lib/tint.h"
#include "effect/lib/particle.h"
#include "effect/lib/tables.h"

static s32 func_801A9FF8(EffectEntity *entity);

static s32 func_801A9F34(EffectEntity *entity);

void func_801A96B8(EffectDrawScript *script);

void func_801AA1C0(EffectEntity *entity);

static void func_801AA138(EffectEntity *entity);

static void func_801AA104(EffectEntity *entity);

void func_801AA090(EffectEntity *entity);

void func_801A9FF0(EffectEntity *entity);

static void func_801A9FD4(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A9F2C(EffectEntity *entity);

static void func_801A9EE4(EffectEntity *entity);

void func_801A9E88(EffectEntity *entity);

void func_801A9DE0(EffectEntity *entity);

void func_801A9D84(EffectEntity *entity);

void func_801A9D6C(EffectEntity *entity);

void func_801A9CC4(EffectEntity *entity);

void func_801A9C5C(EffectEntity *entity);

static void func_801A9C10(EffectEntity *entity);

s32 func_801A9DE8(EffectEntity *entity);

s32 func_801AA1C8(EffectEntity *entity);

s32 func_801A9960(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A96B8);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9960);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9B7C);

static void func_801A9C10(EffectEntity *entity) {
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

void func_801A9C5C(EffectEntity *entity) {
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

void func_801A9CC4(EffectEntity *entity) {
}

static s32 func_801A9CCC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9C10, func_801A9C5C, func_801A9CC4 };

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

void func_801A9D6C(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9D84(EffectEntity *entity) {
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

void func_801A9DE0(EffectEntity *entity) {
}

s32 func_801A9DE8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9D6C, func_801A9D84, func_801A9DE0 };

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

void func_801A9E88(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A96B8(script);
        func_801A9960(entity);
        entity->pc++;
    }
}

static void func_801A9EE4(EffectEntity *entity) {
    if (func_801A9960(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9F2C(EffectEntity *entity) {
}

static s32 func_801A9F34(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9E88, func_801A9EE4, func_801A9F2C };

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

static void func_801A9FD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9FF0(EffectEntity *entity) {
}

static s32 func_801A9FF8(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A9FD4, func_801A9FF0 };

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

void func_801AA090(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9F34, &D_801B3160, 15, 40, 0);
    effectSpawnTask(&D_801E1050, func_801A9FF8, 88, entity);
    entity->pc++;
}

static void func_801AA104(EffectEntity *entity) {
    if (entity->unk024 == 28) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA138(EffectEntity *entity) {
    if (entity->unk024 >= 55) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA1C0(EffectEntity *entity) {
}

s32 func_801AA1C8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA090, func_801AA104, func_801AA138, func_801AA1C0 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AA82C, 0, 0x80);
    }
    if (entity->unk024 == 4) {
        EffectTintScript *child =
            effectSpawnTask(&D_801E0960, effectTintPlay, sizeof(EffectTintScript), entity);

        child->steps = D_801AA7EC;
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

static void func_801AA2D8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2EC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA300);

static void func_801AA390(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E0890, func_801AA1C8, 0x58, entity);
    entity->pc++;
}

static void func_801AA3E8(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 27;
            entity->pc++;
        }
    }
}

static void func_801AA44C(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801DFE00, func_801A9DE8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA4B4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA4DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA4F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA504(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA520(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA528);
