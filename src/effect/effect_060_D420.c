#include "common.h"
#include "effect/effect_060_D420.h"
#include "effect/effect_060.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/step.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_060_C5E4.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/emit.h"
#include "psxsdk/libc.h"
#include "battle/bc_object11.h"
#include "psxsdk/libetc.h"

void func_801AEDE0(EffectEntity *entity);

static void func_801AEDC4(EffectEntity *entity);

void func_801AED80(EffectEntity *entity);

void func_801AED44(EffectEntity *entity);

static void func_801AED0C(EffectEntity *entity);

void func_801AECB8(EffectEntity *entity);

void func_801AEC74(EffectEntity *entity);

s32 func_801AEDE8(EffectEntity *entity);

static void func_801AE490(EffectEntity *entity);

void func_801AF3C4(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static void func_801AE344(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x18C-byte task that func_801AD420 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x84 */ s16 unk84;
    /** 0x86 */ u8 pad86[0x94 - 0x86];
    /** 0x94 */ s32 unk94[57];
    /** 0x178 */ SVECTOR unk178;
    /** 0x180 */ SVECTOR unk180;
    /** 0x188 */ s16 unk188;
} func_801AD420_task;

// The task keeps these fields behind its draw script.
typedef struct {
    /** 0x000 */ u8 pad000[0x290];
    /** 0x290 */ SVECTOR unk290;
    /** 0x298 */ s16 unk298;
} func_801ADEBC_arg0;

// The 0x8C-byte task that func_801AEA0C spawns keeps a vector at 0x78 and an s16 at 0x82.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x78 - 0x24];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ u8 pad80[0x82 - 0x80];
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x8C - 0x84];
} func_801AE820_arg0;

// The 0x8C-byte task that runs func_801AEBD4 keeps a matrix at 0x58.
typedef struct {
    /** 0x00 */ u8 pad00[0x58];
    /** 0x58 */ MATRIX unk58;
} func_801AE980_arg0;

extern s16 D_801D86EC[];

extern SVECTOR D_801DB710;

extern u8 D_801DB718[];

extern u8 D_801E03F0[];

extern EffectPoseModel D_801E475C;

extern EffectPoseModel D_801E6BA8;

s32 func_801AD5C8(func_801A745C_arg0 *arg0);

static void func_801AE1B4(SVECTOR *arg0);

static s32 func_801AF0F0(EffectEntity *entity);

void func_801ADE08(EffectEntity *entity);

void func_801ADBC0(EffectEntity *entity);

void func_801ADAA4(EffectEntity *entity);

void func_801AD93C(EffectEntity *entity);

void func_801AE6EC(EffectEntity *entity);

static void func_801AE690(EffectEntity *entity);

void func_801AE664(EffectEntity *entity);

static void func_801AE608(EffectEntity *entity);

void func_801AE5A8(EffectEntity *entity);

void func_801AF0E8(EffectEntity *entity);

void func_801AF0C0(EffectEntity *entity);

void func_801AF080(EffectEntity *entity);

void func_801AF000(EffectEntity *entity);

void func_801AEFAC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AEBCC(EffectEntity *entity);

void func_801AEA0C(EffectEntity *entity);

void func_801AE980(EffectEntity *entity);

void func_801AE10C(EffectEntity *entity);

void func_801AE0C4(EffectEntity *entity);

void func_801AE038(EffectEntity *entity);

void func_801ADF90(EffectEntity *entity);

void func_801ADF48(EffectEntity *entity);

void func_801ADEBC(EffectEntity *entity);

void func_801AD894(EffectEntity *entity);

void func_801AD84C(EffectEntity *entity);

void func_801AD758(EffectEntity *entity);

void func_801AD420(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD420_task *task;

    task = effectSpawnTask(&D_801DB6E0, arg1, sizeof(func_801AD420_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801AD498(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801D92F0;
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

s32 func_801AD5C8(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D92F0;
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

void func_801AD6F4(EffectEntity *entity) {
    func_801AD420_task *task = (func_801AD420_task *)entity;
    func_801AC6E8_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D92F0;
    effectPoseWalk(task->unk94, func_801AC6E8, (EffectDrawRequest *)&req);
}

void func_801AD758(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk88 = -0x200;
    arg0->unk30 = slot->mtx;
    effectMatrixRotY(&arg0->unk30, 0x800);
    func_800B3960(slot, 241, 0, &entity->pos);
    entity->pos.vy = 0;
    func_801AD5C8(arg0);
    entity->pc++;
}

void func_801AD84C(EffectEntity *entity) {
    if (func_801AD5C8((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD894(EffectEntity *entity) {
}

static s32 func_801AD89C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD758, func_801AD84C, func_801AD894 };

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

void func_801AD93C(EffectEntity *entity) {
    func_801AD420_task *task = (func_801AD420_task *)entity;
    BattleEffectSlot *slot;
    MATRIX m;
    SVECTOR offset;

    if (entity->unk024 >= 6) {
        slot = &D_800EF2D0[entity->unk02D];
        // The slot keeps its angles as separate fields.
        D_801DB710 = *(SVECTOR *)&slot->unkC;
        task->unk180 = slot->pos;
        slot->facing = (D_801AF71C->unk4A + 0x800) & 0xFFF;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, slot->facing);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = -0x200;
        ApplyMatrixSV(&m, &offset, &offset);
        slot->pos.vx += offset.vx;
        slot->pos.vy += offset.vy;
        slot->pos.vz += offset.vz;
        task->unk178 = slot->pos;
        entity->pc++;
    }
}

void func_801ADAA4(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;

    if (entity->unk024 >= 36) {
        slot = &D_800EF2D0[entity->unk02C];
        effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
        arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
        arg0->unk88 = -0x200;
        arg0->unk30 = slot->mtx;
        func_800B3960(slot, 25, 0x400, &entity->pos);
        func_801AD5C8(arg0);
        func_801AD420(entity, func_801AD89C, &D_801E6BA8, 36, 1, 0);
        ((func_801AD420_task *)entity)->unk84 = 0;
        entity->pc++;
    }
}

void func_801ADBC0(EffectEntity *entity) {
    func_801AD420_task *task = (func_801AD420_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    SVECTOR previous = slot->pos;

    task->unk188 = D_801D86EC[task->unk84];
    if (task->unk188 == ONE) {
        slot->pos = task->unk180;
    } else {
        task->unk84++;
        slot->pos.vx = task->unk178.vx + (task->unk180.vx - task->unk178.vx) * task->unk188 / ONE;
        slot->pos.vy = task->unk178.vy + (task->unk180.vy - task->unk178.vy) * task->unk188 / ONE;
        slot->pos.vz = task->unk178.vz + (task->unk180.vz - task->unk178.vz) * task->unk188 / ONE;
    }
    entity->pos.vx += (slot->pos.vx - previous.vx) * 3 / 2;
    entity->pos.vy += (slot->pos.vy - previous.vy) * 3 / 2;
    entity->pos.vz += (slot->pos.vz - previous.vz) * 3 / 2;
    if (func_801AD5C8((func_801A745C_arg0 *)entity) == 0) {
        *(SVECTOR *)&slot->unkC = D_801DB710;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADE08(EffectEntity *entity) {
}

static s32 func_801ADE10(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AD93C, func_801ADAA4, func_801ADBC0,
                                  func_801ADE08 };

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

void func_801ADEBC(EffectEntity *entity) {
    func_801ADEBC_arg0 *arg0 = (func_801ADEBC_arg0 *)entity;

    if (entity->unk024 >= arg0->unk298) {
        func_800B3960(&D_800EF2D0[entity->unk02C], 25, 0x400, &arg0->unk290);
        effectDrawScriptStart((EffectDrawScript *)entity);
        effectDrawScriptRun((EffectDrawScript *)entity);
        entity->pc++;
    }
}

void func_801ADF48(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADF90(EffectEntity *entity) {
}

static s32 func_801ADF98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADEBC, func_801ADF48, func_801ADF90 };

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

void func_801AE038(EffectEntity *entity) {
    func_801ADEBC_arg0 *arg0 = (func_801ADEBC_arg0 *)entity;

    if (entity->unk024 >= arg0->unk298) {
        func_800B3960(&D_800EF2D0[entity->unk02C], 25, 0x400, &arg0->unk290);
        effectDrawScriptStart((EffectDrawScript *)entity);
        effectDrawScriptRun((EffectDrawScript *)entity);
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
    EffectHandler handlers[3] = { func_801AE038, func_801AE0C4, func_801AE10C };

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
        if (++D_801D86FC >= 63) {
            D_801D86FC = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D86FC < 0) {
            D_801D86FC = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D86FE += 0x100;
        if (D_801D86FE > ONE) {
            D_801D86FE = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D86FE -= 0x100;
        if (D_801D86FE < 0) {
            D_801D86FE = 0;
        }
    }
    func_801AE344(arg0, D_801D86FC, D_801D86FE);
}

static void func_801AE490(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF71C, sizeof(D_801AF71C_Struct));
    D_801AF71C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF71C->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801AF71C->unk8.vx - D_801AF71C->unk0.vx;
    delta.vz = D_801AF71C->unk8.vz - D_801AF71C->unk0.vz;
    D_801AF71C->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801AE5A8(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (entity->unk024 >= 5) {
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

static void func_801AE608(EffectEntity *entity) {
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

void func_801AE664(EffectEntity *entity) {
    if (entity->unk024 >= 54) {
        entity->pc++;
    }
}

static void func_801AE690(EffectEntity *entity) {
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

void func_801AE6EC(EffectEntity *entity) {
}

static s32 func_801AE6F4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE5A8, func_801AE608, func_801AE664,
                                  func_801AE690, func_801AE6EC };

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

static void func_801AE7A4(EffectEntity *entity) {
    entity->unk04C = &D_801AF804;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801AE7D0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801AE818(EffectEntity *entity) {
}

static s32 func_801AE820(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE7A4, func_801AE7D0, func_801AE818 };
    func_801AE820_arg0 *arg0 = (func_801AE820_arg0 *)entity;

    handlers[entity->pc](entity);
    arg0->unk78.vy += arg0->unk82;
    arg0->unk78.vx -= arg0->unk78.vx / 8;
    arg0->unk78.vy -= arg0->unk78.vy / 8;
    arg0->unk78.vz -= arg0->unk78.vz / 8;
    entity->pos.vx += arg0->unk78.vx / 16;
    entity->pos.vy += arg0->unk78.vy / 16;
    entity->pos.vz += arg0->unk78.vz / 16;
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

void func_801AE980(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    MATRIX *m;

    if (entity->unk024 >= 36) {
        m = &((func_801AE980_arg0 *)entity)->unk58;
        effectMatrixIdentity(m);
        effectMatrixRotY(m, slot->facing);
        entity->pc++;
    }
}

void func_801AEA0C(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    func_801AE980_arg0 *arg0 = (func_801AE980_arg0 *)entity;
    func_801AE820_arg0 *task;
    SVECTOR offset;
    s32 i;

    entity->pos = slot->pos;
    entity->pos.vy = 0;
    for (i = 0; i < 2; i++) {
        task = effectSpawnTask(&D_801DB220, func_801AE820, sizeof(func_801AE820_arg0), entity);
        task->unk1C = entity->pos;
        task->unk82 = -(rand() & 0x7F);
        offset.vx = (rand() & 0x1FF) - 0x100;
        offset.vy = 0;
        offset.vz = (rand() & 0xFF) - 0x80;
        ApplyMatrixSV(&arg0->unk58, &offset, &offset);
        task->unk1C.vx += offset.vx;
        task->unk1C.vy += offset.vy;
        task->unk1C.vz += offset.vz;
        task->unk78.vx = (rand() & 0x1FF) - 0x100;
        task->unk78.vy = 0;
        task->unk78.vz = -(rand() & 0x7FF) - 0x200;
        ApplyMatrixSV(&arg0->unk58, &task->unk78, &task->unk78);
    }
    if (entity->unk024 >= 44) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEBCC(EffectEntity *entity) {
}

static s32 func_801AEBD4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE980, func_801AEA0C, func_801AEBCC };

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

void func_801AEC74(EffectEntity *entity) {
    if (func_801A0244(1) != 0) {
        entity->pc++;
    }
}

void func_801AECB8(EffectEntity *entity) {
    if (func_801A030C(1) != 0) {
        func_800C4764(D_801AF720, 0, 128);
        entity->pc++;
    }
}

static void func_801AED0C(EffectEntity *entity) {
    if (D_801AF71C->unk46 >= 4) {
        entity->pc++;
    }
}

void func_801AED44(EffectEntity *entity) {
    if (D_801AF71C->unk46 >= 36) {
        D_801AF71C->unk48 = 1;
        entity->pc++;
    }
}

void func_801AED80(EffectEntity *entity) {
    if (func_801A0244(2) != 0) {
        entity->pc++;
    }
}

static void func_801AEDC4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEDE0(EffectEntity *entity) {
}

s32 func_801AEDE8(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801AEC74, func_801AECB8, func_801AED0C, func_801AED44,
                                  func_801AED80, func_801AEDC4, func_801AEDE0 };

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

void func_801AEEB4(EffectEntity *entity) {
}

void func_801AEEBC(EffectEntity *entity) {
    switch (D_801AF71C->unk40) {
    case 1:
        effectStartChildScript(entity, func_801ADF98, D_801DB718, 6, 40, 4);
        effectStartChildScript(entity, func_801AE114, D_801E03F0, 36, 40, 4);
        func_801AD420(entity, func_801ADE10, &D_801E475C, 0xE4, 0, 0);
        effectSpawnTask(&D_801DB220, func_801AEBD4, 0x8C, entity);
        effectSpawnTask(&D_801DB220, func_801AE6F4, 0x8C, entity);
        break;
    }
}

void func_801AEFAC(EffectEntity *entity) {
    func_801AE490(entity);
    effectSpawnTask(&D_801D8860, func_801AEDE8, 0x48, entity);
    entity->pc++;
}

void func_801AF000(EffectEntity *entity) {
    if (D_801AF71C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF080(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF71C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF0C0(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF0E8(EffectEntity *entity) {
}

static s32 func_801AF0F0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEFAC, func_801AF000, func_801AF080,
                                  func_801AF0C0, func_801AF0E8 };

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

static void func_801AF1B0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF1C4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF1D8(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D8710;
        D_801D8710 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D8710;
        D_801D8710 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AF248(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D92E0, func_801AF0F0, 0x58, entity);
    entity->pc++;
}

static void func_801AF2A0(EffectEntity *entity) {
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

static void func_801AF300(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF314(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF33C(EffectEntity *entity) {
    func_800B2FF8(D_801AFCC4, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF380(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF3A8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3C4(EffectEntity *entity) {
}

s32 func_801AF3CC(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AF1B0, func_801AF1C4, func_801AF1D8, func_801AF248, func_801AF2A0,
        func_801AF300, func_801AF314, func_801AF33C, func_801AF380, func_801AF3A8,
        func_801AF3C4
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D9088;
        D_801D9084 = (s32)D_801D9090;
    } else {
        g_effectPrimCursor = D_801D908C;
        D_801D9084 = (s32)D_801D9094;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D92E0);
    entity->unk05E += func_800B2B68(&D_801D8860);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DB220);
    entity->unk05E += func_800B2B68(&D_801DB6E0);
    entity->unk05E += func_800B2B68(&D_801D8AF0);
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
