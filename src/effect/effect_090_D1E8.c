#include "common.h"
#include "effect/effect_090_D1E8.h"
#include "effect/effect_090_6E64.h"
#include "effect.h"
#include "effect/effect_090.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/common.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/pose.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"
#include "psxsdk/libetc.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

extern EffectPoseModel D_801B4C20;

extern func_8019A568_arg1 D_8019E29C;

void func_8019D1E8(EffectEntity *entity) {
    s16 state = D_8019DADC->unk40 - 1;

    switch (state) {
    case 0:
        func_80197DD0(entity, func_80198368, &D_801B4C20, 0x48C, 0, 0);
        effectSpawnTask(&D_801AAEE8, func_8019CC54, 0x7C, entity);
        break;
    case 1:
        func_8019A568(effectSpawnTask(&D_801AB048, func_8019CA0C, sizeof(func_8019A568_arg0), entity), &D_8019E29C, 3);
        effectSpawnTask(&D_801AAEE8, func_8019BF88, 0x7C, entity);
        break;
    case 5:
        effectSpawnTask(&D_801AAEE8, func_8019BA84, 0x7C, entity);
        break;
    case 6:
        effectSpawnTask(&D_801AAEE8, func_8019B8C8, 0x7C, entity);
        break;
    case 7:
        effectSpawnTask(&D_801AAEE8, func_8019CD84, 0x7C, entity);
        break;
    }
}

void func_8019D310(EffectEntity *entity) {
    func_8019B0AC(entity);
    func_801988E0();
    effectSpawnTask(&D_801A5EA8, func_80198CE8, 48, entity);
    effectSpawnTask(&D_801A5FF8, func_8019D11C, 72, entity);
    entity->pc++;
}

void func_8019D388(EffectEntity *entity) {
    if (D_8019DADC->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_8019D408(EffectEntity *entity) {
    if (entity->wait == 0 || D_8019DADC->unk4C == 1) {
        entity->pc++;
    }
}

void func_8019D448(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D470(EffectEntity *entity) {
}

static s32 func_8019D478(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019D310, func_8019D388, func_8019D408,
                                  func_8019D448, func_8019D470 };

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

static void func_8019D538(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D54C(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D560(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_8019D588(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801A6278, func_8019D478, 0x58, entity);
    entity->pc++;
}

static void func_8019D5E0(EffectEntity *entity) {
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

static void func_8019D640(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D654(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_8019D67C(EffectEntity *entity) {
    func_800B2FF8(D_801CEDC0, &entity->unk060[2]);
    entity->pc++;
}

static void func_8019D6C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_8019D6E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D704(EffectEntity *entity) {
}

s32 func_8019D70C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_8019D538, func_8019D54C, func_8019D560, func_8019D588, func_8019D5E0,
        func_8019D640, func_8019D654, func_8019D67C, func_8019D6C0, func_8019D6E8,
        func_8019D704
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801A5CBC = (u8 *)view;
    D_801A5CB8 = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801A6020;
        D_801A601C = (s32)D_801A6028;
    } else {
        g_effectPrimCursor = D_801A6024;
        D_801A601C = (s32)D_801A602C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801A6278);
    entity->unk05E += func_800B2B68(&D_801A5FF8);
    entity->unk05E += func_800B2B68(&D_801A5EA8);
    entity->unk05E += func_800B2B68(&D_801AB048);
    entity->unk05E += func_800B2B68(&D_801AAEE8);
    entity->unk05E += func_800B2B68(&D_801ABA98);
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
