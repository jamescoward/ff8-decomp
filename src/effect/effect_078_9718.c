/**
 * @file effect_078_9718.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect/effect_078_9718.h"
#include "effect.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/effect_078.h"
#include "effect/lib/draw.h"
#include "effect/lib/list.h"
#include "effect/lib/particlestep.h"
#include "effect/lib/aim.h"
#include "effect/lib/trail.h"
#include "effect/lib/strands.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/packet.h"
#include "effect/lib/pose.h"

static s32 func_801A9C10(EffectEntity *entity);

void func_801AA038(EffectEntity *entity);

static void func_801A9FB0(EffectEntity *entity);

static void func_801A9F7C(EffectEntity *entity);

static void func_801A9F24(EffectEntity *entity);

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801AA364(EffectEntity *entity);

static void func_801AA348(EffectEntity *entity);

static void func_801AA334(EffectEntity *entity);

static void func_801AA320(EffectEntity *entity);

static void func_801AA2F8(EffectEntity *entity);

static void func_801AA290(EffectEntity *entity);

void func_801AA22C(EffectEntity *entity);

static void func_801AA1D4(EffectEntity *entity);

void func_801AA144(EffectEntity *entity);

static void func_801AA130(EffectEntity *entity);

static void func_801AA11C(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A9D24(EffectEntity *entity);

void func_801A9CC8(EffectEntity *entity);

void func_801A9CB0(EffectEntity *entity);

void func_801A9E7C(EffectEntity *entity);

static void func_801A9E34(EffectEntity *entity);

void func_801A9DCC(EffectEntity *entity);

void func_801A9C08(EffectEntity *entity);

void func_801A9BA0(EffectEntity *entity);

static void func_801A9B54(EffectEntity *entity);

s32 func_801A9D2C(EffectEntity *entity);

s32 func_801AA040(EffectEntity *entity);

s32 func_801A9E84(EffectEntity *entity);

s32 func_801A9998(EffectEntity *entity);

void func_801A9718(EffectDrawScript *script) {
    EffectModel *model = script->model;
    EffectPoseTables *tables = script->tables;
    s32 slot = script->slot;
    EffectDrawList *list = &script->list;
    SVECTOR from;
    SVECTOR to;
    s32 i;

    list->held = script->unk29A;
    list->unk024 = script->unk29C;
    list->sources = tables->sources;
    list->unk228 = tables->unk044;
    list->targets = tables->targets;
    list->frames = tables->frames;
    g_effectDrawList = list;
    if (tables->ready == 0) {
        effectPoseTablesRelocate(tables);
        tables->ready = 1;
    }
    g_effectDrawList->slot = slot;
    g_effectDrawList->strandLen = 1;
    g_effectDrawList->parts[0] =
        script->animSet->anims[script->anim].parts[script->unk2B].half[0].unk0;
    g_effectDrawList->span = script->unk29E;
    g_effectDrawList->unk214 = g_effectDrawList->unk218 = g_effectDrawList->unk21C = ONE;
    effectTrailAim();
    if (g_effectDrawList->unk024 == 4) {
        effectTrailPush(script);
    }
    effectStrandsAim(script);
    if (g_effectDrawList->unk024 == 1) {

        ((void (*)())effectStrandsSeed)(script);
    }
    if (g_effectDrawList->unk024 == 3) {
        effectStrandsPush(script);
    }
    from = D_800EF2D0[g_effectDrawList->slot].pos;
    to = D_800EF2D0[g_effectDrawList->parts[0]].pos;
    from.vx -= to.vx;
    from.vy -= to.vy;
    from.vz -= to.vz;
    g_effectDrawList->spread =
        SquareRoot0(from.vx * from.vx + from.vy * from.vy + from.vz * from.vz);
}

s32 func_801A9998(EffectEntity *entity) {
    s32 done = 0;

    g_effectDrawList = &((EffectDrawScript *)entity)->list;
    switch (g_effectDrawList->phase) {
    case 0:
        g_effectDrawList->phase++;
        break;
    case 1:
        effectEmittersOnCue();
        effectListRun();
        effectDrawParticles();
        effectParticleLateStep();
        g_effectDrawList->age++;
        if (g_effectDrawList->age >= g_effectDrawList->span) {

            if (*(s32 *)&g_effectDrawList->count == 0) {
                g_effectDrawList->phase++;
            }
        }
        break;
    case 2:
        done = 1;
        break;
    }
    D_801D3544 += g_effectDrawList->count;
    D_801D3546 += g_effectDrawList->live;
    return done;
}

void func_801A9AC0(s16 slot) {
    BattleEffectSlot *entry = &D_800EF2D0[slot];

    s16 span = (s16)((u16)entry->unk03C - entry->unk036) * 3;

    if (span > 0x4000) {
        span = 0x4000;
    } else if (span < 0x400) {
        span = 0x400;
    }
    g_effectDrawList->unk21C = span;
    g_effectDrawList->unk218 = span;
    g_effectDrawList->unk214 = span;
}

static void func_801A9B54(EffectEntity *entity) {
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

void func_801A9BA0(EffectEntity *entity) {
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

void func_801A9C08(EffectEntity *entity) {
}

static s32 func_801A9C10(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9B54, func_801A9BA0, func_801A9C08 };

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

void func_801A9CB0(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9CC8(EffectEntity *entity) {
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

void func_801A9D24(EffectEntity *entity) {
}

s32 func_801A9D2C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9CB0, func_801A9CC8, func_801A9D24 };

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

void func_801A9DCC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A9718(script);
        func_801A9AC0(entity->unk02D);
        func_801A9998(entity);
        entity->pc++;
    }
}

static void func_801A9E34(EffectEntity *entity) {
    if (func_801A9998(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9E7C(EffectEntity *entity) {
}

s32 func_801A9E84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9DCC, func_801A9E34, func_801A9E7C };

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

static void func_801A9F24(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9E84, &D_801D4284, 0, 0x2D, 0);
    entity->pc++;
}

static void func_801A9F7C(EffectEntity *entity) {
    if (entity->unk024 == 20) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A9FB0(EffectEntity *entity) {
    if (entity->unk024 >= 40) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA038(EffectEntity *entity) {
}

s32 func_801AA040(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9F24, func_801A9F7C, func_801A9FB0,
                                  func_801AA038 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 10) {
        func_800C4764(D_801AA600, 0, 0x80);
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

static void func_801AA11C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA130(EffectEntity *entity) {
    entity->pc++;
}

void func_801AA144(EffectEntity *entity) {
    if (entity->wait == 0) {

        g_effectEmitterBank = (EffectEmitter *)D_801D3294;
        D_801D3294 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D3294;
        D_801D3294 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D3524, func_801A9C10, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA1D4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D4254, func_801AA040, 0x58, entity);
    entity->pc++;
}

void func_801AA22C(EffectEntity *entity) {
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

static void func_801AA290(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D3524, func_801A9D2C, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA2F8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA320(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA334(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA348(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA364(EffectEntity *entity) {
}

s32 func_801AA36C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA11C, func_801AA130, func_801AA144, func_801AA1D4, func_801AA22C,
        func_801AA290, func_801AA2F8, func_801AA320, func_801AA334, func_801AA348,
        func_801AA364
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D3FFC;
        D_801D3FF8 = D_801D4004;
    } else {
        g_effectPrimCursor = D_801D4000;
        D_801D3FF8 = D_801D4008;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801D3544 = 0;
    entity->unk05E = 0;
    D_801D3546 = 0;
    entity->unk05E += func_800B2B68(&D_801D4254);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D3524);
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
