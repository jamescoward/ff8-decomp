/**
 * @file effect_093_D458.c
 * @brief Angelo Recover
 */
#include "common.h"
#include "effect/effect_093_D458.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_093_B47C.h"

static void func_801AE5CC(SVECTOR *arg0);

static void func_801AE36C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2);

static s32 func_801AF384(EffectEntity *entity);

void func_801AF37C(EffectEntity *entity);

void func_801AF354(EffectEntity *entity);

void func_801AF314(EffectEntity *entity);

void func_801AF294(EffectEntity *entity);

void func_801AF240(EffectEntity *entity);

void func_801AEEA0(EffectEntity *entity);

static void func_801AEE44(EffectEntity *entity);

void func_801AEE18(EffectEntity *entity);

static void func_801AEDBC(EffectEntity *entity);

void func_801AED5C(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801ADA50(EffectEntity *entity);

void func_801ADA08(EffectEntity *entity);

static void func_801AD9AC(EffectEntity *entity);

void func_801AD904(EffectEntity *entity);

void func_801AD87C(EffectEntity *entity);

void func_801AD790(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD458);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD4D0);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD600);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD72C);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD790);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AD87C);

void func_801AD904(EffectEntity *entity) {
}

static s32 func_801AD90C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD790, func_801AD87C, func_801AD904 };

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

static void func_801AD9AC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ADA08(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADA50(EffectEntity *entity) {
}

static s32 func_801ADA58(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD9AC, func_801ADA08, func_801ADA50 };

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

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADAF8);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADC6C);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADCF0);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADD88);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADE20);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADE50);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADED8);

void func_801ADF98(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801ADFCC);

s32 func_801AE068(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE0C8);

static void func_801AE36C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE384);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE494);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE574);

static void func_801AE5CC(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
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
    D_800FA5F0 = (s32)line;
}

static void func_801AE75C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE5CC(&pos);
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE794);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE8A8);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE984);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEA64);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEABC);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEB70);

void func_801AEBC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEBCC);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AED5C);

static void func_801AEDBC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEE18);

static void func_801AEE44(EffectEntity *entity) {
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

void func_801AEEA0(EffectEntity *entity) {
}

static s32 func_801AEEA8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AED5C, func_801AEDBC, func_801AEE18,
                                  func_801AEE44, func_801AEEA0 };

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

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEF58);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEF98);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AEFDC);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF020);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF080);

void func_801AF0C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF0CC);

void func_801AF18C(void) {
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF194);

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF240);

void func_801AF294(EffectEntity *entity) {
    if (D_801AF9BC->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF314(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF9BC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF354(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF37C(EffectEntity *entity) {
}

static s32 func_801AF384(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF240, func_801AF294, func_801AF314,
                                  func_801AF354, func_801AF37C };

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

static void func_801AF444(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF458(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF46C);

static void func_801AF4DC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DDB68, func_801AF384, 0x58, entity);
    entity->pc++;
}

static void func_801AF534(EffectEntity *entity) {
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

static void func_801AF594(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF5A8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF5D0(EffectEntity *entity) {
    func_800B2FF8(D_801AFF68, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF614(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF63C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF658(void) {
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AF660);
