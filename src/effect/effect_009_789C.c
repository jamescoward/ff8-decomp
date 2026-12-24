/**
 * @file effect_009_789C.c
 * @brief Doom Activation
 */
#include "common.h"
#include "effect/effect_009_789C.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_009.h"
#include "effect/lib/step.h"

s32 func_801A7914(EffectEntity *entity);

static s32 func_801A9C88(EffectEntity *entity);

void func_801A854C(EffectEntity *entity);

void func_801A848C(EffectEntity *entity);

void func_801A9C80(EffectEntity *entity);

void func_801A9C58(EffectEntity *entity);

void func_801A9C18(EffectEntity *entity);

void func_801A9B98(EffectEntity *entity);

void func_801A9B44(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A81E4(EffectEntity *entity);

void func_801A8188(EffectEntity *entity);

void func_801A815C(EffectEntity *entity);

void func_801A80B4(EffectEntity *entity);

void func_801A804C(EffectEntity *entity);

static void func_801A8000(EffectEntity *entity);

void func_801A7E7C(EffectEntity *entity);

void func_801A7E08(EffectEntity *entity);

void func_801A7D5C(EffectEntity *entity);

void func_801A7CB4(EffectEntity *entity);

void func_801A7C6C(EffectEntity *entity);

void func_801A7BD4(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A789C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7914);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7A44);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7B70);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7BD4);

void func_801A7C6C(EffectEntity *entity) {
    if (func_801A7914(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7CB4(EffectEntity *entity) {
}

static s32 func_801A7CBC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7BD4, func_801A7C6C, func_801A7CB4 };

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7D5C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7E08);

void func_801A7E7C(EffectEntity *entity) {
}

static s32 func_801A7E84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7D5C, func_801A7E08, func_801A7E7C };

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7F24);

static void func_801A8000(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A804C);

void func_801A80B4(EffectEntity *entity) {
}

static s32 func_801A80BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8000, func_801A804C, func_801A80B4 };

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A815C);

void func_801A8188(EffectEntity *entity) {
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

void func_801A81E4(EffectEntity *entity) {
}

static s32 func_801A81EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A815C, func_801A8188, func_801A81E4 };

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A828C);

static void func_801A82F4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A833C(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8344);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A848C);

void func_801A854C(EffectEntity *entity) {
}

static s32 func_801A8554(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A848C, func_801A854C };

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A85EC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A868C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8FE4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9240);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A92DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A93F4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9464);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9534);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A95A4);

void func_801A95F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A95F8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A96DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9720);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9758);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A979C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A97F0);

void func_801A9828(EffectEntity *entity) {
    if (func_801A0260(3) != 0) {
        entity->pc++;
    }
}

void func_801A986C(EffectEntity *entity) {
    if (func_801A0328(3) != 0) {
        entity->pc++;
    }
}

void func_801A98B0(EffectEntity *entity) {
    if (func_801A0328(4) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A98F4);

static void func_801A9938(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9954(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A995C);

void func_801A9A38(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9A40);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9B44);

void func_801A9B98(EffectEntity *entity) {
    if (D_801AA238->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801A9C18(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AA238->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A9C58(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9C80(EffectEntity *entity) {
}

static s32 func_801A9C88(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9B44, func_801A9B98, func_801A9C18,
                                  func_801A9C58, func_801A9C80 };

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

static void func_801A9D48(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9D5C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9D70(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A9D98(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D3F64, func_801A9C88, 0x58, entity);
    entity->pc++;
}

static void func_801A9DF0(EffectEntity *entity) {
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

static void func_801A9E50(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9E64(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9E8C(EffectEntity *entity) {
    func_800B2FF8(D_801AA6C0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A9ED0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A9EF8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9F14(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9F1C);
