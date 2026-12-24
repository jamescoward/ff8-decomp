/**
 * @file effect_080_D638.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "effect/effect_080_D638.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_080_B658.h"
#include "effect/lib/step.h"

extern s32 D_801DA6A4;

static void func_801AE908(SVECTOR *arg0);

static s32 func_801B2A40(EffectEntity *entity);

void func_801B0724(EffectEntity *entity);

void func_801B0678(EffectEntity *entity);

void func_801B2A38(EffectEntity *entity);

void func_801B2A10(EffectEntity *entity);

void func_801B29D0(EffectEntity *entity);

void func_801B2950(EffectEntity *entity);

void func_801B28FC(EffectEntity *entity);

void func_801B09A8(EffectEntity *entity);

static void func_801B094C(EffectEntity *entity);

void func_801B0920(EffectEntity *entity);

void func_801B0878(EffectEntity *entity);

void func_801B0810(EffectEntity *entity);

static void func_801B07C4(EffectEntity *entity);

void func_801B03BC(EffectEntity *entity);

void func_801B0360(EffectEntity *entity);

void func_801B0348(EffectEntity *entity);

void func_801ADD8C(EffectEntity *entity);

void func_801ADD44(EffectEntity *entity);

static void func_801ADCE8(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AF760(void);

void func_801AF3E8(void);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD638);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD6B0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD7E0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD90C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD970);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD9E0);

void func_801ADA50(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADA58);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADB20);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADBD0);

void func_801ADC18(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADC20);

static void func_801ADCE8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ADD44(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD8C(EffectEntity *entity) {
}

static s32 func_801ADD94(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADCE8, func_801ADD44, func_801ADD8C };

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADE34);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADFA8);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE02C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE0C4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE15C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE18C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE214);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE2D4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE308);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE3A4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE404);

static void func_801AE6A8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE6C0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE7D0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE8B0);

static void func_801AE908(SVECTOR *arg0) {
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

static void func_801AEA98(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE908(&pos);
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEAD0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEBE4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEC8C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AED10);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEFD4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF3E8);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF5C0);

static s32 func_801AF734(void) {

    D_801DA6A4 = (D_801DA6A4 * 128 - D_801DA6A4 - D_801DA6A4 - D_801DA6A4 + 14) & 0x7FFF;
    return D_801DA6A4;
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF760);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFD3C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFD64);

void func_801AFF70(void) {
    func_801AF3E8();
    func_801AF760();
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFF98);

static void func_801B00BC(EffectEntity *entity) {
    entity->unk04C = &D_801B36E0;
    entity->unk056 = -0x80;
    entity->unk052 = 11;
    entity->pc++;
}

static void func_801B00E8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0130(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0138);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0220);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0348);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0360);

void func_801B03BC(EffectEntity *entity) {
}

static s32 func_801B03C4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0348, func_801B0360, func_801B03BC };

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0464);

static void func_801B04DC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0524(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B052C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0678);

void func_801B0724(EffectEntity *entity) {
}

static s32 func_801B072C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B0678, func_801B0724 };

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

static void func_801B07C4(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0810);

void func_801B0878(EffectEntity *entity) {
}

static s32 func_801B0880(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B07C4, func_801B0810, func_801B0878 };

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0920);

static void func_801B094C(EffectEntity *entity) {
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

void func_801B09A8(EffectEntity *entity) {
}

static s32 func_801B09B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0920, func_801B094C, func_801B09A8 };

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0A50);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0AFC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0B5C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1644);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B188C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1A00);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1C04);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1D54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1DC0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1DF4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1F54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1F88);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B200C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B21DC);

static void func_801B2230(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B224C(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2254);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B23EC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2444);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2488);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B24D4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B250C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2550);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2594);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B25CC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2610);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2654);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2690);

static void func_801B26F4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2710(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2718);

void func_801B27E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B27F0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B28FC);

void func_801B2950(EffectEntity *entity) {
    if (D_801B3164->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B29D0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B3164->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B2A10(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2A38(EffectEntity *entity) {
}

static s32 func_801B2A40(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B28FC, func_801B2950, func_801B29D0,
                                  func_801B2A10, func_801B2A38 };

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

static void func_801B2B00(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2B14);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2BAC);

static void func_801B2C20(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DB5D8, func_801B2A40, 0x58, entity);
    entity->pc++;
}

static void func_801B2C78(EffectEntity *entity) {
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

static void func_801B2CD8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2CEC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B2D14(EffectEntity *entity) {
    func_800B2FF8(D_801B3ABC, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B2D58(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B2D80(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2D9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2DA4);
