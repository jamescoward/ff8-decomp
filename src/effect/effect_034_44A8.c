/**
 * @file effect_034_44A8.c
 * @brief Pain
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_034_44A8.h"
#include "effect/lib/pose.h"

/**
 * The 0x89C-byte task that func_801A44A8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[514];
} func_801A44A8_task;

void func_801A4BDC(EffectEntity *entity);

static void func_801A4B54(EffectEntity *entity);

static void func_801A4B20(EffectEntity *entity);

void func_801A4A9C(EffectEntity *entity);

void func_801A49F4(EffectEntity *entity);

void func_801A4960(EffectEntity *entity);

void func_801A48DC(EffectEntity *entity);

void func_801A4834(EffectEntity *entity);

void func_801A47A0(EffectEntity *entity);

void func_801A471C(EffectEntity *entity);

extern func_800B2A84_List D_801D30E4;

s32 func_801A4BE4(EffectEntity *entity);

void func_801A44A8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A44A8_task *task;

    task = effectSpawnTask(&D_801D87F4, arg1, sizeof(func_801A44A8_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A4520);

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A45E8);

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A46B0);

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A471C);

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A47A0);

void func_801A4834(EffectEntity *entity) {
}

static s32 func_801A483C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A471C, func_801A47A0, func_801A4834 };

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

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A48DC);

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A4960);

void func_801A49F4(EffectEntity *entity) {
}

static s32 func_801A49FC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A48DC, func_801A4960, func_801A49F4 };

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

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A4A9C);

static void func_801A4B20(EffectEntity *entity) {
    if (entity->unk024 == 20) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A4B54(EffectEntity *entity) {
    if (entity->unk024 >= 20) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4BDC(EffectEntity *entity) {
}

s32 func_801A4BE4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4A9C, func_801A4B20, func_801A4B54,
                                  func_801A4BDC };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A506C, 0, 0x80);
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

static void func_801A4CC0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4CD4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4CE8(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A4D10(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D30E4, func_801A4BE4, 88, entity);
    entity->pc++;
}

static void func_801A4D68(EffectEntity *entity) {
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

static void func_801A4DC8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4DDC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A4E04(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4E18(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4E2C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A4E48(void) {
}

INCLUDE_ASM("asm/ovl/effect_034/nonmatchings/effect_034_44A8", func_801A4E50);
