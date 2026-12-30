/**
 * @file effect_023_D4B0.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_D4B0.h"
#include "effect/effect_023.h"
#include "effect/effect_023_1ED8.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/step.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/lib/aim.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/particle.h"
#include "effect/lib/rotz.h"
#include "effect/lib/fill.h"
#include "effect/lib/tables.h"
#include "psxsdk/libetc.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_023_C5E4.h"
#include "battle/bc_object13.h"

extern u8 D_801AF5F4[];
// effect_params.h includes this file's header, so the header can't use a type of particle.h.
extern EffectPoseTables D_801DBAC4;

s32 func_801AECFC(EffectEntity *entity);

static void func_801AE490(EffectEntity *entity);

/**
 * The 0x180-byte task that func_801AD4B0 spawns keeps a matrix, a scale, a rotation, a model pointer and other values
 * where EffectEntity has vectors and a sprite. From 0x94 on it has a pose buffer.
 */
typedef struct {
    /** 0x000 */ u8 pad00[0x1C];
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ s16 unk24;
    /** 0x026 */ u16 unk26;
    /** 0x028 */ u8 unk28;
    /** 0x029 */ u8 unk29;
    /** 0x02A */ u8 pad2A[0x30 - 0x2A];
    /** 0x030 */ MATRIX unk30;
    /** 0x050 */ VECTOR unk50;
    /** 0x060 */ SVECTOR unk60;
    /** 0x068 */ u8 pad68[0x70 - 0x68];
    /** 0x070 */ CVECTOR unk70;
    /** 0x074 */ EffectPoseModel *unk74;
    /** 0x078 */ s32 unk78;
    /** 0x07C */ s32 unk7C;
    /** 0x080 */ s16 unk80;
    /** 0x082 */ s16 unk82;
    /** 0x084 */ u8 pad84[0x86 - 0x84];
    /** 0x086 */ s16 unk86;
    /** 0x088 */ s16 unk88;
    /** 0x08A */ u8 pad8A[0x8C - 0x8A];
    /** 0x08C */ s16 unk8C;
    /** 0x08E */ s16 unk8E;
    /** 0x090 */ s16 unk90;
    /** 0x092 */ s16 unk92;
    /** 0x094 */ s32 unk94[54];
    /** 0x16C */ SVECTOR unk16C;
    /** 0x174 */ SVECTOR unk174;
    /** 0x17C */ s16 unk17C;
    /** 0x17E */ u8 pad17E[0x180 - 0x17E];
} func_801AD784_arg0;

// This task keeps four points and how each moves where an EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x6C];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
    /** 0xAC */ u8 padAC[0xB0 - 0xAC];
} func_801AE5E8_arg0; /* 0xB0 */

#define EFFECT_FRAME_ODD 0x1
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

EffectEntity *func_801AD4B0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);
s32 func_801AD658(EffectEntity *entity);
void func_801AD7E8(EffectEntity *entity, SVECTOR *arg1);
static s32 func_801AE948(EffectEntity *entity);
void func_801AEBA4(EffectEntity *entity);
void func_801AEBF0(EffectEntity *entity);
void func_801AEC34(EffectEntity *entity);
void func_801AEC94(EffectEntity *entity);
void func_801AF0D0(EffectEntity *entity);

static void func_801AE1B4(SVECTOR *arg0);

static s32 func_801AEFE8(EffectEntity *entity);

void func_801AE940(EffectEntity *entity);

void func_801AE798(EffectEntity *entity);

void func_801ADDBC(EffectEntity *entity);

void func_801ADD3C(EffectEntity *entity);

void func_801ADBA8(EffectEntity *entity);

void func_801ADA98(EffectEntity *entity);

void func_801AEFE0(EffectEntity *entity);

void func_801AEFB8(EffectEntity *entity);

void func_801AEF78(EffectEntity *entity);

void func_801AEEF8(EffectEntity *entity);

void func_801AEEA4(EffectEntity *entity);

void func_801AE10C(EffectEntity *entity);

void func_801AE0C4(EffectEntity *entity);

void func_801AE040(EffectEntity *entity);

void func_801ADF98(EffectEntity *entity);

void func_801ADF50(EffectEntity *entity);

void func_801ADE70(EffectEntity *entity);

void func_801AD9F0(EffectEntity *entity);

void func_801AD9A8(EffectEntity *entity);

void func_801AD8CC(EffectEntity *entity);

EffectEntity *func_801AD4B0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AD784_arg0 *task = effectSpawnTask(&D_801DBA94, arg1, sizeof(func_801AD784_arg0), arg0);

    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

void func_801AD528(func_801AD784_arg0 *arg0) {
    func_801AC6E8_arg2 req;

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
    req.unk48 = D_801D90C4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801AC6E8, (EffectDrawRequest *)&req);
}

s32 func_801AD658(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;
    func_801AC6E8_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D90C4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801AC6E8, (EffectDrawRequest *)&req);
}

void func_801AD784(EffectEntity *entity) {
    func_801AD784_arg0 *task = (func_801AD784_arg0 *)entity;
    func_801AC6E8_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D90C4;
    effectPoseWalk(task->unk94, func_801AC6E8, (EffectDrawRequest *)&req);
}

void func_801AD7E8(EffectEntity *entity, SVECTOR *arg1) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;
    SVECTOR offset;
    MATRIX m;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -0x200;
    m = arg0->unk30;
    ScaleMatrix(&m, &arg0->unk50);
    ApplyMatrixSV(&m, &offset, &offset);
    arg1->vx = D_801D8754->unk30.vx + offset.vx;
    arg1->vy = D_801D8754->unk30.vy + offset.vy;
    arg1->vz = D_801D8754->unk30.vz + offset.vz;
}

void func_801AD8CC(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;

    effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
    D_801AF5F0->unk48 = 1;
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk30 = D_801D8754->unk0;
    arg0->unk1C = D_801D8754->unk30;
    func_801AD658(entity);
    arg0->unk29++;
}

void func_801AD9A8(EffectEntity *entity) {
    if (func_801AD658(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD9F0(EffectEntity *entity) {
}

static s32 func_801AD9F8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD8CC, func_801AD9A8, func_801AD9F0 };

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

void func_801ADA98(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;

    if (arg0->unk24 >= 35) {
        effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
        arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
        arg0->unk30 = D_801D8754->unk0;
        arg0->unk1C = D_801D8754->unk28;
        arg0->unk16C = D_801D8754->unk28;
        func_801AD7E8((EffectEntity *)arg0, &arg0->unk174);
        func_801AD658((EffectEntity *)arg0);
        arg0->unk29++;
    }
}

void func_801ADBA8(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;
    EffectEntity *child;

    arg0->unk17C += 0x556;
    if (arg0->unk17C >= ONE) {
        arg0->unk17C = ONE;
        arg0->unk1C = D_801D8754->unk28;
        func_801AD7E8((EffectEntity *)arg0, &arg0->unk1C);
        child = func_801AD4B0((EffectEntity *)arg0, func_801AD9F8, &D_801E2D18, sizeof(arg0->unk94), 2, 0);
        child->pos = arg0->unk1C;
        effectSpawnTask(&D_801DB5C4, func_801AE948, sizeof(func_801AE5E8_arg0), (EffectEntity *)arg0);
        arg0->unk29++;
    } else {
        arg0->unk1C.vx = arg0->unk16C.vx + (arg0->unk174.vx - arg0->unk16C.vx) * arg0->unk17C / 4096;
        arg0->unk1C.vy = arg0->unk16C.vy + (arg0->unk174.vy - arg0->unk16C.vy) * arg0->unk17C / 4096;
        arg0->unk1C.vz = arg0->unk16C.vz + (arg0->unk174.vz - arg0->unk16C.vz) * arg0->unk17C / 4096;
    }
    func_801AD658((EffectEntity *)arg0);
}

void func_801ADD3C(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;

    if (arg0->unk50.vz == ONE) {
        arg0->unk50.vz = 0x800;
    } else if (arg0->unk50.vz == 0x800) {
        arg0->unk50.vz = 0x400;
    } else if (arg0->unk50.vz == 0x400) {
        arg0->unk26 |= EFFECT_FLAG_STOP;
        arg0->unk29++;
    }
    // Passing entity to either call instead of casting arg0 breaks the match.
    func_801AD7E8((EffectEntity *)arg0, &arg0->unk1C);
    func_801AD658((EffectEntity *)arg0);
}

void func_801ADDBC(EffectEntity *entity) {
}

static s32 func_801ADDC4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801ADA98, func_801ADBA8, func_801ADD3C,
                                  func_801ADDBC };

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

void func_801ADE70(EffectEntity *entity) {
    func_801AD784_arg0 *arg0 = (func_801AD784_arg0 *)entity;

    if (arg0->unk24 >= 35) {
        effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
        arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
        arg0->unk30 = D_801D8754->unk0;
        arg0->unk1C = D_801D8754->unk28;
        func_801AD658(entity);
        arg0->unk29++;
    }
}

void func_801ADF50(EffectEntity *entity) {
    if (func_801AD658(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADF98(EffectEntity *entity) {
}

static s32 func_801ADFA0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADE70, func_801ADF50, func_801ADF98 };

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

void func_801AE040(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        script->unk290 = D_801D8754->unk20;
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AE0C4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE10C(EffectEntity *entity) {
}

static s32 func_801AE114(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE040, func_801AE0C4, func_801AE10C };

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

static void func_801AE1B4(SVECTOR *arg0) {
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

static void func_801AE344(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AE1B4(&pos);
}

void func_801AE37C(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D8760 >= 63) {
            D_801D8760 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8760 < 0) {
            D_801D8760 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8762 += 0x100;
        if (D_801D8762 > ONE) {
            D_801D8762 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8762 -= 0x100;
        if (D_801D8762 < 0) {
            D_801D8762 = 0;
        }
    }
    func_801AE344(arg0, D_801D8760, D_801D8762);
}

static void func_801AE490(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF5F0, sizeof(D_801AF5F0_Struct));
    D_801AF5F0->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF5F0->unk0.vx = 0;
    D_801AF5F0->unk0.vy = 0;
    D_801AF5F0->unk0.vz = 0;
    delta.vx = D_801AF5F0->unk8.vx - D_801AF5F0->unk0.vx;
    delta.vz = D_801AF5F0->unk8.vz - D_801AF5F0->unk0.vz;
    D_801AF5F0->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801AE56C(EffectEntity *entity) {
    entity->unk04C = &D_801AF6FC;
    entity->unk056 = -0x40;
    entity->unk052 = 8;
    entity->pc++;
}

static void func_801AE598(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801AE5E0(EffectEntity *entity) {
}

static s32 func_801AE5E8(EffectEntity *entity) {
    func_801AE5E8_arg0 *arg0 = (func_801AE5E8_arg0 *)entity;
    EffectHandler handlers[3] = { func_801AE56C, func_801AE598, func_801AE5E0 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 8;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 8;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 8;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
    }
    for (i = 0; i < 4; i++) {
        entity->pos = ((func_801AE5E8_arg0 *)entity)->unk6C[i];
        func_801A5AD8(entity);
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

void func_801AE798(EffectEntity *entity) {
    MATRIX mtx;
    func_801AE5E8_arg0 *child;
    s32 count;
    s32 i;
    s32 j;

    count = 0;
    if (entity->unk024 == 0) {
        count = 8;
    } else if (entity->unk024 == 1) {
        count = 4;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < count; i++) {
        child = effectSpawnTask(&D_801DB5C4, func_801AE5E8, sizeof(func_801AE5E8_arg0), entity);
        for (j = 0; j < 4; j++) {
            child->unk6C[j] = D_801D8754->unk30;
            child->unk8C[j].vx = 0;
            child->unk8C[j].vy = (rand() & 0xFFF) + 0x400;
            child->unk8C[j].vz = 0;
            mtx = D_801D8754->unk0;
            effectMatrixRotZ(&mtx, rand() & 0xFFF);
            ApplyMatrixSV(&mtx, &child->unk8C[j], &child->unk8C[j]);
        }
    }
}

void func_801AE940(EffectEntity *entity) {
}

static s32 func_801AE948(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801AE798, func_801AE940 };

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

static void func_801AE9E0(EffectEntity *entity) {
    MATRIX mtx;
    SVECTOR pos;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    BattleEffectSlot *target = &D_800EF2D0[entity->unk02D];

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, slot->facing);
    pos.vx = 0;
    pos.vy = -0xE00;
    pos.vz = -0x400;
    ApplyMatrixSV(&mtx, &pos, &pos);
    D_801D8754->unk20 = slot->pos;
    D_801D8754->unk20.vx += pos.vx;
    D_801D8754->unk20.vy += pos.vy;
    D_801D8754->unk20.vz += pos.vz;
    pos.vx = 0;
    pos.vy = -0xE00;
    pos.vz = -0x978;
    ApplyMatrixSV(&mtx, &pos, &pos);
    D_801D8754->unk28 = slot->pos;
    D_801D8754->unk28.vx += pos.vx;
    D_801D8754->unk28.vy += pos.vy;
    D_801D8754->unk28.vz += pos.vz;
    func_800B3960(target, 0xF0, 0, &D_801D8754->unk30);
    effectMatrixLookAt(&D_801D8754->unk0, &D_801D8754->unk28, &D_801D8754->unk30);
}

void func_801AEBA4(EffectEntity *entity) {
    if (func_801A0244(1) != 0) {
        func_801AE9E0(entity);
        entity->pc++;
    }
}

void func_801AEBF0(EffectEntity *entity) {
    if (func_801A030C(1) != 0) {
        entity->pc++;
    }
}

void func_801AEC34(EffectEntity *entity) {
    if (D_801AF5F0->unk46 >= 4) {
        func_800C4764(D_801AF5F4, 0, 128);
        entity->pc++;
    }
}

void func_801AEC94(EffectEntity *entity) {
    if (func_801A0244(2) != 0) {
        entity->pc++;
    }
}

static void func_801AECD8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801AECF4(EffectEntity *entity) {
}

s32 func_801AECFC(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AEBA4, func_801AEBF0, func_801AEC34, func_801AEC94,
                                  func_801AECD8, func_801AECF4 };

    func_801A0288(entity);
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

void func_801AEDBC(EffectEntity *entity) {
}

void func_801AEDC4(EffectEntity *entity) {
    func_801A227C_arg0 *task;

    if (D_801AF5F0->unk40 == 1) {
        effectStartChildScript(entity, func_801AE114, &D_801DBAC4, 0, 0x28, 4);
        func_801AD4B0(entity, func_801ADFA0, &D_801DF828, 0xD8, 0, 0);
        func_801AD4B0(entity, func_801ADDC4, &D_801E1784, 0x58, 1, 0);
        task = effectSpawnTask(&D_801D8B64, func_801A2540, sizeof(func_801A227C_arg0), entity);
        task->unk34 = D_801D8764;
        task->unk38 = 39;
    }
}

void func_801AEEA4(EffectEntity *entity) {
    func_801AE490(entity);
    effectSpawnTask(&D_801D88D4, func_801AECFC, 0x48, entity);
    entity->pc++;
}

void func_801AEEF8(EffectEntity *entity) {
    if (D_801AF5F0->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEF78(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF5F0->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEFB8(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEFE0(EffectEntity *entity) {
}

static s32 func_801AEFE8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEEA4, func_801AEEF8, func_801AEF78,
                                  func_801AEFB8, func_801AEFE0 };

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

static void func_801AF0A8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF0BC(EffectEntity *entity) {
    entity->pc++;
}

void func_801AF0D0(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D8784;
        D_801D8784 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D8784;
        D_801D8784 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF140(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D90B4, func_801AEFE8, 0x58, entity);
    entity->pc++;
}

static void func_801AF198(EffectEntity *entity) {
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

static void func_801AF1F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF20C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF234(EffectEntity *entity) {
    func_800B2FF8(D_801AFB34, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF278(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF2A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801AF2BC(EffectEntity *entity) {
}

s32 func_801AF2C4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF0A8, func_801AF0BC, func_801AF0D0, func_801AF140, func_801AF198,
        func_801AF1F8, func_801AF20C, func_801AF234, func_801AF278, func_801AF2A0,
        func_801AF2BC
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D8E5C;
        D_801D8E58 = D_801D8E64;
    } else {
        g_effectPrimCursor = D_801D8E60;
        D_801D8E58 = D_801D8E68;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D90B4);
    entity->unk05E += func_800B2B68(&D_801D88D4);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DB5C4);
    entity->unk05E += func_800B2B68(&D_801DBA94);
    entity->unk05E += func_800B2B68(&D_801D8B64);
    entity->unk05C++;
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
