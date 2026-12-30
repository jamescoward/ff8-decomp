#include "common.h"
#include "effect/effect_100_138BC.h"
#include "effect/effect_100_CADC.h"
#include "effect/effect_100_1934.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_100_B938.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"

void func_801A4008(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static s32 func_801A3D30(EffectEntity *entity);

void func_801A3D28(EffectEntity *entity);

void func_801A3D00(EffectEntity *entity);

void func_801A3CC0(EffectEntity *entity);

void func_801A3BE4(EffectEntity *entity);

void func_801A3B6C(EffectEntity *entity);

void func_801A38BC(EffectEntity *entity) {
    func_80191CC4_arg0 *task;
    EffectEntity *child;
    s32 i;

    switch (D_801A44D0->unk40) {
    case 2:
        func_8019DAC4(entity, func_8019E04C, D_801CE26C->unk124.models[1], 1100, 1, 0);
        effectSpawnTask(&D_801D30E0, func_801A14F8, 0x70, entity);
        break;
    case 4:
        func_8019DAC4(entity, func_8019E240, D_801CE26C->unk124.models[2], 368, 2, 0);
        effectSpawnTask(&D_801D30E0, func_801A1614, 0x70, entity);
        break;
    case 6:
        effectStartChildScript(entity, func_801A00A4, D_801CE26C->unk104[1], 0, 45, 2);
        func_801A0524(effectSpawnTask(&D_801D3A00, func_801A2FE4, 0x140, entity), D_801CE26C->unk114.scripts[1], 60);
        break;
    case 8:
        func_8019DAC4(entity, func_8019E424, D_801CE26C->unk124.models[3], 812, 3, 0);
        task = effectSpawnTask(&D_801CE6C0, func_80191D28, sizeof(func_80191CC4_arg0), entity);
        task->unk34 = D_801CE0CC;
        task->unk38 = 15;
        effectStartChildScript(entity, func_801A00A4, D_801CE26C->unk104[2], 15, 45, 2);
        break;
    case 9:
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            child = effectSpawnTask(&D_801D3770, func_801A25A0, 0xD0, entity);
            child->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        break;
    }
}

void func_801A3B6C(EffectEntity *entity) {
    func_801A0C18(entity);
    func_8019E724();
    effectSpawnTask(&D_801CE2E0, func_8019EB58, 48, entity);
    effectSpawnTask(&D_801CE430, func_801A37F0, 72, entity);
    entity->pc++;
}

void func_801A3BE4(EffectEntity *entity) {
    s32 i;

    if (D_801A44D0->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A3CC0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A44D0->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A3D00(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A3D28(EffectEntity *entity) {
}

static s32 func_801A3D30(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A3B6C, func_801A3BE4, func_801A3CC0,
                                  func_801A3D00, func_801A3D28 };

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

static void func_801A3DF0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3E04(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3E18(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801CE0F0;
        D_801CE0F0 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801CE0F0;
        D_801CE0F0 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A3E8C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801CF3F0, func_801A3D30, 0x58, entity);
    entity->pc++;
}

static void func_801A3EE4(EffectEntity *entity) {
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

static void func_801A3F44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3F58(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A3F80(EffectEntity *entity) {
    func_800B2FF8(D_801A4EA8, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A3FC4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A3FEC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A4008(EffectEntity *entity) {
}

s32 func_801A4010(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A3DF0, func_801A3E04, func_801A3E18, func_801A3E8C, func_801A3EE4,
        func_801A3F44, func_801A3F58, func_801A3F80, func_801A3FC4, func_801A3FEC,
        func_801A4008
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801CF198;
        D_801CF194 = (s32)D_801CF1A0;
    } else {
        D_801D8F20 = D_801CF19C;
        D_801CF194 = (s32)D_801CF1A4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801CF3F0);
    entity->unk05E += func_800B2B68(&D_801CE430);
    entity->unk05E += func_800B2B68(&D_801CE2E0);
    entity->unk05E += func_800B2B68(&D_801D3A00);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D4F10);
    entity->unk05E += func_800B2B68(&D_801D30E0);
    entity->unk05E += func_800B2B68(&D_801D3770);
    entity->unk05E += func_800B2B68(&D_801CE6C0);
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
