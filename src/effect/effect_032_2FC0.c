/**
 * @file effect_032_2FC0.c
 * @brief Protect
 */
#include "common.h"
#include "effect/effect_032_2FC0.h"
#include "effect.h"
#include "effect/lib/entity.h"

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A36CC(EffectEntity *entity);

void func_801A3670(EffectEntity *entity);

void func_801A3658(EffectEntity *entity);

void func_801A35B0(EffectEntity *entity);

void func_801A3548(EffectEntity *entity);

static void func_801A34FC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A2FC0);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A2FE4);

void func_801A3100(void) {
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3108);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A31B0);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3270);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A329C);

void func_801A3448(void) {
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3450);

static void func_801A34FC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_801A3548(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A35B0(EffectEntity *entity) {
}

static s32 func_801A35B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A34FC, func_801A3548, func_801A35B0 };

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

void func_801A3658(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A3670(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A36CC(EffectEntity *entity) {
}

static s32 func_801A36D4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A3658, func_801A3670, func_801A36CC };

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

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3774);

static void func_801A37E4(EffectEntity *entity) {
    if (entity->unk024 == 18) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A3818(EffectEntity *entity) {
    if (entity->unk024 >= 18) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A38A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A38A8);

static void func_801A39B8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A39CC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A39E0);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3A3C);

static void func_801A3A94(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 7;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3AF8);

static void func_801A3B60(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A3B88(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3B9C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A3BB0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A3BCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A3BD4);
