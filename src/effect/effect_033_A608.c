/**
 * @file effect_033_A608.c
 * @brief Shell
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "effect.h"
#include "effect/effect_033.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/effect_033_A608.h"
#include "effect/effect_033_9254.h"
#include "effect/effect_033_9844.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/pose.h"
#include "effect/lib/rotz.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"
#include "effect/lib/tables.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801AB03C(EffectEntity *entity);

static void func_801AB020(EffectEntity *entity);

static void func_801AB00C(EffectEntity *entity);

static void func_801AAFF8(EffectEntity *entity);

static void func_801AAFD0(EffectEntity *entity);

static void func_801AAF68(EffectEntity *entity);

static void func_801AAF04(EffectEntity *entity);

static void func_801AAEAC(EffectEntity *entity);

static void func_801AAE20(EffectEntity *entity);

static void func_801AAE0C(EffectEntity *entity);

static void func_801AADF8(EffectEntity *entity);

void func_801AAD14(EffectEntity *entity);

static void func_801AAC8C(EffectEntity *entity);

static void func_801AAC58(EffectEntity *entity);

static void func_801AABDC(EffectEntity *entity);

void func_801AAB34(EffectEntity *entity);

void func_801AAA4C(EffectEntity *entity);

void func_801AA928(EffectEntity *entity);

s32 func_801AAD1C(EffectEntity *entity);

static void func_801AA608(EffectEntity *arg0, s32 (*arg1)(EffectEntity *),
                          EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

/**
 * The 0x2EC-byte task func_801AA608 spawns keeps a pose buffer at 0x94, where
 * EffectEntity has an attachment.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x50];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ u8 pad60[0x74 - 0x60];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[0x96];
} func_801AA8C4_arg0;

// The same task as func_801AA680 and func_801AA7A4 read it.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x30 - 0x24];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
    /** 0x70 */ CVECTOR unk70;
    /** 0x74 */ u8 pad74[0x7C - 0x74];
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ u8 pad82[0x86 - 0x82];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ u8 pad88[0x8C - 0x88];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s32 unk94[0x96];
} func_801AA680_arg0;

static void func_801AA608(EffectEntity *arg0, s32 (*arg1)(EffectEntity *),
                          EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AA8C4_arg0 *task;

    task = effectSpawnTask(&D_801DF6F4, arg1, sizeof(func_801AA8C4_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

void func_801AA680(func_801AA680_arg0 *arg0) {
    func_801A9948_arg2 req;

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
    req.unk48 = D_801DD6D4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A9948, (EffectDrawRequest *)&req);
}

void func_801AA7A4(func_801AA680_arg0 *arg0) {
    func_801A9948_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DD6D4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A9948, (EffectDrawRequest *)&req);
}

void func_801AA8C4(EffectEntity *entity) {
    func_801AA8C4_arg0 *task = (func_801AA8C4_arg0 *)entity;
    func_801A9948_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801DD6D4;
    effectPoseWalk(task->unk94, func_801A9948, (EffectDrawRequest *)&req);
}

void func_801AA928(EffectEntity *entity) {
    func_801AA8C4_arg0 *task = (func_801AA8C4_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    s16 span;

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    if (task->unk80 == 0) {
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
        entity->pos.vy = slot->unk03C;
    }
    // Both heights are subtracted as raw halfwords before the span is taken.
    span = (s16)((u16)slot->unk03C - slot->unk036) * 3;
    if (span > 0x4000) {
        span = 0x4000;
    } else if (span < 0x400) {
        span = 0x400;
    }
    // The match needs the casts here, not task.
    ((func_801AA8C4_arg0 *)entity)->unk50.vx = ((func_801AA8C4_arg0 *)entity)->unk50.vy =
        ((func_801AA8C4_arg0 *)entity)->unk50.vz = span;
    // the three scales are the start of a VECTOR
    *(VECTOR *)&g_effectDrawList->unk214 = ((func_801AA8C4_arg0 *)entity)->unk50;
    entity->pc++;
}

void func_801AAA4C(EffectEntity *entity) {
    func_801AA8C4_arg0 *task = (func_801AA8C4_arg0 *)entity;
    func_801A9948_arg2 req;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    effectMatrixRotY(&req.unk0, slot->facing);
    ScaleMatrix(&req.unk0, (VECTOR *)&entity->unk050);
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DD6D4;
    if (effectPoseWalk(task->unk94, func_801A9948, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AAB34(EffectEntity *entity) {
}

static s32 func_801AAB3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA928, func_801AAA4C, func_801AAB34 };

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

static void func_801AABDC(EffectEntity *entity) {
    func_801AA608(entity, func_801AAB3C, &D_801ABAF4, 600, 0, 0);
    effectStartChildScript(entity, func_801A9578, &D_801B1D4C, 0, 45, 0);
    entity->pc++;
}

static void func_801AAC58(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AAC8C(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AAD14(EffectEntity *entity) {
}

s32 func_801AAD1C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AABDC, func_801AAC58, func_801AAC8C,
                                  func_801AAD14 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AB2FC, 0, 0x80);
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

static void func_801AADF8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAE0C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAE20(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801DC9A4;
        D_801DC9A4 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DC9A4;
        D_801DC9A4 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801DCC34, func_801A9310, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AAEAC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DD6C4, func_801AAD1C, 0x58, entity);
    entity->pc++;
}

static void func_801AAF04(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 10;
            entity->pc++;
        }
    }
}

static void func_801AAF68(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801DCC34, func_801A942C, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AAFD0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AAFF8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AB00C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AB020(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB03C(EffectEntity *entity) {
}

s32 func_801AB044(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AADF8, func_801AAE0C, func_801AAE20, func_801AAEAC, func_801AAF04,
        func_801AAF68, func_801AAFD0, func_801AAFF8, func_801AB00C, func_801AB020,
        func_801AB03C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DD46C;
        D_801DD468 = D_801DD474;
    } else {
        g_effectPrimCursor = D_801DD470;
        D_801DD468 = D_801DD478;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DD6C4);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DF6F4);
    entity->unk05E += func_800B2B68(&D_801DCC34);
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
