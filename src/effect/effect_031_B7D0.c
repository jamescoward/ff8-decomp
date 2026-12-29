/**
 * @file effect_031_B7D0.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_B7D0.h"
#include "effect/effect_031_A3D8.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_031_A9C8.h"
#include "effect/effect_031_1BA8.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tint.h"
#include "effect/lib/tables.h"
#include "effect/lib/scatter.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/particle.h"
#include "effect/lib/packet.h"
#include "effect/lib/bankclear.h"
#include "effect/effect_031.h"

/**
 * The 0x1B0-byte task that func_801AB7D0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ EffectAnimSet *unk0C;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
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
    /** 0x94 */ s32 unk94[64];
    /** 0x194 */ SVECTOR unk194;
    /** 0x19C */ SVECTOR unk19C;
    /** 0x1A4 */ SVECTOR unk1A4;
    /** 0x1AC */ s16 unk1AC;
    /** 0x1AE */ s16 unk1AE;
} func_801AB7D0_task;

#define EFFECT_FRAME_ODD 0x1

extern s16 D_801EB108[];

extern s16 D_801EB11C[];

extern EffectPoseModel D_801ADF58[];

extern EffectPoseModel D_801B6CB8[];

extern EffectPoseModel D_801BC684[];

extern EffectPoseModel D_801BF584[];

extern u8 D_801C08C8[];

extern EffectTintStep D_801AD258[];

extern EffectTintStep D_801AD268[];

extern u8 D_801AD280[];

extern void *D_801EBC04;

void func_801AC8FC(EffectEntity *entity);

void func_801AC884(EffectEntity *entity);

void func_801AC724(EffectEntity *entity);

void func_801AC6F8(EffectEntity *entity);

void func_801AC644(EffectEntity *entity);

void func_801AC268(func_801AB7D0_task *arg0);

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

static void func_801AC9B0(EffectEntity *entity);

static void func_801ACAC0(EffectEntity *entity);

static void func_801ACAF4(EffectEntity *entity);

void func_801ACB7C(EffectEntity *entity);

static void func_801ACCCC(EffectEntity *entity);

static void func_801ACCE0(EffectEntity *entity);

static void func_801ACCF4(EffectEntity *entity);

static void func_801ACD80(EffectEntity *entity);

static void func_801ACDD8(EffectEntity *entity);

static void func_801ACE3C(EffectEntity *entity);

static void func_801ACEA4(EffectEntity *entity);

static void func_801ACECC(EffectEntity *entity);

static void func_801ACEE0(EffectEntity *entity);

static void func_801ACEF4(EffectEntity *entity);

void func_801ACF10(EffectEntity *entity);

void func_801AB7D0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AB7D0_task *task;

    task = effectSpawnTask(&D_801F0840, arg1, sizeof(func_801AB7D0_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

void func_801AB848(func_801AB7D0_task *arg0) {
    func_801AAACC_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EBF40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801AAACC, (EffectDrawRequest *)&req);
}

void func_801AB96C(func_801AB7D0_task *arg0) {
    func_801AAACC_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EBF40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801AAACC, (EffectDrawRequest *)&req);
}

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

void func_801ABAF0(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot;

    if (entity->unk024 >= 0) {
        slot = &D_800EF2D0[entity->animSet->slot];
        effectPoseInit(task->unk74, task->unk94, task->unk78);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
        task->unk29++;
    }
}

void func_801ABB84(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    func_801AAACC_arg2 req;
    MATRIX m;
    SVECTOR offset;

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &req.unk0);
    effectMatrixRotX(&req.unk0, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = 32;
    ApplyMatrixSV(&req.unk0, &offset, &offset);
    entity->pos.vx += offset.vx;
    entity->pos.vy += offset.vy;
    entity->pos.vz += offset.vz;
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    m = req.unk0;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EBF40;
    if (effectPoseWalk(task->unk94, func_801AAACC, (EffectDrawRequest *)&req) == 0) {
        func_801A2484_task *child = effectSpawnTask(&D_801EF750, func_801A2484, 128, entity);

        child->unk58 = m;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

void func_801ABE40(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    task->unk29++;
}

void func_801ABEC8(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    func_801AAACC_arg2 req;
    SVECTOR offset;

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &req.unk0);
    effectMatrixRotX(&req.unk0, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = 32;
    ApplyMatrixSV(&req.unk0, &offset, &offset);
    entity->pos.vx += offset.vx;
    entity->pos.vy += offset.vy;
    entity->pos.vz += offset.vz;
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EBF40;
    if (effectPoseWalk(task->unk94, func_801AAACC, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

void func_801AC0F0(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    BattleEffectSlot *target;
    SVECTOR offset;
    MATRIX m;

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    target = &D_800EF2D0[entity->unk02D];
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk19C);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &m);
    effectMatrixRotX(&m, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = 32;
    ApplyMatrixSV(&m, &offset, &offset);
    task->unk19C.vx += offset.vx;
    task->unk19C.vy += offset.vy;
    task->unk19C.vz += offset.vz;
    m.t[0] = task->unk19C.vx;
    m.t[1] = task->unk19C.vy;
    m.t[2] = task->unk19C.vz;
    func_800B3960(target, FUNC_800B3960_UNK_F1, 0, &task->unk1A4);
    entity->pos = task->unk19C;
    entity->pc++;
}

// A second pointer to the task doesn't match, so this handler takes the task instead of an EffectEntity.
void func_801AC268(func_801AB7D0_task *arg0) {
    BattleEffectSlot *slot;
    func_801AAACC_arg2 req;
    EffectEntity *child;
    s32 i;

    arg0->unk194 = arg0->unk1C;
    arg0->unk1AC = D_801EB108[arg0->unk1AE];
    if (arg0->unk1AC >= ONE) {
        arg0->unk26 |= EFFECT_FLAG_STOP;
        arg0->unk29++;
    }
    slot = &D_800EF2D0[arg0->unk0C->slot];
    arg0->unk1C.vx = arg0->unk19C.vx + (arg0->unk1A4.vx - arg0->unk19C.vx) * arg0->unk1AC / ONE;
    arg0->unk1C.vy = arg0->unk19C.vy + (arg0->unk1A4.vy - arg0->unk19C.vy) * arg0->unk1AC / ONE;
    arg0->unk1C.vz = arg0->unk19C.vz + (arg0->unk1A4.vz - arg0->unk19C.vz) * arg0->unk1AC / ONE;
    arg0->unk1C.vy -= D_801EB11C[arg0->unk1AE];
    arg0->unk1AE++;
    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    effectMatrixRotY(&req.unk0, slot->facing);
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EBF40;
    if (!(arg0->unk26 & EFFECT_FLAG_STOP)) {
        effectPoseWalk(arg0->unk94, func_801AAACC, (EffectDrawRequest *)&req);
    }
    child = effectSpawnTask(&D_801EF750, func_801A2598, 128, (EffectEntity *)arg0);
    child->pos = arg0->unk1C;
    child->pos.vy += (rand() & 0xFF) - 128;
    child = effectSpawnTask(&D_801EF750, func_801A2598, 128, (EffectEntity *)arg0);
    child->pos.vx = (arg0->unk1C.vx + arg0->unk194.vx) / 2;
    child->pos.vy = (arg0->unk1C.vy + arg0->unk194.vy) / 2;
    child->pos.vz = (arg0->unk1C.vz + arg0->unk194.vz) / 2;
    child->pos.vy += (rand() & 0xFF) - 128;
    for (i = 0; i < 1; i++) {
        EffectEntity *spark;

        spark = effectSpawnTask(&D_801EF750, func_801A2744, 128, (EffectEntity *)arg0);
        spark->pos = arg0->unk1C;
        effectScatter(spark, 128);
        spark = effectSpawnTask(&D_801EF750, func_801A2744, 128, (EffectEntity *)arg0);
        spark->pos.vx = (arg0->unk1C.vx + arg0->unk194.vx) / 2;
        spark->pos.vy = (arg0->unk1C.vy + arg0->unk194.vy) / 2;
        spark->pos.vz = (arg0->unk1C.vz + arg0->unk194.vz) / 2;
        effectScatter(spark, 128);
    }
}

void func_801AC644(EffectEntity *entity) {
}

static s32 func_801AC64C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC0C4, func_801AC0F0, (EffectHandler)func_801AC268,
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

void func_801AC724(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    SVECTOR offset;
    func_801AAACC_arg2 req;

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &task->unk30);
    effectMatrixRotX(&task->unk30, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = -224;
    ApplyMatrixSV(&task->unk30, &offset, &offset);
    entity->pos.vx += offset.vx;
    entity->pos.vy += offset.vy;
    entity->pos.vz += offset.vz;
    task->unk30.t[0] = entity->pos.vx;
    task->unk30.t[1] = entity->pos.vy;
    task->unk30.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &task->unk30, &req.unk0);
    req.unk48 = D_801EBF40;
    effectPoseWalk(task->unk94, func_801AAACC, (EffectDrawRequest *)&req);
    entity->pc++;
}

void func_801AC884(EffectEntity *entity) {
    func_801AB7D0_task *task = (func_801AB7D0_task *)entity;
    func_801AAACC_arg2 req;

    CompMatrix(&D_800F02C8, &task->unk30, &req.unk0);
    req.unk48 = D_801EBF40;
    if (effectPoseWalk(task->unk94, func_801AAACC, (EffectDrawRequest *)&req) == 0) {
        task->unk26 |= EFFECT_FLAG_STOP;
        task->unk29++;
    }
}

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

static void func_801AC9B0(EffectEntity *entity) {
    func_801AB7D0(entity, func_801ABD74, D_801ADF58, 256, 0, 0);
    func_801AB7D0(entity, func_801AC018, D_801B6CB8, 44, 1, 0);
    func_801AB7D0(entity, func_801AC64C, D_801BC684, 124, 2, 0);
    func_801AB7D0(entity, func_801AC904, D_801BF584, 108, 3, 0);
    effectStartChildScript(entity, func_801AA6FC, D_801C08C8, 0, 45, 0);
    effectSpawnTask(&D_801EF750, func_801A2810, 128, entity);
    entity->pc++;
}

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

void func_801ACB7C(EffectEntity *entity) {
}

s32 func_801ACB84(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AC9B0, func_801ACAC0, func_801ACAF4, func_801ACB7C };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801AD280, 0, 128);
    }
    if (entity->unk024 == 17) {
        EffectTintScript *child =
            effectSpawnTask(&D_801EBF30, effectTintPlay, sizeof(EffectTintScript), entity);

        child->steps = D_801AD258;
    }
    if (entity->unk024 == 26) {
        EffectTintScript *child =
            effectSpawnTask(&D_801EBF30, effectTintPlay, sizeof(EffectTintScript), entity);

        child->steps = D_801AD268;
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

static void func_801ACCCC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACCE0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ACCF4(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801EB140;
        D_801EB140 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801EB140;
        D_801EB140 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801EB3D0, func_801AA494, 0x40, entity);
        entity->pc++;
    }
}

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

void func_801ACF10(EffectEntity *entity) {
}

s32 func_801ACF18(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801ACCCC, func_801ACCE0, func_801ACCF4, func_801ACD80, func_801ACDD8, func_801ACE3C,
        func_801ACEA4, func_801ACECC, func_801ACEE0, func_801ACEF4, func_801ACF10
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801EBC08;
        D_801EBC04 = D_801EBC10;
    } else {
        g_effectPrimCursor = D_801EBC0C;
        D_801EBC04 = D_801EBC14;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801EBE60);
    entity->unk05E += func_800B2B68(&D_801EBF30);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801F0840);
    entity->unk05E += func_800B2B68(&D_801EF750);
    entity->unk05E += func_800B2B68(&D_801EB3D0);
    entity->unk05C++;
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
