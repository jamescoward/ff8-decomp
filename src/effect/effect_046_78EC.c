/**
 * @file effect_046_78EC.c
 * @brief Sigh
 */
#include "common.h"
#include "effect/effect_046_78EC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/sprite.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/effect_046_7444.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/emit.h"
#include "effect/lib/step.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

static s32 func_801A8758(EffectEntity *entity);

void func_801A7CD8(EffectEntity *entity);

void func_801A7BF0(EffectEntity *entity);

void func_801A7B3C(EffectEntity *entity);

void func_801A8750(EffectEntity *entity);

void func_801A866C(EffectEntity *entity);

static void func_801A8638(EffectEntity *entity);

void func_801A85C4(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

// The 0x8C-byte tasks of func_801A7CE0 and func_801A802C, where EffectEntity has other fields from 0x58 on.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x58 - 0x2A];
    /** 0x58 */ union {
        /** 0x58 */ MATRIX m;
        struct {
            /** 0x58 */ u8 pad58[0x78 - 0x58];
            /** 0x78 */ SVECTOR unk78;
        } motion;
    } unk58;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x88 - 0x84];
    /** 0x88 */ s16 unk88;
    /** 0x8A */ u8 pad8A[0x8C - 0x8A];
} func_801A7DC8_task;

extern BattleSpriteAnim D_801A8E6C;

extern BattleSpriteAnim D_801A9000;

extern BattleSpriteAnim D_801A976C;

extern u32 *D_801AD8D8[];

extern s32 D_801B1920[];

extern u32 *D_801B18DC[];

extern s32 D_801B2420[];

extern u8 D_801B2F20[];

extern s16 D_801DEB18[];

extern s16 D_801DEB2C[];

void func_801A8024(func_801A7DC8_task *arg0);

void func_801A7DC8(func_801A7DC8_task *arg0);

void func_801A7D9C(func_801A7DC8_task *arg0);

static void func_801A7D88(func_801A7DC8_task *arg0);

void func_801A80D8(func_801A78EC_arg0 *arg0);

void func_801A8278(func_801A78EC_arg0 *arg0);

void func_801A833C(func_801A78EC_arg0 *arg0);

void func_801A8368(func_801A78EC_arg0 *arg0);

void func_801A83CC(func_801A78EC_arg0 *arg0);

s32 func_801A83D4(func_801A78EC_arg0 *arg0);

void func_801A78EC(func_801A78EC_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->pos.vx;
    mtx.t[1] = arg0->pos.vy;
    mtx.t[2] = arg0->pos.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    g_effectPrimCursor = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    func_800B36B8(sizeof(BattleEffectPrim));
}

void func_801A7A0C(s32 *arg0, u32 *arg1) {
    s32 count;
    s32 i;

    arg0 += arg0[0] / 4;
    arg0 += 7;
    count = *arg0++;
    for (i = 0; i < count; i++) {
        // The four colours of an EffectEmitGouraudTexQuad.
        arg0[0] = *arg1++;
        arg0[6] = *arg1++;
        arg0[7] = *arg1++;
        arg0[8] = *arg1++;
        arg0 += 9;
    }
}

void func_801A7A90(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    RECT rect;

    rect.x = arg0;
    rect.y = arg1;
    rect.w = arg2;
    rect.h = arg3 - arg6;
    func_800BB140(&rect, arg4, arg5 + arg6);
    if (arg6 != 0) {
        rect.y = arg1 + (arg3 - arg6);
        rect.h = arg6;
        func_800BB140(&rect, arg4, arg5);
    }
}

void func_801A7B3C(EffectEntity *entity) {
    switch (rand() % 3) {
    case 0:
        entity->unk04C = &D_801A8E6C;
        break;
    case 1:
        entity->unk04C = &D_801A9000;
        break;
    case 2:
        entity->unk04C = &D_801A976C;
        break;
    }
    entity->unk052 = 14;
    entity->pc++;
}

void func_801A7BF0(EffectEntity *entity) {
    func_801A7DC8_task *task = (func_801A7DC8_task *)entity;

    task->unk58.motion.unk78.vy += task->unk82;
    task->unk58.motion.unk78.vx -= task->unk58.motion.unk78.vx / 16;
    task->unk58.motion.unk78.vz -= task->unk58.motion.unk78.vz / 16;
    entity->pos.vx += task->unk58.motion.unk78.vx / 16;
    entity->pos.vy += task->unk58.motion.unk78.vy / 16;
    entity->pos.vz += task->unk58.motion.unk78.vz / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7CD8(EffectEntity *entity) {
}

static s32 func_801A7CE0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7B3C, func_801A7BF0, func_801A7CD8 };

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

static void func_801A7D88(func_801A7DC8_task *arg0) {
    arg0->pc++;
}

void func_801A7D9C(func_801A7DC8_task *arg0) {
    if (arg0->unk24 >= 8) {
        arg0->unk88 = 0;
        arg0->pc++;
    }
}

void func_801A7DC8(func_801A7DC8_task *arg0) {
    func_801A7DC8_task *child;
    MATRIX m;
    SVECTOR offset;
    SVECTOR turned;
    s32 speed;
    s32 i;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -0xC00;
    for (i = 0; i < D_801DEB18[arg0->unk88]; i++) {
        m = arg0->unk58.m;
        effectMatrixRotY(&m, (rand() % 1024 - 512) & 0xFFF);
        child = effectSpawnTask(&D_801E268C, func_801A7CE0, sizeof(func_801A7DC8_task), (EffectEntity *)arg0);
        child->unk1C = arg0->unk1C;
        ApplyMatrixSV(&m, &offset, &turned);
        child->unk1C.vx += turned.vx;
        child->unk1C.vy += turned.vy;
        child->unk1C.vz += turned.vz;
        speed = (rand() & 0x7FF) + 1024;
        child->unk58.motion.unk78.vx = (turned.vx * speed) / 4096;
        child->unk58.motion.unk78.vz = (turned.vz * speed) / 4096;
        child->unk58.motion.unk78.vy = -(rand() & 0x3FF);
        child->unk82 = -(rand() & 0xF) - 16;
    }
    arg0->unk88++;
    if (D_801DEB18[arg0->unk88] == 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8024(func_801A7DC8_task *arg0) {
}

static s32 func_801A802C(EffectEntity *entity) {
    void (*handlers[4])(func_801A7DC8_task *) = { func_801A7D88, func_801A7D9C, func_801A7DC8, func_801A8024 };

    handlers[entity->pc]((func_801A7DC8_task *)entity);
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

void func_801A80D8(func_801A78EC_arg0 *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk2C];
    MATRIX *m = &arg0->unk54;
    RECT rect;
    SVECTOR offset;

    arg0->pos = slot->pos;
    effectMatrixIdentity(m);
    if (slot->facing != 0) {
        effectMatrixRotY(m, slot->facing);
    }
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -768;
    ApplyMatrixSV(m, &offset, &offset);
    arg0->pos.vx += offset.vx;
    arg0->pos.vy += offset.vy;
    arg0->pos.vz += offset.vz;
    arg0->unk74 = D_801B1920;
    arg0->unk78 = D_801B2420;
    arg0->unk30.vx = ONE;
    arg0->unk30.vy = ONE;
    arg0->unk30.vz = ONE;
    arg0->unk7C[0] = slot->facing - 341;
    arg0->unk7C[1] = slot->facing + 341;
    arg0->unk7C[2] = slot->facing;
    setRECT(&rect, 512, 256, 64, 256);
    func_800BB140(&rect, 704, 256);
    setRECT(&rect, 672, 256, 64, 256);
    func_800BB140(&rect, 768, 256);
    arg0->flags |= EFFECT_FLAG_DONE;
    arg0->pc++;
}

void func_801A8278(func_801A78EC_arg0 *arg0) {
    func_801A7DC8_task *task;

    if (arg0->unk24 >= 4) {
        arg0->flags &= ~EFFECT_FLAG_DONE;
        task = effectSpawnTask(&D_801E268C, func_801A802C, sizeof(func_801A7DC8_task), (EffectEntity *)arg0);
        task->unk1C.vx = arg0->pos.vx;
        task->unk1C.vy = 0;
        task->unk1C.vz = arg0->pos.vz;
        task->unk58.m = arg0->unk54;
        arg0->pc++;
    }
}

void func_801A833C(func_801A78EC_arg0 *arg0) {
    if (arg0->unk24 >= 23) {
        arg0->unk88 = 0;
        arg0->pc++;
    }
}

void func_801A8368(func_801A78EC_arg0 *arg0) {
    arg0->unk88++;
    arg0->unk50 = D_801DEB2C[arg0->unk88];
    if (arg0->unk50 >= ONE) {
        arg0->unk50 = ONE;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A83CC(func_801A78EC_arg0 *arg0) {
}

s32 func_801A83D4(func_801A78EC_arg0 *arg0) {
    void (*handlers[5])(func_801A78EC_arg0 *) = { func_801A80D8, func_801A8278, func_801A833C, func_801A8368,
                                                func_801A83CC };
    s32 i;

    handlers[arg0->pc](arg0);
    if (!(arg0->flags & EFFECT_FLAG_DONE)) {
        arg0->unk84 = (arg0->unk84 + 8) & 0xFF;
        func_801A7A90(704, 256, 64, 256, 512, 256, arg0->unk84);
        arg0->unk86 = (arg0->unk86 + 6) & 0xFF;
        func_801A7A90(768, 256, 32, 256, 672, 256, arg0->unk86);
        func_801A7A0C(arg0->unk74, D_801AD8D8[arg0->unk82]);
        func_801A7A0C(arg0->unk78, D_801B18DC[arg0->unk82]);
        for (i = 0; i < 3; i++) {
            arg0->unk44.vy = arg0->unk7C[i];
            arg0->unk4C = arg0->unk74;
            func_801A78EC(arg0);
            arg0->unk4C = arg0->unk78;
            func_801A78EC(arg0);
        }
        if (++arg0->unk82 >= 17) {
            arg0->unk82 = 16;
        }
    }
    arg0->unk24++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801A85C4(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A7768, D_801B2F20, 0, 45, 0);
    effectSpawnTask(&D_801DFABC, func_801A83D4, sizeof(func_801A78EC_arg0), entity);
    entity->pc++;
}

static void func_801A8638(EffectEntity *entity) {
    if (entity->unk024 == 40) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

void func_801A866C(EffectEntity *entity) {
    s32 i;

    if (entity->unk024 >= 40) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A8750(EffectEntity *entity) {
}

static s32 func_801A8758(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A85C4, func_801A8638, func_801A866C,
                                  func_801A8750 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A8DBC, 0, 0x80);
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

static void func_801A8834(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8848(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A885C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DEB5C;
        D_801DEB5C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DEB5C;
        D_801DEB5C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801DEDEC, func_801A7500, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A88EC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF87C, func_801A8758, 0x58, entity);
    entity->pc++;
}

static void func_801A8944(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 5;
            entity->pc++;
        }
    }
}

static void func_801A89A8(EffectEntity *entity) {
    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801DEDEC, func_801A761C, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A8A10(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8A38(EffectEntity *entity) {
    func_800B2FF8(D_801B5CF8, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A8A7C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A8AA4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8AC0(EffectEntity *entity) {
}

s32 func_801A8AC8(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8834, func_801A8848, func_801A885C, func_801A88EC, func_801A8944,
        func_801A89A8, func_801A8A10, func_801A8A38, func_801A8A7C, func_801A8AA4,
        func_801A8AC0
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DF624;
        D_801DF620 = (s32)D_801DF62C;
    } else {
        g_effectPrimCursor = D_801DF628;
        D_801DF620 = (s32)D_801DF630;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DF87C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DFABC);
    entity->unk05E += func_800B2B68(&D_801E268C);
    entity->unk05E += func_800B2B68(&D_801DEDEC);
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
