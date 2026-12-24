/**
 * @file effect_014_C9C8.c
 * @brief Death/Death Stone
 */
#include "common.h"
#include "effect/effect_014_C9C8.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_014_BA54.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"

void func_801AD5E8(SVECTOR *arg0);

static s32 func_801AF88C(EffectEntity *entity);

void func_801AF884(EffectEntity *entity);

void func_801AF85C(EffectEntity *entity);

void func_801AF81C(EffectEntity *entity);

void func_801AF79C(EffectEntity *entity);

void func_801AF748(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AE41C(EffectEntity *entity);

void func_801ADFFC(EffectEntity *entity);

void func_801ADF94(EffectEntity *entity);

void func_801ADC3C(EffectEntity *entity);

void func_801ADBE0(EffectEntity *entity);

void func_801ADBB8(EffectEntity *entity);

void func_801ADB10(EffectEntity *entity);

void func_801ADAA8(EffectEntity *entity);

void func_801ADA48(EffectEntity *entity);

void func_801ACA6C(EffectEntity *entity);

void func_801ACA24(EffectEntity *entity);

void func_801AC9C8(EffectEntity *entity);

void func_801AC9C8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ACA24(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACA6C(EffectEntity *entity) {
}

static s32 func_801ACA74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC9C8, func_801ACA24, func_801ACA6C };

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

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACB14);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACC88);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACD0C);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACDA4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACE3C);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACE6C);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACEF4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACFB4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ACFE8);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD084);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD0E4);

static void func_801AD388(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD3A0);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD4B0);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD590);

void func_801AD5E8(SVECTOR *arg0) {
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

static void func_801AD778(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AD5E8(&pos);
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD7B0);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD8C4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADA48);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADAA8);

void func_801ADB10(EffectEntity *entity) {
}

static s32 func_801ADB18(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADA48, func_801ADAA8, func_801ADB10 };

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

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADBB8);

void func_801ADBE0(EffectEntity *entity) {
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

void func_801ADC3C(EffectEntity *entity) {
}

static s32 func_801ADC44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADBB8, func_801ADBE0, func_801ADC3C };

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

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADCE4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADD24);

void func_801ADD58(void) {
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADD60);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADF94);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801ADFFC);

void func_801AE41C(EffectEntity *entity) {
}

static s32 func_801AE424(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADF94, func_801ADFFC, func_801AE41C };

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

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AE4C4);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AE564);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AEBC0);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AEE0C);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AEE60);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AEF20);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AEF30);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF000);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF150);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF1E0);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF340);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF3C4);

void func_801AF440(void) {
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF448);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF580);

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF5E4);

static void func_801AF660(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF67C(void) {
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF684);

void func_801AF738(void) {
}

void func_801AF740(void) {
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF748);

void func_801AF79C(EffectEntity *entity) {
    if (D_801AFEB8->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF81C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFEB8->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF85C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF884(EffectEntity *entity) {
}

static s32 func_801AF88C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF748, func_801AF79C, func_801AF81C,
                                  func_801AF85C, func_801AF884 };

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

static void func_801AF94C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF960(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AF974);

static void func_801AF9E4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF11C, func_801AF88C, 0x58, entity);
    entity->pc++;
}

static void func_801AFA3C(EffectEntity *entity) {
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

static void func_801AFA9C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AFAB0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AFAD8(EffectEntity *entity) {
    func_800B2FF8(D_801B1150, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AFB1C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AFB44(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFB60(void) {
}

INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AFB68);
