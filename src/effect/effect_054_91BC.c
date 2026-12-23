/**
 * @file effect_054_91BC.c
 * @brief Everyone's Grudge
 */
#include "common.h"
#include "effect/effect_054_91BC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"

void func_801A9694(EffectEntity *entity);

static void func_801A960C(EffectEntity *entity);

static void func_801A95D8(EffectEntity *entity);

static void func_801A9580(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

static s32 func_801A94E0(EffectEntity *entity);

static s32 func_801A9394(EffectEntity *entity);

void func_801A9208(EffectEntity *entity);
void func_801A9318(EffectEntity *entity);
void func_801A9330(EffectEntity *entity);
static void func_801A9490(EffectEntity *entity);

static s32 func_801A9278(EffectEntity *entity);

static void func_801A97A0(EffectEntity *entity);

static void func_801A91BC(EffectEntity *entity) {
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

void func_801A9208(EffectEntity *entity) {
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

void func_801A9270(EffectEntity *entity) {
}

static s32 func_801A9278(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A91BC, func_801A9208, func_801A9270 };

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

void func_801A9318(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9330(EffectEntity *entity) {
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

void func_801A938C(EffectEntity *entity) {
}

static s32 func_801A9394(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9318, func_801A9330, func_801A938C };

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

static void func_801A9434(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

static void func_801A9490(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94D8(EffectEntity *entity) {
}

static s32 func_801A94E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9434, func_801A9490, func_801A94D8 };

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

static void func_801A9580(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A94E0, &D_801D3160, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A95D8(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A960C(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9694(EffectEntity *entity) {
}

s32 func_801A969C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9580, func_801A95D8, func_801A960C,
                                  func_801A9694 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A9C58, 0, 0x80);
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

static void func_801A9778(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A978C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A97A0(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801D2410;
        D_801D2410 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D2410;
        D_801D2410 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D26A0, func_801A9278, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A982C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D3130, func_801A969C, 0x58, entity);
    entity->pc++;
}

static void func_801A9884(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 15;
            entity->pc++;
        }
    }
}

static void func_801A98E8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D26A0, func_801A9394, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A9950(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9978(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A998C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A99A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A99BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_054/nonmatchings/effect_054_91BC", func_801A99C4);
