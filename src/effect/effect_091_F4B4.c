/**
 * @file effect_091_F4B4.c
 * @brief Angelo Rush
 */
#include "common.h"
#include "effect/effect_091_F4B4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_091_D51C.h"
#include "effect/effect_091_1F10.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_091_5140.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_091.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_091_E6BC.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/step.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "peripherals/gamepad.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

s32 func_801B1B1C(EffectEntity *entity);

void func_801B08A4(EffectEntity *entity);

/**
 * The 0x108-byte task that func_801AF4B4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[29];
} func_801AF788_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AFE4C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AFE1C_arg0;

void func_801AFAF4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AFED4_arg1;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ SVECTOR unk124;
        /** 0x12C */ u8 pad12C[0x134 - 0x12C];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13E - 0x136];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ u8 pad140[0x150 - 0x140];
        /** 0x150 */ s16 unk150;
        /** 0x152 */ s16 unk152;
        /** 0x154 */ s16 unk154;
    } parts;
} func_801AFED4_arg0;

static void func_801B05C8(SVECTOR *arg0);

static s32 func_801B1DF4(EffectEntity *entity);

void func_801B0B10(EffectEntity *entity);

void func_801B09E8(EffectEntity *entity);

void func_801B0990(EffectEntity *entity);

void func_801B0CD0(EffectEntity *entity);

void func_801B0BEC(EffectEntity *entity);

void func_801B0BC0(EffectEntity *entity);

void func_801B1DEC(EffectEntity *entity);

void func_801B1DC4(EffectEntity *entity);

void func_801B1D84(EffectEntity *entity);

void func_801B1D04(EffectEntity *entity);

void func_801B1CB0(EffectEntity *entity);

void func_801B1948(EffectEntity *entity);

static void func_801B18EC(EffectEntity *entity);

void func_801B18C0(EffectEntity *entity);

static void func_801B1864(EffectEntity *entity);

void func_801B1804(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AFA4C(EffectEntity *entity);

void func_801AFA04(EffectEntity *entity);

static void func_801AF9A8(EffectEntity *entity);

void func_801AF900(EffectEntity *entity);

void func_801AF8A0(EffectEntity *entity);

void func_801AF834(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

// The 0x108-byte task that func_801AF4B4 spawns: from 0x94 to 0x104 it is a pose buffer, which is an array of one in the
// type that every overlay's copy of func_801AF52C shares.
typedef union {
    func_801A745C_arg0 model;
    struct {
        /** 0x000 */ u8 pad0[0x1C];
        /** 0x01C */ SVECTOR unk1C;
        /** 0x024 */ u8 pad24[0x104 - 0x24];
        /** 0x104 */ BattleEffectSlot *unk104;
    } parts;
} func_801AF4B4_task;

// The 0x90-byte task of func_801B0CD8, where EffectEntity has padding from 0x82 to 0x8C.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B0BEC_task;

// The 0x40-byte task of func_801A2978, where EffectEntity has vectors.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801B1BDC_task;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801B00C4_scratch;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B0380_record;

extern u8 D_801B2458[];

extern s32 D_801B2700[];

extern func_801AFED4_arg1 D_801DB980;

extern s16 D_801DF234[];

extern u8 D_801DF244[];

extern func_800BB368_out D_801E0148;

extern u8 D_801E51F8[];

extern EffectPoseModel D_801E60E8;

void func_801B111C(func_801AFED4_arg0 *arg0);

void func_801B1200(func_801AFED4_arg0 *arg0);

void func_801B127C(func_801AFED4_arg0 *arg0);

void func_801B12D0(func_801AFED4_arg0 *arg0);

void func_801B131C(func_801AFED4_arg0 *arg0);

void func_801B1388(func_801AFED4_arg0 *arg0);

void func_801B13D8(func_801AFED4_arg0 *arg0);

void func_801B1434(func_801AFED4_arg0 *arg0);

void func_801B151C(func_801AFED4_arg0 *arg0);

void func_801B1578(func_801AFED4_arg0 *arg0);

func_801AF4B4_task *func_801AF4B4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AF4B4_task *task;

    task = effectSpawnTask(&D_801E51C8, arg1, sizeof(func_801AF4B4_task), arg0);
    task->model.unk74 = arg2;
    task->model.unk78 = arg3;
    task->model.unk80 = arg4;
    task->model.unk82 = arg5;
    return task;
}

s32 func_801AF52C(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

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
    req.unk48 = D_801DFBA8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801AE7C0, (EffectDrawRequest *)&req);
}

void func_801AF65C(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DFBA8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801AE7C0, (EffectDrawRequest *)&req);
}

void func_801AF788(EffectEntity *entity) {
    func_801AF788_arg0 *task = (func_801AF788_arg0 *)entity;
    func_801AE7C0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801DFBA8;
    effectPoseWalk(task->unk94, func_801AE7C0, (EffectDrawRequest *)&req);
}

void func_801AF7EC(func_801AF4B4_task *arg0) {
    func_800B3960(arg0->parts.unk104, FUNC_800B3960_UNK_F1, 0, &arg0->parts.unk1C);
    arg0->parts.unk1C.vz -= 256;
}

void func_801AF834(EffectEntity *entity) {
    func_801AF4B4_task *task = (func_801AF4B4_task *)entity;

    effectPoseInit(task->model.unk74, task->model.unk94, task->model.unk78);
    task->model.unk50.vx = task->model.unk50.vy = task->model.unk50.vz = ONE;
    task->model.unk86 = -0x100;
    func_801AF7EC(task);
    func_801AF52C(&task->model);
    entity->pc++;
}

void func_801AF8A0(EffectEntity *entity) {
    func_801AF7EC((func_801AF4B4_task *)entity);
    if (func_801A0344(2) != 0 || func_801AF52C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AF900(EffectEntity *entity) {
}

static s32 func_801AF908(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF834, func_801AF8A0, func_801AF900 };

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

static void func_801AF9A8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AFA04(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AFA4C(EffectEntity *entity) {
}

static s32 func_801AFA54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF9A8, func_801AFA04, func_801AFA4C };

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

void func_801AFAF4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801AFC68(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AFAF4(slot, arg0, arg1);
        }
    }
}

void func_801AFCEC(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AFAF4(slot, arg0, arg1);
        }
    }
}

void func_801AFD84(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AFAF4(slot, arg0, arg1);
        }
    }
}

void func_801AFE1C(func_801AFE1C_arg0 *arg0, s16 arg1) {
    func_801AFAF4(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AFE4C(func_801AFE4C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AFED4(func_801AFED4_arg0 *arg0, func_801AFED4_arg1 *arg1, u16 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectMesh *mesh = &arg0->parts.unkCC;
    D_800F05F0_Entry *entry = &arg0->parts.unkDC;

    slot->unk07C = -1;
    slot->unk078 = NULL;
    slot->unk060.unk001 = 0;
    slot->unk060.unk000 = 0;
    slot->flags |= BATTLE_SLOT_FLAG_UNK02;
    slot->unk060.mesh = slot->unk060.unk008 = mesh;
    slot->unk028.word = 0x808080;
    slot->unk02C.cv = D_800E3E80;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg1 + arg1->unk04);
    mesh->parts = (u32 *)((u8 *)arg1 + arg1->unk08);
    mesh->unk008 = (u8 *)arg1 + arg1->unk0C;
    mesh->unk00C.u = (u16 *)((u8 *)arg1 + arg1->unk10);
    arg0->parts.unk13E = 0x1000;
    slot->unk084 = (u8 *)entry; // unk084 is a byte pointer in the shared slot struct
    entry->unk2 = arg2;
    entry->unk30 = (u8 *)arg1 + arg1->unk10;
}

void func_801AFF94(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AFFC8(EffectEntity *entity) {
    func_801AFED4_arg0 *task = (func_801AFED4_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        entity->unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801B0064(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801B00C4(func_801AFED4_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801B00C4_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801B00C4_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, &slot->mtx, &scratch->unk0);
    func_800BD1B4(attachment, &scratch->unk0);
    scratch->unk20.unk04 = arg1;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_801DF93C;
    arg2 = func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * arg0->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * arg0->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = func_800BC060(slot, D_800FA5E8->unk4064, 16, arg2);
    }
    func_800B36B8(sizeof(func_801B00C4_scratch));
    return arg2;
}

static void func_801B0368(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B0380(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B0380_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B0380_record *)(entry->unk30 + entry->unk30[arg1]);
    uv = record->unk5[arg2];
    n = record->unk0;
    for (i = 0; i < 12; i++) {
        if ((entry->unk2 >> i) & 1) {
            if (--n == -1) {
                n = i;
                break;
            }
        }
    }
    x = 832 - (n / 2) * 64;
    y = (n & 1) * 128;
    rect.x = uv[0] + x;
    rect.y = uv[1] + y + 256;
    rect.w = record->unk3;
    rect.h = record->unk4;
    func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
}

#ifdef NON_MATCHING
void func_801B0490(EffectEntity *entity) {
    EffectEntityUnk110 *table = entity->unk110;

    if (table == NULL) {
        return;
    }
    if (entity->unk132 != 0) {
        if (--entity->unk132 > 0) {
            return;
        }
        entity->unk12C++;
    }
    entity->unk130 = table[entity->unk12C].unk0;
    entity->unk132 = table[entity->unk12C].unk2;
    if (entity->unk130 == 0xFF) {
        entity->unk110 = NULL;
        return;
    }
    if (entity->unk130 == 0xFE) {
        entity->unk12C = 0;
        entity->unk130 = table[0].unk0;
        entity->unk132 = table[entity->unk12C].unk2;
    }
    func_801B0380(&((func_801AFED4_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0490);
#endif

static void func_801B0570(EffectEntity *arg0, void *arg1, func_801AFED4_arg1 *arg2, u16 arg3) {
    func_801AFED4(effectSpawnTask(&D_801E4FA8, arg1, sizeof(func_801AFED4_arg0), arg0), arg2, arg3);
}

static void func_801B05C8(SVECTOR *arg0) {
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

static void func_801B0758(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B05C8(&pos);
}

void func_801B0790(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DB97C >= 63) {
            D_801DB97C = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DB97C < 0) {
            D_801DB97C = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DB97E += 0x100;
        if (D_801DB97E > ONE) {
            D_801DB97E = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DB97E -= 0x100;
        if (D_801DB97E < 0) {
            D_801DB97E = 0;
        }
    }
    func_801B0758(arg0, D_801DB97C, D_801DB97E);
}

void func_801B08A4(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B2454, sizeof(D_801B2454_Struct));
    func_800B3960(&D_800EF2D0[entity->unk02D], FUNC_800B3960_UNK_F1, 0, &D_801B2454->unk8);
    if (D_801B2454->unk8.vy > -768) {
        D_801B2454->unk8.vy = -768;
    }
    D_801B2454->unk0.vx = 0;
    D_801B2454->unk0.vy = 0;
    D_801B2454->unk0.vz = 0;
    delta.vx = D_801B2454->unk8.vx - D_801B2454->unk0.vx;
    delta.vz = D_801B2454->unk8.vz - D_801B2454->unk0.vz;
    D_801B2454->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801B0990(EffectEntity *entity) {
    func_801B0990_arg0 *task = (func_801B0990_arg0 *)entity;

    task->unk4C = D_801B2700;
    task->unk30.vx = task->unk30.vy = task->unk30.vz = ONE;
    task->unk44.vz = rand() & 0xFFF;
    entity->pc++;
}

void func_801B09E8(EffectEntity *entity) {
    func_801B0990_arg0 *task = (func_801B0990_arg0 *)entity;

    task->unk44.vz += 64;
    if (task->unk1C.vy >= 0) {
        task->unk1C.vy = 0;
    }
    if (task->unk24 >= 10) {
        task->unk30.vz -= 1024;
        if (task->unk30.vz <= 0) {
            task->unk30.vz = 16;
            task->flags |= EFFECT_FLAG_STOP;
            task->pc++;
        }
        task->unk30.vx = task->unk30.vy = task->unk30.vz;
    }
    task->unk74[0].vy += 128;
    task->unk74[0].vx -= task->unk74[0].vx / 16;
    task->unk74[0].vy -= task->unk74[0].vy / 16;
    task->unk74[0].vz -= task->unk74[0].vz / 16;
    task->unk1C.vx += task->unk74[0].vx / 16;
    task->unk1C.vy += task->unk74[0].vy / 16;
    task->unk1C.vz += task->unk74[0].vz / 16;
}

void func_801B0B10(EffectEntity *entity) {
}

static s32 func_801B0B18(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0990, func_801B09E8, func_801B0B10 };

    handlers[entity->pc](entity);
    func_801A5298((func_801B0990_arg0 *)entity);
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

void func_801B0BC0(EffectEntity *entity) {
    entity->unk04C = &D_801B25BC;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B0BEC(EffectEntity *entity) {
    func_801B0BEC_task *task = (func_801B0BEC_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B0CD0(EffectEntity *entity) {
}

static s32 func_801B0CD8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0BC0, func_801B0BEC, func_801B0CD0 };

    handlers[entity->pc](entity);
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

void func_801B0D80(func_801AFED4_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B0BEC_task *task;
    func_801B0990_arg0 *spark;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    s32 count;
    s32 i;

    count = 4;
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801E3848, func_801B0CD8, sizeof(func_801B0BEC_task), &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &task->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &task->unk1C);
            break;
        case 2:
            func_800B3960(slot, 28, 0, &task->unk1C);
            break;
        case 3:
            func_800B3960(slot, 29, 0, &task->unk1C);
            break;
        }
        task->unk1C.vx += (rand() & 0xFF) - 128;
        task->unk1C.vz += (rand() & 0xFF) - 128;
        task->unk1C.vy = 0;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, ((rand() & 0x3FF) - 512) & 0xFFF);
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = (rand() & 0xFFF) + 512;
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
    count = 2;
    for (i = 0; i < count; i++) {
        spark = effectSpawnTask(&D_801E4E38, func_801B0B18, 0x8C, &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &spark->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &spark->unk1C);
            break;
        case 2:
            func_800B3960(slot, 28, 0, &spark->unk1C);
            break;
        case 3:
            func_800B3960(slot, 29, 0, &spark->unk1C);
            break;
        }
        spark->unk1C.vy = 0;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, ((rand() & 0x1FF) - 256) & 0xFFF);
        effectMatrixRotX(&m, (rand() % 384 + 256) & 0xFFF);
        spark->unk74[0].vx = 0;
        spark->unk74[0].vy = 0;
        spark->unk74[0].vz = rand() % 2048 + 512;
        ApplyMatrixSV(&m, &spark->unk74[0], &spark->unk74[0]);
    }
}

void func_801B10A0(func_801AFED4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    arg0->parts.unk150 = D_801DF234[arg0->parts.unk154];
    if (arg0->parts.unk150 != ONE) {
        arg0->parts.unk154++;
    }
    slot->pos.vy = (D_801B2454->unk8.vy * arg0->parts.unk150) / 4096;
}

void func_801B111C(func_801AFED4_arg0 *arg0) {
    BattleEffectSlot *target = &D_800EF2D0[arg0->entity.unk02D];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    slot->pos = D_801B2454->unk8;
    slot->pos.vy = 0;
    slot->pos.vz += (target->unk026 * 125) >> 8;
    slot->pos.vz += 0x2400;
    arg0->parts.unk124.vz = -256;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801AFF94(&arg0->entity, 0);
    func_800C4764(D_801B2458, 0, 128);
    arg0->entity.pc++;
}

void func_801B1200(func_801AFED4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_801AFFC8(&arg0->entity);
    if (arg0->entity.unk136 >= 12) {
        func_801AF4B4(&arg0->entity, func_801AF908, &D_801E60E8, 0x70, 0, 0)->parts.unk104 = slot;
        arg0->entity.pc++;
    }
}

void func_801B127C(func_801AFED4_arg0 *arg0) {
    func_801AFFC8(&arg0->entity);
    if (arg0->entity.unk136 >= 24) {
        func_801AFF94(&arg0->entity, 1);
        arg0->entity.pc++;
    }
}

void func_801B12D0(func_801AFED4_arg0 *arg0) {
    if (func_801B0064(&arg0->entity) == 1) {
        func_801AFF94(&arg0->entity, 2);
        arg0->entity.pc++;
    }
}

void func_801B131C(func_801AFED4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_801B10A0(arg0);
    if (func_801B0064(&arg0->entity) == 1) {
        slot->pos.vz -= 512;
        func_801AFF94(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

void func_801B1388(func_801AFED4_arg0 *arg0) {
    func_801AFFC8(&arg0->entity);
    func_801B10A0(arg0);
    if (arg0->entity.unk136 >= 0) {
        arg0->entity.pc++;
    }
}

void func_801B13D8(func_801AFED4_arg0 *arg0) {
    func_801AFFC8(&arg0->entity);
    func_801B10A0(arg0);
    if (func_801A027C(2) != 0) {
        D_801B2454->unk48 = 1;
        arg0->entity.pc++;
    }
}

void func_801B1434(func_801AFED4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = &D_800EF2D0[arg0->entity.unk02D];

    func_801AFFC8(&arg0->entity);
    func_801B10A0(arg0);
    if (func_801A0344(2) != 0) {
        slot->pos.vz = D_801B2454->unk8.vz;
        slot->pos.vz -= (target->unk026 * 125) >> 8;
        arg0->parts.unk124.vz /= 2;
        arg0->parts.unk152 = 8;
        arg0->parts.unk134 = 15;
        arg0->entity.pc++;
    }
}

void func_801B151C(func_801AFED4_arg0 *arg0) {
    func_801AFFC8(&arg0->entity);
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B1578(func_801AFED4_arg0 *arg0) {
}

s32 func_801B1580(func_801AFED4_arg0 *arg0) {
    void (*handlers[10])(func_801AFED4_arg0 *) = {
        func_801B111C, func_801B1200, func_801B127C, func_801B12D0, func_801B131C,
        func_801B1388, func_801B13D8, func_801B1434, func_801B151C, func_801B1578
    };
    BattleEffectSlot *slot;
    BattleEffectSlot *posed;
    s32 next;

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vz += arg0->parts.unk124.vz;
    arg0->parts.unk124.vy += arg0->parts.unk152;
    slot->pos.vy += arg0->parts.unk124.vy;
    if (slot->pos.vy > 0) {
        slot->pos.vy = 0;
    }
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        next = func_801B00C4(arg0, &D_801E0148, (s32)g_effectPrimCursor);
        g_effectPrimCursor = (void *)next;
    }
    if (slot->unk060.unk00C.unk0.b == 0) {
        switch (slot->unk060.unk00C.unk6) {
        case 1:
            func_801B0D80(arg0, 2);
            break;
        case 2:
            func_801B0D80(arg0, 1);
            func_801B0D80(arg0, 3);
            break;
        case 4:
            func_801B0D80(arg0, 0);
            break;
        }
    } else if (slot->unk060.unk00C.unk0.b == 1) {
        switch (slot->unk060.unk00C.unk6) {
        case 1:
            func_801B0D80(arg0, 2);
            func_801B0D80(arg0, 1);
            break;
        case 2:
            func_801B0D80(arg0, 3);
            func_801B0D80(arg0, 0);
            break;
        }
    }
    D_800F1A30 = arg0->parts.unk30.mtx;
    posed = &arg0->parts.unk30;
    posed->mtx.t[0] = posed->pos.vx;
    posed->mtx.t[1] = posed->pos.vy;
    posed->mtx.t[2] = posed->pos.vz;
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801B1804(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (entity->unk024 >= 35) {
        entity->pos.vx = 0;
        tint = D_800EF738;
        for (i = 0; i < 4; i++) {
            tint->level = entity->pos.vx;
            tint->b = 0;
            tint->g = 0;
            tint->r = 0;
            tint++;
        }
        entity->pc++;
    }
}

static void func_801B1864(EffectEntity *entity) {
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

void func_801B18C0(EffectEntity *entity) {
    if (entity->unk024 >= 70) {
        entity->pc++;
    }
}

static void func_801B18EC(EffectEntity *entity) {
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

void func_801B1948(EffectEntity *entity) {
}

static s32 func_801B1950(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1804, func_801B1864, func_801B18C0,
                                  func_801B18EC, func_801B1948 };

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

void func_801B1A00(EffectEntity *entity) {
    func_800BB084(D_801E96AC);
    entity->pc++;
}

void func_801B1A40(EffectEntity *entity) {
    if (func_801A027C(1) != 0) {
        entity->pc++;
    }
}

void func_801B1A84(EffectEntity *entity) {
    if (func_801A0344(1) != 0) {
        entity->pc++;
    }
}

void func_801B1AC8(EffectEntity *entity) {
    if (func_801A0344(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1B14(EffectEntity *entity) {
}

s32 func_801B1B1C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1A00, func_801B1A40, func_801B1A84, func_801B1AC8, func_801B1B14 };

    func_801A02C0(entity);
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

void func_801B1BD4(EffectEntity *entity) {
}

void func_801B1BDC(EffectEntity *entity) {
    func_801B1BDC_task *task;

    switch (D_801B2454->unk40) {
    case 1:
        func_801AFED4(effectSpawnTask(&D_801E4FA8, func_801B1580, sizeof(func_801AFED4_arg0), entity), &D_801DB980, 3);
        break;
    case 2:
        task = effectSpawnTask(&D_801DF648, func_801A2978, sizeof(func_801B1BDC_task), entity);
        task->unk34 = D_801DF244;
        task->unk38 = 0;
        effectStartChildScript(entity, func_801AFA54, D_801E51F8, 0, 15, 0);
        break;
    }
}

void func_801B1CB0(EffectEntity *entity) {
    func_801B08A4(entity);
    effectSpawnTask(&D_801DF3B8, func_801B1B1C, 0x48, entity);
    entity->pc++;
}

void func_801B1D04(EffectEntity *entity) {
    if (D_801B2454->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B1D84(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B2454->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B1DC4(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B1DEC(EffectEntity *entity) {
}

static s32 func_801B1DF4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1CB0, func_801B1D04, func_801B1D84,
                                  func_801B1DC4, func_801B1DEC };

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

static void func_801B1EB4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B1EC8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B1EDC(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DF268;
        D_801DF268 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DF268;
        D_801DF268 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B1F4C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DFB98, func_801B1DF4, 0x58, entity);
    entity->pc++;
}

static void func_801B1FA4(EffectEntity *entity) {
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

static void func_801B2004(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2018(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B2040(EffectEntity *entity) {
    func_800B2FF8(D_801B2D54, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B2084(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B20AC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B20C8(EffectEntity *entity) {
}

s32 func_801B20D0(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B1EB4, func_801B1EC8, func_801B1EDC, func_801B1F4C, func_801B1FA4,
        func_801B2004, func_801B2018, func_801B2040, func_801B2084, func_801B20AC,
        func_801B20C8
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DF940;
        D_801DF93C = (s32)D_801DF948;
    } else {
        g_effectPrimCursor = D_801DF944;
        D_801DF93C = (s32)D_801DF94C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DFB98);
    entity->unk05E += func_800B2B68(&D_801DF3B8);
    entity->unk05E += func_800B2B68(&D_801E4FA8);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E3848);
    entity->unk05E += func_800B2B68(&D_801E4E38);
    entity->unk05E += func_800B2B68(&D_801E51C8);
    entity->unk05E += func_800B2B68(&D_801DF648);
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
