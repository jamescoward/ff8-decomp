/**
 * @file effect_084_F7AC.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/effect_084_F7AC.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/effect_084_D6C8.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/effect_084.h"
#include "effect/lib/pose.h"
#include "effect/effect_084_E868.h"
#include "effect/effect_084_1F04.h"
#include "effect/effect_084_5134.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "psxsdk/inline_c.h"

void func_801B08F8(void);

void func_801B0920(void);

s32 func_801B0E78(D_801DE1CC_unk0 *arg0, s16 *arg1);

void func_801B01AC(void);

static s32 func_801B0D80(D_801DE1CC_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_801B0F08_arg0;

void func_801B0CE4(D_801DE1CC_unk0 *arg0, s16 *arg1);

#define FUNC_801B0D80_END 0x7FFF

#define FUNC_801B0CE4_VALUE_7FFE 0x7FFE

s32 func_801B443C(EffectEntity *entity);

void func_801B404C(EffectEntity *entity);

void func_801B4340(EffectEntity *entity);

static void func_801B1F2C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
} D_801EB63C_Struct;

extern D_801EB63C_Struct D_801EB63C;

extern func_800BB368_out D_801E4B7C;

extern EffectMesh D_801E870C;

extern func_800B3B54_arg2 D_801E163C;

extern SVECTOR D_801E875C[];

extern EffectRenderPart D_801E872C;

void func_801B2494(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801EB63C_Struct *arg3);

void func_801B23F4(D_801EB63C_Struct *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3);

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
} func_801B2494_vertex;

typedef struct {
    /** 0x00 */ u16 unk0[3];
    /** 0x06 */ u16 unk6;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801B2494_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801B2494_quad;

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
    /** 0x54 */ VECTOR unk54;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ s16 unk70;
    /** 0x72 */ s16 unk72;
} func_801B2494_work;

void func_801B4A64(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B1A08_record;

static void func_801B1DE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x830-byte task that func_801AF7AC spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[487];
} func_801AF7AC_task;

s32 func_801AF824(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801B14D4_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801B14A4_arg0;

void func_801B117C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

struct func_801B0928_arg0 {
    /** 0x00 */ u16 *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
};

extern func_801B0928_arg0 D_801E15AC;

extern func_801B0928_arg0 D_801E15F4;

extern func_801B0928_arg0 D_801E144C;

extern func_801B0928_arg0 D_801E1494;

extern func_801B0928_arg0 D_801E1540;

extern func_801B0928_arg0 D_801E1404;

void func_801B0928(func_801B0928_arg0 *arg0, SVECTOR *arg1, s16 arg2);

s32 func_801B03DC(void);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801B155C_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801B174C_scratch;

// This task keeps an s16 at 0x60, where other tasks use EffectEntity's unk060 as separate bytes or the start of an SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ s16 unk60;
} func_801B3A00_arg0;

// This task keeps a VECTOR at 0x30, where EffectEntity has the two SVECTORs unk030 and unk038.
typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ VECTOR unk30;
} func_801B3B80_arg0;

// This script keeps an s16 at 0x60, where EffectEntity has unk060 as separate bytes or the start of an SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad00[0x29];
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x58 - 0x2A];
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ u8 pad5C[0x60 - 0x5C];
    /** 0x60 */ s16 unk60;
} func_801B3998_arg0;

extern func_801B155C_arg1 D_801DE1D4;

extern EffectPoseModel D_801ECB28;

extern EffectPoseModel D_801EF020;

extern EffectPoseModel D_801EDDE8;

extern u8 D_801EB694[];

s32 func_801B174C(func_801B155C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E4910;

void func_801B1C50(SVECTOR *arg0);

static s32 func_801B4794(EffectEntity *entity);

void func_801B3AB0(EffectEntity *entity);

void func_801B3A4C(EffectEntity *entity);

void func_801B3A00(EffectEntity *entity);

void func_801B3998(EffectEntity *entity);

void func_801B2044(EffectEntity *arg0);

void func_801B207C(EffectEntity *entity);

void func_801B212C(EffectEntity *entity);

void func_801B2188(EffectEntity *entity);

void func_801B2298(EffectEntity *entity);

void func_801B22E0(EffectEntity *entity);

void func_801B478C(EffectEntity *entity);

void func_801B4764(EffectEntity *entity);

void func_801B4724(EffectEntity *entity);

void func_801B46A4(EffectEntity *entity);

void func_801B4650(EffectEntity *entity);

void func_801B10D4(EffectEntity *entity);

void func_801B108C(EffectEntity *entity);

static void func_801B1030(EffectEntity *entity);

void func_801AFF74(EffectEntity *entity);

void func_801AFF14(EffectEntity *entity);

void func_801AFE5C(EffectEntity *entity);

void func_801AFDB4(EffectEntity *entity);

void func_801AFD6C(EffectEntity *entity);

void func_801AFCC0(EffectEntity *entity);

void func_801AFC18(EffectEntity *entity);

void func_801AFBBC(EffectEntity *entity);

void func_801AFAE4(EffectEntity *entity);

void func_801AF7AC(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AF7AC_task *task;

    task = effectSpawnTask(&D_801E85EC, arg1, sizeof(func_801AF7AC_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801AF824(func_801A745C_arg0 *arg0) {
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
    req.unk48 = (SVECTOR *)&D_801E3A4C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801AE9FC, (EffectDrawRequest *)&req);
}

void func_801AF954(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = (SVECTOR *)&D_801E3A4C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801AE9FC, (EffectDrawRequest *)&req);
}

void func_801AFA80(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = task->unk1C.vx;
    req.unk0.t[1] = task->unk1C.vy;
    req.unk0.t[2] = task->unk1C.vz;
    req.unk48 = (SVECTOR *)&D_801E3A4C;
    effectPoseWalk(task->unk94, func_801AE9FC, (EffectDrawRequest *)&req);
}

void func_801AFAE4(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (task->unk24 >= 24) {
        BattleEffectSlot *slot = &D_800EF2D0[task->unk2C];

        effectPoseInit(task->unk74, task->unk94, task->unk78);
        task->unk1C = slot->pos;
        task->unk50.vz = 0x1000;
        task->unk50.vy = 0x1000;
        task->unk50.vx = 0x1000;
        task->unk88 = -0x200;
        task->unk1C.vy -= 0x400;
        task->unk1C.vz += 0x200;
        func_801AF824(task);
        task->unk29++;
    }
}

void func_801AFBBC(EffectEntity *entity) {

    if (func_801A0338(3) != 0 || func_801AF824((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AFC18(EffectEntity *entity) {
}

static s32 func_801AFC20(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFAE4, func_801AFBBC, func_801AFC18 };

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

void func_801AFCC0(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk2C];

    effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk1C = slot->pos;
    arg0->unk1C.vy = 0;
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    func_801AF824(arg0);
    arg0->unk29++;
}

void func_801AFD6C(EffectEntity *entity) {
    if (func_801AF824((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AFDB4(EffectEntity *entity) {
}

static s32 func_801AFDBC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFCC0, func_801AFD6C, func_801AFDB4 };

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

void func_801AFE5C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    func_801A0378();
    effectPoseInit(task->unk74, task->unk94, task->unk78);
    task->unk1C = slot->pos;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk60.vx = -128;
    func_801AF824(task);
    entity->pc++;
}

void func_801AFF14(EffectEntity *entity) {
    if (func_801A0338(4) != 0) {
        func_801A03AC();
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    func_801AF824((func_801A745C_arg0 *)entity);
}

void func_801AFF74(EffectEntity *entity) {
}

static s32 func_801AFF7C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFE5C, func_801AFF14, func_801AFF74 };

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

static void func_801B001C(SVECTOR *arg0) {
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

void func_801B01AC(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801DE1CC->unkDA);
    effectMatrixRotX(&mtx, D_801DE1CC->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801DE1CC->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801DE1CC->unkCE) {
    case 0:
        pos.vx = D_801DE1CC->unk5C.vx + moved.vx;
        pos.vy = D_801DE1CC->unk5C.vy + moved.vy;
        pos.vz = D_801DE1CC->unk5C.vz + moved.vz;
        D_801DE1CC->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801DE1CC->unk54.vx + moved.vx;
        pos.vy = D_801DE1CC->unk54.vy + moved.vy;
        pos.vz = D_801DE1CC->unk54.vz + moved.vz;
        D_801DE1CC->unk5C.vx = pos.vx + moved.vx;
        D_801DE1CC->unk5C.vy = pos.vy + moved.vy;
        D_801DE1CC->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801DE1CC->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801DE1CC->unkE0;
    D_800F02A0 = D_801DE1CC->unkDC;
}

s32 func_801B03DC(void) {
    s32 result = 0;

    D_801DE1CC->unkE2 = D_801DE1CC->unkE2 + 1;
    if (D_801DE1CC->unk50 == NULL) {
        D_801DE1CC->unkD2 = D_801DE1CC->unkD2 + D_801DE1CC->unkD4;
        if (D_801DE1CC->unkD4 > 0) {
            if (D_801DE1CC->unkD6 < D_801DE1CC->unkD2) {
                D_801DE1CC->unkD2 = D_801DE1CC->unkD6;
            }
        } else if (D_801DE1CC->unkD4 < 0) {
            if (D_801DE1CC->unkD2 < D_801DE1CC->unkD6) {
                D_801DE1CC->unkD2 = D_801DE1CC->unkD6;
            }
        }
        D_801DE1CC->unkD0 = D_801DE1CC->unkD0 + D_801DE1CC->unkD2;
    } else {
        D_801DE1CC->unkD0 = *D_801DE1CC->unk50;
        if (D_801DE1CC->unkD0 != 0x1000) {
            D_801DE1CC->unk50++;
        }
    }
    if (D_801DE1CC->unkD0 >= 0x1000) {
        D_801DE1CC->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801DE1CC->unkB4 == 0) {
        s16 a = D_801DE1CC->unkC2;
        s16 b = D_801DE1CC->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801DE1CC->unkD8 = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801DE1CC->unkC2;
        s16 b = D_801DE1CC->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801DE1CC->unkD8 = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801DE1CC->unkB6) {
    case 0:
        {
            s16 a = D_801DE1CC->unkC6;
            s16 b = D_801DE1CC->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801DE1CC->unkDA = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801DE1CC->unkC6;
            s16 b = D_801DE1CC->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801DE1CC->unkDA = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801DE1CC->unkB8 == 0) {
        s16 a = D_801DE1CC->unkCA;
        s16 b = D_801DE1CC->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801DE1CC->unkDC = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801DE1CC->unkCA;
        s16 b = D_801DE1CC->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801DE1CC->unkDC = (a + (b - a) * D_801DE1CC->unkD0 / 4096) & 0xFFF;
    }
    D_801DE1CC->unkE0 = D_801DE1CC->unkBA + (D_801DE1CC->unkBC - D_801DE1CC->unkBA) * D_801DE1CC->unkD0 / 4096;
    D_801DE1CC->unkDE = D_801DE1CC->unkBE + (D_801DE1CC->unkC0 - D_801DE1CC->unkBE) * D_801DE1CC->unkD0 / 4096;
    switch (D_801DE1CC->unkCE) {
    case 0:
        D_801DE1CC->unk5C.vx = D_801DE1CC->unk64.vx + (D_801DE1CC->unk6C.vx - D_801DE1CC->unk64.vx) * D_801DE1CC->unkD0 / 4096;
        D_801DE1CC->unk5C.vy = D_801DE1CC->unk64.vy + (D_801DE1CC->unk6C.vy - D_801DE1CC->unk64.vy) * D_801DE1CC->unkD0 / 4096;
        D_801DE1CC->unk5C.vz = D_801DE1CC->unk64.vz + (D_801DE1CC->unk6C.vz - D_801DE1CC->unk64.vz) * D_801DE1CC->unkD0 / 4096;
        break;
    case 1:
        D_801DE1CC->unk54.vx = D_801DE1CC->unk74.vx + (D_801DE1CC->unk7C.vx - D_801DE1CC->unk74.vx) * D_801DE1CC->unkD0 / 4096;
        D_801DE1CC->unk54.vy = D_801DE1CC->unk74.vy + (D_801DE1CC->unk7C.vy - D_801DE1CC->unk74.vy) * D_801DE1CC->unkD0 / 4096;
        D_801DE1CC->unk54.vz = D_801DE1CC->unk74.vz + (D_801DE1CC->unk7C.vz - D_801DE1CC->unk74.vz) * D_801DE1CC->unkD0 / 4096;
        break;
    }
    func_801B01AC();
    return result;
}

void func_801B08F8(void) {
    effectZeroWords(D_801DE1CC, sizeof(D_801DE1CC_Struct));
}

void func_801B0920(void) {
}

void func_801B0928(func_801B0928_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801DE1CC->unkE8);
    D_801DE1CC->unkAC = arg0;
    D_801DE1CC->unkE2 = 0;
    D_801DE1CC->unkD0 = 0;
    D_801DE1CC->unk50 = arg0->unk0;
    D_801DE1CC->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801DE1CC->unkC2 = arg0->unk2A;
        D_801DE1CC->unkC6 = arg0->unk2E;
        D_801DE1CC->unkCA = arg0->unk32;
        D_801DE1CC->unkBA = arg0->unk36;
        D_801DE1CC->unkBE = arg0->unk26;
        break;
    case 1:
        D_801DE1CC->unkC2 = D_801DE1CC->unkD8;
        D_801DE1CC->unkC6 = D_801DE1CC->unkDA;
        D_801DE1CC->unkCA = D_801DE1CC->unkDC;
        D_801DE1CC->unkBA = D_801DE1CC->unkE0;
        D_801DE1CC->unkBE = D_801DE1CC->unkDE;
        break;
    }
    D_801DE1CC->unkD2 = arg0->unk3A;
    D_801DE1CC->unkD4 = arg0->unk3C;
    D_801DE1CC->unkD6 = arg0->unk3E;
    D_801DE1CC->unkCE = arg0->unk24;
    D_801DE1CC->unkC4 = arg0->unk2C;
    D_801DE1CC->unkC8 = arg0->unk30;
    D_801DE1CC->unkCC = arg0->unk34;
    D_801DE1CC->unkB4 = arg0->unk40;
    D_801DE1CC->unkB6 = arg0->unk42;
    D_801DE1CC->unkB8 = arg0->unk44;
    D_801DE1CC->unkBC = arg0->unk38;
    D_801DE1CC->unkC0 = arg0->unk28;
    D_801DE1CC->unkC6 = (D_801DE1CC->unkC6 + D_801DE1CC->unkE8) & 0xFFF;
    D_801DE1CC->unkC8 = (D_801DE1CC->unkC8 + D_801DE1CC->unkE8) & 0xFFF;
    switch (D_801DE1CC->unkCE) {
    case 0:
        D_801DE1CC->unk64 = D_801DE1CC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801DE1CC->unk64.vx += out.vx;
        D_801DE1CC->unk64.vy += out.vy;
        D_801DE1CC->unk64.vz += out.vz;
        D_801DE1CC->unk6C = D_801DE1CC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801DE1CC->unk6C.vx += out.vx;
        D_801DE1CC->unk6C.vy += out.vy;
        D_801DE1CC->unk6C.vz += out.vz;
        break;
    case 1:
        D_801DE1CC->unk74 = D_801DE1CC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801DE1CC->unk74.vx += out.vx;
        D_801DE1CC->unk74.vy += out.vy;
        D_801DE1CC->unk74.vz += out.vz;
        D_801DE1CC->unk7C = D_801DE1CC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801DE1CC->unk7C.vx += out.vx;
        D_801DE1CC->unk7C.vy += out.vy;
        D_801DE1CC->unk7C.vz += out.vz;
        break;
    }
    func_801B03DC();
}

void func_801B0CE4(D_801DE1CC_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_801B0CE4_VALUE_7FFE) {
            arg0->unkA = *arg1;
        } else {
            arg0->unkA = *data;
        }
        data++;
        arg0->unkC = *data++;
        break;
    case 2:
        arg0->unk10 = *data++;
        break;
    }
    arg0->unk4 = data;
}

static s32 func_801B0D80(D_801DE1CC_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_801B0D80_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_801B0D80_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801DE1CC->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_801B0E78(D_801DE1CC_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_801B0D80(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_801B0CE4(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_801B0F08(func_801B0F08_arg0 *arg0) {
    D_801DE1CC->unkE6 = 0;
    D_801DE1CC->unk0[0].unk0 = arg0->unk0;
    D_801DE1CC->unk0[1].unk0 = arg0->unk4;
    D_801DE1CC->unk0[2].unk0 = arg0->unk8;
    D_801DE1CC->unk0[3].unk0 = arg0->unkC;
    func_801B0CE4(&D_801DE1CC->unk0[0], &D_801DE1CC->unk5C.vy);
    func_801B0CE4(&D_801DE1CC->unk0[1], &D_801DE1CC->unkDE);
    func_801B0CE4(&D_801DE1CC->unk0[2], &D_801DE1CC->unkD8);
    func_801B0CE4(&D_801DE1CC->unk0[3], &D_801DE1CC->unkDA);
}

void func_801B0FA8(void) {
    func_801B0E78(&D_801DE1CC->unk0[0], &D_801DE1CC->unk5C.vy);
    func_801B0E78(&D_801DE1CC->unk0[1], &D_801DE1CC->unkDE);
    func_801B0E78(&D_801DE1CC->unk0[2], &D_801DE1CC->unkD8);
    func_801B0E78(&D_801DE1CC->unk0[3], &D_801DE1CC->unkDA);
    D_801DE1CC->unkE6++;
    func_801B01AC();
}

static void func_801B1030(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B108C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B10D4(EffectEntity *entity) {
}

static s32 func_801B10DC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1030, func_801B108C, func_801B10D4 };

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

void func_801B117C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801B12F0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B117C(slot, arg0, arg1);
        }
    }
}

void func_801B1374(s16 arg0, s16 arg1) {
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
            func_801B117C(slot, arg0, arg1);
        }
    }
}

void func_801B140C(s16 arg0, s16 arg1) {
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
            func_801B117C(slot, arg0, arg1);
        }
    }
}

void func_801B14A4(func_801B14A4_arg0 *arg0, s16 arg1) {
    func_801B117C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801B14D4(func_801B14D4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801B155C(func_801B155C_arg0 *arg0, func_801B155C_arg1 *arg1, u16 arg2) {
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

void func_801B161C(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801B1650(EffectEntity *entity) {
    func_801B155C_arg0 *task = (func_801B155C_arg0 *)entity;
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

s32 func_801B16EC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801B174C(func_801B155C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801B174C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801B174C_scratch));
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
    scratch->unk20.unk10 = D_801E4910;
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
    func_800B36B8(sizeof(func_801B174C_scratch));
    return arg2;
}


static void func_801B19F0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B1A08(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B1A08_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B1A08_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801B1B18(EffectEntity *entity) {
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
    func_801B1A08((BattleEffectSlot *)&entity->unk030, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1B18);
#endif

static void func_801B1BF8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), func_801B155C_arg1 *arg2, u16 arg3) {
    func_801B155C(effectSpawnTask(&D_801E6D4C, arg1, sizeof(func_801B155C_arg0), arg0), arg2, arg3);
}

void func_801B1C50(SVECTOR *arg0) {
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

static void func_801B1DE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B1C50(&pos);
}

void func_801B1E18(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DE1D0 >= 63) {
            D_801DE1D0 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DE1D0 < 0) {
            D_801DE1D0 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DE1D2 += 0x100;
        if (D_801DE1D2 > ONE) {
            D_801DE1D2 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DE1D2 -= 0x100;
        if (D_801DE1D2 < 0) {
            D_801DE1D2 = 0;
        }
    }
    func_801B1DE0(arg0, D_801DE1D0, D_801DE1D2);
}

static void func_801B1F2C(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B4E68, sizeof(D_801B4E68_Struct));
    D_801B4E68->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801B4E68->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801B4E68->unk8.vx - D_801B4E68->unk0.vx;
    delta.vz = D_801B4E68->unk8.vz - D_801B4E68->unk0.vz;
    D_801B4E68->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801B2044(EffectEntity *arg0) {
    func_801B08F8();
    arg0->pc++;
}

void func_801B207C(EffectEntity *entity) {
    if (func_801A0358(1) != 0) {
        func_801B0928(&D_801E1404, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B20D4(EffectEntity *entity) {
    if (func_801B03DC() == 1) {
        func_801B0928(&D_801E144C, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B212C(EffectEntity *entity) {
    func_801B03DC();
    if (func_801A0358(2) != 0) {
        func_801B0928(&D_801E1494, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B2188(EffectEntity *entity) {
    func_801B03DC();
    if (func_801A0358(3) != 0) {
        func_801B0928(&D_801E1540, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B21E4(EffectEntity *entity) {
    if (func_801B03DC() == 1) {
        func_801B0928(&D_801E15AC, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B223C(EffectEntity *entity) {
    func_801B03DC();
    if (func_801A0358(4) != 0) {
        func_801B0928(&D_801E15F4, &D_801B4E68->unk0, 0);
        entity->pc++;
    }
}

void func_801B2298(EffectEntity *entity) {
    func_801B03DC();
    if (func_801A0358(5) != 0) {
        entity->pc++;
    }
}

void func_801B22E0(EffectEntity *entity) {
    func_801B0920();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2320(EffectEntity *entity) {
}

s32 func_801B2328(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_801B2044, func_801B207C, func_801B20D4, func_801B212C, func_801B2188,
        func_801B21E4, func_801B223C, func_801B2298, func_801B22E0, func_801B2320
    };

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

void func_801B23F4(D_801EB63C_Struct *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(D_801EB63C_Struct));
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

void func_801B2494(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801EB63C_Struct *arg3) {
    void *head;
    func_801B2494_vertex *verts;
    EffectJoint *joints;
    u32 *part;
    s32 parts;
    BattleEffectSlot *slot;
    func_801B2494_vertex *vertex;
    func_801B2494_work *work;
    func_801B2494_triangle *triangle;
    func_801B2494_quad *quad;
    POLY_GT4 *poly;
    POLY_GT3 *poly3;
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
    head = *arg3->unk4C;
    joints = arg0->skeleton->joints;
    verts = arg3->unk44->unk004;
    parts = *part;
    slot = arg3->unk48;
    part++;
    work = func_800B3698(sizeof(func_801B2494_work));
    work->unk50 = slot->unk07C;
    work->unk48 = slot->unk028.word & 0xFFFFFF;
    work->unk4C = work->unk48 | 0x2C000000;
    work->unk48 |= 0x24000000;
    work->unk70 = arg3->unk54;
    work->unk72 = arg3->unk56;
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
                    work->unk54.vx = work->unk28.vx;
                    work->unk54.vy = work->unk28.vy - work->unk72;
                    work->unk54.vz = 0;
                    work->unk64 = work->unk54.vx * work->unk54.vx + work->unk54.vy * work->unk54.vy;
                    work->unk64 = SquareRoot0(work->unk64);
                    if (work->unk70 - 0x80 >= work->unk64) {
                        vertex->unk8 = 0x80;
                    } else if (work->unk70 >= work->unk64) {
                        vertex->unk8 = work->unk70 - work->unk64;
                    } else {
                        vertex->unk8 = 0;
                    }
                    vertex->unk8 = vertex->unk8 * 2 / 3;
                    vertex->unk0 = work->unk28;
                    vertex++;
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            triangles = *stream++;
            quads = *stream++;
            stream += 4;
            triangle = (func_801B2494_triangle *)stream;
            vertex = verts;
            poly3 = head;
            for (j = 0; j < triangles; triangle++, j++) {
                work->unk38 = triangle->unk0[0] & 0xFFF;
                work->unk3C = triangle->unk0[1] & 0xFFF;
                work->unk40 = triangle->unk0[2] & 0xFFF;
                gte_ldv3(&vertex[work->unk38].unk0, &vertex[work->unk3C].unk0, &vertex[work->unk40].unk0);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk68);
                if (work->unk68 <= 0) {
                    continue;
                }
                setPolyGT3(poly3);
                setSemiTrans(poly3, 1);
                gte_avsz3();
                gte_stotz(&work->unk6C);
                work->unk6C >>= 2;
                gte_stsxy3_gt3(poly3);
                *(s32 *)&poly3->u0 = triangle->unk8;
                *(s32 *)&poly3->u1 = triangle->unkC;
                *(u16 *)&poly3->u2 = triangle->unk6;
                poly3->r0 = poly3->g0 = poly3->b0 = vertex[work->unk38].unk8;
                poly3->r1 = poly3->g1 = poly3->b1 = vertex[work->unk3C].unk8;
                poly3->r2 = poly3->g2 = poly3->b2 = vertex[work->unk40].unk8;
                addPrim(&arg1[work->unk6C], poly3);
                poly3++;
            }
            quad = (func_801B2494_quad *)triangle;
            poly = (POLY_GT4 *)poly3;
            for (j = 0; j < quads; quad++, j++) {
                work->unk38 = quad->unk0[0] & 0xFFF;
                work->unk3C = quad->unk0[1] & 0xFFF;
                work->unk40 = quad->unk0[2] & 0xFFF;
                gte_ldv3(&vertex[work->unk38].unk0, &vertex[work->unk3C].unk0, &vertex[work->unk40].unk0);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk68);
                if (work->unk68 <= 0) {
                    continue;
                }
                setPolyGT4(poly);
                setSemiTrans(poly, 1);
                gte_stsxy3_gt3(poly);
                work->unk44 = quad->unk0[3] & 0xFFF;
                gte_ldv0(&vertex[work->unk44].unk0);
                gte_rtps();
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz(&work->unk6C);
                work->unk6C >>= 2;
                *(s32 *)&poly->u0 = quad->unk8;
                *(s32 *)&poly->u1 = quad->unkC;
                *(u16 *)&poly->u2 = quad->unk10;
                *(u16 *)&poly->u3 = quad->unk12;
                poly->r0 = poly->g0 = poly->b0 = vertex[work->unk38].unk8;
                poly->r1 = poly->g1 = poly->b1 = vertex[work->unk3C].unk8;
                poly->r2 = poly->g2 = poly->b2 = vertex[work->unk40].unk8;
                poly->r3 = poly->g3 = poly->b3 = vertex[work->unk44].unk8;
                addPrim(&arg1[work->unk6C], poly);
                poly++;
            }
            head = poly;
        }
    }
    *arg3->unk4C = head;
    func_800B36B8(sizeof(func_801B2494_work));
}

void func_801B2CE0(D_801EB63C_Struct *arg0) {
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
    func_801B2494(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801B2494(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

void func_801B2F2C(EffectEntity *entity) {
    func_801B155C_arg0 *arg0 = (func_801B155C_arg0 *)entity;

    func_801B23F4(&D_801EB63C, D_801E875C, &D_801E872C, &arg0->parts.unk30);
    entity->flags |= EFFECT_FLAG_UNK08;
}

void func_801B2F80(func_801B155C_arg0 *arg0) {
    BattleEffectSlot *slot;
    D_801EB63C_Struct *state;
    SVECTOR pos;

    if (arg0->entity.flags & EFFECT_FLAG_DONE) {
        return;
    }
    if (arg0->entity.flags & EFFECT_FLAG_UNK08) {
        slot = &arg0->parts.unk30;
        state = &D_801EB63C; // the match needs this address loaded before the calls
        D_801B4E68->unk18 = arg0;
        RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
        slot->mtx.t[0] = slot->pos.vx;
        slot->mtx.t[1] = slot->pos.vy;
        slot->mtx.t[2] = slot->pos.vz;
        ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
        func_800B3960(slot, 0xF1, 0, &pos);
        state->unk56 = pos.vy;
        func_801B2CE0(state);
    } else {
        g_effectPrimCursor = (void *)func_801B174C(arg0, &D_801E4B7C, (s32)g_effectPrimCursor);
    }
}

void func_801B3068(EffectEntity *entity) {
    func_801B155C_arg0 *arg0 = (func_801B155C_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk30.pos = slot->pos;
    arg0->parts.unk114.vz = 0x1000;
    arg0->parts.unk114.vy = 0x1000;
    arg0->parts.unk114.vx = 0x1000;
    func_801B161C(entity, 0);
    func_801B2F2C(entity);
    func_800B3B54(slot, &D_801E870C, &D_801E163C);
    func_800C2AB0(slot, 1);
    entity->pc++;
}

void func_801B3134(EffectEntity *entity) {
    // The match needs the address kept in a local so it stays live across the call.
    D_801EB63C_Struct *arg = &D_801EB63C;

    if (entity->unk136 >= 0x15) {
        func_800C4764(D_801B4E6C, 0, 0x80);
    }
    if (entity->unk136 >= 0x15) {
        arg->unk54 += 0x20;
        if (arg->unk54 >= 0x500) {
            arg->unk54 = 0x500;
        }
    }
    if (func_801A0338(2) != 0) {
        entity->flags &= ~EFFECT_FLAG_UNK08;
        entity->pc++;
    }
    func_801B16EC(entity);
}

void func_801B31F8(EffectEntity *entity) {
    if (func_801B16EC(entity) == 1) {
        func_801B161C(entity, 1);
        entity->pc++;
    }
}

void func_801B3244(EffectEntity *entity) {
    if (func_801A0338(4) != 0) {
        entity->pc++;
    }
    func_801B16EC(entity);
}

void func_801B3290(EffectEntity *entity) {
    func_801B14A4_arg0 *arg0 = (func_801B14A4_arg0 *)entity;

    func_801B16EC(entity);
    arg0->unk13A += 0x100;
    if (arg0->unk13A >= 0x1000) {
        arg0->unk13A = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    ((func_801B14D4_arg0 *)entity)->unk13C = arg0->unk13A;
    func_801B14A4(arg0, 3);
    func_801B14D4((func_801B14D4_arg0 *)entity);
}

void func_801B3314(EffectEntity *entity) {
}

s32 func_801B331C(EffectEntity *entity) {
    EffectHandler handlers[6] = {
        func_801B3068, func_801B3134, func_801B31F8, func_801B3244, func_801B3290, func_801B3314
    };

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        func_801B2F80((func_801B155C_arg0 *)entity);
    }
    if (entity->unk024 == 50 || entity->unk024 == 100) {
        func_801AF7AC(entity, func_801AFDBC, &D_801EDDE8, 344, 1, 0);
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

void func_801B3430(BattleEffectSlot *arg0) {
    BattleEffectSlot *slot = arg0;
    struct EffectAttachment *attachment;
    func_801B174C_scratch *scratch;
    MATRIX mtx;
    MATRIX work;

    scratch = func_800B3698(sizeof(func_801B174C_scratch));
    mtx = slot->mtx;
    attachment = &slot->unk060;
    func_800BC420(attachment);
    gte_MulMatrix0(&D_800F02C8, &mtx, &work);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(mtx.t);
    gte_rt();
    gte_stlvnl(work.t);
    func_800BD1B4(attachment, &work);
    // D_800F085C is a byte cursor reused here as this pointer type.
    scratch->unk20.unk04 = (func_800BB368_out *)D_800F085C;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_801E4910;
    // The render call takes and returns the effect primitive cursor as a 32-bit word.
    g_effectPrimCursor = (void *)func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, (s32)g_effectPrimCursor);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801B174C_scratch));
}

void func_801B36B4(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    CVECTOR colour = slot->unk028.cv;
    MATRIX mtx = slot->mtx;
    SVECTOR offset;

    slot->unk028.cv.r = colour.r * entity->unk058 / 16384;
    slot->unk028.cv.g = colour.g * entity->unk058 / 16384;
    slot->unk028.cv.b = colour.b * entity->unk058 / 16384;
    slot->unk028.cv.cd = 2;

    switch (entity->unk05E) {
    case 0:
        offset.vx = entity->unk05A / 256;
        offset.vy = entity->unk05A / 128;
        offset.vz = entity->unk05A / 64;
        break;
    case 1:
        offset.vx = -(entity->unk05A * 16) / ONE;
        offset.vy = entity->unk05A / 128;
        offset.vz = entity->unk05A / 64;
        break;
    case 2:
        offset.vx = entity->unk05A / 128;
        offset.vy = entity->unk05A / 256;
        offset.vz = entity->unk05A / 64;
        break;
    case 3:
        offset.vx = -(entity->unk05A * 32) / ONE;
        offset.vy = entity->unk05A / 256;
        offset.vz = entity->unk05A / 64;
        break;
    }
    slot->mtx.t[0] = mtx.t[0] + offset.vx;
    slot->mtx.t[1] = mtx.t[1] - offset.vy;
    slot->mtx.t[2] = mtx.t[2] + offset.vz;
    func_801B3430(slot);
    slot->unk028.cv = colour;
    slot->mtx = mtx;
}

void func_801B3998(EffectEntity *entity) {
    func_801B3998_arg0 *arg0 = (func_801B3998_arg0 *)entity;

    arg0->unk58 += 0x300;
    arg0->unk5A += 0x300;
    if (arg0->unk58 >= 0x1000) {
        arg0->unk58 = 0x1000;
        arg0->unk5A = 0x1000;
        arg0->unk60 = 4;
        arg0->unk29++;
    }
    func_801B36B4(entity);
}

void func_801B3A00(EffectEntity *entity) {
    func_801B3A00_arg0 *arg0 = (func_801B3A00_arg0 *)entity;

    if (--arg0->unk60 <= 0) {
        entity->pc++;
    }
    func_801B36B4(entity);
}

void func_801B3A4C(EffectEntity *entity) {
    entity->unk058 -= 0x300;
    entity->unk05A -= 0x300;
    if (entity->unk058 <= 0) {
        entity->unk058 = 0;
        entity->unk05A = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801B36B4(entity);
}

void func_801B3AB0(EffectEntity *entity) {
}

static s32 func_801B3AB8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B3998, func_801B3A00, func_801B3A4C,
                                  func_801B3AB0 };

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

void func_801B3B64(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801B3B80(EffectEntity *entity) {
    func_801B3B80_arg0 *arg0 = (func_801B3B80_arg0 *)entity;

    if (entity->unk024 >= 32) {
        entity->unk04C = &D_801B50A8;
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = ONE;
        entity->unk052 = -0x200;
        entity->unk050 = ONE;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B3BD8(EffectEntity *arg0) {
    arg0->unk050 -= 0x80;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3C0C(EffectEntity *entity) {
    if (func_801A0338(4) != 0) {
        entity->unk054 = 0x18;
        entity->pc++;
    }
}

void func_801B3C50(EffectEntity *entity) {
    entity->unk054--;
    if (entity->unk054 <= 0) {
        entity->pc++;
    }
}

static void func_801B3C84(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3CCC(EffectEntity *entity) {
}

s32 func_801B3CD4(EffectEntity *entity) {
    EffectHandler handlers[7] = {
        func_801B3B64, func_801B3B80, func_801B3BD8, func_801B3C0C,
        func_801B3C50, func_801B3C84, func_801B3CCC
    };

    handlers[entity->pc](entity);
    func_800B3960(&D_800EF2D0[entity->unk02C], 0xF1, 0, &entity->pos);
    func_801A528C(entity);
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

void func_801B3DD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801B3DF0(EffectEntity *entity) {
    func_801B3B80_arg0 *arg0 = (func_801B3B80_arg0 *)entity;

    if (entity->unk024 >= 32) {
        entity->unk04C = &D_801B5808;
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = ONE;
        entity->pos.vx = 0;
        entity->pos.vy = 0;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pos.vz = D_801DE1CC->unkE0;
        entity->unk052 = -0x200;
        entity->unk050 = ONE;
        entity->pc++;
    }
}

void func_801B3E64(EffectEntity *arg0) {
    arg0->unk050 -= 0x80;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3E98(EffectEntity *entity) {
    if (func_801A0338(3) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B3EE4(EffectEntity *entity) {
    if (func_801A0338(4) != 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801B3F30(EffectEntity *entity) {
    entity->unk050 += 0x80;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3F78(EffectEntity *entity) {
}

static s32 func_801B3F80(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801B3DD4, func_801B3DF0, func_801B3E64,
                                  func_801B3E98, func_801B3EE4, func_801B3F30,
                                  func_801B3F78 };

    handlers[entity->pc](entity);
    func_801A53D0(entity);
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

void func_801B404C(EffectEntity *entity) {
    func_800BB084(&D_801F1C70);
    func_800BD594();
    effectSpawnTask(&D_801E690C, func_801B2328, 100, entity);
    entity->pc++;
}

void func_801B40B0(EffectEntity *entity) {
    if (func_801A0270(1) != 0) {
        entity->pc++;
    }
}

void func_801B40F4(EffectEntity *entity) {
    if (func_801A0338(1) != 0) {
        func_801A0630(entity->unk02C);
        entity->pc++;
    }
}

static void func_801B4144(EffectEntity *entity) {
    if (D_801B4E68->unk46 >= 45) {
        entity->pc++;
    }
}

void func_801B417C(EffectEntity *entity) {
    if (func_801A0270(2) != 0) {
        entity->pc++;
    }
}

void func_801B41C0(EffectEntity *entity) {
    if (func_801A0338(2) != 0) {
        entity->pc++;
    }
}

static void func_801B4204(EffectEntity *entity) {
    if (D_801B4E68->unk46 >= 25) {
        entity->pc++;
    }
}

void func_801B423C(EffectEntity *entity) {
    if (func_801A0270(3) != 0) {
        entity->pc++;
    }
}

void func_801B4280(EffectEntity *entity) {
    if (func_801A0338(3) != 0) {
        entity->pc++;
    }
}

static void func_801B42C4(EffectEntity *entity) {
    if (D_801B4E68->unk46 >= 65) {
        entity->pc++;
    }
}

void func_801B42FC(EffectEntity *entity) {
    if (func_801A0270(4) != 0) {
        entity->pc++;
    }
}

void func_801B4340(EffectEntity *entity) {
    if (func_801A0338(4) != 0) {
        func_801A06A0(entity->unk02C);
        entity->pc++;
    }
}

static void func_801B4390(EffectEntity *entity) {
    if (D_801B4E68->unk46 >= 60) {
        entity->pc++;
    }
}

void func_801B43C8(EffectEntity *entity) {
    if (func_801A0270(5) != 0) {
        D_801B4E68->unk48 = 1;
        entity->pc++;
    }
}

static void func_801B4418(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B4434(EffectEntity *entity) {
}

s32 func_801B443C(EffectEntity *entity) {
    EffectHandler handlers[16] = {
        func_801B404C, func_801B40B0, func_801B40F4, func_801B4144,
        func_801B417C, func_801B41C0, func_801B4204, func_801B423C,
        func_801B4280, func_801B42C4, func_801B42FC, func_801B4340,
        func_801B4390, func_801B43C8, func_801B4418, func_801B4434
    };

    func_801A02B4(entity);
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

void func_801B4500(EffectEntity *entity) {
}

void func_801B4508(EffectEntity *entity) {
    switch (D_801B4E68->unk40) {
    case 1:
        func_801B155C(effectSpawnTask(&D_801E6D4C, func_801B331C, 0x154, entity), &D_801DE1D4, 3);
        func_801AF7AC(entity, func_801AFC20, &D_801ECB28, 0x4A0, 0, 0);
        effectSpawnTask(&D_801E6BDC, func_801B3CD4, 0x58, entity);
        effectSpawnTask(&D_801E6BDC, func_801B3F80, 0x58, entity);
        break;
    case 3:
        func_801AF7AC(entity, func_801AFF7C, &D_801EF020, 0x788, 2, 0);
        // falls through
    case 2:
        effectStartChildScript(entity, func_801B10DC, D_801EB694, 8, 15, 0);
        break;
    }
}

void func_801B4650(EffectEntity *entity) {
    func_801B1F2C(entity);
    effectSpawnTask(&D_801E3BAC, func_801B443C, 0x48, entity);
    entity->pc++;
}

void func_801B46A4(EffectEntity *entity) {
    if (D_801B4E68->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B4724(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B4E68->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B4764(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B478C(EffectEntity *entity) {
}

static s32 func_801B4794(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B4650, func_801B46A4, func_801B4724,
                                  func_801B4764, func_801B478C };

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

static void func_801B4854(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B4868(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B487C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E3A5C;
        D_801E3A5C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E3A5C;
        D_801E3A5C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B48E8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E4B6C, func_801B4794, 0x58, entity);
    entity->pc++;
}

static void func_801B4940(EffectEntity *entity) {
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

static void func_801B49A0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B49B4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B49DC(EffectEntity *entity) {
    func_800B2FF8(D_801B5B88, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B4A20(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B4A48(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B4A64(EffectEntity *entity) {
}

s32 func_801B4A6C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B4854, func_801B4868, func_801B487C, func_801B48E8, func_801B4940,
        func_801B49A0, func_801B49B4, func_801B49DC, func_801B4A20, func_801B4A48,
        func_801B4A64
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E4914;
        D_801E4910 = (s32)D_801E491C;
    } else {
        g_effectPrimCursor = D_801E4918;
        D_801E4910 = (s32)D_801E4920;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E4B6C);
    entity->unk05E += func_800B2B68(&D_801E3BAC);
    entity->unk05E += func_800B2B68(&D_801E6D4C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E690C);
    entity->unk05E += func_800B2B68(&D_801E6BDC);
    entity->unk05E += func_800B2B68(&D_801E85EC);
    entity->unk05E += func_800B2B68(&D_801E3E3C);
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
