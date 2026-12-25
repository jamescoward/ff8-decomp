/**
 * @file effect_023_D4B0.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_D4B0.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/step.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_023_C5E4.h"

/**
 * The 0x180-byte task that func_801AD4B0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[59];
} func_801AD784_arg0;

s32 func_801AD658(EffectEntity *entity);

static void func_801AE1B4(SVECTOR *arg0);

static s32 func_801AEFE8(EffectEntity *entity);

void func_801AE940(EffectEntity *entity);

void func_801AE798(EffectEntity *entity);

void func_801ADDBC(EffectEntity *entity);

void func_801ADD3C(EffectEntity *entity);

void func_801ADBA8(EffectEntity *entity);

void func_801ADA98(EffectEntity *entity);

void func_801AEFE0(EffectEntity *entity);

void func_801AEFB8(EffectEntity *entity);

void func_801AEF78(EffectEntity *entity);

void func_801AEEF8(EffectEntity *entity);

void func_801AEEA4(EffectEntity *entity);

void func_801AE10C(EffectEntity *entity);

void func_801AE0C4(EffectEntity *entity);

void func_801AE040(EffectEntity *entity);

void func_801ADF98(EffectEntity *entity);

void func_801ADF50(EffectEntity *entity);

void func_801ADE70(EffectEntity *entity);

void func_801AD9F0(EffectEntity *entity);

void func_801AD9A8(EffectEntity *entity);

void func_801AD8CC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD4B0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD528);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD658);

void func_801AD784(EffectEntity *entity) {
    func_801AD784_arg0 *task = (func_801AD784_arg0 *)entity;
    func_801AC6E8_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D90C4;
    effectPoseWalk(task->unk94, func_801AC6E8, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD7E8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD8CC);

void func_801AD9A8(EffectEntity *entity) {
    if (func_801AD658(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD9F0(EffectEntity *entity) {
}

static s32 func_801AD9F8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD8CC, func_801AD9A8, func_801AD9F0 };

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

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADA98);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADBA8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADD3C);

void func_801ADDBC(EffectEntity *entity) {
}

static s32 func_801ADDC4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801ADA98, func_801ADBA8, func_801ADD3C,
                                  func_801ADDBC };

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

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADE70);

void func_801ADF50(EffectEntity *entity) {
    if (func_801AD658(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADF98(EffectEntity *entity) {
}

static s32 func_801ADFA0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADE70, func_801ADF50, func_801ADF98 };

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

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE040);

void func_801AE0C4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE10C(EffectEntity *entity) {
}

static s32 func_801AE114(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE040, func_801AE0C4, func_801AE10C };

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

static void func_801AE1B4(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

static void func_801AE344(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE1B4(&pos);
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE37C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE490);

static void func_801AE56C(EffectEntity *entity) {
    entity->unk04C = &D_801AF6FC;
    entity->unk056 = -0x40;
    entity->unk052 = 8;
    entity->pc++;
}

static void func_801AE598(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AE5E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE5E8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE798);

void func_801AE940(EffectEntity *entity) {
}

static s32 func_801AE948(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801AE798, func_801AE940 };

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

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE9E0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEBA4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEBF0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEC34);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEC94);

static void func_801AECD8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AECF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AECFC);

void func_801AEDBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEDC4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEEA4);

void func_801AEEF8(EffectEntity *entity) {
    if (D_801AF5F0->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEF78(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF5F0->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEFB8(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEFE0(EffectEntity *entity) {
}

static s32 func_801AEFE8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEEA4, func_801AEEF8, func_801AEF78,
                                  func_801AEFB8, func_801AEFE0 };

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

static void func_801AF0A8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF0BC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF0D0);

static void func_801AF140(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D90B4, func_801AEFE8, 0x58, entity);
    entity->pc++;
}

static void func_801AF198(EffectEntity *entity) {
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

static void func_801AF1F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF20C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF234(EffectEntity *entity) {
    func_800B2FF8(D_801AFB34, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF278(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF2A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF2BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF2C4);
