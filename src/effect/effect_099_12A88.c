#include "common.h"
#include "effect/effect_099_12A88.h"
#include "effect/effect_099_B8C4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_A720.h"
#include "effect/effect_099_1DA4.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"

void func_801A3228(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static s32 func_801A2F50(EffectEntity *entity);

void func_801A2F48(EffectEntity *entity);

void func_801A2F20(EffectEntity *entity);

void func_801A2EE0(EffectEntity *entity);

void func_801A2E04(EffectEntity *entity);

void func_801A2D8C(EffectEntity *entity);

void func_801A2A88(EffectEntity *entity) {
    func_801A2A88_task *task;
    func_801A2A88_task *task2;

    switch (D_801A3774->unk40) {
    case 2:
        func_8019C868(entity, func_8019CDF0, D_801CDD54->unk124.parts.unk128, 1100, 1, 0);
        effectSpawnTask(&D_801D3AA8, func_801A1494, 0xB0, entity);
        break;
    case 4:
        func_8019C868(entity, func_8019CFD4, D_801CDD54->unk124.parts.unk12C, 368, 2, 0);
        break;
    case 5:
        func_8019C868(entity, func_8019D16C, D_801CDD54->unk124.parts.unk130, 176, 3, 0);
        effectSpawnTask(&D_801D3AA8, func_801A1710, 0xB0, entity);
        effectSpawnTask(&D_801D3AA8, func_801A0828, 0xB0, entity);
        effectSpawnTask(&D_801D3AA8, func_801A0BC8, 0xB0, entity);
        break;
    case 7:
        effectSpawnTask(&D_801D3AA8, func_801A2088, 0xB0, entity);
        break;
    case 8:
        effectSpawnTask(&D_801D4198, func_801A1C48, 0x58, entity);
        effectSpawnTask(&D_801D4198, func_801A1D74, 0x58, entity);
        func_8019C868(entity, func_8019D6C4, D_801CDD54->unk124.parts.unk134, 44, 4, 0);
        func_8019C868(entity, func_8019D820, D_801CDD54->unk124.parts.unk138, 404, 5, 0);
        func_8019C868(entity, func_8019D98C, D_801CDD54->unk124.parts.unk13C, 48, 6, 0);
        func_8019C868(entity, func_8019DAF8, D_801CDD54->unk124.parts.unk140, 488, 7, 0);
        break;
    case 9:
        effectSpawnTask(&D_801D3AA8, func_801A1ED8, 0xB0, entity);
        break;
    case 10:
        effectStartChildScript(entity, func_8019F794, D_801CDD54->unk104.parts.unk108, 4, 45, 2);
        task = effectSpawnTask(&D_801CE1A8, func_80192198, 0x40, entity);
        task->unk34 = D_801CDBA4;
        task->unk38 = 8;
        task2 = effectSpawnTask(&D_801CE1A8, func_80192544, 0x40, entity);
        task2->unk34 = D_801CDBB8;
        task2->unk38 = 9;
        break;
    }
}

void func_801A2D8C(EffectEntity *entity) {
    func_8019FF28(entity);
    func_8019DDF8();
    effectSpawnTask(&D_801CDDC8, func_8019E248, 48, entity);
    effectSpawnTask(&D_801CDF18, func_801A29B0, 72, entity);
    entity->pc++;
}

void func_801A2E04(EffectEntity *entity) {
    s32 i;

    if (D_801A3774->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A2EE0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A3774->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A2F20(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A2F48(EffectEntity *entity) {
}

static s32 func_801A2F50(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A2D8C, func_801A2E04, func_801A2EE0,
                                  func_801A2F20, func_801A2F48 };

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

static void func_801A3010(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3024(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3038(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801CDBD8;
        D_801CDBD8 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801CDBD8;
        D_801CDBD8 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A30AC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801CEC38, func_801A2F50, 0x58, entity);
    entity->pc++;
}

static void func_801A3104(EffectEntity *entity) {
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

static void func_801A3164(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3178(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A31A0(EffectEntity *entity) {
    func_800B2FF8(D_801A4930, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A31E4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A320C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A3228(EffectEntity *entity) {
}

s32 func_801A3230(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A3010, func_801A3024, func_801A3038, func_801A30AC, func_801A3104,
        func_801A3164, func_801A3178, func_801A31A0, func_801A31E4, func_801A320C,
        func_801A3228
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801CE9E0;
        D_801CE9DC = (s32)D_801CE9E8;
    } else {
        D_801D8F20 = D_801CE9E4;
        D_801CE9DC = (s32)D_801CE9EC;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801CEC38);
    entity->unk05E += func_800B2B68(&D_801CDF18);
    entity->unk05E += func_800B2B68(&D_801CDDC8);
    entity->unk05E += func_800B2B68(&D_801D4428);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D63E8);
    entity->unk05E += func_800B2B68(&D_801D3AA8);
    entity->unk05E += func_800B2B68(&D_801D4198);
    entity->unk05E += func_800B2B68(&D_801CE1A8);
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
