/**
 * @file effect_043_92C4.c
 * @brief Melting Bubble
 */
#include "common.h"
#include "effect/effect_043_92C4.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/packet.h"

#define EFFECT_FRAME_ODD 0x1

void func_801A9524(EffectEntity *entity);

static void func_801A949C(EffectEntity *entity);

static void func_801A9468(EffectEntity *entity);

static void func_801A9410(EffectEntity *entity);

void func_801A9368(EffectEntity *entity);

static void func_801A9320(EffectEntity *entity);

void func_801A92C4(EffectEntity *entity);

s32 func_801A9370(EffectEntity *entity);

s32 func_801A952C(EffectEntity *entity);

static void func_801A9608(EffectEntity *entity);

static void func_801A961C(EffectEntity *entity);

static void func_801A9630(EffectEntity *entity);

static void func_801A96A4(EffectEntity *entity);

static void func_801A96FC(EffectEntity *entity);

static void func_801A975C(EffectEntity *entity);

static void func_801A9770(EffectEntity *entity);

static void func_801A9798(EffectEntity *entity);

static void func_801A97AC(EffectEntity *entity);

static void func_801A97C0(EffectEntity *entity);

void func_801A97DC(EffectEntity *entity);

extern void *D_801D9040;

void func_801A92C4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

static void func_801A9320(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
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

static void func_801A9630(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D881C;
        D_801D881C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D881C;
        D_801D881C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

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

void func_801A97DC(EffectEntity *entity) {
}

s32 func_801A97E4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A9608, func_801A961C, func_801A9630, func_801A96A4, func_801A96FC, func_801A975C,
        func_801A9770, func_801A9798, func_801A97AC, func_801A97C0, func_801A97DC
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D9044;
        D_801D9040 = D_801D904C;
    } else {
        g_effectPrimCursor = D_801D9048;
        D_801D9040 = D_801D9050;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D929C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05C++;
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
