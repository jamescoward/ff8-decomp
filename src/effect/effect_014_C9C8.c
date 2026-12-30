/**
 * @file effect_014_C9C8.c
 * @brief Death/Death Stone
 */
#include "common.h"
#include "effect/effect_014_C9C8.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/effect_014_BA54.h"
#include "effect/effect_014.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"
#include "character.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/effect_014_1EF4.h"
#include "effect/lib/tables.h"
#include "effect/lib/particle.h"
#include "effect/lib/rotz.h"
#include "effect/lib/vector.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

s32 func_801AF684(EffectEntity *entity);

void func_801AD8C4(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801ACE6C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801ACE3C_arg0;

void func_801ACB14(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801ACEF4_arg1;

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
        /** 0x124 */ u8 pad124[0x13A - 0x124];
        /** 0x13A */ s16 unk13A;
        /** 0x13C */ s16 unk13C;
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801ACEF4_arg0;

static void func_801ACEF4(func_801ACEF4_arg0 *arg0, func_801ACEF4_arg1 *arg1, u16 arg2);

void func_801AD5E8(SVECTOR *arg0);

static s32 func_801AF88C(EffectEntity *entity);

void func_801AF884(EffectEntity *entity);

void func_801AF85C(EffectEntity *entity);

void func_801AF81C(EffectEntity *entity);

void func_801AF79C(EffectEntity *entity);

void func_801AF748(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AE41C(EffectEntity *entity);

void func_801ADFFC(EffectEntity *entity);

void func_801ADF94(EffectEntity *entity);

void func_801ADC3C(EffectEntity *entity);

void func_801ADBE0(EffectEntity *entity);

void func_801ADBB8(EffectEntity *entity);

void func_801ADB10(EffectEntity *entity);

void func_801ADAA8(EffectEntity *entity);

void func_801ADA48(EffectEntity *entity);

void func_801ACA6C(EffectEntity *entity);

void func_801ACA24(EffectEntity *entity);

void func_801AC9C8(EffectEntity *entity);

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1
typedef struct {
    /** 0x000 */ func_801A5718_arg0 unk0;
    /** 0x054 */ MATRIX unk54[4];
    /** 0x0D4 */ SVECTOR unkD4[4];
    /** 0x0F4 */ SVECTOR unkF4[4];
    /** 0x114 */ u8 pad114[0x118 - 0x114];
} func_801ADD60_arg0; /* 0x118 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AD0E4_work; /* 0x4C */

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801AD3A0_record;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
} D_801E59BC_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
} D_801DDFC8_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x28];
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ u8 pad30[0x38 - 0x30];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u32 unk58;
} func_801AE564_work; /* 0x5C */

#define FUNC_801AE564_MASK_FFF 0xFFF

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ s32 unk8;
    /** 0xC */ s32 unkC;
} func_801AE564_triangle; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801AE564_quad; /* 0x14 */

extern s16 D_801D9F78;
extern s16 D_801D9F7A;
extern func_801ACEF4_arg1 D_801D9F7C;
extern s16 D_801DDF48[];
extern s16 D_801DDF68[];
extern s16 D_801DDF88[];
extern s16 D_801DDFA8[];
extern func_800BB368_out D_801DF12C[];
extern D_801E59BC_Struct D_801E59BC;
extern SVECTOR D_801E3A7C[];
extern EffectRenderPart D_801E3A4C;
extern D_801DDFC8_Struct *D_801DDFC8;
extern u8 D_801AFEBC[];
extern u8 D_801AFFA8[];
extern u8 D_801E5A40[];
extern u8 D_801EA434[];
extern u8 D_801ECA20[];
extern u8 D_801F4E40[];

void func_801AE4C4(D_801E59BC_Struct *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3);
void func_801AF000(EffectEntity *entity);
void func_801AF150(EffectEntity *entity);
void func_801AF1E0(EffectEntity *entity);
void func_801AF340(EffectEntity *entity);
void func_801AF3C4(EffectEntity *entity);
void func_801AF440(EffectEntity *entity);
void func_801AF580(EffectEntity *entity);
void func_801AF5E4(EffectEntity *entity);
static void func_801AF660(EffectEntity *entity);
void func_801AF67C(EffectEntity *entity);
void func_801AF974(EffectEntity *entity);
void func_801ADCE4(EffectEntity *entity);
void func_801ADD24(EffectEntity *entity);
void func_801ADD58(EffectEntity *entity);
s32 func_801ADD60(func_801ADD60_arg0 *arg0);
static s32 func_801AE424(EffectEntity *entity);
void func_801AEE0C(EffectEntity *entity);
void func_801AEE60(EffectEntity *entity);
void func_801AEF20(EffectEntity *entity);

void func_801AC9C8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801ACA24(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACA6C(EffectEntity *entity) {
}

static s32 func_801ACA74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC9C8, func_801ACA24, func_801ACA6C };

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

void func_801ACB14(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801ACC88(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801ACB14(slot, arg0, arg1);
        }
    }
}

void func_801ACD0C(s16 arg0, s16 arg1) {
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
            func_801ACB14(slot, arg0, arg1);
        }
    }
}

void func_801ACDA4(s16 arg0, s16 arg1) {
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
            func_801ACB14(slot, arg0, arg1);
        }
    }
}

void func_801ACE3C(func_801ACE3C_arg0 *arg0, s16 arg1) {
    func_801ACB14(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801ACE6C(func_801ACE6C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801ACEF4(func_801ACEF4_arg0 *arg0, func_801ACEF4_arg1 *arg1, u16 arg2) {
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

void func_801ACFB4(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801ACFE8(func_801ACEF4_arg0 *arg0) {
    // The match needs the slot's address as the base, so this doesn't go through entity.unk090.
    BattleEffectSlot *slot = &arg0->parts.unk30;
    s32 result = 0;

    arg0->entity.unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        arg0->entity.unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801AD084(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

static void *func_801AD0E4(func_801ACEF4_arg0 *arg0, func_800BB368_out *arg1, void *arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    MATRIX *mtx;
    struct EffectAttachment *attachment;
    func_801AD0E4_work *work;
    SVECTOR centre;

    work = func_800B3698(sizeof(func_801AD0E4_work));
    attachment = &arg0->parts.unk30.unk060;
    mtx = &arg0->parts.unk30.mtx;
    RotMatrixYXZ((SVECTOR *)&arg0->parts.unk30.unkC, mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk18 = 320;
    work->unk20.unk04 = arg1;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk1C.word = slot->unk028.word;
    work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = slot->unk7;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = slot->unk07C;
    work->unk20.unk10 = D_801DEEC0;
    arg2 = (void *)func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, (s32)arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + (slot->unk034 - centre.vx) * arg0->parts.unk13E / ONE;
        slot->unk03A = centre.vx + (slot->unk03A - centre.vx) * arg0->parts.unk13E / ONE;
        slot->unk038 = centre.vz + (slot->unk038 - centre.vz) * arg0->parts.unk13E / ONE;
        slot->unk03E = centre.vz + (slot->unk03E - centre.vz) * arg0->parts.unk13E / ONE;
    }
    if (!(slot->flags & 0x20)) {
        arg2 = (void *)func_800BC060(slot, &D_800FA5E8->ot[4104], 16, (s32)arg2);
    }
    func_800B36B8(sizeof(func_801AD0E4_work));
    return arg2;
}

static void func_801AD388(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AD3A0(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084; // unk084 is a byte pointer in the shared slot struct
    func_801AD3A0_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801AD3A0_record *)(offsets + offsets[arg1]); // the table holds offsets in bytes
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

#ifdef NON_MATCHING
void func_801AD4B0(EffectEntity *entity) {
    EffectEntityUnk110 *entries = entity->unk110;

    if (entries != NULL) {
        if (entity->unk132 != 0) {
            entity->unk132--;
            if (entity->unk132 > 0) {
                return;
            }
            entity->unk12C++;
        }
        entity->unk130 = entries[entity->unk12C].unk0;
        entity->unk132 = entries[entity->unk12C].unk2;
        if (entity->unk130 == 0xFF) {
            entity->unk110 = NULL;
            return;
        }
        if (entity->unk130 == 0xFE) {
            entity->unk12C = 0;
            entity->unk130 = entries[entity->unk12C].unk0;
            entity->unk132 = entries[entity->unk12C].unk2;
        }
        func_801AD3A0((BattleEffectSlot *)&entity->unk030, entity->unk12E, entity->unk130);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_014/nonmatchings/effect_014_C9C8", func_801AD4B0);
#endif

static void func_801AD590(EffectEntity *arg0, void *arg1, func_801ACEF4_arg1 *arg2, u16 arg3) {
    func_801ACEF4(effectSpawnTask(&D_801E3A1C, arg1, sizeof(func_801ACEF4_arg0), arg0), arg2, arg3);
}

void func_801AD5E8(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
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
    g_effectPrimCursor = line;
}

static void func_801AD778(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AD5E8(&pos);
}

void func_801AD7B0(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D9F78 >= 63) {
            D_801D9F78 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D9F78 < 0) {
            D_801D9F78 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D9F7A += 0x100;
        if (D_801D9F7A > ONE) {
            D_801D9F7A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D9F7A -= 0x100;
        if (D_801D9F7A < 0) {
            D_801D9F7A = 0;
        }
    }
    func_801AD778(arg0, D_801D9F78, D_801D9F7A);
}

void func_801AD8C4(EffectEntity *entity) {
    BattleEffectSlot *slot;
    SVECTOR delta;
    s16 z;

    effectZeroWords((s32 *)D_801AFEB8, 0x54);
    func_800B3960(&D_800EF2D0[entity->unk02D], 0xF1, 0, &D_801AFEB8->unk8);
    D_801AFEB8->unk8.vy = 0;
    slot = &D_800EF2D0[entity->unk02D];
    D_801AFEB8->unk0 = slot->pos;
    D_801AFEB8->unk0.vy = 0;
    if (entity->unk02D < 3) {
        z = D_801AFEB8->unk0.vz - 0x200;
        z -= slot->unk026 * 125 >> 8;
        D_801AFEB8->unk0.vz = z;
    } else {
        z = D_801AFEB8->unk0.vz + 0x200;
        z += slot->unk026 * 125 >> 8;
        D_801AFEB8->unk0.vz = z;
    }
    delta.vx = D_801AFEB8->unk8.vx - D_801AFEB8->unk0.vx;
    delta.vz = D_801AFEB8->unk8.vz - D_801AFEB8->unk0.vz;
    D_801AFEB8->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801ADA48(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (entity->unk024 >= 28) {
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

void func_801ADAA8(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801ADB10(EffectEntity *entity) {
}

static s32 func_801ADB18(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADA48, func_801ADAA8, func_801ADB10 };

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

void func_801ADBB8(EffectEntity *entity) {
    if (entity->unk024 >= 0) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
}

void func_801ADBE0(EffectEntity *entity) {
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

void func_801ADC3C(EffectEntity *entity) {
}

static s32 func_801ADC44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADBB8, func_801ADBE0, func_801ADC3C };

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

void func_801ADCE4(EffectEntity *entity) {
    func_801A5718_arg0 *arg0 = (func_801A5718_arg0 *)entity;

    arg0->unk4C = D_801B0060;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x1000;
    arg0->unk40.r = 0x28;
    arg0->unk40.g = 0;
    arg0->unk40.b = 0xA;
    arg0->pc++;
}

void func_801ADD24(EffectEntity *entity) {
    if (entity->unk024 >= 0xE) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD58(EffectEntity *entity) {
}

s32 func_801ADD60(func_801ADD60_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801ADCE4, func_801ADD24, func_801ADD58 };
    s32 i;

    handlers[arg0->unk0.pc]((EffectEntity *)arg0);
    for (i = 0; i < 4; i++) {
        arg0->unkF4[i].vx -= arg0->unkF4[i].vx / 4;
        arg0->unkF4[i].vy -= arg0->unkF4[i].vy / 4;
        arg0->unkF4[i].vz -= arg0->unkF4[i].vz / 4;
        arg0->unkD4[i].vx += arg0->unkF4[i].vx / 16;
        arg0->unkD4[i].vy += arg0->unkF4[i].vy / 16;
        arg0->unkD4[i].vz += arg0->unkF4[i].vz / 16;
    }
    arg0->unk0.unk30.vx = D_801DDF48[arg0->unk0.unk24];
    arg0->unk0.unk30.vy = D_801DDF68[arg0->unk0.unk24];
    arg0->unk0.unk30.vz = D_801DDF88[arg0->unk0.unk24];
    arg0->unk0.unk50 = D_801DDFA8[arg0->unk0.unk24];
    for (i = 0; i < 4; i++) {
        arg0->unk0.unk1C = arg0->unkD4[i];
        func_801A55AC(&arg0->unk0, &arg0->unk54[i]);
    }
    arg0->unk0.unk24++;
    if (arg0->unk0.flags & EFFECT_FLAG_STOP) {
        if (arg0->unk0.wait != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801ADF94(EffectEntity *entity) {
    func_800B3960(&D_800EF2D0[entity->unk02D], 0xF1, 0, &entity->pos);
    entity->pc++;
}

void func_801ADFFC(EffectEntity *entity) {
    MATRIX mtx;
    MATRIX base;
    SVECTOR rot;
    func_801ADD60_arg0 *part;
    BattleEffectSlot *slot;
    s32 count;
    s32 i;
    s32 j;

    slot = &D_800EF2D0[entity->unk02D];
    effectMatrixIdentity(&base);
    effectMatrixRotY(&base, slot->facing);
    count = 0;
    effectMatrixRotZ(&base, 0x155);
    effectMatrixRotX(&base, 0xEAB);
    if (entity->unk024 == 1) {
        count = 4;
    } else if (entity->unk024 == 2) {
        count = 3;
    } else if (entity->unk024 == 3) {
        count = 2;
    } else if (entity->unk024 == 4) {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        part = effectSpawnTask(&D_801E364C, func_801ADD60, sizeof(func_801ADD60_arg0), entity);
        for (j = 0; j < 4; j++) {
            part->unkD4[j] = entity->pos;
            rot.vy = rand() & 0xFFF;
            rot.vx = ((rand() & 0x1FF) - 0x100) & 0xFFF;
            mtx = base;
            effectMatrixRotY(&mtx, rot.vy);
            effectMatrixRotX(&mtx, rot.vx);
            part->unk54[j] = mtx;
            part->unkF4[j].vy = -(rand() & 0x1FFF) - 0x1000;
            ApplyMatrixSV(&mtx, &part->unkF4[j], &part->unkF4[j]);
        }
    }
    count = 0;
    if (entity->unk024 == 1) {
        count = 2;
    } else if (entity->unk024 == 2) {
        count = 2;
    } else if (entity->unk024 == 3) {
        count = 1;
    } else if (entity->unk024 == 4) {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        part = effectSpawnTask(&D_801E364C, func_801ADD60, sizeof(func_801ADD60_arg0), entity);
        for (j = 0; j < 4; j++) {
            part->unkD4[j] = entity->pos;
            rot.vy = rand() & 0xFFF;
            rot.vx = (rand() & 0xFF) + 0x380;
            mtx = base;
            effectMatrixRotY(&mtx, rot.vy);
            effectMatrixRotX(&mtx, rot.vx);
            part->unk54[j] = mtx;
            part->unkF4[j].vy = -(rand() & 0x1FFF) - 0x1000;
            ApplyMatrixSV(&mtx, &part->unkF4[j], &part->unkF4[j]);
        }
    }
    if (entity->unk024 >= 4) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE41C(EffectEntity *entity) {
}

static s32 func_801AE424(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADF94, func_801ADFFC, func_801AE41C };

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

void func_801AE4C4(D_801E59BC_Struct *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(D_801E59BC_Struct));
    arg0->unk4C = &g_effectPrimCursor;
    arg0->unk50 = &g_effectPrimCursor;
    arg0->unk40 = arg1;
    arg0->unk44 = arg2;
    arg0->unk48 = arg3;
    arg2->unk018 = 320;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk004 = arg1;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk01A = 0;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

void func_801AE564(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E59BC_Struct *arg3) {
    EffectJoint *joints;
    u32 *part;
    s32 parts;
    BattleEffectSlot *slot;
    SVECTOR *verts;
    SVECTOR *vertex;
    func_801AE564_work *work;
    func_801AE564_triangle *triangle;
    func_801AE564_quad *quad;
    s32 head;
    POLY_FT4 *poly;
    MATRIX *mtx;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 triangles;
    s32 quads;
    s32 i;
    s32 j;
    s32 k;

    part = arg0->parts;
    head = (s32)*arg3->unk4C;
    joints = arg0->skeleton->joints;
    verts = arg3->unk44->unk004;
    parts = *part;
    slot = arg3->unk48;
    part++;
    work = func_800B3698(sizeof(func_801AE564_work));
    work->unk50 = slot->unk07C;
    work->unk48 = slot->unk028.word & 0xFFFFFF;
    work->unk4C = work->unk48 | 0x2C000000;
    work->unk48 |= 0x24000000;
    gte_SetRotMatrix(&arg3->unk20);
    gte_SetTransMatrix(&arg3->unk20);
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        vertex = verts;
        if ((work->unk50 >> i) & 1) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetLightMatrix(mtx);
                gte_ldbkdir(mtx->t[0], mtx->t[1], mtx->t[2]);
                count = *stream++;
                for (k = 0; k < count; k++) {
                    work->unk28.vx = *stream++;
                    work->unk28.vy = *stream++;
                    work->unk28.vz = *stream++;
                    gte_ldv0(&work->unk28);
                    gte_mvmva(1, 1, 0, 1, 0);
                    gte_stsv(&work->unk28);
                    *vertex++ = work->unk28;
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            triangles = *stream++;
            quads = *stream++;
            stream += 4;
            triangle = (func_801AE564_triangle *)stream;
            poly = (POLY_FT4 *)head;
            vertex = verts;
            for (j = 0; j < triangles; triangle++, j++) {
                work->unk38 = triangle->unk0[0] & FUNC_801AE564_MASK_FFF;
                work->unk3C = triangle->unk0[1] & FUNC_801AE564_MASK_FFF;
                work->unk40 = triangle->unk0[2] & FUNC_801AE564_MASK_FFF;
                if (vertex[work->unk38].vy > 0 || vertex[work->unk3C].vy > 0 || vertex[work->unk40].vy > 0) {
                    continue;
                }
                gte_ldv3(&vertex[work->unk38], &vertex[work->unk3C], &vertex[work->unk40]);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk54);
                if (work->unk54 <= 0) {
                    continue;
                }
                gte_avsz3();
                gte_stotz((s32 *)&work->unk58);
                work->unk58 >>= 2;
                gte_stsxy3_ft3(poly);
                poly->tag = 7 << 24;
                *(s32 *)&poly->u0 = triangle->unk8;
                *(s32 *)&poly->u1 = triangle->unkC;
                *(u16 *)&poly->u2 = triangle->unk6;
                *(s32 *)&poly->r0 = work->unk48;
                addPrim(&arg1[work->unk58], poly);
                poly = (POLY_FT4 *)((POLY_FT3 *)poly + 1);
            }
            quad = (func_801AE564_quad *)triangle;
            for (j = 0; j < quads; quad++, j++) {
                work->unk38 = quad->unk0[0] & FUNC_801AE564_MASK_FFF;
                work->unk3C = quad->unk0[1] & FUNC_801AE564_MASK_FFF;
                work->unk40 = quad->unk0[2] & FUNC_801AE564_MASK_FFF;
                if (vertex[work->unk38].vy > 0 || vertex[work->unk3C].vy > 0 || vertex[work->unk40].vy > 0 || vertex[work->unk44].vy > 0) {
                    continue;
                }
                gte_ldv3(&vertex[work->unk38], &vertex[work->unk3C], &vertex[work->unk40]);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk54);
                if (work->unk54 <= 0) {
                    continue;
                }
                gte_stsxy3_ft3(poly);
                work->unk44 = quad->unk0[3] & FUNC_801AE564_MASK_FFF;
                gte_ldv0(&vertex[work->unk44]);
                gte_rtps();
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz((s32 *)&work->unk58);
                work->unk58 >>= 2;
                poly->tag = 9 << 24;
                *(s32 *)&poly->u0 = quad->unk8;
                *(s32 *)&poly->u1 = quad->unkC;
                *(u16 *)&poly->u2 = quad->unk10;
                *(u16 *)&poly->u3 = quad->unk12;
                *(s32 *)&poly->r0 = work->unk4C;
                addPrim(&arg1[work->unk58], poly);
                poly++;
            }
            head = (s32)poly;
        }
    }
    *arg3->unk4C = (void *)head;
    func_800B36B8(sizeof(func_801AE564_work));
}

void func_801AEBC0(D_801E59BC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unk48;
    struct EffectAttachment *attachment = &slot->unk060;
    struct EffectAttachment *other;

    arg0->unk0 = slot->mtx;
    func_800BC420(attachment);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk0, &arg0->unk20);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk0.t);
    gte_rt();
    gte_stlvnl(arg0->unk20.t);
    *arg0->unk4C = (void *)func_800BC060(slot, &D_800FA5E8->ot[4095], 16, (s32)*arg0->unk4C);
    func_801AE564(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801AE564(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

void func_801AEE0C(EffectEntity *entity) {
    func_801ACEF4_arg0 *arg0 = (func_801ACEF4_arg0 *)entity;

    func_801AE4C4(&D_801E59BC, D_801E3A7C, &D_801E3A4C, &arg0->parts.unk30);
    entity->flags |= EFFECT_FLAG_UNK08;
}

void func_801AEE60(EffectEntity *entity) {
    func_801ACEF4_arg0 *arg0;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    arg0 = (func_801ACEF4_arg0 *)entity; // the match needs this after the early return
    if (entity->flags & EFFECT_FLAG_UNK08) {
        BattleEffectSlot *slot = &arg0->parts.unk30;
        D_801E59BC_Struct *state = &D_801E59BC; // the match needs this address loaded before the calls

        // The slot keeps its angles as separate fields, but RotMatrixYXZ takes them as one SVECTOR.
        RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
        slot->mtx.t[0] = slot->pos.vx;
        slot->mtx.t[1] = slot->pos.vy;
        slot->mtx.t[2] = slot->pos.vz;
        ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
        func_801AEBC0(state);
    } else {
        func_800BB368_out *table = D_801DF12C; // the match needs the table address loaded before the cursor

        g_effectPrimCursor = func_801AD0E4(arg0, table, g_effectPrimCursor);
    }
}

void func_801AEF20(EffectEntity *entity) {
    D_801DDFC8->unk20 = 0;
}

void func_801AEF30(func_801ACEF4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    switch (D_801DDFC8->unk20) {
    case 0:
        if (arg0->entity.unk136 == 107) {
            func_800B3960(slot, 27, 0, &D_801DDFC8->unk0);
            func_800B3960(slot, 27, 0x1000, &D_801DDFC8->unk8);
            D_801DDFC8->unk20++;
        }
        break;
    case 1:
        func_800B3960(slot, 27, 0, &D_801DDFC8->unk10);
        func_800B3960(slot, 27, 0x1000, &D_801DDFC8->unk18);
        D_801DDFC8->unk20++;
        break;
    case 2: // does nothing, but the compiled code only matches the original with it
        break;
    }
}

void func_801AF000(EffectEntity *entity) {
    func_801ACEF4_arg0 *arg0 = (func_801ACEF4_arg0 *)entity;
    D_801AFEB8_Struct *state;

    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk30.pos = D_801AFEB8->unk0;
    state = D_801AFEB8;
    arg0->parts.unk30.facing = state->unk4A;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801AEF20(entity);
    if (entity->unk02E == 0) {
        func_801ACFB4(entity, 5);
        func_801AEE0C(entity);
        effectStartChildScript(entity, func_801ACA74, D_801E5A40, 0, 20, 2);
        effectSpawnTask(&D_801DFF8C, func_801ADB18, 0x70, entity);
        func_800C4764(D_801AFEBC, 0, 0x80);
        entity->pc++;
    } else {
        func_801ACFB4(entity, 6);
        arg0->parts.unk13A = ONE;
        arg0->parts.unk13C = ONE;
        func_801ACE3C((func_801ACE3C_arg0 *)entity, 1);
        func_801ACE6C((func_801ACE6C_arg0 *)entity);
        func_800C4764(D_801AFFA8, 0, 0x80);
        entity->pc += 2;
    }
}

void func_801AF150(EffectEntity *entity) {
    if (entity->unk136 == 20) {
        entity->flags &= ~EFFECT_FLAG_UNK08;
    }
    if (func_801AD084(entity) == 1) {
        entity->flags &= ~EFFECT_FLAG_UNK08;
        func_801ACFB4(entity, 6);
        func_800C4764(D_801AFFA8, 0, 0x80);
        entity->pc++;
    }
}

void func_801AF1E0(EffectEntity *entity) {
    func_801ACEF4_arg0 *arg0 = (func_801ACEF4_arg0 *)entity;
    s16 done;

    arg0->parts.unk13A -= 0x400;
    if (arg0->parts.unk13A <= 0) {
        arg0->parts.unk13A = 0;
    }
    arg0->parts.unk13C = arg0->parts.unk13A;
    func_801ACE3C((func_801ACE3C_arg0 *)entity, 1);
    func_801ACE6C((func_801ACE6C_arg0 *)entity);
    if (entity->unk136 == 5) {
        D_801AFEB8->unk48 = 1;
        if (!(entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk3 & 4)) {
            effectStartChildScript(entity, func_801ACA74, D_801EA434, 0, 20, 0);
            effectSpawnTask(&D_801E364C, func_801AE424, 0x118, entity);
        }
    }
    done = func_801AD084(entity);
    if (entity->unk02E == entity->unk02F) {
        if (done == 1) {
            entity->pc++;
        }
    } else if (entity->unk136 >= 11) {
        entity->pc++;
    }
}

void func_801AF340(EffectEntity *entity) {
    func_801ACEF4_arg0 *arg0 = (func_801ACEF4_arg0 *)entity;

    func_801AD084(entity);
    arg0->parts.unk13A += 0x200;
    if (arg0->parts.unk13A >= 0x1000) {
        arg0->parts.unk13A = 0x1000;
        entity->flags |= EFFECT_FLAG_DONE;
        entity->pc++;
    }
    arg0->parts.unk13C = arg0->parts.unk13A;
    func_801ACE3C((func_801ACE3C_arg0 *)entity, 1);
    func_801ACE6C((func_801ACE6C_arg0 *)entity);
}

void func_801AF3C4(EffectEntity *entity) {
    if (entity->unk02E == entity->unk02F) {
        effectSpawnTask(&D_801DFF8C, func_801ADC44, 0x70, entity);
    }
    D_801AFEB8->unk4C = 1;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF440(EffectEntity *entity) {
}

s32 func_801AF448(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AF000, func_801AF150, func_801AF1E0,
                                  func_801AF340, func_801AF3C4, func_801AF440 };
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    slot = &((func_801ACEF4_arg0 *)entity)->parts.unk30;
    D_800F1A30 = slot->mtx;
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        func_801AEE60(entity);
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

void func_801AF580(EffectEntity *entity) {
    if (entity->unk02E == 0) {
        func_800BB084(D_801ECA20);
        func_800BB084(D_801F4E40);
        // The match needs this store in both branches. With one store after the if, gcc reads pc first.
        entity->unk040.vz = 1;
    } else {
        entity->unk040.vz = 1;
    }
    entity->pc++;
}

void func_801AF5E4(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        func_801ACEF4(effectSpawnTask(&D_801E3A1C, func_801AF448, 0x140, entity), &D_801D9F7C, 3);
        entity->pc++;
    }
}

static void func_801AF660(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF67C(EffectEntity *entity) {
}

s32 func_801AF684(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AF580, func_801AF5E4, func_801AF660, func_801AF67C };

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

void func_801AF738(EffectEntity *entity) {
}

void func_801AF740(EffectEntity *entity) {
}

void func_801AF748(EffectEntity *entity) {
    func_801AD8C4(entity);
    effectSpawnTask(&D_801DE15C, func_801AF684, 0x48, entity);
    entity->pc++;
}

void func_801AF79C(EffectEntity *entity) {
    if (D_801AFEB8->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF81C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFEB8->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF85C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF884(EffectEntity *entity) {
}

static s32 func_801AF88C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF748, func_801AF79C, func_801AF81C,
                                  func_801AF85C, func_801AF884 };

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

static void func_801AF94C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF960(EffectEntity *entity) {
    entity->pc++;
}

void func_801AF974(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DE00C;
        D_801DE00C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DE00C;
        D_801DE00C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF9E4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF11C, func_801AF88C, 0x58, entity);
    entity->pc++;
}

static void func_801AFA3C(EffectEntity *entity) {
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

static void func_801AFA9C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AFAB0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AFAD8(EffectEntity *entity) {
    func_800B2FF8(D_801B1150, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AFB1C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AFB44(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFB60(EffectEntity *entity) {
}

s32 func_801AFB68(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF94C, func_801AF960, func_801AF974, func_801AF9E4, func_801AFA3C, func_801AFA9C,
        func_801AFAB0, func_801AFAD8, func_801AFB1C, func_801AFB44, func_801AFB60
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DEEC4;
        D_801DEEC0 = D_801DEECC;
    } else {
        g_effectPrimCursor = D_801DEEC8;
        D_801DEEC0 = D_801DEED0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DF11C);
    entity->unk05E += func_800B2B68(&D_801DE15C);
    entity->unk05E += func_800B2B68(&D_801E3A1C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DFF8C);
    entity->unk05E += func_800B2B68(&D_801E364C);
    entity->unk05E += func_800B2B68(&D_801DE3EC);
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
