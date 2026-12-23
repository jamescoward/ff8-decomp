/**
 * @file effect_067_9B14.c
 * @brief Remedy/Remedy+
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_067_9B14.h"
#include "effect/lib/tables.h"
#include "effect/lib/common.h"
#include "effect/effect_067.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801AA318(EffectEntity *entity);

static void func_801AA2FC(EffectEntity *entity);

static void func_801AA2E8(EffectEntity *entity);

static void func_801AA2D4(EffectEntity *entity);

static void func_801AA2AC(EffectEntity *entity);

static void func_801AA244(EffectEntity *entity);

static void func_801AA1E0(EffectEntity *entity);

static void func_801AA188(EffectEntity *entity);

void func_801AA0F8(EffectEntity *entity);

static void func_801AA0E4(EffectEntity *entity);

static void func_801AA0D0(EffectEntity *entity);

void func_801A9FEC(EffectEntity *entity);

static void func_801A9F64(EffectEntity *entity);

static void func_801A9F30(EffectEntity *entity);

static void func_801A9ED8(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A9E30(EffectEntity *entity);

void func_801A9DE8(EffectEntity *entity);

static void func_801A9D8C(EffectEntity *entity);

void func_801A9CE4(EffectEntity *entity);

void func_801A9C88(EffectEntity *entity);

void func_801A9C70(EffectEntity *entity);

void func_801A9BC8(EffectEntity *entity);

void func_801A9B60(EffectEntity *entity);

static void func_801A9B14(EffectEntity *entity);

s32 func_801A9E38(EffectEntity *entity);

s32 func_801A9CEC(EffectEntity *entity);

s32 func_801A9FF4(EffectEntity *entity);

static void func_801A9B14(EffectEntity *entity) {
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

void func_801A9B60(EffectEntity *entity) {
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

void func_801A9BC8(EffectEntity *entity) {
}

static s32 func_801A9BD0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9B14, func_801A9B60, func_801A9BC8 };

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

void func_801A9C70(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9C88(EffectEntity *entity) {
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

void func_801A9CE4(EffectEntity *entity) {
}

s32 func_801A9CEC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9C70, func_801A9C88, func_801A9CE4 };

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

static void func_801A9D8C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A9DE8(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9E30(EffectEntity *entity) {
}

s32 func_801A9E38(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9D8C, func_801A9DE8, func_801A9E30 };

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

static void func_801A9ED8(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9E38, &D_801D533C, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A9F30(EffectEntity *entity) {
    if (entity->unk024 == 20) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A9F64(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9FEC(EffectEntity *entity) {
}

s32 func_801A9FF4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9ED8, func_801A9F30, func_801A9F64,
                                  func_801A9FEC };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AA5B4, 0, 0x80);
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

static void func_801AA0D0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA0E4(EffectEntity *entity) {
    entity->pc++;
}

void func_801AA0F8(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both banks are carved out of the same byte arena behind the TIM
        g_effectEmitterBank = (EffectEmitter *)D_801D45EC;
        D_801D45EC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D45EC;
        D_801D45EC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D487C, func_801A9BD0, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA188(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D530C, func_801A9FF4, 0x58, entity);
    entity->pc++;
}

static void func_801AA1E0(EffectEntity *entity) {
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

static void func_801AA244(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D487C, func_801A9CEC, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA2AC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA2D4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2E8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2FC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA318(EffectEntity *entity) {
}

s32 func_801AA320(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA0D0, func_801AA0E4, func_801AA0F8, func_801AA188, func_801AA1E0,
        func_801AA244, func_801AA2AC, func_801AA2D4, func_801AA2E8, func_801AA2FC,
        func_801AA318
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D50B4;
        D_801D50B0 = D_801D50BC;
    } else {
        g_effectPrimCursor = D_801D50B8;
        D_801D50B0 = D_801D50C0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D530C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D487C);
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
