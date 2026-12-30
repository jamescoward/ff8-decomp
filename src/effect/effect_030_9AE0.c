/**
 * @file effect_030_9AE0.c
 * @brief Counter Laser-Eye
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_030_9AE0.h"
#include "effect/effect_030_9500.h"
#include "effect/lib/sprite.h"
#include "effect/lib/tables.h"
#include "psxsdk/libc.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/effect_030.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/scatter.h"
#include "effect/lib/aim.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_801A9CFC_work;

s32 func_801AA09C(EffectEntity *entity);

void func_801A9C4C(EffectEntity *entity);

void func_801A9B54(EffectEntity *entity);

void func_801A9AE0(EffectEntity *entity);

void func_801AA684(EffectEntity *entity);

static void func_801AA5FC(EffectEntity *entity);

static void func_801AA5C8(EffectEntity *entity);

void func_801AA554(EffectEntity *entity);

s32 func_801AA68C(EffectEntity *entity);

static void func_801A9EAC(EffectEntity *entity);

void func_801A9AE0(EffectEntity *entity) {
    entity->unk04C = &D_801D49F8;
    entity->unk052 = 6;
    entity->unk058 = (rand() & 0x3FF) - 0x200;
    entity->unk05A = (rand() & 0x3FF) - 0x200;
    entity->unk05C = (rand() & 0x3FF) - 0x200;
    entity->pc++;
}

void func_801A9B54(EffectEntity *entity) {
    entity->unk058 -= entity->unk058 / 16;
    entity->unk05A -= entity->unk05A / 16;
    entity->unk05C -= entity->unk05C / 16;
    entity->pos.vx += entity->unk058 / 16;
    entity->pos.vy += entity->unk05A / 16;
    entity->pos.vz += entity->unk05C / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9C4C(EffectEntity *entity) {
}

static s32 func_801A9C54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9AE0, func_801A9B54, func_801A9C4C };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

static void func_801A9CFC(func_801A98C4_arg0 *arg0) {
    func_801A9CFC_work *work;
    D_801D4ABC_entry *entry;
    EffectEntity *child;
    s32 count;
    s32 i;

    if (arg0->unk24 < 19) {
        g_effectStackTop -= sizeof(func_801A9CFC_work);
        work = (func_801A9CFC_work *)g_effectStackTop;
        entry = &D_801D4ABC[arg0->unk24];
        count = entry->unk4;
        for (i = 0; i < count; i++) {
            work->unk4 = entry->unk0 + rand() % entry->unk2;
            work->unk0 = ONE - work->unk4;
            child = effectSpawnTask(&D_801D74C4, func_801A9C54, 0x60, (EffectEntity *)arg0);
            gte_lddp(work->unk0);
            gte_ldsv(&arg0->unk74);
            gte_gpf1();
            gte_lddp(work->unk4);
            gte_ldsv(&arg0->unk7C);
            gte_gpl1();
            gte_stsv(&child->pos);
            effectScatter(child, 0x80);
        }
        g_effectStackTop += sizeof(func_801A9CFC_work);
    }
}

static void func_801A9EAC(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->flags |= EFFECT_FLAG_DONE;
    arg0->pos = arg0->unk74;
    arg0->unk4C = D_801D4120;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = ONE;
    arg0->pc++;
}

void func_801A9F0C(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    if (arg0->unk24 >= 4) {
        arg0->flags &= ~EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801A9F6C(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    arg0->unk8C += 0x400;
    if (arg0->unk8C >= ONE) {
        arg0->unk8C = ONE;
        arg0->pc++;
    }
}

void func_801A9FD4(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    if (arg0->unk24 >= 14) {
        arg0->pc++;
    }
}

void func_801AA02C(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0;
    arg0->pos = arg0->unk7C;
    arg0->unk8C -= 0x800;
    if (arg0->unk8C <= 0) {
        arg0->unk8C = 0;
        arg0->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801AA094(EffectEntity *entity) {
}

s32 func_801AA09C(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;
    EffectHandler handlers[6] = { func_801A9EAC, func_801A9F0C, func_801A9F6C, func_801A9FD4, func_801AA02C, func_801AA094 };
    SVECTOR up;
    SVECTOR delta;

    if (arg0->unk24 == 0) {
        func_800B3960(&D_800EF2D0[arg0->unk2D], 0xF1, 0, &arg0->unk7C);
    }
    func_800B3960(&D_800EF2D0[arg0->animSet->slot], 0xF1, 0, &arg0->unk74);
    {
        SVECTOR offset;
        SVECTOR rotated;

        offset.vx = 0;
        offset.vy = 128;
        offset.vz = 0;
        ApplyMatrixSV(&D_800EF2D0[arg0->animSet->slot].mtx, &offset, &rotated);
        arg0->unk74.vx += rotated.vx;
        arg0->unk74.vy += rotated.vy;
        arg0->unk74.vz += rotated.vz;
    }
    up.vx = 0;
    up.vy = ONE;
    up.vz = 0;
    delta.vx = arg0->unk7C.vx - arg0->unk74.vx;
    delta.vy = arg0->unk7C.vy - arg0->unk74.vy;
    delta.vz = arg0->unk7C.vz - arg0->unk74.vz;
    effectMatrixAim(&arg0->unk54, &delta, &up);
    arg0->unk8E = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
    handlers[arg0->pc](entity);
    effectMatrixRotY(&arg0->unk54, arg0->unk44.vy);
    arg0->unk4C = D_801D4120;
    arg0->unk30.vz = arg0->unk8C * arg0->unk8E / 4864;
    {
        SVECTOR offset;
        SVECTOR rotated;

        offset.vx = 0;
        offset.vy = 0;
        offset.vz = -arg0->unk8C * 4864 / ONE - 128;
        ApplyMatrixSV(&arg0->unk54, &offset, &rotated);
        arg0->unk84.vx = arg0->pos.vx + rotated.vx;
        arg0->unk84.vy = arg0->pos.vy + rotated.vy;
        arg0->unk84.vz = arg0->pos.vz + rotated.vz;
    }
    func_801A98C4(arg0, &arg0->unk54);
    {
        SVECTOR up;
        SVECTOR delta;

        up.vx = 0;
        up.vy = ONE;
        up.vz = 0;
        delta.vx = arg0->unk7C.vx - arg0->unk74.vx;
        delta.vy = 0;
        delta.vz = arg0->unk7C.vz - arg0->unk74.vz;
        effectMatrixAim(&arg0->unk54, &delta, &up);
        effectMatrixRotY(&arg0->unk54, arg0->unk44.vy);
        arg0->unk8E = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
    }
    arg0->pos.vy = 0;
    arg0->unk4C = D_801D48E0;
    arg0->unk30.vz = arg0->unk8C * arg0->unk8E / 4864;
    func_801A98C4(arg0, &arg0->unk54);
    if (arg0->unk8C != ONE) {
        VECTOR scale;
        MATRIX m;

        scale = arg0->unk30;
        arg0->pos = arg0->unk84;
        arg0->unk4C = D_801D4838;
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = ONE;
        TransposeMatrix(&D_800F02C8, &m);
        func_801A98C4(arg0, &m);
        arg0->unk30 = scale;
    }
    func_801A9CFC(arg0);
    arg0->unk24++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AA554(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9824, &D_801D74F4, 0, 45, 0);
    effectSpawnTask(&D_801D5E34, func_801AA09C, 144, entity);
    entity->pc++;
}

static void func_801AA5C8(EffectEntity *entity) {
    if (entity->unk024 == 10) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA5FC(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA684(EffectEntity *entity) {
}

s32 func_801AA68C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA554, func_801AA5C8, func_801AA5FC,
                                  func_801AA684 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AAC9C, 0, 0x80);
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

static void func_801AA768(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA77C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA790(EffectEntity *entity) {
    if (entity->wait == 0) {

        g_effectEmitterBank = (EffectEmitter *)D_801D4B64;
        D_801D4B64 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D4B64;
        D_801D4B64 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D4DF4, func_801A95BC, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA81C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D5884, func_801AA68C, 0x58, entity);
    entity->pc++;
}

static void func_801AA874(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 20;
            entity->pc++;
        }
    }
}

static void func_801AA8D8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D4DF4, func_801A96D8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AA940(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA968(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA97C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA990(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA9AC(EffectEntity *entity) {
}

s32 func_801AA9B4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA768, func_801AA77C, func_801AA790, func_801AA81C, func_801AA874, func_801AA8D8,
        func_801AA940, func_801AA968, func_801AA97C, func_801AA990, func_801AA9AC
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D562C;
        D_801D5628 = (s32)D_801D5634;
    } else {
        g_effectPrimCursor = D_801D5630;
        D_801D5628 = (s32)D_801D5638;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D5884);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D5E34);
    entity->unk05E += func_800B2B68(&D_801D74C4);
    entity->unk05E += func_800B2B68(&D_801D4DF4);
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
