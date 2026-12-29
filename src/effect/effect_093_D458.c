/**
 * @file effect_093_D458.c
 * @brief Angelo Recover
 */
#include "common.h"
#include "effect/effect_093_D458.h"
#include "effect.h"
#include "battle/bc_object10.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_093_B47C.h"
#include "character.h"
#include "effect/effect_093.h"
#include "effect/effect_093_C61C.h"
#include "effect/effect_093_1F10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "peripherals/gamepad.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object11.h"

void func_801AF0C4(EffectEntity *entity);

void func_801AF080(EffectEntity *entity);

void func_801AF020(EffectEntity *entity);

void func_801AEFDC(EffectEntity *entity);

void func_801AEF98(EffectEntity *entity);

void func_801AEF58(EffectEntity *entity);

static s32 func_801AF0CC(EffectEntity *entity);

void func_801AE8A8(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801ADE50_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801ADED8_arg1;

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
        /** 0x12C */ u8 pad12C[0x13E - 0x12C];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801ADED8_arg0; /* 0x140 */

static void func_801ADED8(func_801ADED8_arg0 *arg0, func_801ADED8_arg1 *arg1, u16 arg2);

static void func_801AE574(EffectEntity *arg0, void *arg1, func_801ADED8_arg1 *arg2, u16 arg3);

static void func_801AE5CC(SVECTOR *arg0);

static void func_801AE36C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2);

static s32 func_801AF384(EffectEntity *entity);

void func_801AF37C(EffectEntity *entity);

void func_801AF354(EffectEntity *entity);

void func_801AF314(EffectEntity *entity);

void func_801AF294(EffectEntity *entity);

void func_801AF240(EffectEntity *entity);

void func_801AEEA0(EffectEntity *entity);

static void func_801AEE44(EffectEntity *entity);

void func_801AEE18(EffectEntity *entity);

static void func_801AEDBC(EffectEntity *entity);

void func_801AED5C(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801ADA50(EffectEntity *entity);

void func_801ADA08(EffectEntity *entity);

static void func_801AD9AC(EffectEntity *entity);

void func_801AD904(EffectEntity *entity);

void func_801AD87C(EffectEntity *entity);

void func_801AD790(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801ADE20_arg0;

void func_801ADAF8(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1
#define EFFECT_BANK_SIZE 0x8000

// The 0x17C-byte task that func_801AD458 spawns: from 0x94 to 0x174 it is a pose buffer, which is an array of one in the
// type that every overlay's copy of func_801AD4D0 shares.
typedef union {
    EffectEntity entity;
    func_801A745C_arg0 model;
    struct {
        /** 0x000 */ u8 pad0[0x94];
        /** 0x094 */ s32 unk94[56];
        /** 0x174 */ SVECTOR unk174;
    } parts;
} func_801AD458_task;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AE0C8_scratch;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AE384_record;

extern func_800BB368_out D_801DDB78;

extern func_801ADED8_arg1 D_801D8B94;

extern EffectPoseModel D_801E1C60;

extern u8 D_801AF9C0[];

extern u8 D_801AFA60[];

extern u8 D_801DFA98[];

extern u8 D_801E2170[];

extern u8 D_801EA590[];

extern u8 D_801ED380[];

void func_801AEBC4(func_801ADED8_arg0 *arg0);

void func_801AEB70(func_801ADED8_arg0 *arg0);

void func_801AEABC(func_801ADED8_arg0 *arg0);

void func_801AEA64(func_801ADED8_arg0 *arg0);

void func_801AE984(func_801ADED8_arg0 *arg0);

EffectEntity *func_801AD458(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD458_task *task;

    task = effectSpawnTask(&D_801DFA68, arg1, sizeof(func_801AD458_task), arg0);
    task->model.unk74 = arg2;
    task->model.unk78 = arg3;
    task->model.unk80 = arg4;
    task->model.unk82 = arg5;
    return &task->entity;
}

s32 func_801AD4D0(func_801A745C_arg0 *arg0) {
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
    req.unk48 = (SVECTOR *)&D_801DD228;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801AC720, (EffectDrawRequest *)&req);
}

void func_801AD600(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = (SVECTOR *)&D_801DD228;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801AC720, (EffectDrawRequest *)&req);
}

void func_801AD72C(func_801AD458_task *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = arg0->entity.pos.vx;
    req.unk0.t[1] = arg0->entity.pos.vy;
    req.unk0.t[2] = arg0->entity.pos.vz;
    req.unk48 = (SVECTOR *)&D_801DD228;
    effectPoseWalk(arg0->model.unk94, func_801AC720, (EffectDrawRequest *)&req);
}

void func_801AD790(EffectEntity *entity) {
    func_801AD458_task *task = (func_801AD458_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectPoseInit(task->model.unk74, task->model.unk94, task->model.unk78);
    task->model.unk50.vx = task->model.unk50.vy = task->model.unk50.vz = ONE;
    task->model.unk86 = -0x100;
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->parts.unk174);
    entity->unk068 = (task->parts.unk174.vx - entity->pos.vx) / 8;
    entity->unk06C = (task->parts.unk174.vz - entity->pos.vz) / 8;
    entity->unk06A = -8;
    func_801AD4D0(&task->model);
    entity->pc++;
}

void func_801AD87C(EffectEntity *entity) {
    entity->unk06A += 13;
    entity->pos.vx += entity->unk068;
    entity->pos.vy += entity->unk06A;
    entity->pos.vz += entity->unk06C;
    if (func_801AD4D0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD904(EffectEntity *entity) {
}

static s32 func_801AD90C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD790, func_801AD87C, func_801AD904 };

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

static void func_801AD9AC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ADA08(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADA50(EffectEntity *entity) {
}

static s32 func_801ADA58(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD9AC, func_801ADA08, func_801ADA50 };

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

void func_801ADAF8(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801ADC6C(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801ADAF8(slot, arg0, arg1);
        }
    }
}

void func_801ADCF0(s16 arg0, s16 arg1) {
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
            func_801ADAF8(slot, arg0, arg1);
        }
    }
}

void func_801ADD88(s16 arg0, s16 arg1) {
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
            func_801ADAF8(slot, arg0, arg1);
        }
    }
}

void func_801ADE20(func_801ADE20_arg0 *arg0, s16 arg1) {
    func_801ADAF8(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801ADE50(func_801ADE50_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801ADED8(func_801ADED8_arg0 *arg0, func_801ADED8_arg1 *arg1, u16 arg2) {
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

void func_801ADF98(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801ADFCC(EffectEntity *entity) {
    func_801ADED8_arg0 *task = (func_801ADED8_arg0 *)entity;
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

s32 func_801AE068(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AE0C8(func_801ADED8_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AE0C8_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AE0C8_scratch));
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
    scratch->unk20.unk10 = D_801DD90C;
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
    func_800B36B8(sizeof(func_801AE0C8_scratch));
    return arg2;
}

static void func_801AE36C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AE384(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AE384_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AE384_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801AE494(EffectEntity *entity) {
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
    func_801AE384(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_D458", func_801AE494);
#endif

static void func_801AE574(EffectEntity *arg0, void *arg1, func_801ADED8_arg1 *arg2, u16 arg3) {
    func_801ADED8(effectSpawnTask(&D_801DF758, arg1, sizeof(func_801ADED8_arg0), arg0), arg2, arg3);
}

static void func_801AE5CC(SVECTOR *arg0) {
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

static void func_801AE75C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE5CC(&pos);
}

void func_801AE794(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D8B90 >= 63) {
            D_801D8B90 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8B90 < 0) {
            D_801D8B90 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8B92 += 0x100;
        if (D_801D8B92 > ONE) {
            D_801D8B92 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8B92 -= 0x100;
        if (D_801D8B92 < 0) {
            D_801D8B92 = 0;
        }
    }
    func_801AE75C(arg0, D_801D8B90, D_801D8B92);
}

void func_801AE8A8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF9BC, sizeof(D_801AF9BC_Struct));
    D_801AF9BC->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF9BC->unk0.vx = 0;
    D_801AF9BC->unk0.vy = 0;
    D_801AF9BC->unk0.vz = 0;
    delta.vx = D_801AF9BC->unk8.vx - D_801AF9BC->unk0.vx;
    delta.vz = D_801AF9BC->unk8.vz - D_801AF9BC->unk0.vz;
    D_801AF9BC->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801AE984(func_801ADED8_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_800B3960(&D_800EF2D0[arg0->entity.unk02D], FUNC_800B3960_UNK_F1, 0, &slot->pos);
    slot->pos.vy = 0;
    slot->pos.vx -= 1024;
    slot->pos.vz += 4608;
    arg0->parts.unk124.vz = -256;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801ADF98(&arg0->entity, 0);
    func_800C4764(D_801AF9C0, 0, 128);
    func_800C47CC((s32)D_801EA590, 128, 1, 127);
    arg0->entity.pc++;
}

void func_801AEA64(func_801ADED8_arg0 *arg0) {
    func_801ADFCC(&arg0->entity);
    if (arg0->entity.unk136 >= 16) {
        arg0->parts.unk124.vz = 0;
        func_801ADF98(&arg0->entity, 1);
        arg0->entity.pc++;
    }
}

void func_801AEABC(func_801ADED8_arg0 *arg0) {
    if (func_801AE068(&arg0->entity) == 1) {
        func_801ADF98(&arg0->entity, 2);
        arg0->parts.unk124.vz = 256;
        func_800C47CC((s32)D_801ED380, 128, 1, 127);
        arg0->entity.pc++;
    }
    if (arg0->entity.unk136 == 19) {
        BattleEffectSlot *slot = &arg0->parts.unk30;

        func_800B3960(slot, 24, 0, &func_801AD458(&arg0->entity, func_801AD90C, &D_801E1C60, 0xE0, 0, 0)->pos);
    }
}

void func_801AEB70(func_801ADED8_arg0 *arg0) {
    func_801ADFCC(&arg0->entity);
    if (arg0->entity.unk136 >= 16) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801AEBC4(func_801ADED8_arg0 *arg0) {
}

s32 func_801AEBCC(func_801ADED8_arg0 *arg0) {
    void (*handlers[5])(func_801ADED8_arg0 *) = { func_801AE984, func_801AEA64, func_801AEABC, func_801AEB70,
                                                func_801AEBC4 };
    BattleEffectSlot *slot;
    s32 next;

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vx += arg0->parts.unk124.vx;
    slot->pos.vy += arg0->parts.unk124.vy;
    slot->pos.vz += arg0->parts.unk124.vz;
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        next = func_801AE0C8(arg0, &D_801DDB78, (s32)g_effectPrimCursor);
        g_effectPrimCursor = (void *)next;
    }
    D_800F1A30 = slot->mtx;
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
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

void func_801AED5C(EffectEntity *entity) {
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

static void func_801AEDBC(EffectEntity *entity) {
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

void func_801AEE18(EffectEntity *entity) {
    if (entity->unk024 >= 70) {
        entity->pc++;
    }
}

static void func_801AEE44(EffectEntity *entity) {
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

void func_801AEEA0(EffectEntity *entity) {
}

static s32 func_801AEEA8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AED5C, func_801AEDBC, func_801AEE18,
                                  func_801AEE44, func_801AEEA0 };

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

void func_801AEF58(EffectEntity *entity) {
    func_800BB084(D_801E2170);
    entity->pc++;
}

void func_801AEF98(EffectEntity *entity) {
    if (func_801A027C(1) != 0) {
        entity->pc++;
    }
}

void func_801AEFDC(EffectEntity *entity) {
    if (func_801A0344(1) != 0) {
        entity->pc++;
    }
}

void func_801AF020(EffectEntity *entity) {
    if (D_801AF9BC->unk46 >= 44) {
        func_800C4764(D_801AFA60, 0, 128);
        entity->pc++;
    }
}

void func_801AF080(EffectEntity *entity) {
    if (D_801AF9BC->unk46 >= 75) {
        D_801AF9BC->unk48 = 1;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AF0C4(EffectEntity *entity) {
}

static s32 func_801AF0CC(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AEF58, func_801AEF98, func_801AEFDC, func_801AF020,
                                  func_801AF080, func_801AF0C4 };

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

void func_801AF18C(EffectEntity *entity) {
}

void func_801AF194(EffectEntity *entity) {
    if (D_801AF9BC->unk40 == 1) {
        func_801ADED8(effectSpawnTask(&D_801DF758, func_801AEBCC, sizeof(func_801ADED8_arg0), entity), &D_801D8B94, 3);
        effectStartChildScript(entity, func_801ADA58, D_801DFA98, 44, 30, 0);
        effectSpawnTask(&D_801DF338, func_801AEEA8, 0xB0, entity);
    }
}

void func_801AF240(EffectEntity *entity) {
    func_801AE8A8(entity);
    effectSpawnTask(&D_801DD388, func_801AF0CC, 0x48, entity);
    entity->pc++;
}

void func_801AF294(EffectEntity *entity) {
    if (D_801AF9BC->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF314(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF9BC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF354(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF37C(EffectEntity *entity) {
}

static s32 func_801AF384(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF240, func_801AF294, func_801AF314,
                                  func_801AF354, func_801AF37C };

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

static void func_801AF444(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF458(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF46C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DD238;
        D_801DD238 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DD238;
        D_801DD238 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF4DC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DDB68, func_801AF384, 0x58, entity);
    entity->pc++;
}

static void func_801AF534(EffectEntity *entity) {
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

static void func_801AF594(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF5A8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF5D0(EffectEntity *entity) {
    func_800B2FF8(D_801AFF68, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF614(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF63C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF658(EffectEntity *entity) {
}

s32 func_801AF660(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF444, func_801AF458, func_801AF46C, func_801AF4DC, func_801AF534,
        func_801AF594, func_801AF5A8, func_801AF5D0, func_801AF614, func_801AF63C,
        func_801AF658
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DD910;
        D_801DD90C = (s32)D_801DD918;
    } else {
        g_effectPrimCursor = D_801DD914;
        D_801DD90C = (s32)D_801DD91C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DDB68);
    entity->unk05E += func_800B2B68(&D_801DD388);
    entity->unk05E += func_800B2B68(&D_801DF758);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DF338);
    entity->unk05E += func_800B2B68(&D_801DF608);
    entity->unk05E += func_800B2B68(&D_801DFA68);
    entity->unk05E += func_800B2B68(&D_801DD618);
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
