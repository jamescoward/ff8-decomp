/**
 * @file effect_082_C39C.c
 * @brief Ultimecia Blow Away Magic
 */
#include "common.h"
#include "effect/effect_082_C39C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_082_1EBC.h"
#include "psxsdk/libgte.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/effect_082.h"
#include "psxsdk/libetc.h"

static void func_801AC7C4(EffectEntity *entity);

static void func_801ACFB0(EffectEntity *entity);

// The 0x40-byte task of func_801A2524, where EffectEntity has unk030 and unk038.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801ACCDC_task;

void func_801ACC0C(EffectEntity *entity);

static void func_801ACBF0(EffectEntity *entity);

void func_801ACBAC(EffectEntity *entity);

void func_801ACB70(EffectEntity *entity);

void func_801ACB1C(EffectEntity *entity);

void func_801ACAD8(EffectEntity *entity);

static void func_801AC678(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

static void func_801AC4E8(SVECTOR *arg0);

static s32 func_801ACEC8(EffectEntity *entity);

void func_801ACEC0(EffectEntity *entity);

void func_801ACE98(EffectEntity *entity);

void func_801ACE58(EffectEntity *entity);

void func_801ACDD8(EffectEntity *entity);

void func_801ACD84(EffectEntity *entity);

void func_801ACA20(EffectEntity *entity);

static void func_801AC9C4(EffectEntity *entity);

void func_801AC998(EffectEntity *entity);

static void func_801AC93C(EffectEntity *entity);

void func_801AC8DC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

void func_801AC440(EffectEntity *entity);

void func_801AC3F8(EffectEntity *entity);

static void func_801AC39C(EffectEntity *entity);

static void func_801AC39C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AC3F8(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AC440(EffectEntity *entity) {
}

static s32 func_801AC448(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC39C, func_801AC3F8, func_801AC440 };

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

static void func_801AC4E8(SVECTOR *arg0) {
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

static void func_801AC678(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AC4E8(&pos);
}

void func_801AC6B0(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D6DD0 >= 63) {
            D_801D6DD0 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D6DD0 < 0) {
            D_801D6DD0 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D6DD2 += 0x100;
        if (D_801D6DD2 > ONE) {
            D_801D6DD2 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D6DD2 -= 0x100;
        if (D_801D6DD2 < 0) {
            D_801D6DD2 = 0;
        }
    }
    func_801AC678(arg0, D_801D6DD0, D_801D6DD2);
}

static void func_801AC7C4(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AD454, sizeof(D_801AD454_Struct));
    D_801AD454->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AD454->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801AD454->unk8.vx - D_801AD454->unk0.vx;
    delta.vz = D_801AD454->unk8.vz - D_801AD454->unk0.vz;
    D_801AD454->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801AC8DC(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (entity->unk024 >= 5) {
        entity->pos.vx = 0;
        tint = D_800EF738;
        for (i = 0; i < 4; i++) {
            tint->level = entity->pos.vx;
            tint->b = 0;
            tint->g = 0;
            tint->r = 0;
            tint++;
        }
        entity->pc++;
    }
}

static void func_801AC93C(EffectEntity *entity) {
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

void func_801AC998(EffectEntity *entity) {
    if (entity->unk024 >= 40) {
        entity->pc++;
    }
}

static void func_801AC9C4(EffectEntity *entity) {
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

void func_801ACA20(EffectEntity *entity) {
}

static s32 func_801ACA28(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AC8DC, func_801AC93C, func_801AC998,
                                  func_801AC9C4, func_801ACA20 };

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

void func_801ACAD8(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801ACB1C(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801AD458, 0, 128);
        entity->pc++;
    }
}

void func_801ACB70(EffectEntity *entity) {
    if (D_801AD454->unk46 >= 40) {
        D_801AD454->unk48 = 1;
        entity->pc++;
    }
}

void func_801ACBAC(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801ACBF0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACC0C(EffectEntity *entity) {
}

static s32 func_801ACC14(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801ACAD8, func_801ACB1C, func_801ACB70, func_801ACBAC,
                                  func_801ACBF0, func_801ACC0C };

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

void func_801ACCD4(EffectEntity *entity) {
}

void func_801ACCDC(EffectEntity *entity) {
    func_801ACCDC_task *task;

    if (D_801AD454->unk40 == 1) {
        effectStartChildScript(entity, func_801AC448, D_801D9564, 0, 15, 0);
        effectSpawnTask(&D_801D9534, func_801ACA28, 0x8C, entity);
        task = effectSpawnTask(&D_801D71D4, func_801A2524, sizeof(func_801ACCDC_task), entity);
        task->unk34 = D_801D6DD4;
        task->unk38 = 24;
    }
}

void func_801ACD84(EffectEntity *entity) {
    func_801AC7C4(entity);
    effectSpawnTask(&D_801D6F44, func_801ACC14, 0x48, entity);
    entity->pc++;
}

void func_801ACDD8(EffectEntity *entity) {
    if (D_801AD454->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801ACE58(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AD454->unk4C == 1) {
        entity->pc++;
    }
}

void func_801ACE98(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACEC0(EffectEntity *entity) {
}

static s32 func_801ACEC8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801ACD84, func_801ACDD8, func_801ACE58,
                                  func_801ACE98, func_801ACEC0 };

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

static void func_801ACF88(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACF9C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACFB0(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D6DF4;
        D_801D6DF4 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D6DF4;
        D_801D6DF4 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AD020(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D79C4, func_801ACEC8, 0x58, entity);
    entity->pc++;
}

static void func_801AD078(EffectEntity *entity) {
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

static void func_801AD0D8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD0EC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AD114(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD128(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD13C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD158(EffectEntity *entity) {
}

s32 func_801AD160(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801ACF88, func_801ACF9C, func_801ACFB0, func_801AD020, func_801AD078,
        func_801AD0D8, func_801AD0EC, func_801AD114, func_801AD128, func_801AD13C,
        func_801AD158
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D776C;
        D_801D7768 = (s32)D_801D7774;
    } else {
        g_effectPrimCursor = D_801D7770;
        D_801D7768 = (s32)D_801D7778;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D79C4);
    entity->unk05E += func_800B2B68(&D_801D6F44);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D9534);
    entity->unk05E += func_800B2B68(&D_801D71D4);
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
