/**
 * @file effect_046_78EC.c
 * @brief Sigh
 */
#include "common.h"
#include "effect/effect_046_78EC.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/sprite.h"

static s32 func_801A8758(EffectEntity *entity);

void func_801A8024(EffectEntity *entity);

void func_801A7DC8(EffectEntity *entity);

void func_801A7D9C(EffectEntity *entity);

static void func_801A7D88(EffectEntity *entity);

void func_801A7CD8(EffectEntity *entity);

void func_801A7BF0(EffectEntity *entity);

void func_801A7B3C(EffectEntity *entity);

void func_801A8750(EffectEntity *entity);

void func_801A866C(EffectEntity *entity);

static void func_801A8638(EffectEntity *entity);

void func_801A85C4(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A78EC);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7A0C);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7A90);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7B3C);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7BF0);

void func_801A7CD8(EffectEntity *entity) {
}

static s32 func_801A7CE0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7B3C, func_801A7BF0, func_801A7CD8 };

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

static void func_801A7D88(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7D9C);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A7DC8);

void func_801A8024(EffectEntity *entity) {
}

static s32 func_801A802C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A7D88, func_801A7D9C, func_801A7DC8,
                                  func_801A8024 };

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

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A80D8);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A8278);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A833C);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A8368);

void func_801A83CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A83D4);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A85C4);

static void func_801A8638(EffectEntity *entity) {
    if (entity->unk024 == 40) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A866C);

void func_801A8750(EffectEntity *entity) {
}

static s32 func_801A8758(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A85C4, func_801A8638, func_801A866C,
                                  func_801A8750 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A8DBC, 0, 0x80);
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

static void func_801A8834(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8848(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A885C);

static void func_801A88EC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF87C, func_801A8758, 0x58, entity);
    entity->pc++;
}

static void func_801A8944(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 5;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A89A8);

static void func_801A8A10(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8A38(EffectEntity *entity) {
    func_800B2FF8(D_801B5CF8, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A8A7C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A8AA4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8AC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_78EC", func_801A8AC8);
