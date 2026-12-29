/**
 * @file effect_073_96AC.c
 * @brief Mighty Guard (Quistis)
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect/effect_073_96AC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/particle.h"
#include "effect/lib/tables.h"
#include "effect/lib/common.h"
#include "battle/bc_object12b.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/draw.h"
#include "effect/lib/list.h"
#include "effect/lib/particlestep.h"
#include "effect/lib/strands.h"
#include "effect/lib/trail.h"

void func_801A9FB0(EffectEntity *entity);

static void func_801A9F28(EffectEntity *entity);

static void func_801A9EF4(EffectEntity *entity);

void func_801A9E9C(EffectEntity *entity);

void func_801A96AC(EffectDrawScript *script);

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801AA32C(EffectEntity *entity);

static void func_801AA310(EffectEntity *entity);

static void func_801AA2FC(EffectEntity *entity);

static void func_801AA2E8(EffectEntity *entity);

static void func_801AA2C0(EffectEntity *entity);

static void func_801AA258(EffectEntity *entity);

void func_801AA1F4(EffectEntity *entity);

static void func_801AA19C(EffectEntity *entity);

void func_801AA0BC(EffectEntity *entity);

static void func_801AA0A8(EffectEntity *entity);

static void func_801AA094(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

static s32 func_801A9CB0(EffectEntity *entity);

s32 func_801A9FB8(EffectEntity *entity);

void func_801A9CA8(EffectEntity *entity);

void func_801A9C4C(EffectEntity *entity);

void func_801A9C34(EffectEntity *entity);

void func_801A9DF4(EffectEntity *entity);

static void func_801A9DAC(EffectEntity *entity);

void func_801A9D50(EffectEntity *entity);

void func_801A9B8C(EffectEntity *entity);

void func_801A9B24(EffectEntity *entity);

static void func_801A9AD8(EffectEntity *entity);

s32 func_801A991C(EffectEntity *entity);

void func_801A96AC(EffectDrawScript *script) {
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
    effectTrailAim();
    if (g_effectDrawList->unk024 == 4) {
        effectTrailPush(script);
    }
    effectStrandsAim(script);
    if (g_effectDrawList->unk024 == 1) {
        /* Handed the script the others take, though this one reads nothing. */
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

s32 func_801A991C(EffectEntity *entity) {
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
            /* Both counts are tested as one word; neither alone would do. */
            if (*(s32 *)&g_effectDrawList->count == 0) {
                g_effectDrawList->phase++;
            }
        }
        break;
    case 2:
        done = 1;
        break;
    }
    D_801D5084 += g_effectDrawList->count;
    D_801D5086 += g_effectDrawList->live;
    return done;
}

void func_801A9A44(s16 slot) {
    BattleEffectSlot *entry = &D_800EF2D0[slot];
    /* Both heights are subtracted as raw halfwords before the span is taken. */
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

static void func_801A9AD8(EffectEntity *entity) {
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

void func_801A9B24(EffectEntity *entity) {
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

void func_801A9B8C(EffectEntity *entity) {
}

static s32 func_801A9B94(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9AD8, func_801A9B24, func_801A9B8C };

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

void func_801A9C34(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A9C4C(EffectEntity *entity) {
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

void func_801A9CA8(EffectEntity *entity) {
}

static s32 func_801A9CB0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9C34, func_801A9C4C, func_801A9CA8 };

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

void func_801A9D50(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A96AC(script);
        func_801A991C(entity);
        entity->pc++;
    }
}

static void func_801A9DAC(EffectEntity *entity) {
    if (func_801A991C(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9DF4(EffectEntity *entity) {
}

static s32 func_801A9DFC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9D50, func_801A9DAC, func_801A9DF4 };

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

void func_801A9E9C(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9DFC, D_801D5DE4, 12, 45, 0);
    entity->pc++;
}

static void func_801A9EF4(EffectEntity *entity) {
    if (entity->unk024 == 20) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A9F28(EffectEntity *entity) {
    if (entity->unk024 >= 45) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9FB0(EffectEntity *entity) {
}

s32 func_801A9FB8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A9E9C, func_801A9EF4, func_801A9F28,
                                  func_801A9FB0 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 16) {
        func_800C4764(D_801AA5C8, 0, 0x80);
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

static void func_801AA094(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA0A8(EffectEntity *entity) {
    entity->pc++;
}

void func_801AA0BC(EffectEntity *entity) {
    BattleEffectSlot *slot;

    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D4DD4;
        D_801D4DD4 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D4DD4;
        D_801D4DD4 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D5064, func_801A9B94, 0x40, entity);
        slot = &D_800EF2D0[entity->unk02C];
        func_800B3B54(slot, &D_801D5B34, &D_801AA6D8);
        func_800C2AB0(slot, 1);
        entity->pc++;
    }
}

static void func_801AA19C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D5DB4, func_801A9FB8, 0x58, entity);
    entity->pc++;
}

void func_801AA1F4(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02B < entity->unk05A - 1) {
            entity->unk02B++;
            entity->unk02E++;
            entity->pc--;
        } else {
            *(s16 *)entity->unk060 = 35;
            entity->pc++;
        }
    }
}

static void func_801AA258(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D5064, func_801A9CB0, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA2C0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA2E8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2FC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA310(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA32C(EffectEntity *entity) {
}

s32 func_801AA334(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA094, func_801AA0A8, func_801AA0BC, func_801AA19C, func_801AA1F4,
        func_801AA258, func_801AA2C0, func_801AA2E8, func_801AA2FC, func_801AA310,
        func_801AA32C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D5B5C;
        D_801D5B58 = D_801D5B64;
    } else {
        g_effectPrimCursor = D_801D5B60;
        D_801D5B58 = D_801D5B68;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801D5084 = 0;
    entity->unk05E = 0;
    D_801D5086 = 0;
    entity->unk05E += func_800B2B68(&D_801D5DB4);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D5064);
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
