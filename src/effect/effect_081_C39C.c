#include "common.h"
#include "effect/effect_081_C39C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"

void func_801ACEF4(EffectEntity *entity);

void func_801ACECC(EffectEntity *entity);

void func_801ACE8C(EffectEntity *entity);

void func_801ACE0C(EffectEntity *entity);

void func_801ACDB8(EffectEntity *entity);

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

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC3F8);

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

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC4E8);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC678);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC6B0);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC7C4);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC8DC);

static void func_801AC93C(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x800) {
        entity->pos.vx = 0x800;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AC998);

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

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACAD8);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACB1C);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACB90);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACBCC);

static void func_801ACC24(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACC40(void) {
}

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACC48);

void func_801ACD08(void) {
}

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACD10);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACDB8);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACE0C);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACE8C);

void func_801ACECC(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACEF4(EffectEntity *entity) {
}

static s32 func_801ACEFC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801ACDB8, func_801ACE0C, func_801ACE8C,
                                  func_801ACECC, func_801ACEF4 };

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

static void func_801ACFBC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACFD0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801ACFE4);

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AD054);

static void func_801AD0AC(EffectEntity *entity) {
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

static void func_801AD10C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD120(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AD148(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD15C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD170(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD18C(void) {
}

INCLUDE_ASM("asm/ovl/effect_081/nonmatchings/effect_081_C39C", func_801AD194);
