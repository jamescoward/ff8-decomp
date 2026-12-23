/**
 * @file effect_020_2830.c
 * @brief NORG Pod Opening
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_020_2830.h"

void func_801A2C00(EffectEntity *entity);

void func_801A6890(EffectEntity *entity);

static void func_801A6808(EffectEntity *entity);

static void func_801A67D4(EffectEntity *entity);

static void func_801A6784(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

void func_801A5A2C(EffectEntity *entity);

void func_801A59D0(EffectEntity *entity);

void func_801A59B8(EffectEntity *entity);

void func_801A5910(EffectEntity *entity);

void func_801A58A8(EffectEntity *entity);

static void func_801A585C(EffectEntity *entity);

s32 func_801A66D0(EffectEntity *entity);

s32 func_801A5A34(EffectEntity *entity);

s32 func_801A6898(EffectEntity *entity);
void func_801A2830(EffectEntity *entity);
void func_801A2878(EffectEntity *entity);
void func_801A2EBC(EffectEntity *entity);
void func_801A2F14(EffectEntity *entity);

void func_801A2830(EffectEntity *entity) {
    if (D_801D0300 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A2878);

static void func_801A2B34(EffectEntity *entity) {
}

static s32 func_801A2B3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2830, func_801A2878, func_801A2B34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
        entity->unk038.vz++;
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

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A2C00);

void func_801A2EBC(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2C00(entity);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A2F14);

static void func_801A2F34(EffectEntity *entity) {
}

static s32 func_801A2F3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2EBC, func_801A2F14, func_801A2F34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
        entity->unk038.vz++;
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

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A3000);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A32E8);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A3628);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A3BA8);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A41C8);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A44EC);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A4890);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A4E50);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A54D8);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5704);

static void func_801A585C(EffectEntity *entity) {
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

void func_801A58A8(EffectEntity *entity) {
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

void func_801A5910(EffectEntity *entity) {
}

static s32 func_801A5918(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A585C, func_801A58A8, func_801A5910 };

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

void func_801A59B8(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A59D0(EffectEntity *entity) {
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

void func_801A5A2C(EffectEntity *entity) {
}

s32 func_801A5A34(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A59B8, func_801A59D0, func_801A5A2C };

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

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5AD4);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5B2C);

void func_801A5B90(void) {
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5B98);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5D50);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5E40);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5E6C);

void func_801A5EB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5EBC);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A5F88);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A6130);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A6498);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A6558);

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A6600);

void func_801A66C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A66D0);

static void func_801A6784(EffectEntity *entity) {
    effectSpawnTask(&D_801D1AE0, func_801A66D0, 0x78, entity);
    entity->pc++;
}

static void func_801A67D4(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A6808(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6890(EffectEntity *entity) {
}

s32 func_801A6898(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6784, func_801A67D4, func_801A6808,
                                  func_801A6890 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A6E1C, 0, 0x80);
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

static void func_801A6974(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6988(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A699C);

static void func_801A69F8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D0810, func_801A6898, 0x58, entity);
    entity->pc++;
}

static void func_801A6A50(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 15;
            entity->pc++;
        }
    }
}

static void func_801A6AB4(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D05A0, func_801A5A34, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A6B1C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A6B44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6B58(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6B6C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A6B88(void) {
}

INCLUDE_ASM("asm/ovl/effect_020/nonmatchings/effect_020_2830", func_801A6B90);
