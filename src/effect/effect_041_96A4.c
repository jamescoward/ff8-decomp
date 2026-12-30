/**
 * @file effect_041_96A4.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_041_96A4.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

void func_801ABCD4(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

void func_801ABA20(EffectEntity *entity);

static void func_801AB998(EffectEntity *entity);

static void func_801AB964(EffectEntity *entity);

void func_801AB8F0(EffectEntity *entity);

void func_801AB848(EffectEntity *entity);

static void func_801AB82C(EffectEntity *entity);

static void func_801AB7CC(EffectEntity *entity);

void func_801AA9A4(EffectEntity *entity);

static void func_801AA988(EffectEntity *entity);

void func_801AA7BC(EffectEntity *entity);

s32 func_801AB64C(EffectEntity *entity);

s32 func_801ABA28(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801A96A4);

s32 func_801A9760(s32 arg0) {
    s32 root;
    s32 last;

    if (arg0 > 0) {
        root = arg0;
        do {
            last = root;
            root = (arg0 / last + last) >> 1;
        } while (root < last);
        return root;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801A97C0);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AA2D4);

static void func_801AA540(EffectEntity *entity) {
    entity->unk04C = &D_801AC350;
    entity->unk052 = 15;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AA564);

void func_801AA6B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AA6BC);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AA7BC);

static void func_801AA988(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA9A4(EffectEntity *entity) {
}

static s32 func_801AA9AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA7BC, func_801AA988, func_801AA9A4 };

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

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAA4C);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAA9C);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAC24);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAE50);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAF70);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AAFE4);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB070);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB0D4);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB1D0);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB37C);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB3D4);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB4E0);

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB5DC);

void func_801AB644(void) {
}

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB64C);

static void func_801AB7CC(EffectEntity *entity) {
    if (entity->unk024 >= 0x8) {
        effectSpawnTask(&D_801DBE0C, func_801AB64C, 0xDC, entity);
        entity->pc++;
    }
}

static void func_801AB82C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB848(EffectEntity *entity) {
}

static s32 func_801AB850(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AB7CC, func_801AB82C, func_801AB848 };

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

INCLUDE_ASM("asm/ovl/effect_041/nonmatchings/effect_041_96A4", func_801AB8F0);

static void func_801AB964(EffectEntity *entity) {
    if (entity->unk024 == 116) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AB998(EffectEntity *entity) {
    if (entity->unk024 >= 116) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ABA20(EffectEntity *entity) {
}

s32 func_801ABA28(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AB8F0, func_801AB964, func_801AB998,
                                  func_801ABA20 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 17) {
        func_800C4764(D_801ABFA8, 0, 0x80);
    }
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

static void func_801ABB04(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABB18(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABB2C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DA24C;
        D_801DA24C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DA24C;
        D_801DA24C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801ABB9C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DACCC, func_801ABA28, 0x58, entity);
    entity->pc++;
}

static void func_801ABBF4(EffectEntity *entity) {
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

static void func_801ABC54(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABC68(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ABC90(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABCA4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABCB8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ABCD4(EffectEntity *entity) {
}

s32 func_801ABCDC(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801ABB04, func_801ABB18, func_801ABB2C, func_801ABB9C, func_801ABBF4,
        func_801ABC54, func_801ABC68, func_801ABC90, func_801ABCA4, func_801ABCB8,
        func_801ABCD4
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DAA74;
        D_801DAA70 = (s32)D_801DAA7C;
    } else {
        g_effectPrimCursor = D_801DAA78;
        D_801DAA70 = (s32)D_801DAA80;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801DA260 = 0;
    entity->unk05E = 0;
    D_801DA262 = 0;
    entity->unk05E += func_800B2B68(&D_801DACCC);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DBE0C);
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
