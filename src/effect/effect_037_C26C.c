/**
 * @file effect_037_C26C.c
 * @brief Drink Magic
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_037_C26C.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "psxsdk/libc.h"
#include "effect/lib/sprite.h"
#include "psxsdk/libetc.h"
#include "effect/lib/rotz.h"
#include "effect/effect_037_0CCC.h"
#include "effect/effect_037_C134.h"
#include "effect/effect_037_1944.h"
#include "effect/effect_037_BE28.h"
#include "effect/lib/aim.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/packet.h"
#include "effect/lib/tables.h"
#include "effect/effect_037_95D8.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

void func_801AC784(SVECTOR *arg0, s16 arg1);

static s32 func_801AD664(EffectEntity *entity);

void func_801ACC7C(EffectEntity *entity);

static void func_801ACC34(EffectEntity *entity);

static void func_801ACBD4(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ MATRIX unk60;
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ SVECTOR unk88;
    /** 0x90 */ SVECTOR unk90[11];
} func_801AD4AC_arg0;

static void func_801AC42C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

void func_801ADFEC(EffectEntity *entity);

void func_801ADF1C(EffectEntity *entity);

void func_801ADEA0(EffectEntity *entity);

void func_801ADE24(EffectEntity *entity);

void func_801ADDAC(EffectEntity *entity);

static void func_801ADC3C(EffectEntity *entity);

void func_801ADBE4(EffectEntity *entity);

s32 func_801ACC84(EffectEntity *entity);

void func_801AD65C(EffectEntity *entity);

static void func_801AD5F0(EffectEntity *entity);

void func_801AD4AC(EffectEntity *entity);

void func_801ACF08(EffectEntity *entity);

void func_801ACD54(EffectEntity *entity);

static void func_801AC26C(EffectEntity *entity);

void func_801AC29C(SVECTOR *arg0);

void func_801AE1E4(EffectEntity *entity);

static void func_801AE15C(EffectEntity *entity);

static void func_801AE128(EffectEntity *entity);

static void func_801AE0B4(EffectEntity *entity);

s32 func_801AE1EC(EffectEntity *entity);

static void func_801AC578(s32 *arg0, s32 *arg1, s16 arg2, s16 arg3);

static void func_801AC8A8(EffectEntity *entity);

static void func_801AC8C4(EffectEntity *entity);

static void func_801ACA3C(EffectEntity *entity);

static s32 func_801ACAB4(EffectEntity *entity);

static void func_801AD7C4(EffectEntity *entity);

static void func_801AD928(EffectEntity *entity);

static void func_801ADA4C(EffectEntity *entity);

static s32 func_801ADA9C(EffectEntity *entity);

static void func_801AC26C(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

void func_801AC29C(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

static void func_801AC42C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AC29C(&pos);
}

void func_801AC464(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DB1A4 >= 63) {
            D_801DB1A4 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DB1A4 < 0) {
            D_801DB1A4 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DB1A6 += 0x100;
        if (D_801DB1A6 > ONE) {
            D_801DB1A6 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DB1A6 -= 0x100;
        if (D_801DB1A6 < 0) {
            D_801DB1A6 = 0;
        }
    }
    func_801AC42C(arg0, D_801DB1A4, D_801DB1A6);
}

static void func_801AC578(s32 *arg0, s32 *arg1, s16 arg2, s16 arg3) {
    SVECTOR in;
    SVECTOR out;
    MATRIX m;
    s32 count;
    s32 i;
    s32 angle;
    s32 half;
    s32 scaleX;
    s16 scaleY;
    SVECTOR *src;
    SVECTOR *dst;

    arg0++;
    count = *arg0;
    src = (SVECTOR *)(arg0 + 1);
    dst = (SVECTOR *)(arg1 + 2);
    effectMatrixIdentity(&m);
    effectMatrixRotZ(&m, arg3);
    for (i = 0; i < count; i++) {
        angle = src->vz;
        angle += arg2;
        angle &= 0xFFF;
        half = src->vz / 2;
        half &= 0xFFF;
        scaleX = src->vz / 8;
        scaleY = src->vz * 0xC00 / ONE;
        in = *src;
        gte_SetRotMatrix(&m);
        gte_ldv0(&in);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&out);
        out.vx += rsin(angle) * scaleX / ONE;
        out.vy += -rsin(half / 2) * scaleY / ONE;
        *dst = out;
        src++;
        dst++;
    }
}

void func_801AC784(SVECTOR *arg0, s16 arg1) {
    MATRIX m;
    SVECTOR pos;
    BattleEffectSlot *slot = &D_800EF2D0[arg1];

    func_800B3960(slot, 12, 0x400, arg0);
    pos.vx = 0;
    pos.vy = -256;
    pos.vz = 0;
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, slot->facing);
    gte_SetRotMatrix(&m);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&pos);
    arg0->vx += pos.vx;
    arg0->vy += pos.vy;
    arg0->vz += pos.vz;
}

static void func_801AC8A8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

static void func_801AC8C4(EffectEntity *entity) {
    BattleEffectSlot *slot;
    func_801ABF3C_arg0 *task = (func_801ABF3C_arg0 *)entity;

    if (entity->unk024 >= 15) {
        task->unk4C = D_801AE8A0;
        task->unk30.vx = 0x1400;
        task->unk30.vy = 0x1400;
        entity->flags &= ~EFFECT_FLAG_DONE;
        slot = &D_800EF2D0[entity->unk02C];
        task->unk30.vz = func_801A1944(entity);
        task->unk44.vy = slot->facing;
        task->unk44.vx = 0xF00;
        func_801AC784(&entity->pos, entity->unk02C);
        entity->unk050 = ONE;
        entity->pc++;
    }
}

static void func_801AC980(EffectEntity *entity) {
    func_801AC784(&entity->pos, entity->unk02C);
    entity->unk050 -= 0x100;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->unk05C = 20;
        entity->pc++;
    }
}

static void func_801AC9E0(EffectEntity *entity) {
    func_801AC784(&entity->pos, entity->unk02C);
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
}

static void func_801ACA3C(EffectEntity *entity) {
    func_801AC784(&entity->pos, entity->unk02C);
    entity->unk050 += 0x100;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACAAC(EffectEntity *entity) {
}

static s32 func_801ACAB4(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AC8A8, func_801AC8C4, func_801AC980, func_801AC9E0, func_801ACA3C, func_801ACAAC };
    func_801ABE28_arg1 bounds;
    func_801ABF3C_arg0 *task = (func_801ABF3C_arg0 *)entity;

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        task->unk54 = (task->unk54 + 0xA0) & 0xFFF;
        task->unk58 = (task->unk58 - 0xA0) & 0xFFF;
        func_801AC578(D_801B0BC0, task->unk4C, task->unk54, task->unk58);
        task->unk5E = (task->unk5E + 8) & 0x7F;
        func_801ABF3C(task);
        func_801ABE28(task->unk4C, &bounds);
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

static void func_801ACBD4(EffectEntity *entity) {
    entity->unk04C = &D_801DAED8;
    entity->unk052 = 5;
    entity->unk054 = 0;
    entity->unk040.vy = rand() & 0xFFF;
    entity->unk040.vz = rand() & 0xFFF;
    entity->pc++;
}

static void func_801ACC34(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACC7C(EffectEntity *entity) {
}

s32 func_801ACC84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ACBD4, func_801ACC34, func_801ACC7C };

    entity->pos = entity->unk018->pos;
    handlers[entity->pc](entity);
    func_801AC134(entity);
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

void func_801ACD54(EffectEntity *entity) {
    SVECTOR offset;
    SVECTOR rotated;
    func_801AD4AC_arg0 *view = (func_801AD4AC_arg0 *)entity;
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

void func_801ACF08(EffectEntity *entity) {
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
        func_801AD4AC_arg0 *view = (func_801AD4AC_arg0 *)entity;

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

void func_801AD4AC(EffectEntity *entity) {
    func_801AD4AC_arg0 *view = (func_801AD4AC_arg0 *)entity;
    MATRIX *m;
    SVECTOR delta;
    SVECTOR up;

    entity->unk04C = &D_801DACC8;
    entity->unk052 = 5;
    entity->unk054 = 0;
    entity->unk126 = rand() & 0xFFF;
    view->unk88 = entity->pos;
    view->unk80 = D_801E39A8;
    m = &view->unk60;
    up.vx = 0;
    up.vy = ONE;
    up.vz = 0;
    delta.vx = view->unk80.vx - view->unk88.vx;
    delta.vy = view->unk80.vy - view->unk88.vy;
    delta.vz = view->unk80.vz - view->unk88.vz;
    effectMatrixAim(m, &delta, &up);
    if (entity->unk120 & 1) {
        effectMatrixRotZ(m, (rand() & 0x3FF) | 0x400);
    } else {
        effectMatrixRotZ(m, (rand() & 0x3FF) | 0x800);
    }
    entity->pc++;
}

static void func_801AD5F0(EffectEntity *entity) {
    if (entity->unk124 < 10) {
        effectSpawnTask(&D_801E35A8, func_801ACC84, 304, entity);
    } else {
        entity->unk124 = 10;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AD65C(EffectEntity *entity) {
}

static s32 func_801AD664(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD4AC, func_801AD5F0, func_801AD65C };

    handlers[entity->pc](entity);
    func_801ACD54(entity);
    effectDrawSprite(entity);
    entity->unk126 = (entity->unk126 + 0x180) & 0xFFF;
    func_801ACF08(entity);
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
    func_801AC26C(entity);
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

static void func_801AD7C4(EffectEntity *entity) {
    func_801AD4AC_arg0 *view = (func_801AD4AC_arg0 *)entity;
    SVECTOR offset;
    SVECTOR rotated;
    s32 angle = (s16)entity->unk12C / 2;

    entity->pos = view->unk88;
    entity->pos.vx += (view->unk80.vx - view->unk88.vx) * (s16)entity->unk12C / ONE;
    entity->pos.vy += (view->unk80.vy - view->unk88.vy) * (s16)entity->unk12C / ONE;
    entity->pos.vz += (view->unk80.vz - view->unk88.vz) * (s16)entity->unk12C / ONE;
    offset.vx = 0;
    offset.vy = rsin(angle) / 3;
    offset.vz = 0;
    ApplyMatrixSV(&view->unk60, &offset, &rotated);
    entity->pos.vx += rotated.vx;
    entity->pos.vy += rotated.vy;
    entity->pos.vz += rotated.vz;
}

static void func_801AD928(EffectEntity *entity) {
    func_801AD4AC_arg0 *view = (func_801AD4AC_arg0 *)entity;
    MATRIX *m;
    SVECTOR delta;
    SVECTOR up;

    entity->unk04C = &D_801DAFF8;
    entity->unk052 = 10;
    entity->unk054 = 0;
    entity->unk126 = rand() & 0xFFF;
    view->unk88 = entity->pos;
    view->unk80 = D_801E39A8;
    m = &view->unk60;
    up.vx = 0;
    up.vy = ONE;
    up.vz = 0;
    delta.vx = view->unk80.vx - view->unk88.vx;
    delta.vy = view->unk80.vy - view->unk88.vy;
    delta.vz = view->unk80.vz - view->unk88.vz;
    effectMatrixAim(m, &delta, &up);
    effectMatrixRotZ(m, (rand() & 0x7FF) + 0x400);
    entity->unk12C = (rand() & 0x1FF) + 0xA00;
    entity->pc++;
}

static void func_801ADA4C(EffectEntity *entity) {
    entity->unk12E += 0x30;
    entity->unk12C += entity->unk12E;
    if ((s16)entity->unk12C >= ONE) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801ADA94(EffectEntity *entity) {
}

static s32 func_801ADA9C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD928, func_801ADA4C, func_801ADA94 };

    handlers[entity->pc](entity);
    func_801AD7C4(entity);
    effectDrawSprite(entity);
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
    func_801AC26C(entity);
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

void func_801ADBE4(EffectEntity *entity) {
    if (entity->unk024 < 14) {
        return;
    }
    if (entity->unk024 < 63) {
        func_801A0CCC(effectSpawnTask(&D_801E35A8, func_801ADA9C, 304, entity), 128);
    }
}

static void func_801ADC3C(EffectEntity *entity) {
    SVECTOR offset;
    MATRIX m;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    func_800B3960(slot, 12, 0, &D_801E39A8);
    offset.vx = 0;
    offset.vy = -256;
    offset.vz = 0;
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, slot->facing);
    gte_SetRotMatrix(&m);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&offset);
    D_801E39A8.vx += offset.vx;
    D_801E39A8.vy += offset.vy;
    D_801E39A8.vz += offset.vz;
    effectSlotAnchor1(entity, &entity->pos);
    effectSpawnTask(&D_801E3978, func_801ACAB4, 96, entity);
    entity->pc++;
}

void func_801ADDAC(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 40) {
        child = effectSpawnTask(&D_801E35A8, func_801AD664, 304, entity);
        func_801A0CCC(child, 128);
        child->unk120 = 0;
        entity->pc++;
    }
}

void func_801ADE24(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 42) {
        child = effectSpawnTask(&D_801E35A8, func_801AD664, 304, entity);
        func_801A0CCC(child, 128);
        child->unk120 = 1;
        entity->pc++;
    }
}

void func_801ADEA0(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 44) {
        child = effectSpawnTask(&D_801E35A8, func_801AD664, 304, entity);
        func_801A0CCC(child, 128);
        child->unk120 = 2;
        entity->pc++;
    }
}

void func_801ADF1C(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 == 46) {
        child = effectSpawnTask(&D_801E35A8, func_801AD664, 304, entity);
        func_801A0CCC(child, 128);
        child->unk120 = 3;
        child = effectSpawnTask(&D_801E35A8, func_801AD664, 304, entity);
        func_801A0CCC(child, 128);
        child->unk120 = 4;
        child->unk122 = 1;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADFEC(EffectEntity *entity) {
}

static s32 func_801ADFF4(EffectEntity *entity) {
    EffectHandler handlers[6] = {
        func_801ADC3C, func_801ADDAC, func_801ADE24,
        func_801ADEA0, func_801ADF1C, func_801ADFEC
    };

    handlers[entity->pc](entity);
    func_801ADBE4(entity);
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

static void func_801AE0B4(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9684, D_801E39B0, 40, 15, 0);
    effectSpawnTask(&D_801E35A8, func_801ADFF4, 304, entity);
    entity->pc++;
}

static void func_801AE128(EffectEntity *entity) {
    if (entity->unk024 == 15) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AE15C(EffectEntity *entity) {
    if (entity->unk024 >= 15) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE1E4(EffectEntity *entity) {
}

s32 func_801AE1EC(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AE0B4, func_801AE128, func_801AE15C,
                                  func_801AE1E4 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AE7A8, 0, 0x80);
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

static void func_801AE2C8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE2DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE2F0(EffectEntity *entity) {
    if (entity->wait == 0) {

        // both banks are carved out of the same byte arena
        g_effectEmitterBank = (EffectEmitter *)D_801DB1B8;
        D_801DB1B8 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DB1B8;
        D_801DB1B8 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AE35C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DBED8, func_801AE1EC, 0x58, entity);
    entity->pc++;
}

static void func_801AE3B4(EffectEntity *entity) {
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

static void func_801AE414(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE428(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AE450(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE464(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AE478(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE494(EffectEntity *entity) {
}

s32 func_801AE49C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AE2C8, func_801AE2DC, func_801AE2F0, func_801AE35C, func_801AE3B4, func_801AE414,
        func_801AE428, func_801AE450, func_801AE464, func_801AE478, func_801AE494
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DBC80;
        D_801DBC7C = (s32)D_801DBC88;
    } else {
        g_effectPrimCursor = D_801DBC84;
        D_801DBC7C = (s32)D_801DBC8C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DBED8);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E35A8);
    entity->unk05E += func_800B2B68(&D_801E3978);
    entity->unk05E += func_800B2B68(&D_801DB448);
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
