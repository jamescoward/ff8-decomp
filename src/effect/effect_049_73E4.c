/**
 * @file effect_049_73E4.c
 * @brief Resonance
 */
#include "common.h"
#include "effect/effect_049_73E4.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_049.h"

s32 func_801A745C(EffectEntity *entity);

static s32 func_801A9250(EffectEntity *entity);

void func_801A8D50(EffectEntity *arg0);

void func_801A8C9C(EffectEntity *arg0);

void func_801A8C64(EffectEntity *arg0);

void func_801A8C2C(EffectEntity *arg0);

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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A76B8);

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

void func_801A89BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A89C4);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8A88);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8B10);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8B5C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8BB0);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8C2C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8C64);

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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8E10);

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

void func_801A8FE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A8FEC);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A9158);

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

void func_801A94DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A94E4);
