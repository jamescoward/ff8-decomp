#include "common.h"
#include "effect/effect_085_131D4.h"
#include "effect/effect_085_D2D0.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_085_C130.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"

void func_801B3840(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static s32 func_801B356C(EffectEntity *entity);

void func_801B3564(EffectEntity *entity);

void func_801B353C(EffectEntity *entity);

void func_801B34FC(EffectEntity *entity);

void func_801B3420(EffectEntity *entity);

void func_801B33A8(EffectEntity *entity);

void func_801B31D4(EffectEntity *entity) {
    func_801AE684_arg0 *task;

    switch (D_801B3CCC->unk40) {
    case 1:
        effectSpawnTask(&D_801E4340, func_801B1294, 0x60, entity);
        effectSpawnTask(&D_801E4340, func_801B166C, 0x60, entity);
        effectSpawnTask(&D_801E4340, func_801B2A14, 0x60, entity);
        effectSpawnTask(&D_801E4340, func_801B148C, 0x60, entity);
        effectSpawnTask(&D_801E78C0, func_801B1D5C, 0xE4, entity);
        break;
    case 2:
        effectSpawnTask(&D_801E78C0, func_801B1EAC, 0xE4, entity);
        break;
    case 3:
        func_801AE3B0(entity, func_801AE940, &D_801EC814, 32, 1, 0);
        task = func_801AE3B0(entity, func_801AECA4, &D_801EFD5C, 80, 2, 0);
        task->unk8A = 0;
        task = func_801AE3B0(entity, func_801AECA4, &D_801EFD5C, 80, 2, 0);
        task->unk8A = 1;
        break;
    case 4:
        effectSpawnTask(&D_801E78C0, func_801B248C, 0xE4, entity);
        break;
    case 5:
        effectSpawnTask(&D_801E4340, func_801B2730, 0x60, entity);
        break;
    }
}

void func_801B33A8(EffectEntity *entity) {
    func_801B0CDC(entity);
    func_801AEFB0();
    effectSpawnTask(&D_801E2D30, func_801AF3C8, 48, entity);
    effectSpawnTask(&D_801E2E80, func_801B30F0, 72, entity);
    entity->pc++;
}

void func_801B3420(EffectEntity *entity) {
    s32 i;

    if (D_801B3CCC->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801B34FC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B3CCC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B353C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3564(EffectEntity *entity) {
}

static s32 func_801B356C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B33A8, func_801B3420, func_801B34FC,
                                  func_801B353C, func_801B3564 };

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

static void func_801B362C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3640(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3654(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E2B40;
        D_801E2B40 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E2B40;
        D_801E2B40 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B36C4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E3BA0, func_801B356C, 0x58, entity);
    entity->pc++;
}

static void func_801B371C(EffectEntity *entity) {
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

static void func_801B377C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3790(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B37B8(EffectEntity *entity) {
    func_800B2FF8(D_801B96E4, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B37FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3824(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3840(EffectEntity *entity) {
}

s32 func_801B3848(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B362C, func_801B3640, func_801B3654, func_801B36C4, func_801B371C,
        func_801B377C, func_801B3790, func_801B37B8, func_801B37FC, func_801B3824,
        func_801B3840
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E3948;
        D_801E3944 = (s32)D_801E3950;
    } else {
        g_effectPrimCursor = D_801E394C;
        D_801E3944 = (s32)D_801E3954;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E3BA0);
    entity->unk05E += func_800B2B68(&D_801E2E80);
    entity->unk05E += func_800B2B68(&D_801E2D30);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E4340);
    entity->unk05E += func_800B2B68(&D_801E78C0);
    entity->unk05E += func_800B2B68(&D_801E8A00);
    entity->unk05E += func_800B2B68(&D_801E3110);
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
