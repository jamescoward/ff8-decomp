/**
 * @file effect_061_E1A4.c
 * @brief Revive
 */
#include "common.h"
#include "effect/effect_061_E1A4.h"
#include "effect/effect_061.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "psxsdk/libgte.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/effect_061_D22C.h"
#include "psxsdk/libetc.h"

static void func_801AE5CC(EffectEntity *entity);

static s32 func_801AEA08(EffectEntity *entity);

void func_801AE8CC(EffectEntity *entity);

void func_801AE910(EffectEntity *entity);

void func_801AE964(EffectEntity *entity);

void func_801AE9A0(EffectEntity *entity);

static void func_801AE480(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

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

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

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

void func_801AE4B8(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D89B8 >= 63) {
            D_801D89B8 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D89B8 < 0) {
            D_801D89B8 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D89BA += 0x100;
        if (D_801D89BA > ONE) {
            D_801D89BA = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D89BA -= 0x100;
        if (D_801D89BA < 0) {
            D_801D89BA = 0;
        }
    }
    func_801AE480(arg0, D_801D89B8, D_801D89BA);
}

static void func_801AE5CC(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF21C, sizeof(D_801AF21C_Struct));
    D_801AF21C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF21C->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801AF21C->unk8.vx - D_801AF21C->unk0.vx;
    delta.vz = D_801AF21C->unk8.vz - D_801AF21C->unk0.vz;
    D_801AF21C->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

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

void func_801AE8CC(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801AE910(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801AF220, 0, 128);
        entity->pc++;
    }
}

void func_801AE964(EffectEntity *entity) {
    if (D_801AF21C->unk46 >= 40) {
        D_801AF21C->unk48 = 1;
        entity->pc++;
    }
}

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

static s32 func_801AEA08(EffectEntity *entity) {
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

void func_801AEAD0(EffectEntity *entity) {
    if (D_801AF21C->unk40 == 1) {
        effectStartChildScript(entity, func_801AE250, D_801DB13C, 4, 15, 0);
        effectSpawnTask(&D_801DB10C, func_801AE81C, 0x8C, entity);
    }
}

void func_801AEB48(EffectEntity *entity) {
    func_801AE5CC(entity);
    effectSpawnTask(&D_801D8B1C, func_801AEA08, 0x48, entity);
    entity->pc++;
}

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

void func_801AEF20(EffectEntity *entity) {
}

s32 func_801AEF28(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AED4C, func_801AED60, func_801AED74, func_801AEDE8, func_801AEE40,
        func_801AEEA0, func_801AEEB4, func_801AEEDC, func_801AEEF0, func_801AEF04,
        func_801AEF20
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D9344;
        D_801D9340 = (s32)D_801D934C;
    } else {
        g_effectPrimCursor = D_801D9348;
        D_801D9340 = (s32)D_801D9350;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D959C);
    entity->unk05E += func_800B2B68(&D_801D8B1C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DB10C);
    entity->unk05E += func_800B2B68(&D_801D8DAC);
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
