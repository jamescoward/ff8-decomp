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

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801B0380_record;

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
        /** 0x110 */ u8 pad110[0x13E - 0x110];
        /** 0x13E */ s16 unk13E;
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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF4B4);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF7EC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF834);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF8A0);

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
        arg0->unk7 = 255 - arg1 * 255 / 0x1000;
        arg0->unk7 /= 4;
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
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 0x1000;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 0x1000;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 0x1000;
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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFFC8);

s32 func_801B0064(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B00C4);

static void func_801B0368(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B0380(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B0380_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801B0380_record *)(offsets + offsets[arg1]);
        pair = record->unk5[arg2];
        page = record->unk0;
        for (i = 0; i < 12; i++) {
            if ((entry->unk2 >> i) & 1) {
                page--;
                if (page == -1) {
                    page = i;
                    break;
                }
            }
        }
        x = 832 - page / 2 * 64;
        y = (page & 1) * 128;
        rect.x = pair[0] + x;
        rect.y = pair[1] + y + 256;
        rect.w = record->unk3;
        rect.h = record->unk4;
        func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
    }
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0490);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0570);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0790);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B08A4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0990);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B09E8);

void func_801B0B10(EffectEntity *entity) {
}

static s32 func_801B0B18(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0990, func_801B09E8, func_801B0B10 };

    handlers[entity->pc](entity);
    func_801A5298(entity);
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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0BEC);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0D80);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B10A0);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B111C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1200);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B127C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B12D0);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B131C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1388);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B13D8);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1434);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B151C);

void func_801B1578(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1580);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1804);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1A00);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1AC8);

void func_801B1B14(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1B1C);

void func_801B1BD4(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1BDC);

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1EDC);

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

void func_801B20C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B20D0);
