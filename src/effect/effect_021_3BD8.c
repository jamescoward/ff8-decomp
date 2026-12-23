/**
 * @file effect_021_3BD8.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_021_3BD8.h"
#include "effect/lib/sprite.h"
#include "effect/lib/common.h"

void func_801A59F8(EffectEntity *arg0);

static void func_801A59C8(EffectEntity *entity);

static void func_801A5978(EffectEntity *entity);

static void func_801A5920(EffectEntity *entity);

static void func_801A590C(EffectEntity *entity);

void func_801A5280(EffectEntity *entity);

void func_801A5224(EffectEntity *entity);

void func_801A5194(EffectEntity *entity);

void func_801A5600(EffectEntity *entity);

void func_801A5590(EffectEntity *entity);

void func_801A5528(EffectEntity *entity);

void func_801A54C0(EffectEntity *entity);

void func_801A545C(EffectEntity *entity);

s32 func_801A57C8(EffectEntity *entity);

s32 func_801A5608(EffectEntity *entity);

static void func_801A3BD8(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A3C08);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A3CE4);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A3ED4);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A3FB4);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4048);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4134);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A41D4);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4218);

void func_801A4298(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A42A0);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A43D4);

void func_801A4440(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4448);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4508);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4558);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A458C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A45C0);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4638);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4668);

void func_801A4714(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A471C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4980);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A49B8);

void func_801A4A34(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4A3C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4B94);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4BDC);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4C0C);

void func_801A4C68(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4C70);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4E24);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4E44);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4E64);

static void func_801A4E84(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4E98);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4EB8);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4ED8);

void func_801A4EF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A4EFC);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5020);

void func_801A5074(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A507C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5194);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5224);

void func_801A5280(EffectEntity *entity) {
}

static s32 func_801A5288(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5194, func_801A5224, func_801A5280 };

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

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5330);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A545C);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A54C0);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5528);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5590);

void func_801A5600(EffectEntity *entity) {
}

s32 func_801A5608(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A545C, func_801A54C0, func_801A5528,
                                  func_801A5590, func_801A5600 };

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

static void func_801A56B8(EffectEntity *entity) {
    effectSpawnTask(&D_801CA974, func_801A5608, 0x40, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A5708);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A575C);

void func_801A57C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3BD8", func_801A57C8);

static void func_801A590C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5920(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C9F64, func_801A57C8, 0x5C, entity);
    entity->pc++;
}

static void func_801A5978(EffectEntity *entity) {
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

static void func_801A59C8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A59F8(EffectEntity *arg0) {
}

s32 func_801A5A00(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A590C, func_801A5920, func_801A5978, func_801A59C8,
        func_801A59F8
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801C9D08;
    } else {
        g_effectPrimCursor = D_801C9D0C;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801C9F64);
    arg0->unk05E += func_800B2B68(&D_801CA974);
    arg0->unk05E += func_800B2B68(&D_801D0104);
    arg0->unk05E += func_800B2B68(&D_801D61F4);
    arg0->unk05E += func_800B2B68(&D_801C9CF4);
    arg0->unk05C++;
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
