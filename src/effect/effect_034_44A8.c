/**
 * @file effect_034_44A8.c
 * @brief Pain
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_034_44A8.h"
#include "effect/lib/common.h"
#include "effect/lib/pose.h"
#include "effect/effect_034_35D4.h"
#include "psxsdk/libetc.h"

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

/**
 * The 0x89C-byte task that func_801A44A8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x70 - 0x24];
    /** 0x70 */ CVECTOR unk70;
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x86 - 0x84];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ u8 pad88[0x8C - 0x88];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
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



s32 func_801A4BE4(EffectEntity *entity);

extern EffectPoseModel D_801A5138;

extern EffectPoseModel D_801A83E0;

extern SVECTOR D_801D30F4[];

void func_801A44A8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A44A8_task *task;

    task = effectSpawnTask(&D_801D87F4, arg1, sizeof(func_801A44A8_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

void func_801A4520(func_801A44A8_task *arg0) {
    func_801A36D8_arg2 req;

    req.unk20 = arg0->unk1C;
    req.unk48 = D_801D30F4;
    if (arg0->unk82 == 1) {
        req.unk40 = 1;
    }
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A36D8, (EffectDrawRequest *)&req);
}

void func_801A45E8(func_801A44A8_task *arg0) {
    func_801A36D8_arg2 req;

    req.unk20 = arg0->unk1C;
    req.unk48 = D_801D30F4;
    if (arg0->unk82 == 1) {
        req.unk40 = 1;
    }
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A36D8, (EffectDrawRequest *)&req);
}

void func_801A46B0(func_801A44A8_task *arg0) {
    func_801A36D8_arg2 req;

    req.unk20 = arg0->unk1C;
    req.unk48 = D_801D30F4;
    if (arg0->unk82 == 1) {
        req.unk40 = 1;
    }
    effectPoseWalk(arg0->unk94, func_801A36D8, (EffectDrawRequest *)&req);
}

void func_801A471C(EffectEntity *entity) {
    func_801A44A8_task *task = (func_801A44A8_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    entity->pc++;
}

void func_801A47A0(EffectEntity *entity) {
    func_801A44A8_task *arg0 = (func_801A44A8_task *)entity;
    func_801A36D8_arg2 req;

    req.unk20 = arg0->unk1C;
    req.unk48 = D_801D30F4;
    if (arg0->unk82 == 1) {
        req.unk40 = 1;
    }
    if (effectPoseWalk(arg0->unk94, func_801A36D8, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

void func_801A48DC(EffectEntity *entity) {
    func_801A44A8_task *task = (func_801A44A8_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    entity->pc++;
}

void func_801A4960(EffectEntity *entity) {
    func_801A44A8_task *arg0 = (func_801A44A8_task *)entity;
    func_801A36D8_arg2 req;

    req.unk20 = arg0->unk1C;
    req.unk48 = D_801D30F4;
    if (arg0->unk82 == 1) {
        req.unk40 = 1;
    }
    if (effectPoseWalk(arg0->unk94, func_801A36D8, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

void func_801A4A9C(EffectEntity *entity) {
    func_801A44A8(entity, func_801A483C, &D_801A5138, 0x808, 0, 1);
    func_801A44A8(entity, func_801A49FC, &D_801A83E0, 0x280, 1, 0);
    entity->pc++;
}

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

void func_801A4E48(EffectEntity *entity) {
}

s32 func_801A4E50(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A4CC0, func_801A4CD4, func_801A4CE8, func_801A4D10, func_801A4D68,
        func_801A4DC8, func_801A4DDC, func_801A4E04, func_801A4E18, func_801A4E2C,
        func_801A4E48
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801D2E80 = (u8 *)view;
    D_801D2E7C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D2E90;
        D_801D2E8C = (s32)D_801D2E98;
    } else {
        g_effectPrimCursor = D_801D2E94;
        D_801D2E8C = (s32)D_801D2E9C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D30E4);
    entity->unk05E += func_800B2B68(&D_801D87F4);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
