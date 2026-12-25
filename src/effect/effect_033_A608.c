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
#include "effect/effect_033_8DDC.h"
#include "effect/effect_033_9844.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/pose.h"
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
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[0x96];
} func_801AA8C4_arg0;

static void func_801AA608(EffectEntity *arg0, s32 (*arg1)(EffectEntity *),
                          EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AA8C4_arg0 *task;

    task = effectSpawnTask(&D_801DF6F4, arg1, sizeof(func_801AA8C4_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_A608", func_801AA680);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_A608", func_801AA7A4);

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

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_A608", func_801AA928);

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
    D_801DC99C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DD46C;
        D_801DD468 = D_801DD474;
    } else {
        g_effectPrimCursor = D_801DD470;
        D_801DD468 = D_801DD478;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801DCC54 = 0;
    entity->unk05E = 0;
    D_801DCC56 = 0;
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
