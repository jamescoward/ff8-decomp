#include "common.h"
#include "effect/effect_060_D420.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/step.h"

s32 func_801AD5C8(EffectEntity *entity);

static void func_801AE1B4(SVECTOR *arg0);

static s32 func_801AF0F0(EffectEntity *entity);

void func_801ADE08(EffectEntity *entity);

void func_801ADBC0(EffectEntity *entity);

void func_801ADAA4(EffectEntity *entity);

void func_801AD93C(EffectEntity *entity);

void func_801AE6EC(EffectEntity *entity);

static void func_801AE690(EffectEntity *entity);

void func_801AE664(EffectEntity *entity);

static void func_801AE608(EffectEntity *entity);

void func_801AE5A8(EffectEntity *entity);

void func_801AF0E8(EffectEntity *entity);

void func_801AF0C0(EffectEntity *entity);

void func_801AF080(EffectEntity *entity);

void func_801AF000(EffectEntity *entity);

void func_801AEFAC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AEBCC(EffectEntity *entity);

void func_801AEA0C(EffectEntity *entity);

void func_801AE980(EffectEntity *entity);

void func_801AE10C(EffectEntity *entity);

void func_801AE0C4(EffectEntity *entity);

void func_801AE038(EffectEntity *entity);

void func_801ADF90(EffectEntity *entity);

void func_801ADF48(EffectEntity *entity);

void func_801ADEBC(EffectEntity *entity);

void func_801AD894(EffectEntity *entity);

void func_801AD84C(EffectEntity *entity);

void func_801AD758(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD420);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD498);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD5C8);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD6F4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD758);

void func_801AD84C(EffectEntity *entity) {
    if (func_801AD5C8(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD894(EffectEntity *entity) {
}

static s32 func_801AD89C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD758, func_801AD84C, func_801AD894 };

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD93C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADAA4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADBC0);

void func_801ADE08(EffectEntity *entity) {
}

static s32 func_801ADE10(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AD93C, func_801ADAA4, func_801ADBC0,
                                  func_801ADE08 };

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADEBC);

void func_801ADF48(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADF90(EffectEntity *entity) {
}

static s32 func_801ADF98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADEBC, func_801ADF48, func_801ADF90 };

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE038);

void func_801AE0C4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE10C(EffectEntity *entity) {
}

static s32 func_801AE114(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE038, func_801AE0C4, func_801AE10C };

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

static void func_801AE1B4(SVECTOR *arg0) {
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

static void func_801AE344(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE1B4(&pos);
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE37C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE490);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE5A8);

static void func_801AE608(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE664);

static void func_801AE690(EffectEntity *entity) {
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

void func_801AE6EC(EffectEntity *entity) {
}

static s32 func_801AE6F4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE5A8, func_801AE608, func_801AE664,
                                  func_801AE690, func_801AE6EC };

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

static void func_801AE7A4(EffectEntity *entity) {
    entity->unk04C = &D_801AF804;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801AE7D0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AE818(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE820);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE980);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEA0C);

void func_801AEBCC(EffectEntity *entity) {
}

static s32 func_801AEBD4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE980, func_801AEA0C, func_801AEBCC };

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEC74);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AECB8);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED0C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED44);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED80);

static void func_801AEDC4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEDE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEDE8);

void func_801AEEB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEEBC);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEFAC);

void func_801AF000(EffectEntity *entity) {
    if (D_801AF71C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF080(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF71C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF0C0(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF0E8(EffectEntity *entity) {
}

static s32 func_801AF0F0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEFAC, func_801AF000, func_801AF080,
                                  func_801AF0C0, func_801AF0E8 };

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

static void func_801AF1B0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF1C4(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF1D8);

static void func_801AF248(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D92E0, func_801AF0F0, 0x58, entity);
    entity->pc++;
}

static void func_801AF2A0(EffectEntity *entity) {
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

static void func_801AF300(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF314(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF33C(EffectEntity *entity) {
    func_800B2FF8(D_801AFCC4, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF380(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF3A8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF3CC);
