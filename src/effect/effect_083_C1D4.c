/**
 * @file effect_083_C1D4.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "effect/effect_083_C1D4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/effect_083_B25C.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_083.h"
#include "effect/lib/common.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object13.h"
#include "psxsdk/inline_c.h"

void func_801AF474(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801AEEBC(EffectEntity *entity);

void func_801AD0D0(EffectEntity *entity);

extern u8 D_801EC894[];

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801ACBAC_record;

static void func_801ACF84(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AC678_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AC648_arg0;

void func_801AC320(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AC700_arg1;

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
} func_801AC700_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AC8F0_scratch;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
} func_801AD3AC_arg0; /* 0x58 */

// The 0xC8-byte task that func_801AE880 steps keeps what func_801AD3AC fills in where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ func_801AD3AC_arg0 unk6C;
    /** 0xC4 */ s16 unkC4;
    /** 0xC6 */ u8 padC6[0xC8 - 0xC6];
} func_801AE880_arg0; /* 0xC8 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 pad8[0x10 - 0x8];
} func_801AD47C_vertex; /* 0x10 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[3];
    /** 0x10 */ s16 unk10[3];
    /** 0x16 */ s16 unk16[3];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801AD47C_face; /* 0x20 */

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
    /** 0x54 */ SVECTOR unk54[4];
    /** 0x74 */ s32 unk74;
    /** 0x78 */ u32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
} func_801AD47C_work; /* 0x94 */

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ s32 unk8;
    /** 0xC */ union {
        s32 word;
        u16 half[2];
    } unkC;
} func_801AD47C_triangle; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ union {
        s32 word;
        u16 half[2];
    } unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801AD47C_quad; /* 0x14 */

#define FUNC_801AD47C_MASK_FFF 0xFFF

void func_801AD47C(EffectMesh *arg0, u32 *arg1, s32 arg2, func_801AD3AC_arg0 *arg3);

extern func_801AC700_arg1 D_801D8158;

s32 func_801AC8F0(func_801AC700_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801DB048;

static void func_801AC700(func_801AC700_arg0 *arg0, func_801AC700_arg1 *arg1, u16 arg2);

static void func_801ACDF4(SVECTOR *arg0);

static s32 func_801AF19C(EffectEntity *entity);

void func_801AF194(EffectEntity *entity);

void func_801AF16C(EffectEntity *entity);

void func_801AF12C(EffectEntity *entity);

void func_801AF0AC(EffectEntity *entity);

void func_801AF058(EffectEntity *entity);

void func_801AD2F4(EffectEntity *entity);

static void func_801AD298(EffectEntity *entity);

void func_801AD26C(EffectEntity *entity);

static void func_801AD210(EffectEntity *entity);

static void func_801AD1C4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AC278(EffectEntity *entity);

void func_801AC230(EffectEntity *entity);

static void func_801AC1D4(EffectEntity *entity);

static void func_801AD3AC(func_801AD3AC_arg0 *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3);

static void func_801AD44C(void);

static void func_801AE4BC(func_801AD3AC_arg0 *arg0);

static void func_801AE6E4(EffectEntity *entity);

static void func_801AE7B4(EffectEntity *entity);

static s32 func_801AE880(EffectEntity *entity);

static void func_801AE93C(EffectEntity *entity);

static void func_801AE9F4(EffectEntity *entity);

static void func_801AEA80(EffectEntity *entity);

static void func_801AEAD0(EffectEntity *entity);

static void func_801AEB1C(EffectEntity *entity);

static s32 func_801AEBA8(EffectEntity *entity);

static void func_801AC1D4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AC230(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AC278(EffectEntity *entity) {
}

static s32 func_801AC280(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC1D4, func_801AC230, func_801AC278 };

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

void func_801AC320(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801AC494(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AC320(slot, arg0, arg1);
        }
    }
}

void func_801AC518(s16 arg0, s16 arg1) {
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
            func_801AC320(slot, arg0, arg1);
        }
    }
}

void func_801AC5B0(s16 arg0, s16 arg1) {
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
            func_801AC320(slot, arg0, arg1);
        }
    }
}

void func_801AC648(func_801AC648_arg0 *arg0, s16 arg1) {
    func_801AC320(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AC678(func_801AC678_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AC700(func_801AC700_arg0 *arg0, func_801AC700_arg1 *arg1, u16 arg2) {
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

void func_801AC7C0(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AC7F4(EffectEntity *entity) {
    func_801AC700_arg0 *task = (func_801AC700_arg0 *)entity;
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

s32 func_801AC890(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AC8F0(func_801AC700_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AC8F0_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AC8F0_scratch));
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
    scratch->unk20.unk10 = D_801DB048;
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
    func_800B36B8(sizeof(func_801AC8F0_scratch));
    return arg2;
}

static void func_801ACB94(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801ACBAC(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801ACBAC_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801ACBAC_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801ACCBC(EffectEntity *entity) {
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
    func_801ACBAC(&((func_801AC700_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACCBC);
#endif

static void func_801ACD9C(EffectEntity *arg0, void *arg1, func_801AC700_arg1 *arg2, u16 arg3) {
    func_801AC700(effectSpawnTask(&D_801DC134, arg1, sizeof(func_801AC700_arg0), arg0), arg2, arg3);
}

static void func_801ACDF4(SVECTOR *arg0) {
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

static void func_801ACF84(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801ACDF4(&pos);
}

void func_801ACFBC(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D8154 >= 63) {
            D_801D8154 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8154 < 0) {
            D_801D8154 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8156 += 0x100;
        if (D_801D8156 > ONE) {
            D_801D8156 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8156 -= 0x100;
        if (D_801D8156 < 0) {
            D_801D8156 = 0;
        }
    }
    func_801ACF84(arg0, D_801D8154, D_801D8156);
}

void func_801AD0D0(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    SVECTOR delta;

    effectZeroWords(D_801AF7C8, sizeof(D_801AF7C8_Struct));
    func_800B3960(slot, 0xF1, 0, &D_801AF7C8->unk8);
    D_801AF7C8->unk8.vy = 0;
    D_801AF7C8->unk0.vx = 0;
    D_801AF7C8->unk0.vy = 0;
    D_801AF7C8->unk0.vz = 0;
    delta.vx = D_801AF7C8->unk8.vx - D_801AF7C8->unk0.vx;
    delta.vz = D_801AF7C8->unk8.vz - D_801AF7C8->unk0.vz;
    D_801AF7C8->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
    effectMatrixIdentity(&D_800F1A30);
    effectMatrixRotY(&D_800F1A30, D_801AF7C8->unk4A);
}

static void func_801AD1C4(EffectEntity *entity) {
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

static void func_801AD210(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x800) {
        entity->pos.vx = 0x800;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801AD26C(EffectEntity *entity) {
    if (entity->unk024 >= 80) {
        entity->pc++;
    }
}

static void func_801AD298(EffectEntity *entity) {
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

void func_801AD2F4(EffectEntity *entity) {
}

static s32 func_801AD2FC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AD1C4, func_801AD210, func_801AD26C,
                                  func_801AD298, func_801AD2F4 };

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

static void func_801AD3AC(func_801AD3AC_arg0 *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(func_801AD3AC_arg0));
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

static void func_801AD44C(void) {
    D_801E0014 = D_801EC894;
    effectZeroWords(D_801E0014, 0x7D00);
}

void func_801AD47C(EffectMesh *arg0, u32 *arg1, s32 arg2, func_801AD3AC_arg0 *arg3) {
    func_801AD47C_vertex *verts;
    EffectJoint *joints;
    u32 *part;
    s32 parts;
    BattleEffectSlot *slot;
    func_801AD47C_vertex *vertex;
    func_801AD47C_work *work;
    func_801AD47C_face *face;
    func_801AD47C_triangle *triangle;
    func_801AD47C_quad *quad;
    s32 head;
    POLY_FT4 *poly;
    MATRIX *mtx;
    s16 *stream;
    s32 i;
    s32 groups;
    s32 count;
    s32 triangles;
    s32 quads;
    s32 j;
    s32 k;

    part = arg0->parts;
    head = (s32)*arg3->unk4C;
    joints = arg0->skeleton->joints;
    verts = arg3->unk44->unk004;
    parts = *part;
    slot = arg3->unk48;
    part++;
    work = func_800B3698(sizeof(func_801AD47C_work));
    face = (func_801AD47C_face *)D_801E0014;
    work->unk50 = slot->unk07C;
    work->unk48 = slot->unk028.word & 0xFFFFFF;
    work->unk8C = 0;
    work->unk4C = work->unk48 | 0x2C000000;
    work->unk48 |= 0x24000000;
    work->unk90 = arg3->unk54;
    gte_SetRotMatrix(&arg3->unk20);
    gte_SetTransMatrix(&arg3->unk20);
    for (i = 0; i < parts; i++) {
        vertex = verts;
        stream = (s16 *)((u8 *)arg0->parts + *part++);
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
                    vertex->unk0 = work->unk28;
                    vertex++;
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            triangles = *stream++;
            quads = *stream++;
            stream += 4;
            triangle = (func_801AD47C_triangle *)stream;
            poly = (POLY_FT4 *)head;
            vertex = verts;
            for (j = 0; j < triangles; triangle++, j++) {
                work->unk8C++;
                work->unk38 = triangle->unk0[0] & FUNC_801AD47C_MASK_FFF;
                work->unk3C = triangle->unk0[1] & FUNC_801AD47C_MASK_FFF;
                work->unk40 = triangle->unk0[2] & FUNC_801AD47C_MASK_FFF;
                work->unk54[0] = vertex[work->unk38].unk0;
                work->unk54[1] = vertex[work->unk3C].unk0;
                work->unk54[2] = vertex[work->unk40].unk0;
                face++;
                if (face->unk6 == 0) {
                    face->unk8++;
                    face->unk0 = work->unk54[0].vy;
                    face->unkA[0] = work->unk54[1].vx - work->unk54[0].vx;
                    face->unk10[0] = work->unk54[1].vy - work->unk54[0].vy;
                    face->unk16[0] = work->unk54[1].vz - work->unk54[0].vz;
                    face->unkA[1] = work->unk54[2].vx - work->unk54[0].vx;
                    face->unk10[1] = work->unk54[2].vy - work->unk54[0].vy;
                    face->unk16[1] = work->unk54[2].vz - work->unk54[0].vz;
                    face->unk4 = ratan2(work->unk54[0].vx, work->unk54[0].vz) & 0xFFF;
                    work->unk88 = work->unk54[0].vx * work->unk54[0].vx + work->unk54[0].vz * work->unk54[0].vz;
                    face->unk2 = SquareRoot0(work->unk88);
                    face->unk1C = ONE;
                    face->unk8 = 0;
                    face->unk6++;
                } else if (face->unk6 == 1) {
                    if (face->unk2 >= work->unk90) {
                        face->unk8 = 0;
                        face->unk6++;
                    }
                } else {
                    face->unk8++;
                    face->unk1E += 0x10;
                    if (face->unk1E > 0x100) {
                        face->unk1E = 0x100;
                    }
                    face->unk4 = (face->unk4 + face->unk1E) & 0xFFF;
                    if (face->unk8 >= 15) {
                        face->unk1C -= 0x20;
                        if (face->unk1C < 0x100) {
                            face->unk1C = 0x100;
                        }
                        work->unk8E = face->unk1C;
                        face->unkA[0] = face->unkA[0] * work->unk8E / ONE;
                        face->unk10[0] = face->unk10[0] * work->unk8E / ONE;
                        face->unk16[0] = face->unk16[0] * work->unk8E / ONE;
                        face->unkA[1] = face->unkA[1] * work->unk8E / ONE;
                        face->unk10[1] = face->unk10[1] * work->unk8E / ONE;
                        face->unk16[1] = face->unk16[1] * work->unk8E / ONE;
                    }
                    work->unk7C = rsin(face->unk4) * face->unk2 / ONE;
                    work->unk84 = rcos(face->unk4) * face->unk2 / ONE;
                    face->unk0 -= 48;
                    work->unk80 = face->unk0;
                    work->unk54[0].vx = work->unk7C;
                    work->unk54[0].vy = work->unk80;
                    work->unk54[0].vz = work->unk84;
                    work->unk54[1].vx = work->unk7C + face->unkA[0];
                    work->unk54[1].vy = work->unk80 + face->unk10[0];
                    work->unk54[1].vz = work->unk84 + face->unk16[0];
                    work->unk54[2].vx = work->unk7C + face->unkA[1];
                    work->unk54[2].vy = work->unk80 + face->unk10[1];
                    work->unk54[2].vz = work->unk84 + face->unk16[1];
                }
                gte_ldv3c(work->unk54);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk74);
                if (work->unk74 <= 0) {
                    continue;
                }
                gte_avsz3();
                gte_stotz((s32 *)&work->unk78);
                work->unk78 >>= 2;
                gte_stsxy3_ft3(poly);
                poly->tag = 7 << 24;
                *(s32 *)&poly->u0 = triangle->unk8;
                *(s32 *)&poly->u1 = triangle->unkC.word;
                *(u16 *)&poly->u2 = triangle->unk6;
                *(s32 *)&poly->r0 = work->unk48;
                if (triangle->unkC.half[1] & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(poly, 1);
                }
                if (face->unk6 >= 2) {
                    setSemiTrans(poly, 1);
                }
                addPrim(&arg1[work->unk78], poly);
                poly = (POLY_FT4 *)((POLY_FT3 *)poly + 1);
            }
            quad = (func_801AD47C_quad *)triangle;
            for (j = 0; j < quads; quad++, j++) {
                work->unk8C++;
                work->unk38 = quad->unk0[0] & FUNC_801AD47C_MASK_FFF;
                work->unk3C = quad->unk0[1] & FUNC_801AD47C_MASK_FFF;
                work->unk40 = quad->unk0[2] & FUNC_801AD47C_MASK_FFF;
                work->unk44 = quad->unk0[3] & FUNC_801AD47C_MASK_FFF;
                work->unk54[0] = vertex[work->unk38].unk0;
                work->unk54[1] = vertex[work->unk3C].unk0;
                work->unk54[2] = vertex[work->unk40].unk0;
                work->unk54[3] = vertex[work->unk44].unk0;
                face++;
                if (face->unk6 == 0) {
                    face->unk8++;
                    face->unk0 = work->unk54[0].vy;
                    face->unkA[0] = work->unk54[1].vx - work->unk54[0].vx;
                    face->unk10[0] = work->unk54[1].vy - work->unk54[0].vy;
                    face->unk16[0] = work->unk54[1].vz - work->unk54[0].vz;
                    face->unkA[1] = work->unk54[2].vx - work->unk54[0].vx;
                    face->unk10[1] = work->unk54[2].vy - work->unk54[0].vy;
                    face->unk16[1] = work->unk54[2].vz - work->unk54[0].vz;
                    face->unk4 = ratan2(work->unk54[0].vx, work->unk54[0].vz) & 0xFFF;
                    work->unk88 = work->unk54[0].vx * work->unk54[0].vx + work->unk54[0].vz * work->unk54[0].vz;
                    face->unk2 = SquareRoot0(work->unk88);
                    face->unk1C = ONE;
                    face->unk8 = 0;
                    face->unk6++;
                } else if (face->unk6 == 1) {
                    if (face->unk2 >= work->unk90) {
                        face->unk8 = 0;
                        face->unk6++;
                    }
                } else {
                    face->unk8++;
                    face->unk1E += 0x10;
                    if (face->unk1E > 0x100) {
                        face->unk1E = 0x100;
                    }
                    face->unk4 = (face->unk4 + face->unk1E) & 0xFFF;
                    if (face->unk8 >= 15) {
                        face->unk1C -= 0x20;
                        if (face->unk1C < 0x100) {
                            face->unk1C = 0x100;
                        }
                        work->unk8E = face->unk1C;
                        face->unkA[0] = face->unkA[0] * work->unk8E / ONE;
                        face->unk10[0] = face->unk10[0] * work->unk8E / ONE;
                        face->unk16[0] = face->unk16[0] * work->unk8E / ONE;
                        face->unkA[1] = face->unkA[1] * work->unk8E / ONE;
                        face->unk10[1] = face->unk10[1] * work->unk8E / ONE;
                        face->unk16[1] = face->unk16[1] * work->unk8E / ONE;
                        face->unkA[2] = face->unkA[2] * work->unk8E / ONE;
                        face->unk10[2] = face->unk10[2] * work->unk8E / ONE;
                        face->unk16[2] = face->unk16[2] * work->unk8E / ONE;
                    }
                    work->unk7C = rsin(face->unk4) * face->unk2 / ONE;
                    work->unk84 = rcos(face->unk4) * face->unk2 / ONE;
                    face->unk0 -= 48;
                    work->unk80 = face->unk0;
                    work->unk54[0].vx = work->unk7C;
                    work->unk54[0].vy = work->unk80;
                    work->unk54[0].vz = work->unk84;
                    work->unk54[1].vx = work->unk7C + face->unkA[0];
                    work->unk54[1].vy = work->unk80 + face->unk10[0];
                    work->unk54[1].vz = work->unk84 + face->unk16[0];
                    work->unk54[2].vx = work->unk7C + face->unkA[1];
                    work->unk54[2].vy = work->unk80 + face->unk10[1];
                    work->unk54[2].vz = work->unk84 + face->unk16[1];
                    work->unk54[3].vx = work->unk7C + face->unkA[2];
                    work->unk54[3].vy = work->unk80 + face->unk10[2];
                    work->unk54[3].vz = work->unk84 + face->unk16[2];
                }
                gte_ldv3c(work->unk54);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk74);
                if (work->unk74 <= 0) {
                    continue;
                }
                gte_stsxy3_ft3(poly);
                gte_ldv0(&work->unk54[3]);
                gte_rtps();
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz((s32 *)&work->unk78);
                work->unk78 >>= 2;
                poly->tag = 9 << 24;
                *(s32 *)&poly->u0 = quad->unk8;
                *(s32 *)&poly->u1 = quad->unkC.word;
                *(u16 *)&poly->u2 = quad->unk10;
                *(u16 *)&poly->u3 = quad->unk12;
                *(s32 *)&poly->r0 = work->unk4C;
                if (quad->unkC.half[1] & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(poly, 1);
                }
                if (face->unk6 >= 2) {
                    setSemiTrans(poly, 1);
                }
                addPrim(&arg1[work->unk78], poly);
                poly++;
            }
            head = (s32)poly;
        }
    }
    *arg3->unk4C = (void *)head;
    func_800B36B8(sizeof(func_801AD47C_work));
}

static void func_801AE4BC(func_801AD3AC_arg0 *arg0) {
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
    func_801AD47C(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801AD47C(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

static void func_801AE6E4(EffectEntity *entity) {
    func_801AD3AC_arg0 *state;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    state = &((func_801AE880_arg0 *)entity)->unk6C;
    if (entity->unk024 >= 55) {
        func_801AD3AC(state, D_801DC194, &D_801DC164, slot);
        func_801AD44C();
        entity->flags |= EFFECT_FLAG_UNK08;
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        state->unk54 = 0x300;
        ((func_801AE880_arg0 *)entity)->unkC4 = 90;
        entity->pc++;
    }
}

static void func_801AE7B4(EffectEntity *entity) {
    func_801AE880_arg0 *task = (func_801AE880_arg0 *)entity;
    func_801AD3AC_arg0 *state = &task->unk6C;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    state->unk54 -= 16;
    if (state->unk54 < 0) {
        state->unk54 = 0;
    }
    task->unkC4--;
    if (task->unkC4 == 60) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
    }
    if (task->unkC4 <= 0) {
        entity->flags &= ~EFFECT_FLAG_UNK08;
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE878(EffectEntity *entity) {
}

static s32 func_801AE880(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE6E4, func_801AE7B4, func_801AE878 };

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        func_801AE4BC(&((func_801AE880_arg0 *)entity)->unk6C);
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

static void func_801AE93C(EffectEntity *entity) {
    func_801AC700_arg0 *task = (func_801AC700_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;

    func_801AC7C0(entity, 0);
    slot->pos = D_801AF7C8->unk8;
    slot->pos.vy = -0x580;
    entity->unk126 = 32;
    task->parts.unk114.vx = task->parts.unk114.vy = task->parts.unk114.vz = ONE;
    task->parts.unk13A = ONE;
    task->parts.unk13C = ONE;
    task->parts.unk30.flags |= BATTLE_SLOT_FLAG_UNK20;
    func_801AC648((func_801AC648_arg0 *)entity, 3);
    func_801AC678((func_801AC678_arg0 *)entity);
    entity->pc++;
}

static void func_801AE9F4(EffectEntity *entity) {
    func_801AC700_arg0 *task = (func_801AC700_arg0 *)entity;

    task->parts.unk13A -= 0x100;
    if (task->parts.unk13A <= 0) {
        task->parts.unk13A = 0;
    }
    task->parts.unk13C = task->parts.unk13A;
    func_801AC648((func_801AC648_arg0 *)entity, 3);
    func_801AC678((func_801AC678_arg0 *)entity);
    if (func_801AC890(entity) == 1) {
        func_801AC7C0(entity, 1);
        entity->unk126 = 0;
        entity->pc++;
    }
}

static void func_801AEA80(EffectEntity *entity) {
    if (func_801AC890(entity) == 1) {
        func_801AC7C0(entity, 2);
        entity->unk126 = -32;
        entity->pc++;
    }
}

static void func_801AEAD0(EffectEntity *entity) {
    func_801AC7F4(entity);
    if (entity->unk136 >= 21) {
        entity->pc++;
    }
}

static void func_801AEB1C(EffectEntity *entity) {
    func_801AC700_arg0 *task = (func_801AC700_arg0 *)entity;

    func_801AC7F4(entity);
    task->parts.unk13A += 0x100;
    if (task->parts.unk13A >= ONE) {
        task->parts.unk13A = ONE;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->parts.unk13C = task->parts.unk13A;
    func_801AC648((func_801AC648_arg0 *)entity, 3);
    func_801AC678((func_801AC678_arg0 *)entity);
}

void func_801AEBA0(EffectEntity *entity) {
}

static s32 func_801AEBA8(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AE93C, func_801AE9F4, func_801AEA80, func_801AEAD0, func_801AEB1C, func_801AEBA0 };
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    slot = &((func_801AC700_arg0 *)entity)->parts.unk30;
    slot->pos.vx += entity->unk124;
    slot->pos.vy += entity->unk126;
    slot->pos.vz += entity->unk128;
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        func_800BB368_out *table = D_801E0024; // the match needs the table address loaded before the cursor

        g_effectPrimCursor = (void *)func_801AC8F0((func_801AC700_arg0 *)entity, table, (s32)g_effectPrimCursor);
    }
    D_800F1A30 = ((func_801AC700_arg0 *)entity)->parts.unk30.mtx;
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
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

void func_801AED40(EffectEntity *entity) {
    func_800BB084(D_801EC894);
    entity->pc++;
}

void func_801AED80(EffectEntity *entity) {
    if (func_801A0260(1) != 0) {
        entity->pc++;
    }
}

void func_801AEDC4(EffectEntity *entity) {
    if (func_801A0328(1) != 0) {
        func_800C4764(D_801AF7CC, 0, 128);
        entity->pc++;
    }
}

void func_801AEE18(EffectEntity *entity) {
    if (D_801AF7C8->unk46 >= 110) {
        D_801AF7C8->unk48 = 1;
        entity->pc++;
    }
}

void func_801AEE54(EffectEntity *entity) {
    if (func_801A0260(2) != 0) {
        entity->pc++;
    }
}

static void func_801AEE98(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEEB4(EffectEntity *entity) {
}

s32 func_801AEEBC(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801AED40, func_801AED80, func_801AEDC4, func_801AEE18, func_801AEE54, func_801AEE98, func_801AEEB4 };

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

void func_801AEF88(EffectEntity *entity) {
}

void func_801AEF90(EffectEntity *entity) {
    if (D_801AF7C8->unk40 == 1) {
        func_801AC700(effectSpawnTask(&D_801DC134, func_801AEBA8, sizeof(func_801AC700_arg0), entity), &D_801D8158, 3);
        effectStartChildScript(entity, func_801AC280, D_801E04A4, 0, 15, 0);
        effectSpawnTask(&D_801DBFE4, func_801AE880, sizeof(func_801AE880_arg0), entity);
        effectSpawnTask(&D_801DB994, func_801AD2FC, 0xB0, entity);
    }
}

void func_801AF058(EffectEntity *entity) {
    func_801AD0D0(entity);
    effectSpawnTask(&D_801DAAC4, func_801AEEBC, 0x48, entity);
    entity->pc++;
}

void func_801AF0AC(EffectEntity *entity) {
    if (D_801AF7C8->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF12C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF7C8->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF16C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF194(EffectEntity *entity) {
}

static s32 func_801AF19C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF058, func_801AF0AC, func_801AF12C,
                                  func_801AF16C, func_801AF194 };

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

static void func_801AF25C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF270(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF284(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DA974;
        D_801DA974 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DA974;
        D_801DA974 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF2F8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DB2A4, func_801AF19C, 0x58, entity);
    entity->pc++;
}

static void func_801AF350(EffectEntity *entity) {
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

static void func_801AF3B0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF3C4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF3EC(EffectEntity *entity) {
    func_800B2FF8(D_801AFD2C, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF430(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF458(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF474(EffectEntity *entity) {
}

s32 func_801AF47C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF25C, func_801AF270, func_801AF284, func_801AF2F8, func_801AF350,
        func_801AF3B0, func_801AF3C4, func_801AF3EC, func_801AF430, func_801AF458,
        func_801AF474
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DB04C;
        D_801DB048 = (s32)D_801DB054;
    } else {
        g_effectPrimCursor = D_801DB050;
        D_801DB048 = (s32)D_801DB058;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DB2A4);
    entity->unk05E += func_800B2B68(&D_801DAAC4);
    entity->unk05E += func_800B2B68(&D_801DC134);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DB994);
    entity->unk05E += func_800B2B68(&D_801DBFE4);
    entity->unk05E += func_800B2B68(&D_801DAD54);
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
