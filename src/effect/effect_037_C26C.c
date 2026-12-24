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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC464);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC578);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC784);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC8A8);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC8C4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC980);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AC9E0);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACA3C);

void func_801ACAAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACAB4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACBD4);

static void func_801ACC34(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACC7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACC84);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACD54);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ACF08);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD4AC);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD5F0);

void func_801AD65C(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD664);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD7C4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AD928);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADA4C);

void func_801ADA94(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADA9C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADBE4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADC3C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADDAC);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADE24);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADEA0);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADF1C);

void func_801ADFEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801ADFF4);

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_C26C", func_801AE2F0);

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
