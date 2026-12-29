/**
 * @file effect_038_67C0.c
 * @brief Quake
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_038_67C0.h"
#include "effect/lib/sprite.h"
#include "effect/lib/common.h"

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A9D48(EffectEntity *entity);

static void func_801A9D18(EffectEntity *entity);

static void func_801A9CC8(EffectEntity *entity);

static void func_801A9C70(EffectEntity *entity);

static void func_801A9C5C(EffectEntity *entity);

void func_801A6F90(EffectEntity *entity);

void func_801A6F10(EffectEntity *entity);

void func_801A6EAC(EffectEntity *entity);

void func_801A6CFC(EffectEntity *entity);

void func_801A8030(EffectEntity *entity);

void func_801A7F74(EffectEntity *entity);

void func_801A7EFC(EffectEntity *entity);

void func_801A9944(EffectEntity *entity);

void func_801A98EC(EffectEntity *entity);

void func_801A9894(EffectEntity *entity);

void func_801A984C(EffectEntity *entity);

void func_801A9794(EffectEntity *entity);

void func_801A973C(EffectEntity *entity);

void func_801A9710(EffectEntity *entity);

void func_801A96C4(EffectEntity *entity);

void func_801A9698(EffectEntity *entity);

s32 func_801A9BAC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A67C0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A6A5C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A6CFC);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A6EAC);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A6F10);

void func_801A6F90(EffectEntity *entity) {
}

static s32 func_801A6F98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6EAC, func_801A6F10, func_801A6F90 };

    handlers[entity->pc](entity);
    func_801A6CFC(entity);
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

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7040);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A729C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A758C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A75E4);

void func_801A763C(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7644);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7794);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A781C);

void func_801A7874(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A787C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A79D0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7C1C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7D94);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7EFC);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A7F74);

void func_801A8030(EffectEntity *entity) {
}

static s32 func_801A8038(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7EFC, func_801A7F74, func_801A8030 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A80E0);

void func_801A81F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A81FC);

void func_801A82EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A82F4);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8378);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8624);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8698);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A86D0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8714);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8770);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A88E8);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8C38);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8DC0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8E28);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A8F44);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9154);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9450);

void func_801A95D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A95DC);

void func_801A9698(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A96C4);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9710);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A973C);

void func_801A9794(EffectEntity *entity) {
}

static s32 func_801A979C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9698, func_801A96C4, func_801A9710,
                                  func_801A973C, func_801A9794 };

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

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A984C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9894);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A98EC);

void func_801A9944(EffectEntity *entity) {
}

static s32 func_801A994C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A984C, func_801A9894, func_801A98EC,
                                  func_801A9944 };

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

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A99F8);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9AB8);

void func_801A9BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_67C0", func_801A9BAC);

static void func_801A9C5C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9C70(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801AB614, func_801A9BAC, 0x58, entity);
    entity->pc++;
}

static void func_801A9CC8(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A9D18(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9D48(EffectEntity *entity) {
}

s32 func_801A9D50(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9C5C, func_801A9C70, func_801A9CC8, func_801A9D18,
                                  func_801A9D48 };

    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801AB3BC;
    } else {
        g_effectPrimCursor = D_801AB3C0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801AB614);
    entity->unk05E += func_800B2B68(&D_801AB834);
    entity->unk05E += func_800B2B68(&D_801AFB74);
    entity->unk05E += func_800B2B68(&D_801B1704);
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
