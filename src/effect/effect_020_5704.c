#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/step.h"
#include "effect/effect_020_2830.h"
#include "effect/effect_020_5704.h"
#include "battle/bc_object5.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

#define EFFECT_TINT_MAX 0x400
#define EFFECT_TINT_STEP 0x100

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

// EffectEntity has SVECTORs at 0x30 and 0x38 and a sprite animation at 0x4C, where this entity
// keeps a VECTOR scale and model data. From 0x54 and 0x74 it keeps two arrays of SVECTORs.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ SVECTOR unk54[2];
    /** 0x64 */ u8 pad64[0x74 - 0x64];
    /** 0x74 */ SVECTOR unk74[2];
} func_801A5AD4_arg0;

// EffectEntity has bytes at 0x60 and a pointer at 0x70, where this entity keeps a vector and
// two counters.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
    /** 0x70 */ s16 unk70;
    /** 0x72 */ s16 unk72;
} func_801A6558_arg0;

// EffectEntity has an SVECTOR at 0x30, where a func_801A2B3C task keeps a pointer in the second half.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
} func_801A6558_task;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ func_800BB1B4_arg1 unk60;
} func_801A6130_work;

static void func_801A5704(func_801A5AD4_arg0 *arg0);
static void func_801A585C(EffectEntity *entity);
void func_801A58A8(EffectEntity *entity);
void func_801A5910(EffectEntity *entity);
void func_801A59B8(EffectEntity *entity);
void func_801A59D0(EffectEntity *entity);
void func_801A5A2C(EffectEntity *entity);
s32 func_801A5A34(EffectEntity *entity);
static void func_801A5AD4(func_801A5AD4_arg0 *arg0);
static void func_801A5B2C(func_801A5AD4_arg0 *arg0);
static void func_801A5B90(func_801A5AD4_arg0 *arg0);
static s32 func_801A5B98(func_801A5AD4_arg0 *arg0);
static void func_801A5D50(EffectEntity *entity, s16 arg1);
static void func_801A5E40(EffectEntity *entity);
static void func_801A5E6C(EffectEntity *entity);
void func_801A5EB4(EffectEntity *entity);
static s32 func_801A5EBC(EffectEntity *entity);
static void func_801A5F88(EffectEntity *entity);
static void func_801A6130(EffectEntity *entity);
static void func_801A6498(EffectEntity *entity);
static void func_801A6558(EffectEntity *entity);
static void func_801A6600(EffectEntity *entity);
static void func_801A66C8(EffectEntity *entity);
static s32 func_801A66D0(EffectEntity *entity);
static void func_801A6784(EffectEntity *entity);
static void func_801A67D4(EffectEntity *entity);
static void func_801A6808(EffectEntity *entity);
void func_801A6890(EffectEntity *entity);
s32 func_801A6898(EffectEntity *entity);
static void func_801A6974(EffectEntity *entity);
static void func_801A6988(EffectEntity *entity);
static void func_801A699C(EffectEntity *entity);
static void func_801A69F8(EffectEntity *entity);
static void func_801A6A50(EffectEntity *entity);
static void func_801A6AB4(EffectEntity *entity);
static void func_801A6B1C(EffectEntity *entity);
static void func_801A6B44(EffectEntity *entity);
static void func_801A6B58(EffectEntity *entity);
static void func_801A6B6C(EffectEntity *entity);
static void func_801A6B88(EffectEntity *entity);

static void func_801A5704(func_801A5AD4_arg0 *arg0) {
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801A585C(EffectEntity *entity) {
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

void func_801A58A8(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A5910(EffectEntity *entity) {
}

static s32 func_801A5918(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A585C, func_801A58A8, func_801A5910 };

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

void func_801A59B8(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

void func_801A59D0(EffectEntity *entity) {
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

void func_801A5A2C(EffectEntity *entity) {
}

s32 func_801A5A34(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A59B8, func_801A59D0, func_801A5A2C };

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

static void func_801A5AD4(func_801A5AD4_arg0 *arg0) {
    arg0->unk4C = D_801A7148;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x300;
    arg0->unk44.vz = rand() & 0xFFF;
    arg0->pc++;
}

static void func_801A5B2C(func_801A5AD4_arg0 *arg0) {
    arg0->unk44.vz += 0x20;
    if (arg0->unk24 >= 8) {
        arg0->unk30.vz -= 0xC0;
        if (arg0->unk30.vz <= 0) {
            arg0->unk30.vz = 0x10;
            arg0->flags |= EFFECT_FLAG_STOP;
            arg0->pc++;
        }
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz;
    }
}

static void func_801A5B90(func_801A5AD4_arg0 *arg0) {
}

static s32 func_801A5B98(func_801A5AD4_arg0 *arg0) {
    void (*handlers[3])(func_801A5AD4_arg0 *) = { func_801A5AD4, func_801A5B2C, func_801A5B90 };
    s32 i;

    handlers[arg0->pc](arg0);
    for (i = 0; i < 2; i++) {
        arg0->unk74[i].vy += 0x100;
        arg0->unk74[i].vx -= arg0->unk74[i].vx / 8;
        arg0->unk74[i].vy -= arg0->unk74[i].vy / 8;
        arg0->unk74[i].vz -= arg0->unk74[i].vz / 8;
        arg0->unk54[i].vx += arg0->unk74[i].vx / 16;
        arg0->unk54[i].vy += arg0->unk74[i].vy / 16;
        arg0->unk54[i].vz += arg0->unk74[i].vz / 16;
    }
    for (i = 0; i < 2; i++) {
        arg0->unk1C = arg0->unk54[i];
        func_801A5704(arg0);
    }
    arg0->unk24++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

static void func_801A5D50(EffectEntity *entity, s16 arg1) {
    func_801A5AD4_arg0 *task;
    s32 i;
    s32 j;

    for (i = 0; i < arg1; i++) {
        task = effectSpawnTask(&D_801D5650, func_801A5B98, 0x98, entity);
        for (j = 0; j < 2; j++) {
            task->unk54[j] = entity->pos;
            task->unk74[j].vx = (rand() & 0x3FFF) - 0x2000;
            task->unk74[j].vz = (rand() & 0x3FFF) - 0x2000;
            task->unk74[j].vy = -(rand() & 0xFFF) - 0x100;
        }
    }
}

static void func_801A5E40(EffectEntity *entity) {
    entity->unk04C = &D_801A6F9C;
    entity->unk056 = -0x200;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801A5E6C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A5EB4(EffectEntity *entity) {
}

static s32 func_801A5EBC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5E40, func_801A5E6C, func_801A5EB4 };

    handlers[entity->pc](entity);
    // Both cases do the same, but sharing one body compiles to a range test and breaks the match.
    switch (entity->unk024) {
    case 0:
        func_801A5D50(entity, 1);
        break;
    case 1:
        func_801A5D50(entity, 1);
        break;
    }
    func_801A5AD8(entity);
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

static void func_801A5F88(EffectEntity *entity) {
    func_801A6558_arg0 *script = (func_801A6558_arg0 *)entity;
    EffectEntity *task;
    SVECTOR *offset;
    s32 i;

    if (D_801D02EC[script->unk72] == entity->unk024) {
        script->unk72++;
        for (i = 0; i < 4; i++) {
            offset = &D_801D028C[rand() % 12];
            task = effectSpawnTask(&D_801D1AE0, func_801A5EBC, 0x78, entity);
            task->pos = entity->pos;
            task->pos.vx += offset->vx;
            task->pos.vy += offset->vy;
            task->pos.vz += offset->vz;
            task->pos.vx += (rand() & 0xFF) - 0x80;
            task->pos.vy += (rand() & 0xFF) - 0x80;
            task->pos.vz += (rand() & 0xFF) - 0x80;
            if (i & 1) {
                task->pos.vx *= -1;
            }
        }
    }
}

static void func_801A6130(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    struct EffectAttachment *attach = &slot->unk060;
    EffectSkeleton *skeleton = attach->mesh->skeleton;
    func_801A6130_work *work = func_800B3698(sizeof(func_801A6130_work));
    EffectJoint *joint;
    u32 parts = slot->unk07C;

    slot->unk07C = BATTLE_SLOT_UNK7C_FLAG_UNK02;
    func_800BC420(attach);
    effectMatrixIdentity(&work->unk40);
    work->unk40.t[0] = entity->unk058;
    work->unk40.t[1] = entity->unk05A;
    work->unk40.t[2] = entity->unk05C;
    work->unk40.t[1] -= 4416;
    work->unk40.t[2] += 0; // changes nothing, but the original loads the value here and drops it
    joint = &skeleton->joints[1];
    joint->mtx.t[1] += 4416;
    joint->mtx.t[2] += 0; // the same dropped load
    effectMatrixRotY(&work->unk40, entity->unk06A);
    effectMatrixRotX(&work->unk40, entity->unk068);
    effectMatrixRotZ(&work->unk40, entity->unk06C);
    CompMatrix(&work->unk40, &skeleton->joints[1].mtx, &skeleton->joints[1].mtx);
    work->unk0 = slot->mtx;
    gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk20);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(work->unk0.t);
    gte_rt();
    gte_stlvnl(work->unk20.t);
    CompMatrix(&work->unk20, &skeleton->joints[1].mtx, &skeleton->joints[1].mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk60.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk60.unk18 = 320;
    work->unk60.unk14 = 0;
    work->unk60.unk16 = 0;
    work->unk60.unk1A = 216;
    work->unk60.unk1C.word = slot->unk028.word;
    work->unk60.unk28 = work->unk60.unk29 = work->unk60.unk2A = slot->unk7;
    work->unk60.unk24 = 0;
    work->unk60.unk20 = slot->unk07C;
    work->unk60.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(slot->unk060.mesh, &work->unk60, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    slot->unk07C = parts;
    func_800B36B8(sizeof(func_801A6130_work));
}

static void func_801A6498(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    entity->unk074 = startVibration(D_801D5680, 1, 0x80);
    entity->pos = slot->pos;
    entity->pos.vy -= 4416;
    entity->pos.vz += 0; // changes nothing, but the original loads vz here and drops it
    slot->unk07C &= ~BATTLE_SLOT_UNK7C_FLAG_UNK02;
    func_801A6130(entity);
    entity->pc++;
}

static void func_801A6558(EffectEntity *entity) {
    func_801A6558_arg0 *script = (func_801A6558_arg0 *)entity;
    func_801A6558_task *task;

    if (entity->unk024 >= 34) {
        task = effectSpawnTask(&D_801D05A0, func_801A2B3C, 0x40, entity);
        task->unk34 = D_801D027C;
        task->unk38 = 1;
        script->unk60.vx = 288;
        script->unk60.vy = -320;
        script->unk60.vz = 32;
        func_800C2AB0(&D_800EF2D0[6], 12);
        script->unk70 = 24;
        entity->pc++;
    }
    func_801A6130(entity);
}

static void func_801A6600(EffectEntity *entity) {
    func_801A6558_arg0 *script = (func_801A6558_arg0 *)entity;

    entity->unk068 = (entity->unk068 - 64) & 0xFFF;
    entity->unk06C = (entity->unk06C + 48) & 0xFFF;
    script->unk60.vy += 40;
    entity->unk058 += script->unk60.vx;
    entity->unk05A += script->unk60.vy;
    entity->unk05C += script->unk60.vz;
    if (--script->unk70 <= 0) {
        func_800AB11C(6);
        stopVibration(entity->unk074);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801A6130(entity);
}

static void func_801A66C8(EffectEntity *entity) {
}

static s32 func_801A66D0(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6498, func_801A6558, func_801A6600,
                                  func_801A66C8 };
    s32 unused[2]; // never used, but the match needs its stack space

    handlers[entity->pc](entity);
    func_801A5F88(entity);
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

static void func_801A6784(EffectEntity *entity) {
    effectSpawnTask(&D_801D1AE0, func_801A66D0, 0x78, entity);
    entity->pc++;
}

static void func_801A67D4(EffectEntity *entity) {
    if (entity->unk024 == 30) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801A6808(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6890(EffectEntity *entity) {
}

s32 func_801A6898(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6784, func_801A67D4, func_801A6808,
                                  func_801A6890 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A6E1C, 0, 0x80);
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

static void func_801A6974(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6988(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A699C(EffectEntity *entity) {
    if (entity->wait == 0) {
        effectSpawnTask(&D_801D05A0, func_801A5918, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A69F8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D0810, func_801A6898, 0x58, entity);
    entity->pc++;
}

static void func_801A6A50(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 15;
            entity->pc++;
        }
    }
}

static void func_801A6AB4(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D05A0, func_801A5A34, 0x40, entity);
        entity->pc++;
    }
}

static void func_801A6B1C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A6B44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6B58(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6B6C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801A6B88(EffectEntity *entity) {
}

s32 func_801A6B90(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A6974, func_801A6988, func_801A699C, func_801A69F8, func_801A6A50,
        func_801A6AB4, func_801A6B1C, func_801A6B44, func_801A6B58, func_801A6B6C,
        func_801A6B88
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D030C = view;
    D_801D0308 = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D05B8;
        D_801D05B4 = D_801D05C0;
    } else {
        g_effectPrimCursor = D_801D05BC;
        D_801D05B4 = D_801D05C4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D0810);
    entity->unk05E += func_800B2B68(&D_801D1AE0);
    entity->unk05E += func_800B2B68(&D_801D5650);
    entity->unk05E += func_800B2B68(&D_801D05A0);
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
