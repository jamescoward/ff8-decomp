/**
 * @file effect_074_C564.c
 * @brief LV?Death (Quistis)
 */
#include "common.h"
#include "effect/effect_074_C564.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/effect_074_BA54.h"
#include "effect/lib/particle.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle.h"
#include "battle/bc_object12.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "psxsdk/libetc.h"
#include "effect/lib/tables.h"
#include "effect/lib/list.h"
#include "effect/lib/strands.h"

void func_801AFA58(EffectEntity *entity);

void func_801AFB7C(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801AF6A0(EffectEntity *entity);

void func_801AD88C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AD368_record;

static void func_801AD740(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801ACE34_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801ACE04_arg0;

void func_801ACADC(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801ACEBC_arg1;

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
} func_801ACEBC_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AD0AC_scratch;

s32 func_801AD0AC(func_801ACEBC_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801DFC24;

static void func_801ACEBC(func_801ACEBC_arg0 *arg0, func_801ACEBC_arg1 *arg1, u16 arg2);

void func_801AC564(EffectDrawScript *script);

void func_801AD5B0(SVECTOR *arg0);

static s32 func_801AF8A8(EffectEntity *entity);

void func_801AF8A0(EffectEntity *entity);

void func_801AF878(EffectEntity *entity);

void func_801AF838(EffectEntity *entity);

void func_801AF7B8(EffectEntity *entity);

void func_801AF764(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AE3E4(EffectEntity *entity);

void func_801ADFC4(EffectEntity *entity);

void func_801ADF5C(EffectEntity *entity);

void func_801ADC04(EffectEntity *entity);

void func_801ADBA8(EffectEntity *entity);

void func_801ADB80(EffectEntity *entity);

void func_801ADAD8(EffectEntity *entity);

void func_801ADA70(EffectEntity *entity);

void func_801ADA10(EffectEntity *entity);

void func_801ACA34(EffectEntity *entity);

static void func_801AC9EC(EffectEntity *entity);

void func_801AC990(EffectEntity *entity);

s32 func_801AC7D4(EffectEntity *entity);

void func_801AC564(EffectDrawScript *script) {
    EffectModel *model = script->model;
    EffectPoseTables *tables = script->tables;
    s32 slot = script->slot;
    EffectDrawList *list = &script->list;
    SVECTOR from;
    SVECTOR to;
    s32 i;

    list->held = script->unk29A;
    list->unk024 = script->unk29C;
    list->sources = tables->sources;
    list->unk228 = tables->unk044;
    list->targets = tables->targets;
    list->frames = tables->frames;
    g_effectDrawList = list;
    if (tables->ready == 0) {
        effectPoseTablesRelocate(tables);
        tables->ready = 1;
    }
    g_effectDrawList->slot = slot;
    g_effectDrawList->strandLen = 1;
    g_effectDrawList->parts[0] =
        script->animSet->anims[script->anim].parts[script->unk2B].half[0].unk0;
    g_effectDrawList->span = script->unk29E;
    func_801ABA54();
    if (g_effectDrawList->unk024 == 4) {
        effectTrailPush(script);
    }
    effectStrandsAim(script);
    if (g_effectDrawList->unk024 == 1) {

        ((void (*)())effectStrandsSeed)(script);
    }
    if (g_effectDrawList->unk024 == 3) {
        effectStrandsPush(script);
    }
    from = D_800EF2D0[g_effectDrawList->slot].pos;
    to = D_800EF2D0[g_effectDrawList->parts[0]].pos;
    from.vx -= to.vx;
    from.vy -= to.vy;
    from.vz -= to.vz;
    g_effectDrawList->spread =
        SquareRoot0(from.vx * from.vx + from.vy * from.vy + from.vz * from.vz);
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AC7D4);

void func_801AC8FC(s16 slot) {
    BattleEffectSlot *entry = &D_800EF2D0[slot];

    s16 span = (s16)((u16)entry->unk03C - entry->unk036) * 3;

    if (span > 0x4000) {
        span = 0x4000;
    } else if (span < 0x400) {
        span = 0x400;
    }
    g_effectDrawList->unk21C = span;
    g_effectDrawList->unk218 = span;
    g_effectDrawList->unk214 = span;
}

void func_801AC990(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801AC564(script);
        func_801AC7D4(entity);
        entity->pc++;
    }
}

static void func_801AC9EC(EffectEntity *entity) {
    if (func_801AC7D4(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACA34(EffectEntity *entity) {
}

static s32 func_801ACA3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC990, func_801AC9EC, func_801ACA34 };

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

void func_801ACADC(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801ACC50(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801ACADC(slot, arg0, arg1);
        }
    }
}

void func_801ACCD4(s16 arg0, s16 arg1) {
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
            func_801ACADC(slot, arg0, arg1);
        }
    }
}

void func_801ACD6C(s16 arg0, s16 arg1) {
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
            func_801ACADC(slot, arg0, arg1);
        }
    }
}

void func_801ACE04(func_801ACE04_arg0 *arg0, s16 arg1) {
    func_801ACADC(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801ACE34(func_801ACE34_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801ACEBC(func_801ACEBC_arg0 *arg0, func_801ACEBC_arg1 *arg1, u16 arg2) {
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

void func_801ACF7C(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801ACFB0(EffectEntity *entity) {
    func_801ACEBC_arg0 *task = (func_801ACEBC_arg0 *)entity;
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

s32 func_801AD04C(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AD0AC(func_801ACEBC_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AD0AC_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AD0AC_scratch));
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
    scratch->unk20.unk10 = D_801DFC24;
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
    func_800B36B8(sizeof(func_801AD0AC_scratch));
    return arg2;
}


static void func_801AD350(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AD368(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AD368_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AD368_record *)(entry->unk30 + entry->unk30[arg1]);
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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AD478);

static void func_801AD558(EffectEntity *arg0, void *arg1, func_801ACEBC_arg1 *arg2, u16 arg3) {
    func_801ACEBC(effectSpawnTask(&D_801E4780, arg1, sizeof(func_801ACEBC_arg0), arg0), arg2, arg3);
}

void func_801AD5B0(SVECTOR *arg0) {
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

static void func_801AD740(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AD5B0(&pos);
}

void func_801AD778(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D9168 >= 63) {
            D_801D9168 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D9168 < 0) {
            D_801D9168 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D916A += 0x100;
        if (D_801D916A > ONE) {
            D_801D916A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D916A -= 0x100;
        if (D_801D916A < 0) {
            D_801D916A = 0;
        }
    }
    func_801AD740(arg0, D_801D9168, D_801D916A);
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AD88C);

void func_801ADA10(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADA70);

void func_801ADAD8(EffectEntity *entity) {
}

static s32 func_801ADAE0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADA10, func_801ADA70, func_801ADAD8 };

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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADB80);

void func_801ADBA8(EffectEntity *entity) {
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

void func_801ADC04(EffectEntity *entity) {
}

static s32 func_801ADC0C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADB80, func_801ADBA8, func_801ADC04 };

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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADCAC);

void func_801ADCEC(EffectEntity *entity) {
    if (entity->unk024 >= 0xE) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD20(void) {
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADD28);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADF5C);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801ADFC4);

void func_801AE3E4(EffectEntity *entity) {
}

static s32 func_801AE3EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADF5C, func_801ADFC4, func_801AE3E4 };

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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AE48C);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AE52C);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEB88);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEDD4);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEE28);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEEE8);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEEF8);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AEFC8);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF118);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF1A8);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF308);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF38C);

void func_801AF408(void) {
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF410);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF548);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF600);

static void func_801AF67C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF698(void) {
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AF6A0);

void func_801AF754(void) {
}

void func_801AF75C(void) {
}

void func_801AF764(EffectEntity *entity) {
    func_801AD88C(entity);
    effectSpawnTask(&D_801DEEC0, func_801AF6A0, 0x48, entity);
    entity->pc++;
}

void func_801AF7B8(EffectEntity *entity) {
    if (D_801AFED4->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF838(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AFED4->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF878(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF8A0(EffectEntity *entity) {
}

static s32 func_801AF8A8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF764, func_801AF7B8, func_801AF838,
                                  func_801AF878, func_801AF8A0 };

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

static void func_801AF968(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF97C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF990(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DED70;
        D_801DED70 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DED70;
        D_801DED70 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AFA00(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DFE80, func_801AF8A8, 0x58, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_C564", func_801AFA58);

static void func_801AFAB8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AFACC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AFAF4(EffectEntity *entity) {
    func_800B2FF8(D_801B0340, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AFB38(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AFB60(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFB7C(EffectEntity *entity) {
}

s32 func_801AFB84(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF968, func_801AF97C, func_801AF990, func_801AFA00, func_801AFA58,
        func_801AFAB8, func_801AFACC, func_801AFAF4, func_801AFB38, func_801AFB60,
        func_801AFB7C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DFC28;
        D_801DFC24 = (s32)D_801DFC30;
    } else {
        g_effectPrimCursor = D_801DFC2C;
        D_801DFC24 = (s32)D_801DFC34;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801DF170 = 0;
    entity->unk05E = 0;
    D_801DF172 = 0;
    entity->unk05E += func_800B2B68(&D_801DFE80);
    entity->unk05E += func_800B2B68(&D_801DEEC0);
    entity->unk05E += func_800B2B68(&D_801E4780);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E0CF0);
    entity->unk05E += func_800B2B68(&D_801E43B0);
    entity->unk05E += func_800B2B68(&D_801DF150);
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
