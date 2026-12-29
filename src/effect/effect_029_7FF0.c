/**
 * @file effect_029_7FF0.c
 * @brief Wind Blast
 */
#include "common.h"
#include "effect/effect_029_7FF0.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "psxsdk/libetc.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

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

void func_801A813C(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A809C, D_801D1F0C, 12, 45, 1);
    entity->pc++;
}

static void func_801A8198(EffectEntity *entity) {
    if (entity->unk024 == 41) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

void func_801A81CC(EffectEntity *entity) {
    s32 i;

    if (entity->unk024 >= 41) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

static void func_801A83BC(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D145C;
        D_801D145C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D145C;
        D_801D145C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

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

void func_801A8564(EffectEntity *entity) {
}

s32 func_801A856C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8394, func_801A83A8, func_801A83BC, func_801A842C, func_801A8484,
        func_801A84E4, func_801A84F8, func_801A8520, func_801A8534, func_801A8548,
        func_801A8564
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D1C84;
        D_801D1C80 = (s32)D_801D1C8C;
    } else {
        g_effectPrimCursor = D_801D1C88;
        D_801D1C80 = (s32)D_801D1C90;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D1EDC);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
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
