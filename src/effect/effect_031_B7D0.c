/**
 * @file effect_031_B7D0.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_B7D0.h"
#include "effect/effect_031_A3D8.h"

void func_801AC8FC(EffectEntity *entity);

void func_801AC884(EffectEntity *entity);

void func_801AC724(EffectEntity *entity);

void func_801AC6F8(EffectEntity *entity);

void func_801AC644(EffectEntity *entity);

void func_801AC268(EffectEntity *entity);

void func_801AC0F0(EffectEntity *entity);

void func_801AC0C4(EffectEntity *entity);

void func_801AC010(EffectEntity *entity);

void func_801ABEC8(EffectEntity *entity);

void func_801ABE40(EffectEntity *entity);

void func_801ABE14(EffectEntity *entity);

void func_801ABD6C(EffectEntity *entity);

void func_801ABB84(EffectEntity *entity);

void func_801ABAF0(EffectEntity *entity);

s32 func_801ACB84(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AB7D0);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AB848);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AB96C);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABA8C);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABAF0);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABB84);

void func_801ABD6C(EffectEntity *entity) {
}

static s32 func_801ABD74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABAF0, func_801ABB84, func_801ABD6C };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABE14);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABE40);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABEC8);

void func_801AC010(EffectEntity *entity) {
}

static s32 func_801AC018(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801ABE14, func_801ABE40, func_801ABEC8,
                                  func_801AC010 };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC0C4);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC0F0);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC268);

void func_801AC644(EffectEntity *entity) {
}

static s32 func_801AC64C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC0C4, func_801AC0F0, func_801AC268,
                                  func_801AC644 };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC6F8);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC724);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC884);

void func_801AC8FC(EffectEntity *entity) {
}

static s32 func_801AC904(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC6F8, func_801AC724, func_801AC884,
                                  func_801AC8FC };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC9B0);

static void func_801ACAC0(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801ACAF4(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACB7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACB84);

static void func_801ACCCC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACCE0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACCF4);

static void func_801ACD80(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801EBE60, func_801ACB84, 0x58, entity);
    entity->pc++;
}

static void func_801ACDD8(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 10;
            entity->pc++;
        }
    }
}

static void func_801ACE3C(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801EB3D0, func_801AA5B0, 0x40, entity);
        entity->pc++;
    }
}

static void func_801ACEA4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ACECC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACEE0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACEF4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACF10(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACF18);
