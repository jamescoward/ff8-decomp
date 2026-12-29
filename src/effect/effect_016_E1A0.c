/**
 * @file effect_016_E1A0.c
 * @brief Recover
 */
#include "common.h"
#include "effect/effect_016_E1A0.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "psxsdk/libgte.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/effect_016_D22C.h"
#include "effect/effect_016.h"
#include "psxsdk/libetc.h"

static s32 func_801AEC88(EffectEntity *entity);

static void func_801AE5C8(EffectEntity *entity);

static s32 func_801AEA04(EffectEntity *entity);

static void func_801AED70(EffectEntity *entity);

void func_801AE90C(EffectEntity *entity);

void func_801AE960(EffectEntity *entity);

void func_801AEC80(EffectEntity *entity);

void func_801AEC58(EffectEntity *entity);

void func_801AEC18(EffectEntity *entity);

void func_801AEB98(EffectEntity *entity);

void func_801AEB44(EffectEntity *entity);

void func_801AE810(EffectEntity *entity);

static void func_801AE7B4(EffectEntity *entity);

void func_801AE788(EffectEntity *entity);

static void func_801AE72C(EffectEntity *entity);

static void func_801AE6E0(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static void func_801AE47C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

static void func_801AE2EC(SVECTOR *arg0);

void func_801AE244(EffectEntity *entity);

void func_801AE1FC(EffectEntity *entity);

static void func_801AE1A0(EffectEntity *entity);

static void func_801AE1A0(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AE1FC(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE244(EffectEntity *entity) {
}

static s32 func_801AE24C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE1A0, func_801AE1FC, func_801AE244 };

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

static void func_801AE2EC(SVECTOR *arg0) {
    MATRIX unused; // never used, but the stack frame only matches the original with it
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

static void func_801AE47C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE2EC(&pos);
}

void func_801AE4B4(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D8440 >= 63) {
            D_801D8440 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8440 < 0) {
            D_801D8440 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8442 += 0x100;
        if (D_801D8442 > ONE) {
            D_801D8442 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8442 -= 0x100;
        if (D_801D8442 < 0) {
            D_801D8442 = 0;
        }
    }
    func_801AE47C(arg0, D_801D8440, D_801D8442);
}

static void func_801AE5C8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF214, sizeof(D_801AF214_Struct));
    D_801AF214->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF214->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801AF214->unk8.vx - D_801AF214->unk0.vx;
    delta.vz = D_801AF214->unk8.vz - D_801AF214->unk0.vz;
    D_801AF214->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801AE6E0(EffectEntity *entity) {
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

static void func_801AE72C(EffectEntity *entity) {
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

void func_801AE788(EffectEntity *entity) {
    if (entity->unk024 >= 40) {
        entity->pc++;
    }
}

static void func_801AE7B4(EffectEntity *entity) {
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

void func_801AE810(EffectEntity *entity) {
}

static s32 func_801AE818(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE6E0, func_801AE72C, func_801AE788,
                                  func_801AE7B4, func_801AE810 };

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

void func_801AE8C8(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801AE90C(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801AF218, 0, 128);
        entity->pc++;
    }
}

void func_801AE960(EffectEntity *entity) {
    if (D_801AF214->unk46 >= 40) {
        D_801AF214->unk48 = 1;
        entity->pc++;
    }
}

void func_801AE99C(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801AE9E0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE9FC(EffectEntity *entity) {
}

static s32 func_801AEA04(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AE8C8, func_801AE90C, func_801AE960, func_801AE99C,
                                  func_801AE9E0, func_801AE9FC };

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

void func_801AEAC4(EffectEntity *entity) {
}

void func_801AEACC(EffectEntity *entity) {
    if (D_801AF214->unk40 == 1) {
        effectStartChildScript(entity, func_801AE24C, D_801DABC4, 4, 15, 0);
        effectSpawnTask(&D_801DAB94, func_801AE818, 0x8C, entity);
    }
}

void func_801AEB44(EffectEntity *entity) {
    func_801AE5C8(entity);
    effectSpawnTask(&D_801D85A4, func_801AEA04, 0x48, entity);
    entity->pc++;
}

void func_801AEB98(EffectEntity *entity) {
    if (D_801AF214->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEC18(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF214->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEC58(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEC80(EffectEntity *entity) {
}

static s32 func_801AEC88(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEB44, func_801AEB98, func_801AEC18,
                                  func_801AEC58, func_801AEC80 };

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

static void func_801AED48(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED5C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED70(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D8454;
        D_801D8454 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D8454;
        D_801D8454 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AEDE0(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9024, func_801AEC88, 0x58, entity);
    entity->pc++;
}

static void func_801AEE38(EffectEntity *entity) {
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

static void func_801AEE98(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEAC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AEED4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEE8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEFC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEF18(EffectEntity *entity) {
}

s32 func_801AEF20(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AED48, func_801AED5C, func_801AED70, func_801AEDE0, func_801AEE38,
        func_801AEE98, func_801AEEAC, func_801AEED4, func_801AEEE8, func_801AEEFC,
        func_801AEF18
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D8DCC;
        D_801D8DC8 = (s32)D_801D8DD4;
    } else {
        g_effectPrimCursor = D_801D8DD0;
        D_801D8DC8 = (s32)D_801D8DD8;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D9024);
    entity->unk05E += func_800B2B68(&D_801D85A4);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DAB94);
    entity->unk05E += func_800B2B68(&D_801D8834);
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
