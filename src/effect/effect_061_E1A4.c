/**
 * @file effect_061_E1A4.c
 * @brief Revive
 */
#include "common.h"
#include "effect/effect_061_E1A4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_061_D22C.h"
#include "effect/effect_061.h"

void func_801AEA00(EffectEntity *entity);

static void func_801AE9E4(EffectEntity *entity);

void func_801AE9A0(EffectEntity *entity);

void func_801AE964(EffectEntity *entity);

void func_801AE910(EffectEntity *entity);

void func_801AE8CC(EffectEntity *entity);

static void func_801AE2F0(SVECTOR *arg0);

static s32 func_801AEC8C(EffectEntity *entity);

void func_801AEC84(EffectEntity *entity);

void func_801AEC5C(EffectEntity *entity);

void func_801AEC1C(EffectEntity *entity);

void func_801AEB9C(EffectEntity *entity);

void func_801AEB48(EffectEntity *entity);

void func_801AE814(EffectEntity *entity);

static void func_801AE7B8(EffectEntity *entity);

void func_801AE78C(EffectEntity *entity);

static void func_801AE730(EffectEntity *entity);

static void func_801AE6E4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AE248(EffectEntity *entity);

void func_801AE200(EffectEntity *entity);

static void func_801AE1A4(EffectEntity *entity);

static void func_801AE1A4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AE200(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE248(EffectEntity *entity) {
}

static s32 func_801AE250(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE1A4, func_801AE200, func_801AE248 };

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

static void func_801AE2F0(SVECTOR *arg0) {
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

static void func_801AE480(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE2F0(&pos);
}

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AE4B8);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AE5CC);

static void func_801AE6E4(EffectEntity *entity) {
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

static void func_801AE730(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x800) {
        entity->pos.vx = 0x800;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801AE78C(EffectEntity *entity) {
    if (entity->unk024 >= 40) {
        entity->pc++;
    }
}

static void func_801AE7B8(EffectEntity *entity) {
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

void func_801AE814(EffectEntity *entity) {
}

static s32 func_801AE81C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE6E4, func_801AE730, func_801AE78C,
                                  func_801AE7B8, func_801AE814 };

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

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AE8CC);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AE910);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AE964);

void func_801AE9A0(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801AE9E4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEA00(EffectEntity *entity) {
}

s32 func_801AEA08(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AE8CC, func_801AE910, func_801AE964, func_801AE9A0,
                                  func_801AE9E4, func_801AEA00 };

    func_801A026C(entity);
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

void func_801AEAC8(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AEAD0);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AEB48);

void func_801AEB9C(EffectEntity *entity) {
    if (D_801AF21C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEC1C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF21C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEC5C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEC84(EffectEntity *entity) {
}

static s32 func_801AEC8C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEB48, func_801AEB9C, func_801AEC1C,
                                  func_801AEC5C, func_801AEC84 };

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

static void func_801AED4C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED60(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED74(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D89CC;
        D_801D89CC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D89CC;
        D_801D89CC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AEDE8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D959C, func_801AEC8C, 0x58, entity);
    entity->pc++;
}

static void func_801AEE40(EffectEntity *entity) {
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

static void func_801AEEA0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEB4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AEEDC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEF0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEF04(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEF20(void) {
}

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_E1A4", func_801AEF28);
