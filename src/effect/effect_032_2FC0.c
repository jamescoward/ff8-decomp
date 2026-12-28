/**
 * @file effect_032_2FC0.c
 * @brief Protect
 */
#include "common.h"
#include "effect/effect_032_2FC0.h"
#include "effect.h"
#include "effect/effect_032_299C.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/lib/rotz.h"
#include "effect/lib/sprite.h"
#include "effect/lib/step.h"
#include "effect/lib/tint.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

static s32 func_801A35B8(EffectEntity *entity);

static s32 func_801A36D4(EffectEntity *entity);

static s32 func_801A38A8(EffectEntity *entity);

void func_801A38A0(EffectEntity *entity);

static void func_801A3818(EffectEntity *entity);

static void func_801A37E4(EffectEntity *entity);

void func_801A3774(EffectEntity *entity);

void func_801A3100(EffectEntity *entity);

void func_801A2FE4(EffectEntity *entity);

static void func_801A2FC0(EffectEntity *entity);

void func_801A3448(EffectEntity *entity);

void func_801A329C(EffectEntity *entity);

void func_801A3270(EffectEntity *entity);

void func_801A31B0(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A36CC(EffectEntity *entity);

void func_801A3670(EffectEntity *entity);

void func_801A3658(EffectEntity *entity);

void func_801A35B0(EffectEntity *entity);

void func_801A3548(EffectEntity *entity);

static void func_801A34FC(EffectEntity *entity);

// The task keeps a matrix at 0x58, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x58];
    /** 0x58 */ MATRIX mtx;
} func_801A31B0_arg0;

// The task keeps two vectors from 0x78 on, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x78];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ SVECTOR unk80;
} func_801A2FE4_arg0; /* 0x88 */

static void func_801A2FC0(EffectEntity *entity) {
    entity->unk04C = &D_801D20E8;
    entity->unk052 = 11;
    entity->pc++;
}

void func_801A2FE4(EffectEntity *entity) {
    func_801A2FE4_arg0 *arg0 = (func_801A2FE4_arg0 *)entity;

    arg0->unk80.vx = -arg0->unk78.vx / 5;
    arg0->unk80.vy = -arg0->unk78.vy / 5;
    arg0->unk80.vz = -arg0->unk78.vz / 5;
    arg0->unk78.vx += arg0->unk80.vx;
    arg0->unk78.vy += arg0->unk80.vy;
    arg0->unk78.vz += arg0->unk80.vz;
    entity->pos.vx += arg0->unk78.vx;
    entity->pos.vy += arg0->unk78.vy;
    entity->pos.vz += arg0->unk78.vz;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3100(EffectEntity *entity) {
}

static s32 func_801A3108(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2FC0, func_801A2FE4, func_801A3100 };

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

void func_801A31B0(EffectEntity *entity) {
    func_801A31B0_arg0 *arg0 = (func_801A31B0_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    if (entity->pos.vy > -512) {
        entity->pos.vy = -512;
    }
    effectMatrixIdentity(&arg0->mtx);
    effectMatrixRotY(&arg0->mtx, slot->facing);
    arg0->mtx.t[0] = entity->pos.vx;
    arg0->mtx.t[1] = entity->pos.vy;
    arg0->mtx.t[2] = entity->pos.vz;
    entity->pc++;
}

void func_801A3270(EffectEntity *entity) {
    if (entity->unk024 >= 20) {
        entity->pc++;
    }
}

void func_801A329C(EffectEntity *entity) {
    func_801A31B0_arg0 *arg0 = (func_801A31B0_arg0 *)entity;
    func_801A2FE4_arg0 *child;
    SVECTOR unused;
    MATRIX m;
    s16 count;
    s32 speed;
    s32 i;

    count = D_801D2218[entity->unk024];
    for (i = 0; i < count; i++) {
        child = effectSpawnTask(&D_801D9430, func_801A3108, sizeof(func_801A2FE4_arg0), entity);
        effectMatrixIdentity(&m);
        m.t[0] = 0;
        m.t[1] = -640;
        m.t[2] = -640;
        effectMatrixRotZ(&arg0->mtx, rand() & 0xFFF);
        CompMatrix(&arg0->mtx, &m, &m);
        ((EffectEntity *)child)->pos.vx = m.t[0];
        ((EffectEntity *)child)->pos.vy = m.t[1];
        ((EffectEntity *)child)->pos.vz = m.t[2];
        effectMatrixRotX(&m, 256);
        speed = (rand() & 0x1FF) + 16;
        child->unk78.vx = m.m[0][2] * speed / ONE;
        child->unk78.vy = m.m[1][2] * speed / ONE;
        child->unk78.vz = m.m[2][2] * speed / ONE;
    }
    if (entity->unk024 >= 25) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3448(EffectEntity *entity) {
}

static s32 func_801A3450(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A31B0, func_801A3270, func_801A329C,
                                  func_801A3448 };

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

static void func_801A34FC(EffectEntity *entity) {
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

void func_801A3548(EffectEntity *entity) {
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

void func_801A35B0(EffectEntity *entity) {
}

static s32 func_801A35B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A34FC, func_801A3548, func_801A35B0 };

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

void func_801A3658(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A3670(EffectEntity *entity) {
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

void func_801A36CC(EffectEntity *entity) {
}

static s32 func_801A36D4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A3658, func_801A3670, func_801A36CC };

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

void func_801A3774(EffectEntity *entity) {
    func_801A299C(entity, func_801A2E3C, &D_801A3F88, 0x470, 0, 0);
    effectSpawnTask(&D_801D9430, func_801A3450, 0x88, entity);
    entity->pc++;
}

static void func_801A37E4(EffectEntity *entity) {
    if (entity->unk024 == 18) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A3818(EffectEntity *entity) {
    if (entity->unk024 >= 18) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A38A0(EffectEntity *entity) {
}

static s32 func_801A38A8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3774, func_801A37E4, func_801A3818, func_801A38A0 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A3E6C, 0, 0x80);
    }
    if (entity->unk024 == 22) {
        EffectTintScript *child =
            effectSpawnTask(&D_801D2820, effectTintPlay, sizeof(EffectTintScript), entity);

        child->steps = D_801A3E60;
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

static void func_801A39B8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A39CC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A39E0(EffectEntity *entity) {
    if (entity->wait == 0) {
        effectSpawnTask(&D_801D24E0, func_801A35B8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A3A3C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D2750, func_801A38A8, 0x58, entity);
    entity->pc++;
}

static void func_801A3A94(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 7;
            entity->pc++;
        }
    }
}

static void func_801A3AF8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D24E0, func_801A36D4, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A3B60(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A3B88(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3B9C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3BB0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A3BCC(EffectEntity *entity) {
}

s32 func_801A3BD4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A39B8, func_801A39CC, func_801A39E0, func_801A3A3C, func_801A3A94,
        func_801A3AF8, func_801A3B60, func_801A3B88, func_801A3B9C, func_801A3BB0,
        func_801A3BCC
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D224C = view;
    D_801D2248 = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D24F8;
        D_801D24F4 = D_801D2500;
    } else {
        g_effectPrimCursor = D_801D24FC;
        D_801D24F4 = D_801D2504;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D2750);
    entity->unk05E += func_800B2B68(&D_801D2820);
    entity->unk05E += func_800B2B68(&D_801D9430);
    entity->unk05E += func_800B2B68(&D_801DC670);
    entity->unk05E += func_800B2B68(&D_801D24E0);
    entity->unk05C++;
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

