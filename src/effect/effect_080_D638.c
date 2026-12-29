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
    /** 0x84 */ u8 pad84[0x94 - 0x84];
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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD970);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AD9E0);

void func_801ADA50(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADA58);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADB20);

void func_801ADBD0(EffectEntity *entity) {
    if (func_801AD6B0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADC18(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801ADC20);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AE7D0);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEBE4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEC8C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AED10);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AEFD4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF3E8);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF5C0);

static s32 func_801AF734(void) {

    D_801DA6A4 = (D_801DA6A4 * 128 - D_801DA6A4 - D_801DA6A4 - D_801DA6A4 + 14) & 0x7FFF;
    return D_801DA6A4;
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AF760);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFD3C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFD64);

void func_801AFF70(void) {
    func_801AF3E8();
    func_801AF760();
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801AFF98);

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

void func_801B0130(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0138);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0220);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0348);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0360);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0464);

static void func_801B04DC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0524(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B052C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0678);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0810);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0920);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0A50);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B0B5C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1644);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B188C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1A00);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1C04);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1D54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1DC0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1DF4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1F54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B1F88);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B200C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B21DC);

static void func_801B2230(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B224C(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2254);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B23EC);

void func_801B2444(EffectEntity *entity) {
    if (func_801A0350(1) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2488);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2690);

static void func_801B26F4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2710(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2718);

void func_801B27E8(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B27F0);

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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_D638", func_801B2B14);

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
