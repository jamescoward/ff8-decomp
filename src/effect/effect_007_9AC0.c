/**
 * @file effect_007_9AC0.c
 * @brief Mega Phoenix
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_007_9AC0.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801A9F98(EffectEntity *entity);

static void func_801A9F10(EffectEntity *entity);

static void func_801A9EDC(EffectEntity *entity);

static void func_801A9E84(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A9DDC(EffectEntity *entity);

static void func_801A9D94(EffectEntity *entity);

static void func_801A9D38(EffectEntity *entity);

void func_801A9C90(EffectEntity *entity);

void func_801A9C34(EffectEntity *entity);

void func_801A9C1C(EffectEntity *entity);

void func_801A9B74(EffectEntity *entity);

void func_801A9B0C(EffectEntity *entity);

static void func_801A9AC0(EffectEntity *entity);

s32 func_801A9DE4(EffectEntity *entity);

s32 func_801A9C98(EffectEntity *entity);

s32 func_801A9FA0(EffectEntity *entity);

static void func_801A9AC0(EffectEntity *entity) {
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

void func_801A9B0C(EffectEntity *entity) {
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

void func_801A9B74(EffectEntity *entity) {
}

static s32 func_801A9B7C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9AC0, func_801A9B0C, func_801A9B74 };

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

void func_801A9C1C(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9C34(EffectEntity *entity) {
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

void func_801A9C90(EffectEntity *entity) {
}

s32 func_801A9C98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9C1C, func_801A9C34, func_801A9C90 };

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

static void func_801A9D38(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

static void func_801A9D94(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9DDC(EffectEntity *entity) {
}

s32 func_801A9DE4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9D38, func_801A9D94, func_801A9DDC };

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

static void func_801A9E84(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9DE4, &D_801ACD44, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A9EDC(EffectEntity *entity) {
    if (entity->unk024 == 7) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A9F10(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9F98(EffectEntity *entity) {
}

s32 func_801A9FA0(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9E84, func_801A9EDC, func_801A9F10,
                                  func_801A9F98 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AA55C, 0, 0x80);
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

static void func_801AA07C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA090(EffectEntity *entity) {
    entity->pc++;
}

void func_801AA0A4(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801D79F4;
        D_801D79F4 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D79F4;
        D_801D79F4 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D7C84, func_801A9B7C, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA130(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D89B4, func_801A9FA0, 0x58, entity);
    entity->pc++;
}

static void func_801AA188(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02B < entity->unk05A - 1) {
            entity->unk02B++;
            entity->unk02E++;
            entity->pc--;
        } else {
            *(s16 *)entity->unk060 = 13;
            entity->pc++;
        }
    }
}

static void func_801AA1EC(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D7C84, func_801A9C98, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA254(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA27C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA290(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2A4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA2C0(EffectEntity *entity) {
}

s32 func_801AA2C8(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA07C, func_801AA090, func_801AA0A4, func_801AA130, func_801AA188,
        func_801AA1EC, func_801AA254, func_801AA27C, func_801AA290, func_801AA2A4,
        func_801AA2C0
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D875C;
        D_801D8758 = D_801D8764;
    } else {
        g_effectPrimCursor = D_801D8760;
        D_801D8758 = D_801D8768;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D89B4);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D7C84);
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
