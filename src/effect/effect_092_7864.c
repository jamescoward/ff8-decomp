/**
 * @file effect_092_7864.c
 * @brief Angelo Search
 */
#include "common.h"
#include "effect/effect_092_7864.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_092.h"
#include "effect/lib/step.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/rotz.h"
#include "battle/bc_object15.h"
#include "battle/bc_object9.h"
#include "effect/lib/tint.h"
#include "battle/bc_object5.h"
#include "battle/bc_object12b.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_092_5124.h"
#include "effect/effect_092_6A28.h"
#include "effect/effect_092_1EF4.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "peripherals/gamepad.h"

s32 func_801A9FA0(EffectEntity *entity);

void func_801A8AC8(EffectEntity *entity);

s32 func_801A78DC(func_801A745C_arg0 *arg0);


typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801A8070_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801A8040_arg0;

void func_801A7D18(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801A80F8_arg1;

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
        /** 0x140 */ SVECTOR unk140;
        /** 0x148 */ SVECTOR unk148;
        /** 0x150 */ s16 unk150;
    } parts;
} func_801A80F8_arg0;

void func_801A8794(EffectEntity *arg0, void *arg1, func_801A80F8_arg1 *arg2, u16 arg3);
static void func_801A87EC(SVECTOR *arg0);

static s32 func_801AA200(EffectEntity *entity);

void func_801AA1F8(EffectEntity *entity);

void func_801AA1D0(EffectEntity *entity);

void func_801AA190(EffectEntity *entity);

void func_801AA110(EffectEntity *entity);

void func_801AA0BC(EffectEntity *entity);

void func_801A9DD4(EffectEntity *entity);

static void func_801A9D78(EffectEntity *entity);

void func_801A9D4C(EffectEntity *entity);

static void func_801A9CF0(EffectEntity *entity);

void func_801A9C90(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A9298(EffectEntity *entity);

void func_801A8FC4(EffectEntity *entity);

void func_801A8F98(EffectEntity *entity);

void func_801A7C70(EffectEntity *entity);

void func_801A7C28(EffectEntity *entity);

void func_801A7B9C(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

// The 0x17C-byte task that func_801A7864 spawns: from 0x94 to 0x174 it is a pose buffer, which is an array of one in the
// type that every overlay's copy of func_801A78DC shares.
typedef union {
    EffectEntity entity;
    func_801A745C_arg0 model;
    struct {
        /** 0x000 */ u8 pad0[0x94];
        /** 0x094 */ s32 unk94[56];
        /** 0x174 */ SVECTOR unk174;
    } parts;
} func_801A7864_task;

// The 0x90-byte task of func_801A8E54 and func_801A92A0, where EffectEntity has padding from 0x82 to 0x8C.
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
    /** 0x84 */ u8 pad84[0x88 - 0x84];
    /** 0x88 */ BattleEffectSlot *unk88;
    /** 0x8C */ u8 pad8C[0x90 - 0x8C];
} func_801A8E54_task;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A82E8_scratch;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801A85A4_record;

extern MATRIX *D_801D9338;

extern u8 *D_801D933C;

extern func_800BB368_out D_801D99A0;

extern func_801A80F8_arg1 D_801D37F8;

extern EffectPoseModel D_801DD4E0;

extern u8 D_801AA7A4[];

extern u8 D_801AA844[];

extern u8 D_801AA958[];

extern EffectMesh D_801DD4C0;

extern u8 D_801DD9F0[];

extern func_800B3B54_arg2 D_801E5E10;

extern u8 D_801E7B1C[];

extern u8 D_801EA90C[];

static void func_801A8BA4(func_801A8BA4_arg0 *arg0);

void func_801A8BFC(func_801A8BA4_arg0 *arg0);

void func_801A8C74(func_801A8BA4_arg0 *arg0);

static void func_801A8DD8(EffectEntity *entity);

static void func_801A8E04(EffectEntity *entity);

void func_801A8E4C(EffectEntity *entity);

static s32 func_801A92A0(EffectEntity *entity);

EffectEntity *func_801A7864(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A7864_task *task;

    task = effectSpawnTask(&D_801DD490, arg1, sizeof(func_801A7864_task), arg0);
    task->model.unk74 = arg2;
    task->model.unk78 = arg3;
    task->model.unk80 = arg4;
    task->model.unk82 = arg5;
    return &task->entity;
}

s32 func_801A78DC(func_801A745C_arg0 *arg0) {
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
    req.unk48 = (SVECTOR *)&D_801D9330;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801A6B2C, (EffectDrawRequest *)&req);
}

void func_801A7A0C(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = (SVECTOR *)&D_801D9330;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801A6B2C, (EffectDrawRequest *)&req);
}

void func_801A7B38(func_801A7864_task *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = arg0->entity.pos.vx;
    req.unk0.t[1] = arg0->entity.pos.vy;
    req.unk0.t[2] = arg0->entity.pos.vz;
    req.unk48 = (SVECTOR *)&D_801D9330;
    effectPoseWalk(arg0->model.unk94, func_801A6B2C, (EffectDrawRequest *)&req);
}

void func_801A7B9C(EffectEntity *entity) {
    func_801A7864_task *task = (func_801A7864_task *)entity;

    if (entity->unk024 >= 8) {
        effectPoseInit(task->model.unk74, task->model.unk94, task->model.unk78);
        task->model.unk50.vx = task->model.unk50.vy = task->model.unk50.vz = ONE;
        task->model.unk86 = -0x100;
        func_801A78DC(&task->model);
        func_800C4764(D_801AA958, 1, 128);
        entity->pc++;
    }
}

void func_801A7C28(EffectEntity *entity) {
    if (func_801A78DC((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7C70(EffectEntity *entity) {
}

static s32 func_801A7C78(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7B9C, func_801A7C28, func_801A7C70 };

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

void func_801A7D18(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801A7E8C(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A7D18(slot, arg0, arg1);
        }
    }
}

void func_801A7F10(s16 arg0, s16 arg1) {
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
            func_801A7D18(slot, arg0, arg1);
        }
    }
}

void func_801A7FA8(s16 arg0, s16 arg1) {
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
            func_801A7D18(slot, arg0, arg1);
        }
    }
}

void func_801A8040(func_801A8040_arg0 *arg0, s16 arg1) {
    func_801A7D18(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801A8070(func_801A8070_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801A80F8(func_801A80F8_arg0 *arg0, func_801A80F8_arg1 *arg1, u16 arg2) {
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

void func_801A81B8(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801A81EC(EffectEntity *entity) {
    func_801A80F8_arg0 *task = (func_801A80F8_arg0 *)entity;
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

s32 func_801A8288(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801A82E8(func_801A80F8_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801A82E8_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801A82E8_scratch));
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
    scratch->unk20.unk10 = D_801D9734;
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
    func_800B36B8(sizeof(func_801A82E8_scratch));
    return arg2;
}

static void func_801A858C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801A85A4(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801A85A4_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801A85A4_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801A86B4(EffectEntity *entity) {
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
    func_801A85A4(&((func_801A80F8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A86B4);
#endif

void func_801A8794(EffectEntity *arg0, void *arg1, func_801A80F8_arg1 *arg2, u16 arg3) {
    func_801A80F8(effectSpawnTask(&D_801DD180, arg1, sizeof(func_801A80F8_arg0), arg0), arg2, arg3);
}

static void func_801A87EC(SVECTOR *arg0) {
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

static void func_801A897C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801A87EC(&pos);
}

void func_801A89B4(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D37F4 >= 63) {
            D_801D37F4 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D37F4 < 0) {
            D_801D37F4 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D37F6 += 0x100;
        if (D_801D37F6 > ONE) {
            D_801D37F6 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D37F6 -= 0x100;
        if (D_801D37F6 < 0) {
            D_801D37F6 = 0;
        }
    }
    func_801A897C(arg0, D_801D37F4, D_801D37F6);
}

void func_801A8AC8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AA7A0, sizeof(D_801AA7A0_Struct));
    D_801AA7A0->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AA7A0->unk0.vx = 0;
    D_801AA7A0->unk0.vy = 0;
    D_801AA7A0->unk0.vz = 0;
    delta.vx = D_801AA7A0->unk8.vx - D_801AA7A0->unk0.vx;
    delta.vz = D_801AA7A0->unk8.vz - D_801AA7A0->unk0.vz;
    D_801AA7A0->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801A8BA4(func_801A8BA4_arg0 *arg0) {
    arg0->unk4C = D_801AAAF4;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x1000;
    arg0->unk44.vz = rand() & 0xFFF;
    arg0->pc++;
}

void func_801A8BFC(func_801A8BA4_arg0 *arg0) {
    arg0->unk44.vz += 64;
    if (arg0->unk1C.vy >= 0) {
        arg0->unk1C.vy = 0;
    }
    if (arg0->unk24 >= 10) {
        arg0->unk30.vz -= 1024;
        if (arg0->unk30.vz <= 0) {
            arg0->unk30.vz = 16;
            arg0->flags |= EFFECT_FLAG_STOP;
            arg0->pc++;
        }
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz;
    }
}

void func_801A8C74(func_801A8BA4_arg0 *arg0) {
}

s32 func_801A8C7C(func_801A8BA4_arg0 *arg0) {
    void (*handlers[3])(func_801A8BA4_arg0 *) = { func_801A8BA4, func_801A8BFC, func_801A8C74 };

    handlers[arg0->pc](arg0);
    arg0->unk74[0].vy += 128;
    arg0->unk74[0].vx -= arg0->unk74[0].vx / 16;
    arg0->unk74[0].vy -= arg0->unk74[0].vy / 16;
    arg0->unk74[0].vz -= arg0->unk74[0].vz / 16;
    arg0->unk1C.vx += arg0->unk74[0].vx / 16;
    arg0->unk1C.vy += arg0->unk74[0].vy / 16;
    arg0->unk1C.vz += arg0->unk74[0].vz / 16;
    func_801A527C(arg0);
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

static void func_801A8DD8(EffectEntity *entity) {
    entity->unk04C = &D_801AAA18;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

static void func_801A8E04(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A8E4C(EffectEntity *entity) {
}

s32 func_801A8E54(EffectEntity *entity) {
    func_801A8E54_task *task = (func_801A8E54_task *)entity;
    EffectHandler handlers[3] = { func_801A8DD8, func_801A8E04, func_801A8E4C };

    handlers[entity->pc](entity);
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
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

void func_801A8F98(EffectEntity *entity) {
    if (entity->unk024 >= 37) {
        entity->pc++;
    }
}

void func_801A8FC4(EffectEntity *entity) {
    BattleEffectSlot *slot = ((func_801A8E54_task *)entity)->unk88;
    func_801A8E54_task *task;
    func_801A8BA4_arg0 *spark;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    s32 i;

    for (i = 0; i < 2; i++) {
        task = effectSpawnTask(&D_801DBA20, func_801A8E54, sizeof(func_801A8E54_task), entity);
        if (i == 0) {
            func_800B3960(slot, 30, 0, &task->unk1C);
        } else {
            func_800B3960(slot, 33, 0, &task->unk1C);
        }
        task->unk1C.vx += (rand() & 0x7F) - 64;
        task->unk1C.vz += (rand() & 0x7F) - 64;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, ((rand() & 0x1FF) - 256) & 0xFFF);
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = rand() % 2560 + 512;
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
    for (i = 0; i < 2; i++) {
        spark = effectSpawnTask(&D_801DD010, func_801A8C7C, 0x8C, entity);
        if (i == 0) {
            func_800B3960(slot, 30, 0, &spark->unk1C);
        } else {
            func_800B3960(slot, 33, 0, &spark->unk1C);
        }
        spark->unk1C.vx += (rand() & 0x7F) - 64;
        spark->unk1C.vz += (rand() & 0x7F) - 64;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, ((rand() & 0x1FF) - 256) & 0xFFF);
        effectMatrixRotX(&m, (rand() % 384 + 256) & 0xFFF);
        spark->unk74[0].vx = 0;
        spark->unk74[0].vy = 0;
        spark->unk74[0].vz = rand() % 2048 + 512;
        ApplyMatrixSV(&m, &spark->unk74[0], &spark->unk74[0]);
    }
    if (entity->unk024 >= 50) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9298(EffectEntity *entity) {
}

static s32 func_801A92A0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8F98, func_801A8FC4, func_801A9298 };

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

void func_801A9340(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *target = &D_800EF2D0[arg0->entity.unk02D];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_800B3B54(target, &D_801DD4C0, &D_801E5E10);
    func_800C2AB0(target, 1);
    arg0->parts.unk148 = target->pos;
    arg0->parts.unk148.vy = 0;
    arg0->parts.unk148.vx -= 384;
    arg0->parts.unk148.vz -= 1536;
    arg0->parts.unk140 = arg0->parts.unk148;
    arg0->parts.unk140.vz += 4096;
    slot->pos = arg0->parts.unk140;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801A81B8(&arg0->entity, 0);
    func_800C4764(D_801AA7A4, 0, 128);
    func_800C47CC((s32)D_801E7B1C, 128, 1, 127);
    arg0->entity.pc++;
}

void func_801A9494(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801A8E54_task *task;

    func_801A81EC(&arg0->entity);
    arg0->parts.unk150 += 256;
    if (arg0->parts.unk150 >= ONE) {
        arg0->parts.unk150 = ONE;
        slot->pos = arg0->parts.unk148;
        func_801A81B8(&arg0->entity, 1);
        task = effectSpawnTask(&D_801DBA20, func_801A92A0, sizeof(func_801A8E54_task), &arg0->entity);
        task->unk1C = slot->pos;
        task->unk88 = slot;
        arg0->entity.pc++;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + ((arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk150) / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + ((arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk150) / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + ((arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk150) / 4096;
    }
}

void func_801A960C(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *target = &D_800EF2D0[arg0->entity.unk02D];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    if (arg0->entity.unk136 == 6) {
        func_800C4764(D_801AA844, 1, 128);
    }
    if (func_801A8288(&arg0->entity) == 1) {
        func_801A81B8(&arg0->entity, 2);
        arg0->parts.unk140 = slot->pos;
        arg0->parts.unk148 = target->pos;
        // The original loads this field here and never uses it.
        arg0->parts.unk148.vx = arg0->parts.unk148.vx;
        arg0->parts.unk148.vz -= 640;
        slot->facing = 160;
        arg0->parts.unk150 = 0;
        arg0->entity.pc++;
    }
}

void func_801A9710(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = &D_800EF2D0[arg0->entity.unk02D];

    func_801A81EC(&arg0->entity);
    arg0->parts.unk150 += 683;
    if (arg0->parts.unk150 >= ONE) {
        arg0->parts.unk150 = ONE;
        slot->pos = D_800EF2D0[arg0->entity.unk02D].pos;
        func_800C2AB0(target, 2);
        func_801A81B8(&arg0->entity, 3);
        slot->facing = 0;
        arg0->entity.pc++;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + ((arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk150) / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + ((arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk150) / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + ((arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk150) / 4096;
    }
}

void func_801A98A8(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectEntity *child;

    if (func_801A8288(&arg0->entity) == 1) {
        func_801A81B8(&arg0->entity, 4);
        func_800C47CC((s32)D_801EA90C, 128, 1, 127);
        arg0->parts.unk140 = slot->pos;
        arg0->parts.unk148 = arg0->parts.unk140;
        arg0->parts.unk150 = 0;
        arg0->parts.unk148.vz += 4096;
        arg0->entity.pc++;
    }
    if (arg0->entity.unk136 == 11) {
        child = func_801A7864(&arg0->entity, func_801A7C78, &D_801DD4E0, 0xE0, 0, 0);
        func_800B3960(&arg0->parts.unk30, 24, 0, &child->pos);
        child->pos.vy = 0;
    }
}

void func_801A99B0(func_801A80F8_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_801A81EC(&arg0->entity);
    arg0->parts.unk150 += 256;
    if (arg0->parts.unk150 >= ONE) {
        arg0->parts.unk150 = ONE;
        slot->pos = arg0->parts.unk148;
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + ((arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk150) / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + ((arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk150) / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + ((arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk150) / 4096;
    }
}

void func_801A9AE4(func_801A80F8_arg0 *arg0) {
}

s32 func_801A9AEC(func_801A80F8_arg0 *arg0) {
    void (*handlers[7])(func_801A80F8_arg0 *) = { func_801A9340, func_801A9494, func_801A960C, func_801A9710,
                                                func_801A98A8, func_801A99B0, func_801A9AE4 };
    BattleEffectSlot *slot;
    s32 next;

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vx += arg0->parts.unk124.vx;
    slot->pos.vy += arg0->parts.unk124.vy;
    slot->pos.vz += arg0->parts.unk124.vz;
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        next = func_801A82E8(arg0, &D_801D99A0, (s32)g_effectPrimCursor);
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

void func_801A9C90(EffectEntity *entity) {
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

static void func_801A9CF0(EffectEntity *entity) {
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

void func_801A9D4C(EffectEntity *entity) {
    if (entity->unk024 >= 70) {
        entity->pc++;
    }
}

static void func_801A9D78(EffectEntity *entity) {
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

void func_801A9DD4(EffectEntity *entity) {
}

static s32 func_801A9DDC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9C90, func_801A9CF0, func_801A9D4C,
                                  func_801A9D78, func_801A9DD4 };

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

void func_801A9E8C(EffectEntity *entity) {
    func_800BB084(D_801DD9F0);
    entity->pc++;
}

void func_801A9ECC(EffectEntity *entity) {
    if (func_801A0260(1) != 0) {
        entity->pc++;
    }
}

void func_801A9F10(EffectEntity *entity) {
    if (func_801A0328(1) != 0) {
        entity->pc++;
    }
}

void func_801A9F54(EffectEntity *entity) {
    if (D_801AA7A0->unk46 >= 155) {
        D_801AA7A0->unk48 = 1;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A9F98(EffectEntity *entity) {
}

s32 func_801A9FA0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9E8C, func_801A9ECC, func_801A9F10, func_801A9F54, func_801A9F98 };

    func_801A02A4(entity);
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

void func_801AA058(EffectEntity *entity) {
}

void func_801AA060(EffectEntity *entity) {
    if (D_801AA7A0->unk40 == 1) {
        func_801A80F8(effectSpawnTask(&D_801DD180, func_801A9AEC, sizeof(func_801A80F8_arg0), entity), &D_801D37F8, 3);
    }
}

void func_801AA0BC(EffectEntity *entity) {
    func_801A8AC8(entity);
    effectSpawnTask(&D_801D9490, func_801A9FA0, 0x48, entity);
    entity->pc++;
}

void func_801AA110(EffectEntity *entity) {
    if (D_801AA7A0->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AA190(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AA7A0->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AA1D0(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA1F8(EffectEntity *entity) {
}

static s32 func_801AA200(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AA0BC, func_801AA110, func_801AA190,
                                  func_801AA1D0, func_801AA1F8 };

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

static void func_801AA2C0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2D4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2E8(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801AA310(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9990, func_801AA200, 0x58, entity);
    entity->pc++;
}

static void func_801AA368(EffectEntity *entity) {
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

static void func_801AA3C8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA3DC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA404(EffectEntity *entity) {
    func_800B2FF8(D_801AADCC, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AA448(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AA470(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA48C(EffectEntity *entity) {
}

s32 func_801AA494(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AA2C0, func_801AA2D4, func_801AA2E8, func_801AA310, func_801AA368,
        func_801AA3C8, func_801AA3DC, func_801AA404, func_801AA448, func_801AA470,
        func_801AA48C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801D933C = (u8 *)view;
    D_801D9338 = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D9738;
        D_801D9734 = (s32)D_801D9740;
    } else {
        g_effectPrimCursor = D_801D973C;
        D_801D9734 = (s32)D_801D9744;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D9990);
    entity->unk05E += func_800B2B68(&D_801D9490);
    entity->unk05E += func_800B2B68(&D_801DD180);
    entity->unk05E += func_800B2B68(&D_801DBA20);
    entity->unk05E += func_800B2B68(&D_801DD010);
    entity->unk05E += func_800B2B68(&D_801DD490);
    entity->unk05E += func_800B2B68(&D_801D9720);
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
