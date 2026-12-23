/**
 * @file effect_047_C808.c
 * @brief Curse
 */
#include "common.h"
#include "effect/effect_047_C808.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_047_B668.h"

#define FUNC_801ACE30_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ACE30_arg1;

#define FUNC_801ACDC8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ACDC8_arg1;

void func_801AEB44(SVECTOR *arg0);

static s32 func_801AF738(EffectEntity *entity);

void func_801AF730(EffectEntity *entity);

void func_801AF708(EffectEntity *entity);

void func_801AF6C8(EffectEntity *entity);

void func_801AF648(EffectEntity *entity);

void func_801AF5D0(EffectEntity *entity);

void func_801AF044(EffectEntity *entity);

static void func_801AEFE8(EffectEntity *entity);

void func_801AEFA4(EffectEntity *entity);

static void func_801AEF48(EffectEntity *entity);

static void func_801AEEFC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AEA9C(EffectEntity *entity);

void func_801AEA54(EffectEntity *entity);

static void func_801AE9F8(EffectEntity *entity);

void func_801AE8A0(EffectEntity *entity);

void func_801AE7FC(EffectEntity *entity);

void func_801AE60C(EffectEntity *entity);

void func_801AE564(EffectEntity *entity);

static void func_801AE4C0(EffectEntity *entity);

void func_801AE288(EffectEntity *entity);

s32 func_801AE0F8(void);

void func_801ADE44(EffectEntity *entity);

void func_801ADDFC(EffectEntity *entity);

void func_801ADCE4(EffectEntity *entity);

void func_801ADC3C(EffectEntity *entity);

void func_801ADBF4(EffectEntity *entity);

void func_801ADB70(EffectEntity *entity);

void func_801ADAC8(EffectEntity *entity);

void func_801ADA80(EffectEntity *entity);

void func_801AD9FC(EffectEntity *entity);

void func_801AC808(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AC90C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACC48);

static void func_801ACDC8(s32 arg0, func_801ACDC8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACDC8_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801ACE30(s32 arg0, func_801ACE30_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACE30_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACE98);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD0A4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD6C4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD73C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD86C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD998);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD9FC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADA80);

void func_801ADAC8(EffectEntity *entity) {
}

static s32 func_801ADAD0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD9FC, func_801ADA80, func_801ADAC8 };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADB70);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADBF4);

void func_801ADC3C(EffectEntity *entity) {
}

static s32 func_801ADC44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADB70, func_801ADBF4, func_801ADC3C };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADCE4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADDFC);

void func_801ADE44(EffectEntity *entity) {
}

static s32 func_801ADE4C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADCE4, func_801ADDFC, func_801ADE44 };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADEEC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADF58);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFA0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFD4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFFC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE044);

void func_801AE078(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE088(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE098(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE0A8(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE0B8(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE0C8(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE0D8(void) {
    D_801D955C->unk164 = 0;
}

void func_801AE0E8(void) {
    D_801D955C->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0F8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE14C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE234);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE288);

static void func_801AE4C0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D9560->unk0 == 6) {
        if (D_801D955C->unk164 == 0 && D_801D955C->unk16A != 0) {
            D_801D955C->unk16A = 0;
            D_801D9560++;
            entity->pc--;
        }
    } else if (D_801D955C->unk164 == 0) {
        D_801D9560++;
        entity->pc--;
    }
}

void func_801AE564(EffectEntity *entity) {
}

static s32 func_801AE56C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE288, func_801AE4C0, func_801AE564 };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE60C);

void func_801AE7FC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D9560->unk0 == 6) {
        if (D_801D955C->unk164 == 0 && D_801D955C->unk16A != 0) {
            D_801D955C->unk16A = 0;
            D_801D9560++;
            entity->pc--;
        }
    } else if (D_801D955C->unk164 == 0) {
        D_801D9560++;
        entity->pc--;
    }
}

void func_801AE8A0(EffectEntity *entity) {
}

static s32 func_801AE8A8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE60C, func_801AE7FC, func_801AE8A0 };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE948);

static void func_801AE9F8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AEA54(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEA9C(EffectEntity *entity) {
}

static s32 func_801AEAA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE9F8, func_801AEA54, func_801AEA9C };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEB44);

static void func_801AECD4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AEB44(&pos);
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AED0C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEE20);

static void func_801AEEFC(EffectEntity *entity) {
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

static void func_801AEF48(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEFA4);

static void func_801AEFE8(EffectEntity *entity) {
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

void func_801AF044(EffectEntity *entity) {
}

static s32 func_801AF04C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEEFC, func_801AEF48, func_801AEFA4,
                                  func_801AEFE8, func_801AF044 };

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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF0FC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF140);

static void func_801AF194(EffectEntity *entity) {
    if (func_801AE0F8() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF1D8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF254);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF28C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF2D0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF314);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF350);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF394);

static void func_801AF3D8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF3FC);

void func_801AF4C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF4C8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF5D0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF648);

void func_801AF6C8(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFD8C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF708(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF730(EffectEntity *entity) {
}

static s32 func_801AF738(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF5D0, func_801AF648, func_801AF6C8,
                                  func_801AF708, func_801AF730 };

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

static void func_801AF7F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF80C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF820);

static void func_801AF890(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9F00, func_801AF738, 0x58, entity);
    entity->pc++;
}

static void func_801AF8E8(EffectEntity *entity) {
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

static void func_801AF948(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF95C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF984(EffectEntity *entity) {
    func_800B2FF8(D_801B0144, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF9C8(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF9F0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFA0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AFA14);
