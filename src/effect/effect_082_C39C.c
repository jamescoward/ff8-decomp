/**
 * @file effect_082_C39C.c
 * @brief Ultimecia Blow Away Magic
 */
#include "common.h"
#include "effect/effect_082_C39C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"

void func_801ACEC0(EffectEntity *entity);

void func_801ACE98(EffectEntity *entity);

void func_801ACE58(EffectEntity *entity);

void func_801ACDD8(EffectEntity *entity);

void func_801ACD84(EffectEntity *entity);

void func_801ACA20(EffectEntity *entity);

static void func_801AC9C4(EffectEntity *entity);

void func_801AC998(EffectEntity *entity);

static void func_801AC93C(EffectEntity *entity);

void func_801AC8DC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AC440(EffectEntity *entity);

void func_801AC3F8(EffectEntity *entity);

static void func_801AC39C(EffectEntity *entity);

static void func_801AC39C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC3F8);

void func_801AC440(EffectEntity *entity) {
}

static s32 func_801AC448(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC39C, func_801AC3F8, func_801AC440 };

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

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC4E8);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC678);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC6B0);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC7C4);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC8DC);

static void func_801AC93C(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AC998);

static void func_801AC9C4(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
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

void func_801ACA20(EffectEntity *entity) {
}

static s32 func_801ACA28(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AC8DC, func_801AC93C, func_801AC998,
                                  func_801AC9C4, func_801ACA20 };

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

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACAD8);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACB1C);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACB70);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACBAC);

static void func_801ACBF0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACC0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACC14);

void func_801ACCD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACCDC);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACD84);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACDD8);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACE58);

void func_801ACE98(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACEC0(EffectEntity *entity) {
}

static s32 func_801ACEC8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801ACD84, func_801ACDD8, func_801ACE58,
                                  func_801ACE98, func_801ACEC0 };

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

static void func_801ACF88(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACF9C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801ACFB0);

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AD020);

static void func_801AD078(EffectEntity *entity) {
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

static void func_801AD0D8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD0EC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AD114(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD128(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD13C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD158(void) {
}

INCLUDE_ASM("asm/ovl/effect_082/nonmatchings/effect_082_C39C", func_801AD160);
