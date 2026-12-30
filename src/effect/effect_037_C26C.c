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

void func_801ADC3C(EffectEntity *entity);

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

void func_801AE0B4(EffectEntity *entity);

s32 func_801AE1EC(EffectEntity *entity);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC578);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC784);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC8A8);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC8C4);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACA3C);

void func_801ACAAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACAB4);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD4AC);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD7C4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD928);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADA4C);

void func_801ADA94(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADA9C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADBE4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADC3C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADDAC);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AE0B4);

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

void func_801AE494(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AE49C);
