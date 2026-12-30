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
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801AC700_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AC8F0_scratch;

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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACCBC);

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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD0D0);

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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD3AC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD44C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD47C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE4BC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE6E4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE7B4);

void func_801AE878(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE880);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE93C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE9F4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEA80);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEAD0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEB1C);

void func_801AEBA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEBA8);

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

void func_801AEEB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEEBC);

void func_801AEF88(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEF90);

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
