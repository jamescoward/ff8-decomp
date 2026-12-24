/**
 * @file effect_045_6820.c
 * @brief Stare
 */
#include "common.h"
#include "effect/effect_045.h"
#include "effect/effect_045_6820.h"
#include "effect.h"
#include "effect/lib/entity.h"

s32 func_801A6898(EffectEntity *entity);

static s32 func_801A7674(EffectEntity *entity);

void func_801A766C(EffectEntity *entity);

static void func_801A7644(EffectEntity *entity);

static void func_801A7604(EffectEntity *entity);

static void func_801A7584(EffectEntity *entity);

void func_801A7530(EffectEntity *entity);

void func_801A71E4(EffectEntity *entity);

static void func_801A7188(EffectEntity *entity);

void func_801A715C(EffectEntity *entity);

static void func_801A7100(EffectEntity *entity);

static void func_801A70B4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A6F30(EffectEntity *entity);

void func_801A6EE8(EffectEntity *entity);

void func_801A6E38(EffectEntity *entity);

void func_801A6D90(EffectEntity *entity);

void func_801A6C8C(EffectEntity *entity);

void func_801A6B58(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6820);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6898);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A69C8);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6AF4);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6B58);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6C8C);

void func_801A6D90(EffectEntity *entity) {
}

static s32 func_801A6D98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6B58, func_801A6C8C, func_801A6D90 };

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

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6E38);

void func_801A6EE8(EffectEntity *entity) {
    if (func_801A6898(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6F30(EffectEntity *entity) {
}

static s32 func_801A6F38(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6E38, func_801A6EE8, func_801A6F30 };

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

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6FD8);

static void func_801A70B4(EffectEntity *entity) {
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

static void func_801A7100(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A715C);

static void func_801A7188(EffectEntity *entity) {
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

void func_801A71E4(EffectEntity *entity) {
}

static s32 func_801A71EC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A70B4, func_801A7100, func_801A715C,
                                  func_801A7188, func_801A71E4 };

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

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A729C);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A72E0);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A7334);

static void func_801A7370(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A738C(void) {
}

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A7394);

void func_801A744C(void) {
}

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A7454);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A7530);

static void func_801A7584(EffectEntity *entity) {
    if (D_801A7B80->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

static void func_801A7604(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A7B80->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A7644(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A766C(EffectEntity *entity) {
}

static s32 func_801A7674(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A7530, func_801A7584, func_801A7604,
                                  func_801A7644, func_801A766C };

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

static void func_801A7734(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A7748(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A775C(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A7784(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D13C0, func_801A7674, 0x58, entity);
    entity->pc++;
}

static void func_801A77DC(EffectEntity *entity) {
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

static void func_801A783C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A7850(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A7878(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A788C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A78A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A78BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A78C4);
