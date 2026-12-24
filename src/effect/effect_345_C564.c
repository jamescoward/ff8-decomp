/**
 * @file effect_345_C564.c
 * @brief LV5 Death
 */
#include "common.h"
#include "effect/effect_345_C564.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_345_BA54.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"

void func_801AC564(EffectDrawScript *script);

void func_801AD5B0(SVECTOR *arg0);

static s32 func_801AF854(EffectEntity *entity);

void func_801AF84C(EffectEntity *entity);

void func_801AF824(EffectEntity *entity);

void func_801AF7E4(EffectEntity *entity);

void func_801AF764(EffectEntity *entity);

void func_801AF710(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AE3E4(EffectEntity *entity);

void func_801ADFC4(EffectEntity *entity);

void func_801ADF5C(EffectEntity *entity);

void func_801ADC04(EffectEntity *entity);

void func_801ADBA8(EffectEntity *entity);

void func_801ADB80(EffectEntity *entity);

void func_801ADAD8(EffectEntity *entity);

void func_801ADA70(EffectEntity *entity);

void func_801ADA10(EffectEntity *entity);

void func_801ACA34(EffectEntity *entity);

static void func_801AC9EC(EffectEntity *entity);

void func_801AC990(EffectEntity *entity);

s32 func_801AC7D4(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AC564);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AC7D4);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AC8FC);

void func_801AC990(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801AC564(script);
        func_801AC7D4(entity);
        entity->pc++;
    }
}

static void func_801AC9EC(EffectEntity *entity) {
    if (func_801AC7D4(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACA34(EffectEntity *entity) {
}

static s32 func_801ACA3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC990, func_801AC9EC, func_801ACA34 };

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

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACADC);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACC50);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACCD4);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACD6C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACE04);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACE34);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACEBC);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACF7C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ACFB0);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD04C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD0AC);

static void func_801AD350(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD368);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD478);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD558);

void func_801AD5B0(SVECTOR *arg0) {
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

static void func_801AD740(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AD5B0(&pos);
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD778);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AD88C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADA10);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADA70);

void func_801ADAD8(EffectEntity *entity) {
}

static s32 func_801ADAE0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADA10, func_801ADA70, func_801ADAD8 };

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

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADB80);

void func_801ADBA8(EffectEntity *entity) {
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

void func_801ADC04(EffectEntity *entity) {
}

static s32 func_801ADC0C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADB80, func_801ADBA8, func_801ADC04 };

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

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADCAC);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADCEC);

void func_801ADD20(void) {
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADD28);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADF5C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801ADFC4);

void func_801AE3E4(EffectEntity *entity) {
}

static s32 func_801AE3EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADF5C, func_801ADFC4, func_801AE3E4 };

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

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AE48C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AE52C);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEB88);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEDD4);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEE28);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEEE8);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEEF8);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AEFC8);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF118);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF1A8);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF308);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF38C);

void func_801AF408(void) {
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF410);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF548);

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF5AC);

static void func_801AF628(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF644(void) {
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF64C);

void func_801AF700(void) {
}

void func_801AF708(void) {
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF710);

void func_801AF764(EffectEntity *entity) {
    if (D_801AFE80->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF7E4(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFE80->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF824(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF84C(EffectEntity *entity) {
}

static s32 func_801AF854(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF710, func_801AF764, func_801AF7E4,
                                  func_801AF824, func_801AF84C };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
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

static void func_801AF914(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF928(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AF93C);

static void func_801AF9AC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF0E4, func_801AF854, 0x58, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AFA04);

static void func_801AFA64(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AFA78(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AFAA0(EffectEntity *entity) {
    func_800B2FF8(D_801B1118, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AFAE4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AFB0C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFB28(void) {
}

INCLUDE_ASM("asm/ovl/effect_345/nonmatchings/effect_345_C564", func_801AFB30);
