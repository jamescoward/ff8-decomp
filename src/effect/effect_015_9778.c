/**
 * @file effect_015_9778.c
 * @brief Draw
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/aim.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rotz.h"
#include "effect/lib/sprite.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_015_0CB0.h"
#include "effect/effect_015_9458.h"
#include "effect/effect_015_9640.h"
#include "effect/effect_015_9778.h"

#define EFFECT_FRAME_ODD 0x1
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

extern void *D_801DB2C0;

void func_801AA5F4(EffectEntity *entity);

static void func_801AA524(EffectEntity *entity);

static void func_801AA4A8(EffectEntity *entity);

static void func_801AA42C(EffectEntity *entity);

static void func_801AA3AC(EffectEntity *entity);

static s32 func_801AA7E4(EffectEntity *entity);

static s32 func_801A9858(EffectEntity *entity);

static s32 func_801AA24C(EffectEntity *entity);

static void func_801A9928(EffectEntity *entity);

static void func_801A9ADC(EffectEntity *entity);

static void func_801AA6AC(EffectEntity *entity);

// EffectEntity reads the bytes from 0x60 to 0xE7 as separate fields, but this task keeps a matrix and vectors there.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ MATRIX unk60;
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ SVECTOR unk88;
    /** 0x90 */ SVECTOR unk90[11];
} func_801AA080_arg0;

static void func_801A9778(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

static void func_801A97A8(EffectEntity *entity) {
    entity->unk04C = &D_801D4D88;
    entity->unk052 = 5;
    entity->unk054 = 0;
    entity->unk040.vy = rand() & 0xFFF;
    entity->unk040.vz = rand() & 0xFFF;
    entity->pc++;
}

static void func_801A9808(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A9850(EffectEntity *entity) {
}

static s32 func_801A9858(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A97A8, func_801A9808, func_801A9850 };

    entity->pos = entity->unk018->pos;
    handlers[entity->pc](entity);
    func_801A9640(entity);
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

static void func_801A9928(EffectEntity *entity) {
    SVECTOR offset;
    SVECTOR rotated;
    func_801AA080_arg0 *view = (func_801AA080_arg0 *)entity;
    s16 angle = entity->unk124 * 204;

    entity->pos = view->unk88;
    entity->pos.vx += (view->unk80.vx - view->unk88.vx) * entity->unk124 / 10;
    entity->pos.vy += (view->unk80.vy - view->unk88.vy) * entity->unk124 / 10;
    entity->pos.vz += (view->unk80.vz - view->unk88.vz) * entity->unk124 / 10;
    offset.vx = 0;
    offset.vy = rsin(angle) / 3;
    offset.vz = 0;
    ApplyMatrixSV(&view->unk60, &offset, &rotated);
    entity->pos.vx += rotated.vx;
    entity->pos.vy += rotated.vy;
    entity->pos.vz += rotated.vz;
    view->unk90[entity->unk124] = entity->pos;
}

static void func_801A9ADC(EffectEntity *entity) {
    SVECTOR points[36];
    s32 sxy[36];
    s32 sz[36];
    u8 shades[18];
    SVECTOR offset;
    SVECTOR rotated;
    MATRIX m;
    POLY_GT3 *prim = g_effectPrimCursor;
    u32 *ot = D_800FA5E8->ot;
    s32 otz;
    s32 i;
    u8 shade;

    if (entity->unk12A == 0 || entity->unk128 >= 10) {
        return;
    }
    shade = 0;
    for (i = entity->unk128; i < entity->unk12A + 1; i++) {
        shades[i] = shade;
        shade += 32;
        if (shade > 128) {
            shade = 128;
        }
    }
    for (i = entity->unk128; i < entity->unk12A + 1; i++) {
        func_801AA080_arg0 *view = (func_801AA080_arg0 *)entity;

        m = view->unk60;
        effectMatrixRotZ(&m, (entity->unk126 + i * 288) & 0xFFF);
        points[i * 2].vx = points[i * 2 + 1].vx = view->unk90[i].vx;
        points[i * 2].vy = points[i * 2 + 1].vy = view->unk90[i].vy;
        points[i * 2].vz = points[i * 2 + 1].vz = view->unk90[i].vz;
        offset.vx = 0;
        offset.vy = -128;
        offset.vz = 0;
        ApplyMatrixSV(&m, &offset, &rotated);
        points[i * 2].vx += rotated.vx;
        points[i * 2].vy += rotated.vy;
        points[i * 2].vz += rotated.vz;
        offset.vx = 0;
        offset.vy = 128;
        offset.vz = 0;
        ApplyMatrixSV(&m, &offset, &rotated);
        points[i * 2 + 1].vx += rotated.vx;
        points[i * 2 + 1].vy += rotated.vy;
        points[i * 2 + 1].vz += rotated.vz;
    }
    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    for (i = entity->unk128 * 2; i < (entity->unk12A + 1) * 2; i++) {
        gte_ldv0(&points[i]);
        gte_rtps();
        gte_stsxy(&sxy[i]);
        gte_stsz(&sz[i]);
    }
    for (i = entity->unk128; i < entity->unk12A; i++) {
        setPolyGT3(prim);
        setSemiTrans(prim, 1);
        prim->tpage = getTPage(1, 1, 576, 256);
        prim->clut = getClut(320, 246);
        otz = (sz[i * 2] + sz[i * 2 + 2] + sz[i * 2 + 1]) / 12 >> 2;
        *(s32 *)&prim->x0 = sxy[i * 2];
        *(s32 *)&prim->x1 = sxy[i * 2 + 2];
        *(s32 *)&prim->x2 = sxy[i * 2 + 1];
        setUV3(prim, 96, 0, 127, 0, 96, 63);
        prim->r0 = prim->g0 = prim->b0 = shades[i];
        prim->r1 = prim->g1 = prim->b1 = shades[i + 1];
        prim->r2 = prim->g2 = prim->b2 = shades[i];
        AddPrim(&ot[otz], prim);
        prim++;
        setPolyGT3(prim);
        setSemiTrans(prim, 1);
        prim->tpage = getTPage(1, 1, 576, 256);
        prim->clut = getClut(320, 246);
        otz = (sz[i * 2 + 1] + sz[i * 2 + 2] + sz[i * 2 + 3]) / 12 >> 2;
        *(s32 *)&prim->x0 = sxy[i * 2 + 1];
        *(s32 *)&prim->x1 = sxy[i * 2 + 2];
        *(s32 *)&prim->x2 = sxy[i * 2 + 3];
        setUV3(prim, 96, 63, 127, 0, 127, 63);
        prim->r0 = prim->g0 = prim->b0 = shades[i];
        prim->r1 = prim->g1 = prim->b1 = prim->r2 = prim->g2 = prim->b2 = shades[i + 1];
        AddPrim(&ot[otz], prim);
        prim++;
    }
    g_effectPrimCursor = prim;
}

static void func_801AA080(EffectEntity *entity) {
    SVECTOR dir;
    SVECTOR up;
    BattleEffectSlot *slot;
    func_801AA080_arg0 *view = (func_801AA080_arg0 *)entity;

    slot = &D_800EF2D0[entity->animSet->slot];
    entity->unk04C = &D_801D4B78;
    entity->unk052 = 5;
    entity->unk054 = 0;
    entity->unk126 = rand() & 0xFFF;
    view->unk88 = entity->pos;
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &view->unk80);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    dir.vx = view->unk80.vx - view->unk88.vx;
    dir.vy = view->unk80.vy - view->unk88.vy;
    dir.vz = view->unk80.vz - view->unk88.vz;
    effectMatrixAim(&view->unk60, &dir, &up);
    if (entity->unk120 & 1) {
        effectMatrixRotZ(&view->unk60, (rand() & 0x3FF) + 0x300);
    } else {
        effectMatrixRotZ(&view->unk60, (rand() & 0x3FF) + 0x900);
    }
    entity->pc++;
}

static void func_801AA1D8(EffectEntity *entity) {
    if (entity->unk124 < 10) {
        effectSpawnTask(&D_801E2A5C, func_801A9858, 300, entity);
    } else {
        entity->unk124 = 10;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801AA244(EffectEntity *entity) {
}

static s32 func_801AA24C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA080, func_801AA1D8, func_801AA244 };

    handlers[entity->pc](entity);
    func_801A9928(entity);
    effectDrawSprite(entity);
    entity->unk126 = (entity->unk126 + 0x180) & 0xFFF;
    func_801A9ADC(entity);
    entity->unk124++;
    if (entity->unk124 > 10) {
        entity->unk124 = 10;
    }
    entity->unk12A++;
    if (entity->unk12A < 10) {
        entity->unk128 = entity->unk12A - 6;
        if (entity->unk128 <= 0) {
            entity->unk128 = 1;
        }
    } else {
        entity->unk12A = 10;
        entity->unk128++;
        if (entity->unk128 > 10) {
            entity->unk128 = 10;
        }
    }
    func_801A9778(entity);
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

static void func_801AA3AC(EffectEntity *entity) {
    EffectEntity *child;

    effectSlotAnchor1(entity, &entity->pos);
    if (entity->unk024 >= 0) {
        child = effectSpawnTask(&D_801E2A5C, func_801AA24C, 300, entity);
        func_801A0CB0(child, 128);
        child->unk120 = 0;
        entity->pc++;
    }
}

static void func_801AA42C(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 2) {
        child = effectSpawnTask(&D_801E2A5C, func_801AA24C, 300, entity);
        func_801A0CB0(child, 128);
        child->unk120 = 1;
        entity->pc++;
    }
}

static void func_801AA4A8(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 4) {
        child = effectSpawnTask(&D_801E2A5C, func_801AA24C, 300, entity);
        func_801A0CB0(child, 128);
        child->unk120 = 2;
        entity->pc++;
    }
}

static void func_801AA524(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 6) {
        child = effectSpawnTask(&D_801E2A5C, func_801AA24C, 300, entity);
        func_801A0CB0(child, 128);
        child->unk120 = 3;
        child = effectSpawnTask(&D_801E2A5C, func_801AA24C, 300, entity);
        func_801A0CB0(child, 128);
        child->unk120 = 4;
        child->unk122 = 1;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA5F4(EffectEntity *entity) {
}

static s32 func_801AA5FC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AA3AC, func_801AA42C, func_801AA4A8,
                                  func_801AA524, func_801AA5F4 };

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

static void func_801AA6AC(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9504, &D_801D4EA8, 0, 15, 0);
    effectSpawnTask(&D_801E2A5C, func_801AA5FC, 300, entity);
    entity->pc++;
}

static void func_801AA720(EffectEntity *entity) {
    if (entity->unk024 == 15) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA754(EffectEntity *entity) {
    if (entity->unk024 >= 15) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801AA7DC(EffectEntity *entity) {
}

static s32 func_801AA7E4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA6AC, func_801AA720, func_801AA754, func_801AA7DC };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4900(115, 0, 128);
        func_800C4900(116, 0, 128);
        func_800C4900(117, 0, 128);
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

static void func_801AA8DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA8F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA904(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both banks are carved out of the same byte arena
        g_effectEmitterBank = (EffectEmitter *)D_801DA7FC;
        D_801DA7FC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DA7FC;
        D_801DA7FC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AA970(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DB51C, func_801AA7E4, 0x58, entity);
    entity->pc++;
}

static void func_801AA9C8(EffectEntity *entity) {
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

static void func_801AAA28(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAA3C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AAA64(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAA78(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAA8C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AAAA8(EffectEntity *entity) {
}

s32 func_801AAAB0(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA8DC, func_801AA8F0, func_801AA904, func_801AA970, func_801AA9C8,
        func_801AAA28, func_801AAA3C, func_801AAA64, func_801AAA78, func_801AAA8C,
        func_801AAAA8
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DB2C4;
        D_801DB2C0 = D_801DB2CC;
    } else {
        g_effectPrimCursor = D_801DB2C8;
        D_801DB2C0 = D_801DB2D0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DB51C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E2A5C);
    entity->unk05E += func_800B2B68(&D_801DAA8C);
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
