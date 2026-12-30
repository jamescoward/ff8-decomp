/**
 * @file effect_041_8E60.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_041_8E60.h"
#include "effect/lib/particle.h"
#include "effect/lib/list.h"
#include "effect/lib/trail.h"
#include "effect/lib/strands.h"
#include "effect/lib/tables.h"
#include "effect/lib/draw.h"
#include "effect/lib/particlestep.h"
#include "battle/bc_object9.h"
#include "effect/effect_041_96A4.h"

void func_801A8E60(EffectDrawScript *script);

void func_801A9518(EffectEntity *entity);

static void func_801A94D0(EffectEntity *entity);

void func_801A9474(EffectEntity *entity);

s32 func_801A9108(EffectEntity *entity);

void func_801A8E60(EffectDrawScript *script) {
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
    g_effectDrawList->strandLen = model->unk05A;
    for (i = 0; i < g_effectDrawList->strandLen; i++) {
        g_effectDrawList->parts[i] =
            script->animSet->anims[script->anim].parts[i].half[0].unk0;
    }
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

s32 func_801A9108(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;
    s32 done = 0;
    BattleEffectSlot *fromSlot;
    MATRIX unused1; // the original's stack frame has room for this and unused2
    SVECTOR from;
    BattleEffectSlot *toSlot;
    SVECTOR to;
    BattleEffectSlot *floorSlot;
    SVECTOR floor;
    SVECTOR unused2;

    g_effectDrawList = &script->list;
    fromSlot = &D_800EF2D0[g_effectDrawList->slot];
    if (g_effectDrawList->unk024 != 2) {
        func_800B3960(fromSlot, 24, 0, &from);
    }
    from.vz += 256;
    g_effectDrawList->strands[3][0].vx = from.vx << 16;
    g_effectDrawList->strands[3][0].vy = from.vy << 16;
    g_effectDrawList->strands[3][0].vz = from.vz << 16;
    toSlot = &D_800EF2D0[g_effectDrawList->slot];
    if (g_effectDrawList->unk024 != 2) {
        func_800B3960(toSlot, 21, 0, &to);
    }
    to.vz += 256;
    g_effectDrawList->strands[4][0].vx = to.vx << 16;
    g_effectDrawList->strands[4][0].vy = to.vy << 16;
    g_effectDrawList->strands[4][0].vz = to.vz << 16;
    g_effectDrawList->strands[2][0].vx = (g_effectDrawList->strands[4][0].vx + g_effectDrawList->strands[3][0].vx) / 2;
    g_effectDrawList->strands[2][0].vy = (g_effectDrawList->strands[4][0].vy + g_effectDrawList->strands[3][0].vy) / 2;
    g_effectDrawList->strands[2][0].vz = (g_effectDrawList->strands[4][0].vz + g_effectDrawList->strands[3][0].vz) / 2;
    floorSlot = &D_800EF2D0[g_effectDrawList->slot];
    if (g_effectDrawList->unk024 != 2) {
        func_800B3960(floorSlot, 24, 0, &floor);
    }
    floor.vz += 256;
    g_effectDrawList->trail[5].vx = floor.vx << 16;
    g_effectDrawList->trail[5].vy = 0;
    g_effectDrawList->trail[5].vz = floor.vz << 16;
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
            // Both counts are tested as one word.
            if (*(s32 *)&g_effectDrawList->count == 0) {
                g_effectDrawList->phase++;
            }
        }
        break;
    case 2:
        done = 1;
        break;
    }
    D_801DA260 += g_effectDrawList->count;
    D_801DA262 += g_effectDrawList->live;
    return done;
}

void func_801A93E0(s16 slot) {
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

void func_801A9474(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8E60(script);
        func_801A9108(entity);
        entity->pc++;
    }
}

static void func_801A94D0(EffectEntity *entity) {
    if (func_801A9108(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9518(EffectEntity *entity) {
}

s32 func_801A9520(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9474, func_801A94D0, func_801A9518 };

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
