#include "common.h"
#include "effect/effect_095_18058.h"
#include "effect/effect_095_C708.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/effect_095_B568.h"
#include "effect/lib/pose.h"
#include "battle/bc_object14.h"
#include "effect/lib/tint.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"

void func_801A8AF0(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static s32 func_801A881C(EffectEntity *entity);

void func_801A8814(EffectEntity *entity);

void func_801A87EC(EffectEntity *entity);

void func_801A87AC(EffectEntity *entity);

void func_801A86D0(EffectEntity *entity);

void func_801A8658(EffectEntity *entity);

void func_801A8058(EffectEntity *entity) {
    EffectEntity *task;
    s32 i;
    s32 j;

    switch (D_801A9128->unk40) {
    case 1:
        func_8019D7E8(entity, func_8019DC14, &D_801D4F64, 148, 0, 0);
        effectSpawnTask(&D_801CF130, func_801A2EF8, 0xE0, entity);
        effectSpawnTask(&D_801CF130, func_801A34C4, 0xE0, entity);
        effectSpawnTask(&D_801CF130, func_801A6EA4, 0xE0, entity);
        break;
    case 2:
        func_8019D7E8(entity, func_8019DDC8, D_801C38AC->unk124.parts.unk128, 72, 1, 0);
        effectSpawnTask(&D_801CF130, func_801A3A14, 0xE0, entity);
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801CF130, func_801A4658, 0xE0, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        break;
    case 3:
        func_801A1788(effectSpawnTask(&D_801D0A00, func_801A7618, 0x140, entity), D_801C38AC->unk114.model, 0);
        func_8019D7E8(entity, func_8019E04C, D_801C38AC->unk124.parts.unk12C, 552, 2, 0);
        func_8019D7E8(entity, func_8019E250, D_801C38AC->unk124.parts.unk130, 1184, 3, 0);
        func_8019D7E8(entity, func_8019EAE8, D_801C38AC->unk124.parts.unk138, 236, 5, 0);
        effectSpawnTask(&D_801CF130, func_801A4968, 0xE0, entity);
        break;
    case 4:
        func_8019D7E8(entity, func_8019E414, D_801C38AC->unk124.parts.unk134, 1184, 4, 0);
        func_8019D7E8(entity, func_8019E654, D_801C38AC->unk124.parts.unk134, 1184, 4, 0);
        func_8019D7E8(entity, func_8019E8B8, D_801C38AC->unk124.parts.unk134, 1184, 4, 0);
        effectSpawnTask(&D_801D08B0, func_801A4F30, 0x64, entity);
        for (j = 0; j < 4; j++) {
            task = effectSpawnTask(&D_801CF130, func_801A67B0, 0xE0, entity);
            task->unk0DE = j;
        }
        break;
    case 6:
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801D08B0, func_801A5410, 0x64, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801CF130, func_801A276C, 0xE0, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        break;
    case 7:
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = func_8019D7E8(entity, func_8019EC8C, D_801C38AC->unk124.parts.unk13C, 320, 6, 0);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        effectStartChildScript(entity, func_801A10FC, D_801C38AC->unk104.parts.unk10C, 0, 45, 0);
        break;
    case 8:
        effectSpawnTask(&D_801CF130, func_801A7024, 0xE0, entity);
        break;
    }
}

void func_801A8658(EffectEntity *entity) {
    func_801A1E7C(entity);
    func_8019EF8C();
    effectSpawnTask(&D_801C3920, func_8019F3E0, 48, entity);
    effectSpawnTask(&D_801C3A70, func_801A7F8C, 72, entity);
    entity->pc++;
}

void func_801A86D0(EffectEntity *entity) {
    s32 i;

    if (D_801A9128->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A87AC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A9128->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A87EC(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8814(EffectEntity *entity) {
}

static s32 func_801A881C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8658, func_801A86D0, func_801A87AC,
                                  func_801A87EC, func_801A8814 };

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

static void func_801A88DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A88F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8904(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801C3730;
        D_801C3730 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801C3730;
        D_801C3730 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A8974(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C5D30, func_801A881C, 0x58, entity);
    entity->pc++;
}

static void func_801A89CC(EffectEntity *entity) {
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

static void func_801A8A2C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8A40(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8A68(EffectEntity *entity) {
    func_800B2FF8(D_801A9EE0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A8AAC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A8AD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8AF0(EffectEntity *entity) {
}

s32 func_801A8AF8(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A88DC, func_801A88F0, func_801A8904, func_801A8974, func_801A89CC,
        func_801A8A2C, func_801A8A40, func_801A8A68, func_801A8AAC, func_801A8AD4,
        func_801A8AF0
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801C5AD8;
        D_801C5AD4 = (s32)D_801C5AE0;
    } else {
        D_801D8F20 = D_801C5ADC;
        D_801C5AD4 = (s32)D_801C5AE4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801C5D30);
    entity->unk05E += func_800B2B68(&D_801C3A70);
    entity->unk05E += func_800B2B68(&D_801C3920);
    entity->unk05E += func_800B2B68(&D_801D0A00);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D33B0);
    entity->unk05E += func_800B2B68(&D_801CF130);
    entity->unk05E += func_800B2B68(&D_801D08B0);
    entity->unk05E += func_800B2B68(&D_801C3D00);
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
