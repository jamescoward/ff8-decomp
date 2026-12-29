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
#include "effect/effect_092_6A28.h"
#include "effect/effect_092_1EF4.h"
#include "effect/lib/func_801A745C.h"

s32 func_801A9FA0(EffectEntity *entity);

static void func_801A8AC8(EffectEntity *entity);

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801A85A4_record;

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
        /** 0x110 */ u8 pad110[0x13E - 0x110];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801A80F8_arg0;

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
} func_801A8BA4_arg0;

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A7864);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A7B38);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A7B9C);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A81EC);

s32 func_801A8288(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A82E8);

static void func_801A858C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801A85A4(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801A85A4_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801A85A4_record *)(offsets + offsets[arg1]);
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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A86B4);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A8794);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A89B4);

static void func_801A8AC8(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A8BFC);

void func_801A8C74(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A8C7C);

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

void func_801A8E4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A8E54);

void func_801A8F98(EffectEntity *entity) {
    if (entity->unk024 >= 37) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A8FC4);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9340);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9494);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A960C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9710);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A98A8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A99B0);

void func_801A9AE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9AEC);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9C90);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9E8C);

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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9F54);

void func_801A9F98(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801A9FA0);

void func_801AA058(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801AA060);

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

void func_801AA48C(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_7864", func_801AA494);
