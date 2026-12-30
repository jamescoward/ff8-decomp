/**
 * @file effect_080_D638.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "effect/effect_080_D638.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/effect_080_B658.h"
#include "effect/lib/step.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_080.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_080_C7FC.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "psxsdk/libetc.h"
#include "effect/lib/rot.h"
#include "effect/lib/render.h"
#include "effect/lib/aim.h"
#include "effect/lib/func_801A520C.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object12b.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

void func_801B2B14(EffectEntity *entity);

void func_801B2D9C(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801B2718(EffectEntity *entity);

void func_801AFF98(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AE6C0_record;

static void func_801AEA98(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x180-byte task that func_801AD638 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x84 */ s16 unk84;
    /** 0x86 */ u8 pad86[0x94 - 0x86];
    /** 0x94 */ s32 unk94[59];
} func_801AD638_task;

s32 func_801AD6B0(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AE18C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AE15C_arg0;

void func_801ADE34(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AE214_arg1;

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
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801AE214_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AE404_scratch;

s32 func_801AE404(func_801AE214_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_801AE214(func_801AE214_arg0 *arg0, func_801AE214_arg1 *arg1, u16 arg2);

extern s32 D_801DA6A4;

static void func_801AE908(SVECTOR *arg0);

static s32 func_801B2A40(EffectEntity *entity);

void func_801B0724(EffectEntity *entity);

void func_801B0678(EffectEntity *entity);

void func_801B2A38(EffectEntity *entity);

void func_801B2A10(EffectEntity *entity);

void func_801B29D0(EffectEntity *entity);

void func_801B2950(EffectEntity *entity);

void func_801B28FC(EffectEntity *entity);

void func_801B09A8(EffectEntity *entity);

static void func_801B094C(EffectEntity *entity);

void func_801B0920(EffectEntity *entity);

void func_801B0878(EffectEntity *entity);

void func_801B0810(EffectEntity *entity);

static void func_801B07C4(EffectEntity *entity);

void func_801B03BC(EffectEntity *entity);

void func_801B0360(EffectEntity *entity);

void func_801B0348(EffectEntity *entity);

void func_801ADD8C(EffectEntity *entity);

void func_801ADD44(EffectEntity *entity);

static void func_801ADCE8(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AF760(void);

void func_801AF3E8(void);

typedef struct D_801DA690_Entry {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ union {
        s32 word;
        s16 half[2];
    } unk10;
    /** 0x14 */ struct D_801DA690_Entry *unk14;
} D_801DA690_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ D_801DA690_Entry *unk0;
    /** 0x04 */ D_801DA690_Entry *unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ union {
        s32 word;
        s16 half[2];
    } unk28;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
} D_801DA694_Entry; /* 0x30 */

typedef struct {
    /** 0x0000 */ D_801DA690_Entry unk0[0x200];
    /** 0x3000 */ D_801DA694_Entry unk3000[0x40];
} D_801DA6A0_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ CVECTOR unk10;
} func_801AED10_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u8 pad8[0x4];
    /** 0x0C */ CVECTOR unkC[4];
    /** 0x1C */ CVECTOR unk1C[4];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ func_801AED10_arg0 unk30[0x20];
} func_801AEFD4_arg0; /* 0x2B0 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ EffectRenderPart *unk60;
    /** 0x64 */ BattleEffectSlot *unk64;
    /** 0x68 */ void **unk68;
    /** 0x6C */ void **unk6C;
    /** 0x70 */ SVECTOR unk70;
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ SVECTOR unk88;
    /** 0x90 */ SVECTOR unk90;
    /** 0x98 */ SVECTOR unk98;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ s16 unkA2;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
    /** 0xA8 */ s16 unkA8;
    /** 0xAA */ u8 padAA[0xB4 - 0xAA];
    /** 0xB4 */ SVECTOR unkB4;
    /** 0xBC */ u8 padBC[0xC0 - 0xBC];
    /** 0xC0 */ s16 unkC0;
    /** 0xC2 */ s16 unkC2;
} D_801E5078_Struct; /* 0xC4 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
} func_801B0B5C_vertex; /* 0x10 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24[4];
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ u8 pad3C[0x4C - 0x3C];
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ u8 pad64[0x78 - 0x64];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ u32 unk90;
    /** 0x94 */ u32 unk94;
    /** 0x98 */ u32 unk98;
    /** 0x9C */ u16 unk9C;
    /** 0x9E */ u16 unk9E;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ s16 unkA2;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
} func_801B0B5C_scratch; /* 0xA8 */

// The 0xA0-byte tasks of this file keep two s16s at 0x9C and 0x9E, where EffectEntity has an attachment.
typedef struct {
    /** 0x00 */ u8 pad0[0x5C];
    /** 0x5C */ SVECTOR unk5C[1];
    /** 0x64 */ u8 pad64[0x9C - 0x64];
    /** 0x9C */ s16 unk9C;
    /** 0x9E */ s16 unk9E;
} func_801B0138_task; /* 0xA0 */

extern u8 D_801B3168[];
extern u8 D_801B3338[];
extern BattleSpriteAnim D_801B34E4;
extern u8 D_801D568C[128][128];
extern s16 D_801D968C[];
extern u8 D_801DA68E;
extern D_801DA690_Entry *D_801DA690;
extern D_801DA694_Entry *D_801DA694;
extern s16 D_801DA698;
extern s16 D_801DA69A;
extern s16 D_801DA69C;
extern s16 D_801DA69E;
extern D_801DA6A0_Struct *D_801DA6A0;
extern s16 D_801DA6B8[];
extern EffectRenderPart D_801DEC38;
extern u8 D_801DEC68[];
extern D_801E5078_Struct D_801E5078;
extern u8 D_801E513C[];
extern u8 D_801EA594[];
extern u8 D_801EBB38[];
extern EffectPoseModel D_801F0004;
extern EffectPoseModel D_801F3004;
extern u8 D_801F5FB8[];

void func_801AFD3C(void);

void func_801AFD64(SVECTOR *arg0, SVECTOR *arg1, s16 arg2);

void func_801AD638(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD638_task *task;

    task = effectSpawnTask(&D_801DEC28, arg1, sizeof(func_801AD638_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801AD6B0(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801DB5E8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801AC900, (EffectDrawRequest *)&req);
}

void func_801AD7E0(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DB5E8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801AC900, (EffectDrawRequest *)&req);
}

void func_801AD90C(EffectEntity *entity) {
    func_801AD638_task *task = (func_801AD638_task *)entity;
    func_801AC900_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801DB5E8;
    effectPoseWalk(task->unk94, func_801AC900, (EffectDrawRequest *)&req);
}

void func_801AD970(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    effectPoseInit(((func_801AD638_task *)entity)->unk74, task->unk94, ((func_801AD638_task *)entity)->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_801A027C(entity, &entity->pos, ((func_801AD638_task *)entity)->unk84);
    task->unk88 = 0;
    func_801AD6B0(task);
    entity->pc++;
}

void func_801AD9E0(EffectEntity *entity) {
    D_801B3164->unk50++;
    func_801A027C(entity, &entity->pos, D_801B3164->unk50);
    if (func_801AD6B0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADA50(EffectEntity *entity) {
}

s32 func_801ADA58(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD970, func_801AD9E0, func_801ADA50 };

    handlers[entity->pc](entity);
    D_801B3164->unk10 = entity->pos;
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

void func_801ADB20(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    effectPoseInit(((func_801AD638_task *)entity)->unk74, task->unk94, ((func_801AD638_task *)entity)->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    entity->pos = slot->pos;
    task->unk88 = -0x400;
    func_801AD6B0(task);
    entity->pc++;
}

void func_801ADBD0(EffectEntity *entity) {
    if (func_801AD6B0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADC18(EffectEntity *entity) {
}

s32 func_801ADC20(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADB20, func_801ADBD0, func_801ADC18 };

    handlers[entity->pc](entity);
    D_801B3164->unk10 = entity->pos;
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

static void func_801ADCE8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ADD44(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD8C(EffectEntity *entity) {
}

static s32 func_801ADD94(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADCE8, func_801ADD44, func_801ADD8C };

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

void func_801ADE34(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801ADFA8(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801ADE34(slot, arg0, arg1);
        }
    }
}

void func_801AE02C(s16 arg0, s16 arg1) {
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
            func_801ADE34(slot, arg0, arg1);
        }
    }
}

void func_801AE0C4(s16 arg0, s16 arg1) {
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
            func_801ADE34(slot, arg0, arg1);
        }
    }
}

void func_801AE15C(func_801AE15C_arg0 *arg0, s16 arg1) {
    func_801ADE34(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AE18C(func_801AE18C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AE214(func_801AE214_arg0 *arg0, func_801AE214_arg1 *arg1, u16 arg2) {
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

void func_801AE2D4(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AE308(EffectEntity *entity) {
    func_801AE214_arg0 *task = (func_801AE214_arg0 *)entity;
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

s32 func_801AE3A4(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AE404(func_801AE214_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AE404_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AE404_scratch));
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
    scratch->unk20.unk10 = D_800FA4FC;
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
    func_800B36B8(sizeof(func_801AE404_scratch));
    return arg2;
}


static void func_801AE6A8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AE6C0(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AE6C0_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AE6C0_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801AE7D0(EffectEntity *entity) {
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
    func_801AE6C0(&((func_801AE214_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE7D0);
#endif

static void func_801AE8B0(EffectEntity *arg0, void *arg1, func_801AE214_arg1 *arg2, u16 arg3) {
    func_801AE214(effectSpawnTask(&D_801DE618, arg1, sizeof(func_801AE214_arg0), arg0), arg2, arg3);
}

static void func_801AE908(SVECTOR *arg0) {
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

static void func_801AEA98(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE908(&pos);
}

void func_801AEAD0(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D5688 >= 63) {
            D_801D5688 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D5688 < 0) {
            D_801D5688 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D568A += 0x100;
        if (D_801D568A > ONE) {
            D_801D568A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D568A -= 0x100;
        if (D_801D568A < 0) {
            D_801D568A = 0;
        }
    }
    func_801AEA98(arg0, D_801D5688, D_801D568A);
}

void func_801AEBE4(s16 arg0, s16 arg1, s16 arg2) {
    D_801DA690_Entry *point;
    D_801DA694_Entry *entry;
    s32 i;

    D_801DA698 = 15 - arg0;
    D_801DA69A = (1 << arg0) / 2;
    D_801DA69C = arg1;
    D_801DA69E = arg2;
    D_801DA68E = 0;
    // The match needs both counts to go down.
    for (i = 0x200, point = D_801DA690 = D_801DA6A0->unk0; i != 0; i--, point++) {
        point->unk0.pad = -1;
    }
    for (i = 0x40, entry = D_801DA694 = D_801DA6A0->unk3000; i != 0; i--, entry++) {
        entry->unk0 = NULL;
    }
}

static D_801DA690_Entry *func_801AEC8C(void) {
    D_801DA690_Entry *entry = D_801DA690;
    s32 i;

    if (entry->unk0.pad == -1) {
found:
        if (entry >= &D_801DA6A0->unk0[0x200 - 1]) {
            D_801DA690 = D_801DA6A0->unk0;
        } else {
            D_801DA690 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801DA6A0->unk0, i = 0x200; i != 0; i--, entry++) {
        if (entry->unk0.pad == -1) {
            goto found;
        }
    }
    return NULL;
}

static void func_801AED10(func_801AED10_arg0 *arg0, func_801AED10_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801D568C[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = arg1->unk0.pad / (arg0->unk0.vz + 0x80);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

#ifdef NON_MATCHING
void func_801AEFD4(func_801AEFD4_arg0 *arg0, D_801DA690_Entry *arg1, s32 arg2) {
    func_801AED10_arg0 *point = arg0->unk30;
    func_801AED10_arg0 *next;
    s32 angle = 0;
    s32 count = arg2;
    POLY_GT4 *poly;
    POLY_GT4 *poly2;
    s32 index;
    s32 t;
    s32 depth;
    s32 i;

    arg2 = 0x800 / count;
    do {
        gte_ldv0(&arg1->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0.vx);
        gte_stszotz((s32 *)&point->unk0.vz);
        point->unk0.pad = (arg1->unk0.pad * D_801D968C[angle]) >> 12;
        angle += arg2;
        index = arg1->unk10.half[0] >> 12;
        t = arg1->unk10.half[0] & 0xFFF;
        gte_lddp(0x1000 - t);
        gte_ldcv(&arg0->unk1C[index]);
        gte_gpf1();
        gte_lddp(t);
        gte_ldcv(&arg0->unk1C[index + 1]);
        gte_gpl1();
        gte_stcv(&point->unk10);
        point++;
        arg1 = arg1->unk14;
    } while (arg1 != NULL);
    func_801AED10(&arg0->unk30[0], &arg0->unk30[1], NULL, &arg0->unk4);
    // The original counts down.
    i = count - 2;
    point = &arg0->unk30[1];
    while (--i != -1) {
        next = point + 1;
        func_801AED10(point, next, &arg0->unk4, &arg0->unk4);
        point = next;
    }
    func_801AED10(point, NULL, &arg0->unk4, NULL);
    point = arg0->unk30;
    i = count - 1;
    while (--i != -1) {
        if (point[0].unk0.vz > 0 && point[1].unk0.vz > 0) {
            poly = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point[0].unk0.vx;
            *(s32 *)&poly->x1 = *(s32 *)&point[0].unk8;
            *(s32 *)&poly->u0 = 0x3E54F808;
            *(s16 *)&poly->u2 = -0x7F8;
            *(s32 *)&poly->u1 = 0xB9F838;
            *(s16 *)&poly->u3 = -0x7C8;
            *(s32 *)&poly->x2 = *(s32 *)&point[1].unk0.vx;
            *(s32 *)&poly->x3 = *(s32 *)&point[1].unk8;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = *(s32 *)&point[0].unk10;
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = *(s32 *)&point[1].unk10;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            depth = ((point[0].unk0.vz + point[1].unk0.vz) >> 3) + arg0->unk2C;
            if (depth < 0) {
                depth = 0;
            }
            addPrim(&arg0->unk0[depth], poly);
            poly2 = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly2 + 1);
            *(s32 *)&poly2->x0 = *(s32 *)&point[0].unk0.vx;
            *(s32 *)&poly2->x1 = *(s32 *)&point[0].unk8;
            *(s32 *)&poly2->u0 = 0x3E54F908;
            *(s16 *)&poly2->u2 = -0x6F8;
            *(s32 *)&poly2->u1 = 0xD9F938;
            *(s16 *)&poly2->u3 = -0x6C8;
            *(s32 *)&poly2->x2 = *(s32 *)&point[1].unk0.vx;
            *(s32 *)&poly2->x3 = *(s32 *)&point[1].unk8;
            *(s32 *)&poly2->r0 = *(s32 *)&poly2->r1 = *(s32 *)&point[0].unk10;
            *(s32 *)&poly2->r2 = *(s32 *)&poly2->r3 = *(s32 *)&point[1].unk10;
            setPolyGT4(poly2);
            setSemiTrans(poly2, 1);
            depth = ((point[0].unk0.vz + point[1].unk0.vz) >> 3) + arg0->unk2C;
            if (depth < 0) {
                depth = 0;
            }
            addPrim(&arg0->unk0[depth], poly2);
        }
        point++;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEFD4);
#endif

void func_801AF3E8(void) {
    D_801DA6A0_Struct *data = D_801DA6A0;
    func_801AEFD4_arg0 *work = func_800B3698(sizeof(func_801AEFD4_arg0));
    D_801DA694_Entry *entry;
    s32 i;
    s32 j;
    s32 k;

    *(s32 *)&work->unkC[2] = 0x40F0;
    *(s32 *)&work->unkC[3] = 0x80F0F0;
    entry = data->unk3000;
    *(s32 *)&work->unkC[1] = 0x80F0F0;
    work->unk0 = D_800FA5E8->ot;
    work->unk2C = D_801DA69E;
    *(s32 *)&work->unkC[0] = 0;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    // The original counts down.
    for (i = 0x40; i != 0; i--) {
        if (entry->unk0 != NULL && entry->unk2C >= 2) {
            if (entry->unk2E < ONE) {
                gte_lddp(entry->unk2E);
                j = 3;
                do {
                    gte_ldcv(&work->unkC[j]);
                    gte_gpf1();
                    gte_stcv(&work->unk1C[j]);
                } while (--j != -1);
            } else {
                k = 3;
                do {
                    *(s32 *)&work->unk1C[k] = *(s32 *)&work->unkC[k];
                } while (--k != -1);
            }
            func_801AEFD4(work, entry->unk0, entry->unk2C);
        }
        entry++;
    }
    func_800B36B8(sizeof(func_801AEFD4_arg0));
}

static D_801DA690_Entry *func_801AF5C0(D_801DA694_Entry *arg0) {
    D_801DA694_Entry *entry = D_801DA694;
    D_801DA690_Entry *point;
    s32 i;

    if (entry->unk0 == NULL) {
found:
        if (entry >= &D_801DA6A0->unk3000[0x3F]) {
            D_801DA694 = D_801DA6A0->unk3000;
        } else {
            D_801DA694 = entry + 1;
        }
        goto alloc;
    }
    // The match needs the count to go down.
    for (i = 0x40, entry = D_801DA6A0->unk3000; i != 0; i--, entry++) {
        if (entry->unk0 == NULL) {
            goto found;
        }
    }
    return NULL;

alloc:
    point = func_801AEC8C();
    if (point == NULL) {
        return NULL;
    }
    point->unk14 = NULL;
    *(s32 *)&point->unk0.vx = *(s32 *)&arg0->unk8.vx;
    *(s32 *)&point->unk0.vz = *(s32 *)&arg0->unk8.vz;
    *(s32 *)&point->unk8.vx = 0;
    *(s32 *)&point->unk8.vz = 0;
    point->unk10.word = arg0->unk28.word;
    entry->unk2C = 1;
    entry->unk0 = entry->unk4 = point;
    entry->unk28.word = arg0->unk28.word;
    *(s32 *)&entry->unk8.vx = *(s32 *)&arg0->unk8.vx;
    *(s32 *)&entry->unk8.vz = *(s32 *)&arg0->unk8.vz;
    *(s32 *)&entry->unk10.vx = *(s32 *)&arg0->unk10.vx;
    *(s32 *)&entry->unk10.vz = *(s32 *)&arg0->unk10.vz;
    *(s32 *)&entry->unk18.vx = *(s32 *)&arg0->unk18.vx;
    *(s32 *)&entry->unk18.vz = *(s32 *)&arg0->unk18.vz;
    *(s32 *)&entry->unk20.vx = *(s32 *)&arg0->unk20.vx;
    *(s32 *)&entry->unk20.vz = *(s32 *)&arg0->unk20.vz;
    D_801DA68E = 2;
    entry->unk2E = arg0->unk2E;
    return point;
}

static s32 func_801AF734(void) {

    D_801DA6A4 = (D_801DA6A4 * 128 - D_801DA6A4 - D_801DA6A4 - D_801DA6A4 + 14) & 0x7FFF;
    return D_801DA6A4;
}

void func_801AF760(void) {
    SVECTOR pos;
    SVECTOR unused; // The original leaves room for this on its stack.
    D_801DA694_Entry branch;
    D_801DA694_Entry *entry = D_801DA6A0->unk3000;
    D_801DA690_Entry *point;
    D_801DA690_Entry *split;
    s32 i;

    // The original counts down.
    for (i = 0x40; i != 0; entry++, i--) {
        if (entry->unk0 == NULL) {
            continue;
        }
        entry->unk2E -= 0x100;
        if (entry->unk2E <= 0) {
            D_801DA690 = point = entry->unk0;
            do {
                point->unk0.pad = -1;
                point = point->unk14;
            } while (point != NULL);
            goto release;
        }
        if (entry->unk10.pad < ONE) {
            entry->unk10.pad += entry->unk18.pad;
            entry->unk8.vx += entry->unk18.vx;
            entry->unk8.vy += entry->unk18.vy;
            entry->unk8.vz += entry->unk18.vz;
            entry->unk18.vx += (func_801AF734() >> D_801DA698) - D_801DA69A;
            entry->unk18.vy += (func_801AF734() >> D_801DA698) - D_801DA69A;
            entry->unk18.vz += (func_801AF734() >> D_801DA698) - D_801DA69A;
            if (func_801AF734() < D_801DA69C) {
                entry->unk8.vx += (func_801AF734() >> (D_801DA698 - 2)) - (D_801DA69A << 2);
                entry->unk8.vy += (func_801AF734() >> (D_801DA698 - 2)) - (D_801DA69A << 2);
                entry->unk8.vz += (func_801AF734() >> (D_801DA698 - 2)) - (D_801DA69A << 2);
            }
            if (entry->unk10.pad >= ONE) {
                entry->unk10.pad = ONE;
                pos = entry->unk10;
            } else {
                gte_lddp(ONE - entry->unk10.pad);
                gte_ldsv(&entry->unk8);
                gte_gpf1();
                gte_lddp(entry->unk10.pad);
                gte_ldsv(&entry->unk10);
                gte_gpl1();
                gte_stsv(&pos);
            }
            point = func_801AEC8C();
            if (point == NULL) {
                entry->unk10.pad = ONE;
                return;
            }
            point->unk14 = NULL;
            point->unk0 = pos;
            point->unk0.pad = entry->unk8.pad;
            point->unk10.word = entry->unk28.word;
            entry->unk4->unk14 = point;
            entry->unk4 = point;
            gte_lddp(D_801D968C[entry->unk10.pad >> 1]);
            gte_ldsv(&entry->unk20);
            gte_gpf1();
            entry->unk2C++;
            gte_stsv(&point->unk8);
            if (entry->unk10.pad < 0xC00 && func_801AF734() < entry->unk20.pad << 13) {
                branch.unk8 = pos;
                branch.unk8.pad = entry->unk8.pad;
                branch.unk10.vx = entry->unk10.vx;
                branch.unk10.vy = entry->unk10.vy;
                branch.unk10.vz = entry->unk10.vz;
                branch.unk10.pad = entry->unk10.pad;
                branch.unk18.vx = entry->unk18.vx + (func_801AF734() & 0x1FF) - 0x100;
                branch.unk18.vy = entry->unk18.vy + (func_801AF734() & 0x1FF) - 0x100;
                branch.unk18.vz = entry->unk18.vz + (func_801AF734() & 0x1FF) - 0x100;
                branch.unk18.pad = entry->unk18.pad;
                *(s32 *)&branch.unk20.vx = *(s32 *)&entry->unk20.vx;
                branch.unk20.vz = entry->unk20.vz;
                branch.unk20.pad = 0;
                *(s32 *)&branch.unk28 = *(s32 *)&entry->unk28;
                branch.unk2E = entry->unk2E;
                split = func_801AF5C0(&branch);
                if (split != NULL) {
                    split->unk8 = point->unk8;
                }
                entry->unk20.pad--;
            }
        }
        point = entry->unk0;
        do {
            point->unk10.half[0] += point->unk10.half[1];
            if (point->unk10.half[0] < 0) {
                point->unk10.half[0] = 0;
            }
            point->unk0.vx += point->unk8.vx;
            point->unk0.vy += point->unk8.vy;
            point->unk0.vz += point->unk8.vz;
            point = point->unk14;
        } while (point != NULL);
        while (1) {
            point = entry->unk0;
            if (point->unk10.half[0] > 0x400 || point->unk14->unk10.half[0] > 0x400) {
                break;
            }
            point->unk0.pad = -1;
            entry->unk0 = point->unk14;
            D_801DA690 = point;
            entry->unk2C--;
            if (entry->unk2C < 2) {
release:
                entry->unk0 = NULL;
                D_801DA694 = entry;
                break;
            }
        }
    }
}

void func_801AFD3C(void) {
    func_801AEBE4(5, 0, -32);
}

void func_801AFD64(SVECTOR *arg0, SVECTOR *arg1, s16 arg2) {
    D_801DA694_Entry trail;
    s32 angle;
    s32 x;
    s32 y;
    s32 radius;
    s32 spread;
    s32 i;

    if (arg2 <= 0) {
        arg2 = 1;
    }
    // The match needs the count to go down.
    for (i = 2, spread = 256; i != 0; i--) {
        angle = rand();
        radius = (rand() & 0x3FF) + 0x400;
        x = rcos(angle) * radius / 4096;
        y = rsin(angle) * radius / 4096;
        trail.unk8.vx = arg0->vx;
        trail.unk8.vy = arg0->vy;
        trail.unk8.vz = arg0->vz;
        trail.unk10.vx = arg1->vx;
        trail.unk10.vy = arg1->vy;
        trail.unk10.vz = arg1->vz;
        radius = rand() * spread >> 15;
        trail.unk8.pad = 3000;
        trail.unk18.vx = radius * x >> 12;
        trail.unk18.vy = 0;
        trail.unk18.vz = radius * y >> 12;
        trail.unk18.pad = 0x1000 / arg2;
        trail.unk20.vx = trail.unk20.vy = trail.unk20.vz = 0;
        trail.unk20.pad = 2;
        trail.unk10.pad = 0;
        trail.unk28.half[0] = 0x3000;
        trail.unk28.half[1] = -0x200;
        trail.unk20.vx = (rand() & 0xFF) - 0x80;
        trail.unk20.vy = (rand() & 0xFF) - 0x80;
        trail.unk20.vz = (rand() & 0xFF) - 0x80;
        trail.unk2E = ONE;
        func_801AF5C0(&trail);
    }
}

void func_801AFF70(void) {
    func_801AF3E8();
    func_801AF760();
}

void func_801AFF98(EffectEntity *entity) {
    BattleEffectSlot *target = &D_800EF2D0[entity->unk02D];
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    SVECTOR delta;

    effectZeroWords(D_801B3164, sizeof(D_801B3164_Struct));
    D_801B3164->unk1C = target;
    D_801B3164->unk8 = target->pos;
    D_801B3164->unk0 = slot->pos;
    delta.vx = D_801B3164->unk8.vx - D_801B3164->unk0.vx;
    delta.vz = D_801B3164->unk8.vz - D_801B3164->unk0.vz;
    D_801B3164->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
}

static void func_801B00BC(EffectEntity *entity) {
    entity->unk04C = &D_801B36E0;
    entity->unk056 = -0x80;
    entity->unk052 = 11;
    entity->pc++;
}

static void func_801B00E8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0130(EffectEntity *entity) {
}

s32 func_801B0138(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B00BC, func_801B00E8, func_801B0130 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 1; i++) {
        entity->pos = ((func_801B0138_task *)entity)->unk5C[i];
        func_801A5AD8(entity);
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

static void func_801B0220(EffectEntity *entity) {
    func_801B0138_task *task;
    s32 count;
    s32 i;
    s32 j;

    func_800B3960(&D_800EF2D0[entity->unk02D], FUNC_800B3960_UNK_F1, 0, &entity->pos);
    for (i = 0, count = 1; i < count; i++) {
        task = effectSpawnTask(&D_801DE1F8, func_801B0138, sizeof(func_801B0138_task), entity);
        for (j = 0; j < 1; j++) {
            task->unk5C[j] = entity->pos;
            task->unk5C[j].vx += (rand() & 0x7FF) - 0x400;
            task->unk5C[j].vy += (rand() & 0x7FF) - 0x400;
            task->unk5C[j].vz += (rand() & 0x1FF) - 0x100;
        }
    }
}

void func_801B0348(EffectEntity *entity) {
    ((func_801B0138_task *)entity)->unk9C = 38;
    entity->pc++;
}

void func_801B0360(EffectEntity *entity) {
    func_801B0138_task *task = (func_801B0138_task *)entity;

    func_801B0220(entity);
    task->unk9C--;
    if (task->unk9C <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B03BC(EffectEntity *entity) {
}

static s32 func_801B03C4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0348, func_801B0360, func_801B03BC };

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

void func_801B0464(EffectEntity *entity) {
    entity->unk04C = &D_801B34E4;
    entity->unk052 = 18;
    entity->unk040.vx = rand() & 0xFFF;
    entity->unk040.vy = rand() & 0xFFF;
    entity->unk040.vz = rand() & 0xFFF;
    ((func_801B0138_task *)entity)->unk9E = (rand() & 0xFF) + 0x180;
    entity->pc++;
}

static void func_801B04DC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0524(EffectEntity *entity) {
}

s32 func_801B052C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0464, func_801B04DC, func_801B0524 };
    MATRIX m;
    SVECTOR offset;
    SVECTOR turned;

    handlers[entity->pc](entity);
    entity->unk040.vy += 0x40;
    effectMatrixIdentity(&m);
    effectMatrixRotZ(&m, entity->unk040.vz);
    effectMatrixRotX(&m, entity->unk040.vx);
    effectMatrixRotY(&m, entity->unk040.vy);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = ((func_801B0138_task *)entity)->unk9E;
    ApplyMatrixSV(&m, &offset, &turned);
    entity->pos.vx = D_801B3164->unk10.vx + turned.vx;
    entity->pos.vy = D_801B3164->unk10.vy + turned.vy;
    entity->pos.vz = D_801B3164->unk10.vz + turned.vz;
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

void func_801B0678(EffectEntity *entity) {
    s32 count = 1;
    s32 i;

    if (entity->unk024 >= 120) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else if (!(entity->unk024 & 1)) {
        for (i = 0; i < count; i++) {
            effectSpawnTask(&D_801DE1F8, func_801B052C, sizeof(func_801B0138_task), entity);
        }
    }
}

void func_801B0724(EffectEntity *entity) {
}

static s32 func_801B072C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B0678, func_801B0724 };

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

static void func_801B07C4(EffectEntity *entity) {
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

void func_801B0810(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0xA0;
    if (entity->pos.vx >= 0xA00) {
        entity->pos.vx = 0xA00;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B0878(EffectEntity *entity) {
}

static s32 func_801B0880(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B07C4, func_801B0810, func_801B0878 };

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

void func_801B0920(EffectEntity *entity) {
    if (entity->unk024 >= 150) {
        entity->pos.vx = 0xA00;
        entity->pc++;
    }
}

static void func_801B094C(EffectEntity *entity) {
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

void func_801B09A8(EffectEntity *entity) {
}

static s32 func_801B09B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0920, func_801B094C, func_801B09A8 };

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

static void func_801B0A50(D_801E5078_Struct *arg0, void *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3, s32 arg4) {
    effectZeroWords(arg0, sizeof(D_801E5078_Struct));
    arg0->unk60 = arg2;
    arg0->unk64 = arg3;
    arg0->unk68 = (void **)&D_800FA5F0;
    arg0->unk6C = (void **)&D_800FA5F0;
    arg0->unkA8 = arg4;
    arg2->unk004 = arg1;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk018 = 320;
    arg2->unk01A = 0;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

s32 func_801B0AFC(s32 arg0) {
    s32 root;
    s32 last;

    if (arg0 > 0) {
        root = arg0;
        do {
            last = root;
            root = (arg0 / last + last) >> 1;
        } while (root < last);
        return root;
    }
    return 0;
}

static void func_801B0B5C(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E5078_Struct *arg3) {
    POLY_FT3 *ft3;
    func_801B0B5C_vertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    func_801B0B5C_scratch *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = arg0->parts;
    ft3 = *arg3->unk68;
    joints = arg0->skeleton->joints;
    vbuf = arg3->unk60->unk004;
    count = *parts++;
    slot = arg3->unk64;
    s = func_800B3698(sizeof(func_801B0B5C_scratch));

    s->unk9E = arg3->unkA0;
    s->unk9C = ONE - s->unk9E;
    s->unk5C = arg3->unk70;
    s->unkA0 = arg3->unkA2;
    s->unkA2 = arg3->unkA4;
    s->unkA4 = arg3->unkA6;
    s->unkA6 = arg3->unkC0;
    s->unk98 = slot->unk07C;
    s->unk90 = slot->unk028.word & EFFECT_PRIM_RGB;
    s->unk94 = s->unk90 | EFFECT_PRIM_CODE(0x2C);
    s->unk90 |= EFFECT_PRIM_CODE(0x24);
    s->unk0 = arg3->unk0;
    if (arg3->unk98.vx != 0) {
        effectMatrixRotX(&s->unk0, arg3->unk98.vx);
    }
    if (arg3->unk98.vz != 0) {
        effectMatrixRotZ(&s->unk0, arg3->unk98.vz);
    }
    if (arg3->unk98.vy != 0) {
        effectMatrixRotY(&s->unk0, arg3->unk98.vy);
    }
    gte_SetColorMatrix(&s->unk0);
    gte_SetRotMatrix(&arg3->unk40);
    gte_SetTransMatrix(&arg3->unk40);
    for (part = 0; part < count; part++) {
        func_801B0B5C_vertex *vb = vbuf;
        s16 *stream = (s16 *)((u8 *)arg0->parts + *parts++);
        s16 *start = stream;
        s32 groups;
        s32 n;
        s32 tris;
        s32 quads;
        s32 g;
        s32 v;
        MATRIX *joint;
        EffectMeshTri *tri;
        EffectMeshQuad *quad;
        POLY_FT3 *ft;
        u32 *screen;

        if (!((s->unk98 >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            joint = &joints[*stream++].mtx;
            gte_SetLightMatrix(joint);
            gte_ldbkdir(joint->t[0], joint->t[1], joint->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk4C.vx = *stream++;
                s->unk4C.vy = *stream++;
                s->unk4C.vz = *stream++;
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx -= s->unk5C.vx;
                s->unk4C.vy -= s->unk5C.vy;
                s->unk4C.vz -= s->unk5C.vz;
                s->unk54 = s->unk4C;
                VectorNormalSS(&s->unk4C, &s->unk4C);
                s->unk4C.vx = s->unk4C.vx * s->unkA0 / ONE;
                s->unk4C.vy = s->unk4C.vy * s->unkA2 / ONE;
                s->unk4C.vz = s->unk4C.vz * s->unkA4 / ONE;
                gte_lddp(s->unk9C);
                gte_ldsv(&s->unk54);
                gte_gpf1();
                gte_lddp(s->unk9E);
                gte_ldsv(&s->unk4C);
                gte_gpl1();
                gte_stsv(&s->unk4C);
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 2, 0, 3, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx += s->unk5C.vx;
                s->unk4C.vy += s->unk5C.vy;
                s->unk4C.vz += s->unk5C.vz;
                vb->unk0 = s->unk4C;
                vb++;
            }
        }
        // the posed points are projected in a second pass over the same list
        stream = start;
        vb = vbuf;
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            stream++;
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk34 = vb->unk0;
                stream += 3;
                gte_ldv0(&s->unk34);
                gte_rtps();
                gte_stsxy(&vb->unk8);
                gte_stsz(&vb->unkC);
                vb++;
            }
        }
        // the faces begin on a word boundary after the points
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->unk80 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            s->unk24[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->x0 = s->unk24[0];
                *(u32 *)&ft->x1 = screen[1];
                *(u32 *)&ft->x2 = screen[2];
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->unk90;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC) / 3 >> arg2;
                s->unk78 += s->unkA6;
                if (s->unk78 < 0) {
                    s->unk78 = 0;
                }
                addPrim(&arg1[s->unk78], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->unk80 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            s->unk24[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                s->unk8C = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                screen[3] = vb[s->unk8C].unk8;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->x0 = s->unk24[0];
                *(u32 *)&ft4->x1 = screen[1];
                *(u32 *)&ft4->x2 = screen[2];
                *(u32 *)&ft4->x3 = screen[3];
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->unk94;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft4, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC + vb[s->unk8C].unkC) >> (arg2 + 2);
                s->unk78 += s->unkA6;
                if (s->unk78 < 0) {
                    s->unk78 = 0;
                }
                addPrim(&arg1[s->unk78], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    *arg3->unk68 = ft3;
    func_800B36B8(sizeof(func_801B0B5C_scratch));
}

static void func_801B1644(D_801E5078_Struct *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkA8];

    arg0->unk20 = slot->mtx;
    func_800BC420(&slot->unk060);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk20, &arg0->unk40);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk20.t);
    gte_rt();
    gte_stlvnl(arg0->unk40.t);
    func_801B0B5C(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801B0B5C(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(&slot->unk060);
}

void func_801B188C(EffectEntity *entity, D_801E5078_Struct *arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    SVECTOR pos;
    MATRIX mtx;

    mtx = slot->mtx;
    pos = slot->pos;
    slot->pos.vx = 0;
    slot->pos.vy = 0;
    slot->pos.vz = 0;
    effectMatrixIdentity(&slot->mtx);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &arg1->unk70);
    arg1->unk70.vx -= slot->pos.vx;
    arg1->unk70.vy -= slot->pos.vy;
    arg1->unk70.vz -= slot->pos.vz;
    slot->mtx = mtx;
    slot->pos = pos;
}

static void func_801B1A00(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    MATRIX m;
    SVECTOR start;
    SVECTOR end;
    SVECTOR offset;
    s16 steps;

    if (entity->unk024 >= 80 && entity->unk024 < 151 && D_801DA6B8[(s16)(entity->unk024 - 82)] != 0) {
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, rand() & 0xFFF);
        effectMatrixRotX(&m, rand() & 0xFFF);
        start.vx = 0;
        start.vy = 0;
        start.vz = 0x200;
        ApplyMatrixSV(&m, &start, &start);
        start.vx += slot->pos.vx;
        start.vy += slot->pos.vy;
        start.vz += slot->pos.vz;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, rand() & 0xFFF);
        effectMatrixRotX(&m, rand() & 0xFFF);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = 0x100;
        ApplyMatrixSV(&m, &offset, &offset);
        steps = func_801A0308(D_801B3164->unk50);
        steps /= 512;
        func_801A027C(entity, &end, D_801B3164->unk50 + steps);
        end.vx += offset.vx;
        end.vy += offset.vy;
        end.vz += offset.vz;
        if (steps > 0) {
            func_801AFD64(&start, &end, steps);
        }
    }
}

void func_801B1C04(EffectEntity *entity) {
    BattleEffectSlot *target = &D_800EF2D0[entity->unk02D];
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    EffectDrawScript *script;

    func_801B0A50(&D_801E5078, D_801DEC68, &D_801DEC38, target, (s16)entity->unk02D);
    target->flags |= BATTLE_SLOT_FLAG_UNK04;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    target->flags |= BATTLE_SLOT_FLAG_UNK800;
    slot->flags |= BATTLE_SLOT_FLAG_UNK800;
    func_801AFD3C();
    script = effectStartChildScript(entity, func_801ADD94, D_801E513C, 0, 15, 4);
    *(SVECTOR *)&script->unk290 = slot->pos;
    func_800C4764(D_801B3168, 0, 0x80);
    entity->pc++;
}

void func_801B1D54(EffectEntity *entity) {
    if (func_801A0418(3) != 0) {
        func_801AD638(entity, func_801ADC20, &D_801F3004, 0xD8, 1, 0);
        ((func_801B0138_task *)entity)->unk9C = 2;
        entity->pc++;
    }
}

void func_801B1DC0(EffectEntity *entity) {
    func_801B0138_task *task = (func_801B0138_task *)entity;

    task->unk9C--;
    if (task->unk9C <= 0) {
        entity->pc++;
    }
}

void func_801B1DF4(EffectEntity *entity) {
    BattleEffectSlot *target;
    BattleEffectSlot *slot;
    EffectDrawScript *script;

    entity->flags |= EFFECT_FLAG_UNK08;
    target = &D_800EF2D0[entity->unk02D];
    slot = &D_800EF2D0[entity->unk02C];
    target->flags |= BATTLE_SLOT_FLAG_UNK04;
    func_801B188C(entity, &D_801E5078);
    D_801E5078.unkA2 = D_801E5078.unkA6 = D_801E5078.unkA4 = 0x200;
    effectMatrixIdentity(&D_801E5078.unk0);
    D_801E5078.unk78 = slot->pos;
    D_801E5078.unkC2 = ONE;
    D_801E5078.unkA0 = ONE;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    script = effectStartChildScript(entity, func_801ADD94, D_801EA594, 12, 15, 4);
    *(SVECTOR *)&script->unk290 = slot->pos;
    func_800C4764(D_801B3338, 0, 0x80);
    ((func_801B0138_task *)entity)->unk9C = 30;
    entity->pc++;
}

void func_801B1F54(EffectEntity *entity) {
    func_801B0138_task *task = (func_801B0138_task *)entity;

    task->unk9C--;
    if (task->unk9C <= 0) {
        entity->pc++;
    }
}

void func_801B1F88(EffectEntity *entity) {
    func_801B188C(entity, &D_801E5078);
    D_801E5078.unkA4 += 0x40;
    if (D_801E5078.unkA4 >= 0x500) {
        D_801E5078.unkA4 = 0x500;
        ((func_801B0138_task *)entity)->unk9C = 0;
        entity->pc++;
    }
    D_801E5078.unkA2 = D_801E5078.unkA6 = D_801E5078.unkA4;
}

void func_801B200C(EffectEntity *entity) {
    D_801E5078_Struct *state = &D_801E5078;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    BattleEffectSlot *target = &D_800EF2D0[entity->unk02D];
    EffectDrawScript *script;

    ((func_801B0138_task *)entity)->unk9C++;
    if (((func_801B0138_task *)entity)->unk9C < 46) {
        state->unk98.vx = (state->unk98.vx + 91) & 0xFFF;
    } else {
        state->unk98.vx = 0;
    }
    if (((func_801B0138_task *)entity)->unk9C == 45) {
        func_800C2AB0(target, 26);
        script = effectStartChildScript(entity, func_801ADD94, D_801EBB38, 14, 15, 4);
        *(SVECTOR *)&script->unk290 = slot->pos;
    }
    state->unkB4.vx = (rand() & 0xFF) - 0x80;
    state->unkB4.vz = (rand() & 0xFF) - 0x80;
    state->unkB4.vy = (rand() & 0xFF) - 0x80;
    func_801B188C(entity, state);
    state->unkA4 += 0x40;
    if (state->unkA4 >= 0x600) {
        state->unkA4 = 0x600;
    }
    state->unkA2 = state->unkA6 = state->unkA4;
    state->unkC2 -= 0x40;
    if (state->unkC2 <= 0) {
        state->unkC2 = 0;
        state->unkA0 = 0;
        state->unkB4.vx = 0;
        state->unkB4.vy = 0;
        state->unkB4.vz = 0;
        state->unk98.vx = 0;
        entity->pc++;
        return;
    }
    state->unkA0 = state->unkC2;
}

void func_801B21DC(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    entity->flags &= ~EFFECT_FLAG_UNK08;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    entity->pc++;
}

static void func_801B2230(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B224C(EffectEntity *entity) {
}

s32 func_801B2254(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_801B1C04, func_801B1D54, func_801B1DC0, func_801B1DF4, func_801B1F54,
        func_801B1F88, func_801B200C, func_801B21DC, func_801B2230, func_801B224C
    };
    D_801E5078_Struct *state = &D_801E5078;
    BattleEffectSlot *slots = D_800EF2D0;
    BattleEffectSlot *slot = &slots[entity->unk02D];

    handlers[entity->pc](entity);
    func_801AFF70();
    if (entity->flags & EFFECT_FLAG_UNK08) {
        slot->pos.vx = state->unk78.vx - state->unk70.vx + state->unkB4.vx;
        slot->mtx.t[0] = slot->pos.vx;
        slot->pos.vy = state->unk78.vy - state->unk70.vy + state->unkB4.vy;
        slot->mtx.t[1] = slot->pos.vy;
        slot->pos.vz = state->unk78.vz - state->unk70.vz + state->unkB4.vz;
        slot->mtx.t[2] = slot->pos.vz;
        func_801B1644(state);
    }
    func_801B1A00(entity);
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

void func_801B23EC(EffectEntity *entity) {
    D_801B3164->unk52 = startVibration(D_801F5FB8, 1, 0x80);
    entity->pc++;
}

void func_801B2444(EffectEntity *entity) {
    if (func_801A0350(1) != 0) {
        entity->pc++;
    }
}

void func_801B2488(EffectEntity *entity) {
    if (func_801A0418(1) != 0) {
        func_801A0654();
        entity->pc++;
    }
}

static void func_801B24D4(EffectEntity *entity) {
    if (D_801B3164->unk46 >= 45) {
        entity->pc++;
    }
}

void func_801B250C(EffectEntity *entity) {
    if (func_801A0350(2) != 0) {
        entity->pc++;
    }
}

void func_801B2550(EffectEntity *entity) {
    if (func_801A0418(2) != 0) {
        entity->pc++;
    }
}

static void func_801B2594(EffectEntity *entity) {
    if (D_801B3164->unk46 >= 118) {
        entity->pc++;
    }
}

void func_801B25CC(EffectEntity *entity) {
    if (func_801A0350(3) != 0) {
        entity->pc++;
    }
}

void func_801B2610(EffectEntity *entity) {
    if (func_801A0418(3) != 0) {
        entity->pc++;
    }
}

void func_801B2654(EffectEntity *entity) {
    if (D_801B3164->unk46 >= 160) {
        D_801B3164->unk48 = 1;
        entity->pc++;
    }
}

void func_801B2690(EffectEntity *entity) {
    if (func_801A0350(4) != 0) {
        func_801A06B4();
        stopVibration(D_801B3164->unk52);
        entity->pc++;
    }
}

static void func_801B26F4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2710(EffectEntity *entity) {
}

s32 func_801B2718(EffectEntity *entity) {
    EffectHandler handlers[13] = {
        func_801B23EC, func_801B2444, func_801B2488, func_801B24D4, func_801B250C, func_801B2550, func_801B2594,
        func_801B25CC, func_801B2610, func_801B2654, func_801B2690, func_801B26F4, func_801B2710
    };

    func_801A0394(entity);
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

void func_801B27E8(EffectEntity *entity) {
}

void func_801B27F0(EffectEntity *entity) {
    switch (D_801B3164->unk40) {
    case 1:
        effectSpawnTask(&D_801DE1F8, func_801B2254, sizeof(func_801B0138_task), entity);
        effectSpawnTask(&D_801DE1F8, func_801B0880, sizeof(func_801B0138_task), entity);
        break;
    case 2:
        func_801AD638(entity, func_801ADA58, &D_801F0004, 0xC4, 0, 1);
        effectSpawnTask(&D_801DE1F8, func_801B072C, sizeof(func_801B0138_task), entity);
        break;
    case 3:
        effectSpawnTask(&D_801DE1F8, func_801B03C4, sizeof(func_801B0138_task), entity);
        effectSpawnTask(&D_801DE1F8, func_801B09B0, sizeof(func_801B0138_task), entity);
        break;
    }
}

void func_801B28FC(EffectEntity *entity) {
    func_801AFF98(entity);
    effectSpawnTask(&D_801DA8B8, func_801B2718, 0x48, entity);
    entity->pc++;
}

void func_801B2950(EffectEntity *entity) {
    if (D_801B3164->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B29D0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B3164->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B2A10(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2A38(EffectEntity *entity) {
}

static s32 func_801B2A40(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B28FC, func_801B2950, func_801B29D0,
                                  func_801B2A10, func_801B2A38 };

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

static void func_801B2B00(EffectEntity *entity) {
    entity->pc++;
}

void func_801B2B14(EffectEntity *entity) {
    BattleEffectSlot *target = &D_800EF2D0[entity->unk02D];
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    slot->pos = target->pos;
    slot->pos.vy -= 1768;
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    entity->pc++;
}

static void func_801B2BAC(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DA768;
        D_801DA768 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DA768;
        D_801DA768 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B2C20(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DB5D8, func_801B2A40, 0x58, entity);
    entity->pc++;
}

static void func_801B2C78(EffectEntity *entity) {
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

static void func_801B2CD8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2CEC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B2D14(EffectEntity *entity) {
    func_800B2FF8(D_801B3ABC, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B2D58(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B2D80(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2D9C(EffectEntity *entity) {
}

s32 func_801B2DA4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B2B00, func_801B2B14, func_801B2BAC, func_801B2C20, func_801B2C78,
        func_801B2CD8, func_801B2CEC, func_801B2D14, func_801B2D58, func_801B2D80,
        func_801B2D9C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DB380;
        D_801DB37C = (s32)D_801DB388;
    } else {
        g_effectPrimCursor = D_801DB384;
        D_801DB37C = (s32)D_801DB38C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DB5D8);
    entity->unk05E += func_800B2B68(&D_801DA8B8);
    entity->unk05E += func_800B2B68(&D_801DE618);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DEC28);
    entity->unk05E += func_800B2B68(&D_801DE1F8);
    entity->unk05E += func_800B2B68(&D_801DE4C8);
    entity->unk05E += func_800B2B68(&D_801DAB48);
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
