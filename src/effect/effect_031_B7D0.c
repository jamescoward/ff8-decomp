/**
 * @file effect_031_B7D0.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_B7D0.h"
#include "effect/effect_031_A3D8.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_031_A9C8.h"

/**
 * The 0x1B0-byte task that func_801AB7D0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[71];
} func_801AB7D0_task;

void func_801AC8FC(EffectEntity *entity);

void func_801AC884(EffectEntity *entity);

void func_801AC724(EffectEntity *entity);

void func_801AC6F8(EffectEntity *entity);

void func_801AC644(EffectEntity *entity);

void func_801AC268(EffectEntity *entity);

void func_801AC0F0(EffectEntity *entity);

void func_801AC0C4(EffectEntity *entity);

void func_801AC010(EffectEntity *entity);

void func_801ABEC8(EffectEntity *entity);

void func_801ABE40(EffectEntity *entity);

void func_801ABE14(EffectEntity *entity);

void func_801ABD6C(EffectEntity *entity);

void func_801ABB84(EffectEntity *entity);

void func_801ABAF0(EffectEntity *entity);

s32 func_801ACB84(EffectEntity *entity);

void func_801AB7D0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AB7D0_task *task;

    task = effectSpawnTask(&D_801F0840, arg1, sizeof(func_801AB7D0_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AB848);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AB96C);

void func_801ABA8C(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    func_801AAACC_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801EBF40;
    effectPoseWalk(task->unk94, func_801AAACC, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABAF0);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABB84);

void func_801ABD6C(EffectEntity *entity) {
}

static s32 func_801ABD74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABAF0, func_801ABB84, func_801ABD6C };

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

void func_801ABE14(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABE40);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ABEC8);

void func_801AC010(EffectEntity *entity) {
}

static s32 func_801AC018(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801ABE14, func_801ABE40, func_801ABEC8,
                                  func_801AC010 };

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

void func_801AC0C4(EffectEntity *entity) {
    if (entity->unk024 >= 15) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC0F0);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC268);

void func_801AC644(EffectEntity *entity) {
}

static s32 func_801AC64C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC0C4, func_801AC0F0, func_801AC268,
                                  func_801AC644 };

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

void func_801AC6F8(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC724);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC884);

void func_801AC8FC(EffectEntity *entity) {
}

static s32 func_801AC904(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC6F8, func_801AC724, func_801AC884,
                                  func_801AC8FC };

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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801AC9B0);

static void func_801ACAC0(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801ACAF4(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACB7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACB84);

static void func_801ACCCC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACCE0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACCF4);

static void func_801ACD80(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801EBE60, func_801ACB84, 0x58, entity);
    entity->pc++;
}

static void func_801ACDD8(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 10;
            entity->pc++;
        }
    }
}

static void func_801ACE3C(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801EB3D0, func_801AA5B0, 0x40, entity);
        entity->pc++;
    }
}

static void func_801ACEA4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ACECC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACEE0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACEF4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ACF10(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_B7D0", func_801ACF18);
