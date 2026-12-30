/**
 * @file effect_042_script.c
 * @brief Shoot: its own draw-script runner and frame handlers.
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_042_script.h"
#include "effect/lib/particle.h"
#include "effect/lib/list.h"
#include "effect/lib/trail.h"
#include "effect/lib/strands.h"
#include "effect/lib/tables.h"
#include "effect/lib/draw.h"
#include "effect/lib/particlestep.h"
#include "battle/bc_object9.h"
#include "effect/lib/drawscript.h"

extern SVECTOR D_801DC118;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A9578_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

void func_801A8E7C(EffectDrawScript *script);

void func_801A94D0(EffectEntity *entity);

static void func_801A9488(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

s32 func_801A9124(EffectEntity *entity);

void func_801A8E7C(EffectDrawScript *script) {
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

s32 func_801A9124(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;
    s32 done = 0;
    BattleEffectSlot *fromSlot;
    MATRIX unused1; // the original's stack frame has room for this and unused2
    SVECTOR from;
    BattleEffectSlot *toSlot;
    SVECTOR to;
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
    g_effectParticleTotal += g_effectDrawList->count;
    g_effectLiveTotal += g_effectDrawList->live;
    return done;
}

void func_801A9398(s16 slot) {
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

void func_801A942C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8E7C(script);
        func_801A9124(entity);
        entity->pc++;
    }
}

static void func_801A9488(EffectEntity *entity) {
    if (func_801A9124(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A942C, func_801A9488, func_801A94D0 };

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

s32 func_801A9578(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A9578_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A9578_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joint = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        if (arg1 & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            arg1 &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint += arg1;
    if (joint->unk000 >= 0) {
        D_801DC118.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801DC118.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801DC118, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A9578_scratch));
    return 0;
}
