/**
 * @file effect_032_2FC0.c
 * @brief Protect
 */
#include "common.h"
#include "effect/effect_032_2FC0.h"
#include "effect.h"
#include "effect/effect_032_299C.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/lib/sprite.h"
#include "effect/lib/tint.h"

static s32 func_801A35B8(EffectEntity *entity);

static s32 func_801A36D4(EffectEntity *entity);

static s32 func_801A38A8(EffectEntity *entity);

void func_801A38A0(EffectEntity *entity);

static void func_801A3818(EffectEntity *entity);

static void func_801A37E4(EffectEntity *entity);

void func_801A3774(EffectEntity *entity);

void func_801A3100(EffectEntity *entity);

void func_801A2FE4(EffectEntity *entity);

static void func_801A2FC0(EffectEntity *entity);

void func_801A3448(EffectEntity *entity);

void func_801A329C(EffectEntity *entity);

void func_801A3270(EffectEntity *entity);

void func_801A31B0(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A36CC(EffectEntity *entity);

void func_801A3670(EffectEntity *entity);

void func_801A3658(EffectEntity *entity);

void func_801A35B0(EffectEntity *entity);

void func_801A3548(EffectEntity *entity);

static void func_801A34FC(EffectEntity *entity);

// The task keeps a matrix at 0x58, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x58];
    /** 0x58 */ MATRIX mtx;
} func_801A31B0_arg0;

static void func_801A2FC0(EffectEntity *entity) {
    entity->unk04C = &D_801D20E8;
    entity->unk052 = 11;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A2FE4);

void func_801A3100(EffectEntity *entity) {
}

static s32 func_801A3108(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2FC0, func_801A2FE4, func_801A3100 };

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

void func_801A31B0(EffectEntity *entity) {
    func_801A31B0_arg0 *arg0 = (func_801A31B0_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    if (entity->pos.vy > -512) {
        entity->pos.vy = -512;
    }
    effectMatrixIdentity(&arg0->mtx);
    effectMatrixRotY(&arg0->mtx, slot->facing);
    arg0->mtx.t[0] = entity->pos.vx;
    arg0->mtx.t[1] = entity->pos.vy;
    arg0->mtx.t[2] = entity->pos.vz;
    entity->pc++;
}

void func_801A3270(EffectEntity *entity) {
    if (entity->unk024 >= 20) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_2FC0", func_801A329C);

void func_801A3448(EffectEntity *entity) {
}

static s32 func_801A3450(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A31B0, func_801A3270, func_801A329C,
                                  func_801A3448 };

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

void func_801A3774(EffectEntity *entity) {
    func_801A299C(entity, func_801A2E3C, &D_801A3F88, 0x470, 0, 0);
    effectSpawnTask(&D_801D9430, func_801A3450, 0x88, entity);
    entity->pc++;
}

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

void func_801A38A0(EffectEntity *entity) {
}

static s32 func_801A38A8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3774, func_801A37E4, func_801A3818, func_801A38A0 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A3E6C, 0, 0x80);
    }
    if (entity->unk024 == 22) {
        EffectTintScript *child =
            effectSpawnTask(&D_801D2820, effectTintPlay, sizeof(EffectTintScript), entity);

        child->steps = D_801A3E60;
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

static void func_801A39B8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A39CC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A39E0(EffectEntity *entity) {
    if (entity->wait == 0) {
        effectSpawnTask(&D_801D24E0, func_801A35B8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A3A3C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D2750, func_801A38A8, 0x58, entity);
    entity->pc++;
}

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

static void func_801A3AF8(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D24E0, func_801A36D4, 0x40, entity);
        entity->pc++;
    }
}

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
