/**
 * @file effect_053_9178.c
 * @brief Mega-Potion
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect/effect_053_9178.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801A997C(EffectEntity *entity);

static void func_801A9960(EffectEntity *entity);

static void func_801A994C(EffectEntity *entity);

static void func_801A9938(EffectEntity *entity);

static void func_801A9910(EffectEntity *entity);

static void func_801A98A8(EffectEntity *entity);

void func_801A9844(EffectEntity *entity);

static void func_801A97EC(EffectEntity *entity);

void func_801A975C(EffectEntity *entity);

static void func_801A9748(EffectEntity *entity);

static void func_801A9734(EffectEntity *entity);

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

void func_801A93F0(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

static void func_801A944C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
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

void func_801A975C(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801D5348;
        D_801D5348 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D5348;
        D_801D5348 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D55D8, func_801A9234, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A97EC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D6308, func_801A9658, 0x58, entity);
    entity->pc++;
}

void func_801A9844(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02B < entity->unk05A - 1) {
            entity->unk02B++;
            entity->unk02E++;
            entity->pc--;
        } else {
            *(s16 *)entity->unk060 = 30;
            entity->pc++;
        }
    }
}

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

void func_801A997C(EffectEntity *entity) {
}

s32 func_801A9984(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A9734, func_801A9748, func_801A975C, func_801A97EC, func_801A9844,
        func_801A98A8, func_801A9910, func_801A9938, func_801A994C, func_801A9960,
        func_801A997C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D60B0;
        D_801D60AC = D_801D60B8;
    } else {
        g_effectPrimCursor = D_801D60B4;
        D_801D60AC = D_801D60BC;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D6308);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D55D8);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
