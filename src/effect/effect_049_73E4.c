/**
 * @file effect_049_73E4.c
 * @brief Resonance
 */
#include "common.h"
#include "effect/effect_049_73E4.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_049.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_049_65DC.h"
#include "psxsdk/libetc.h"

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A94DC(EffectEntity *entity);

static void func_801A94C0(EffectEntity *entity);

static void func_801A9498(EffectEntity *entity);

static void func_801A9454(EffectEntity *entity);

static void func_801A942C(EffectEntity *entity);

static void func_801A9418(EffectEntity *entity);

static void func_801A93B8(EffectEntity *entity);

static void func_801A9360(EffectEntity *entity);

static void func_801A9338(EffectEntity *entity);

static void func_801A9324(EffectEntity *entity);

static void func_801A9310(EffectEntity *entity);

void func_801A89BC(EffectEntity *entity);

static void func_801A89A0(EffectEntity *entity);

void func_801A8940(EffectEntity *entity);

void func_801A88F4(EffectEntity *entity);

void func_801A888C(EffectEntity *arg0);

void func_801A8808(EffectEntity *arg0);

void func_801A87B8(EffectEntity *entity);

s32 func_801A8F2C(EffectEntity *entity);

void func_801A7A74(EffectEntity *entity);

/**
 * The 0x368-byte task that func_801A73E4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[181];
} func_801A76B8_arg0;

s32 func_801A745C(EffectEntity *entity);

static s32 func_801A9250(EffectEntity *entity);

void func_801A8D50(EffectEntity *arg0);

void func_801A8C9C(EffectEntity *arg0);

void func_801A8C64(EffectEntity *entity);

void func_801A8C2C(EffectEntity *entity);

void func_801A8BB0(EffectEntity *entity);

void func_801A8B5C(EffectEntity *entity);

void func_801A9248(EffectEntity *entity);

static void func_801A9220(EffectEntity *entity);

static void func_801A91E0(EffectEntity *entity);

void func_801A91AC(EffectEntity *entity);

void func_801A9158(EffectEntity *entity);

void func_801A79CC(EffectEntity *entity);

void func_801A7984(EffectEntity *entity);

void func_801A78C8(EffectEntity *entity);

void func_801A7820(EffectEntity *entity);

void func_801A77D8(EffectEntity *entity);

void func_801A771C(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A73E4);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A745C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A758C);

void func_801A76B8(EffectEntity *entity) {
    func_801A76B8_arg0 *task = (func_801A76B8_arg0 *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D330C;
    effectPoseWalk(task->unk94, func_801A66E0, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A771C);

void func_801A77D8(EffectEntity *entity) {
    if (func_801A745C(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7820(EffectEntity *entity) {
}

static s32 func_801A7828(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A771C, func_801A77D8, func_801A7820 };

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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A78C8);

void func_801A7984(EffectEntity *entity) {
    if (func_801A745C(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A79CC(EffectEntity *entity) {
}

static s32 func_801A79D4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A78C8, func_801A7984, func_801A79CC };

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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A7A74);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A7B50);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A7D04);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A7DF8);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A7EFC);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A80F4);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A81C8);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8404);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8628);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A868C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A87B8);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8808);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A888C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A88F4);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8940);

static void func_801A89A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A89BC(EffectEntity *entity) {
}

static s32 func_801A89C4(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A87B8, func_801A8808, func_801A888C, func_801A88F4, func_801A8940, func_801A89A0, func_801A89BC };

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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8A88);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8B10);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8B5C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8BB0);

void func_801A8C2C(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 55) {
        entity->pc++;
    }
}

void func_801A8C64(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 75) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8C9C);

void func_801A8D50(EffectEntity *arg0) {
}

static s32 func_801A8D58(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A8B5C, func_801A8BB0, func_801A8C2C, func_801A8C64,
        func_801A8C9C, func_801A8D50
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A8E10(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801A8E54(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8E98);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8EF8);

void func_801A8F24(void) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8F2C);

void func_801A8FE4(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8FEC);

void func_801A9158(EffectEntity *entity) {
    func_801A7A74(entity);
    effectSpawnTask(&D_801D2DFC, func_801A8F2C, 0x48, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A91AC);

static void func_801A91E0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A97AC->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A9220(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9248(EffectEntity *entity) {
}

static s32 func_801A9250(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9158, func_801A91AC, func_801A91E0,
                                  func_801A9220, func_801A9248 };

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

static void func_801A9310(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9324(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9338(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A9360(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D32FC, func_801A9250, 0x58, entity);
    entity->pc++;
}

static void func_801A93B8(EffectEntity *entity) {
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

static void func_801A9418(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A942C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9454(EffectEntity *entity) {
    func_800B2FF8(D_801A9A00, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A9498(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A94C0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A94DC(EffectEntity *entity) {
}

s32 func_801A94E4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A9310, func_801A9324, func_801A9338, func_801A9360, func_801A93B8,
        func_801A9418, func_801A942C, func_801A9454, func_801A9498, func_801A94C0,
        func_801A94DC
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D2CB0 = view;
    D_801D2CAC = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D30AC;
        D_801D30A8 = D_801D30B4;
    } else {
        g_effectPrimCursor = D_801D30B0;
        D_801D30A8 = D_801D30B8;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D32FC);
    entity->unk05E += func_800B2B68(&D_801D2DFC);
    entity->unk05E += func_800B2B68(&D_801D3ACC);
    entity->unk05E += func_800B2B68(&D_801D41AC);
    entity->unk05E += func_800B2B68(&D_801D308C);
    entity->unk05C++;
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
