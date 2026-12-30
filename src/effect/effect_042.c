/**
 * @file effect_042.c
 * @brief Shoot
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_042.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_042_C810.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "effect/lib/particle.h"
#include "effect/effect_042_script.h"
#include "effect/effect_042_warp.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

#define EFFECT_FRAME_ODD 0x1

void func_801ADFD8(EffectEntity *entity);

void func_801ADEF4(EffectEntity *entity);

static void func_801ADEC0(EffectEntity *entity);

void func_801ADE00(EffectEntity *entity);

/**
 * The 0x118-byte task that func_801AD6C8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[33];
} func_801AD6C8_task;

void func_801ADBFC(EffectEntity *entity);

static void func_801ADBE0(EffectEntity *entity);

void func_801ADB40(EffectEntity *entity);

void func_801AD9E8(EffectEntity *entity);

void func_801ADD58(EffectEntity *entity);

void func_801ADCE0(EffectEntity *entity);

void func_801ADC9C(EffectEntity *entity);

s32 func_801ADFE0(EffectEntity *entity);

void func_801AD6C8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD6C8_task *task;

    task = effectSpawnTask(&D_801E9B90, arg1, sizeof(func_801AD6C8_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

static void func_801AE0E4(EffectEntity *entity);

s32 func_801AD740(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DD040;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    return effectPoseWalk(arg0->unk94, func_801AC9A4, (EffectDrawRequest *)&req);
}

void func_801AD864(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DD040;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801AC9A4, (EffectDrawRequest *)&req);
}

void func_801AD984(EffectEntity *entity) {
    func_801AD6C8_task *task = (func_801AD6C8_task *)entity;
    func_801AC9A4_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801DD040;
    effectPoseWalk(task->unk94, func_801AC9A4, (EffectDrawRequest *)&req);
}

void func_801AD9E8(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    func_801AC9A4_arg2 req;

    switch (state->unkDE) {
    case 0:
        break;
    case 1:
        effectPoseInit(((func_801AD6C8_task *)entity)->unk74, ((func_801AD6C8_task *)entity)->unk94, ((func_801AD6C8_task *)entity)->unk78);
        state->unkDE = 2;
        break;
    case 3:
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
    if (state->unkDE == 2) {
        entity->pos = state->unk7C;
        effectMatrixIdentity(&req.unk0);
        req.unk0.t[0] = entity->pos.vx;
        req.unk0.t[1] = entity->pos.vy;
        req.unk0.t[2] = entity->pos.vz;
        if (state->unkA4.vx != 0) {
            effectMatrixRotX(&req.unk0, state->unkA4.vx);
        }
        if (state->unkA4.vz != 0) {
            effectMatrixRotZ(&req.unk0, state->unkA4.vz);
        }
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk48 = D_801DD040;
        if (effectPoseWalk(((func_801AD6C8_task *)entity)->unk94, func_801AC9A4, (EffectDrawRequest *)&req) == 0) {
            state->unkDE = 0;
        }
    }
}

void func_801ADB40(EffectEntity *entity) {
}

static s32 func_801ADB48(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801AD9E8, func_801ADB40 };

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

static void func_801ADBE0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ADBFC(EffectEntity *entity) {
}

static s32 func_801ADC04(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801ADBE0, func_801ADBFC };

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

void func_801ADC9C(EffectEntity *entity) {
    func_801AD6C8_task *task = (func_801AD6C8_task *)entity;

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    entity->pc++;
}

void func_801ADCE0(EffectEntity *entity) {
    func_801AD6C8_task *task = (func_801AD6C8_task *)entity;
    func_801AC9A4_arg2 req;

    CompMatrix(&D_800F02C8, (MATRIX *)&entity->unk030, &req.unk0);
    req.unk48 = D_801DD040;
    if (effectPoseWalk(task->unk94, func_801AC9A4, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD58(EffectEntity *entity) {
}

s32 func_801ADD60(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADC9C, func_801ADCE0, func_801ADD58 };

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

void func_801ADE00(EffectEntity *entity) {
    func_801AD6C8(entity, func_801ADB48, &D_801AEF64, 84, 0, 0);
    func_801AD6C8(entity, func_801ADC04, &D_801B07F4, 132, 1, 0);
    effectStartChildScript(entity, func_801A94D8, D_801B1BA0, 15, 45, 0);
    effectSpawnTask(&D_801E2300, func_801AC544, 0x1FC, entity);
    entity->pc++;
}

static void func_801ADEC0(EffectEntity *entity) {
    if (entity->unk024 == 125) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

void func_801ADEF4(EffectEntity *entity) {
    s32 i;

    if (entity->unk024 >= 125) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADFD8(EffectEntity *entity) {
}

s32 func_801ADFE0(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801ADE00, func_801ADEC0, func_801ADEF4,
                                  func_801ADFD8 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 17) {
        func_800C4764(D_801AE5A8, 0, 0x80);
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

static void func_801AE0BC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE0D0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE0E4(EffectEntity *entity) {
    if (entity->wait == 0) {
        // Both banks are carved out of the same bytes.
        g_effectEmitterBank = (EffectEmitter *)D_801DC5B0;
        D_801DC5B0 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DC5B0;
        D_801DC5B0 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AE150(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DD030, func_801ADFE0, 0x58, entity);
    entity->pc++;
}

static void func_801AE1A8(EffectEntity *entity) {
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

static void func_801AE208(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE21C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AE244(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE258(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE26C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE288(EffectEntity *entity) {
}

s32 func_801AE290(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AE0BC, func_801AE0D0, func_801AE0E4, func_801AE150, func_801AE1A8, func_801AE208,
        func_801AE21C, func_801AE244, func_801AE258, func_801AE26C, func_801AE288
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DCDD8;
        D_801DCDD4 = (s32)D_801DCDE0;
    } else {
        g_effectPrimCursor = D_801DCDDC;
        D_801DCDD4 = (s32)D_801DCDE4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DD030);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E2300);
    entity->unk05E += func_800B2B68(&D_801E9B90);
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
