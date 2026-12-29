/**
 * @file effect_094_D458.c
 * @brief Angelo Reverse
 */
#include "common.h"
#include "effect/effect_094_D458.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_094_B47C.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_094.h"
#include "effect/effect_094_C61C.h"
#include "effect/effect_094_1F10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "psxsdk/libetc.h"

s32 func_801ADFCC(EffectEntity *entity);

s32 func_801AD4D0(func_801A745C_arg0 *arg0);

typedef union {
    EffectEntity entity;
    func_801A745C_arg0 model;
    struct {
        /** 0x000 */ u8 pad0[0x94];
        /** 0x094 */ s32 unk94[56];
        /** 0x174 */ SVECTOR unk174;
    } parts;
} func_801AD458_task;

extern u8 D_801E2BA0[];

s32 func_801AF0CC(EffectEntity *entity);

void func_801AE8A8(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AE384_record;

static void func_801AE75C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801ADE50_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801ADE20_arg0;

void func_801ADAF8(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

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
        /** 0x110 */ u8 pad110[0x13E - 0x110];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801ADED8_arg0;

static void func_801ADED8(func_801ADED8_arg0 *arg0, func_801ADED8_arg1 *arg1, u16 arg2);

static void func_801AE5CC(SVECTOR *arg0);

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

EffectEntity *func_801AD458(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD458_task *task;

    task = effectSpawnTask(&D_801DFA60, arg1, sizeof(func_801AD458_task), arg0);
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
    req.unk48 = (SVECTOR *)&D_801DD220;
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
    req.unk48 = (SVECTOR *)&D_801DD220;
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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AD72C);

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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AE0C8);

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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AE494);

static void func_801AE574(EffectEntity *arg0, void *arg1, func_801ADED8_arg1 *arg2, u16 arg3) {
    func_801ADED8(effectSpawnTask(&D_801DF750, arg1, sizeof(func_801ADED8_arg0), arg0), arg2, arg3);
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
        if (++D_801D8B88 >= 63) {
            D_801D8B88 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8B88 < 0) {
            D_801D8B88 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8B8A += 0x100;
        if (D_801D8B8A > ONE) {
            D_801D8B8A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8B8A -= 0x100;
        if (D_801D8B8A < 0) {
            D_801D8B8A = 0;
        }
    }
    func_801AE75C(arg0, D_801D8B88, D_801D8B8A);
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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AE984);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AEA64);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AEABC);

void func_801AEB70(func_801ADED8_arg0 *arg0) {
    func_801ADFCC(&arg0->entity);
    if (arg0->entity.unk136 >= 16) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801AEBC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AEBCC);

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
    func_800BB084(D_801E2BA0);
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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AF020);

void func_801AF080(EffectEntity *entity) {
    if (D_801AF9BC->unk46 >= 75) {
        D_801AF9BC->unk48 = 1;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AF0C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AF0CC);

void func_801AF18C(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AF194);

void func_801AF240(EffectEntity *entity) {
    func_801AE8A8(entity);
    effectSpawnTask(&D_801DD380, func_801AF0CC, 0x48, entity);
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

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AF46C);

static void func_801AF4DC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DDB60, func_801AF384, 0x58, entity);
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
    func_800B2FF8(D_801AFD60, &entity->unk060[2]);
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

void func_801AF658(void) {
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094_D458", func_801AF660);
