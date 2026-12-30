#include "common.h"
#include "effect/effect_060_D420.h"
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
#include "battle/bc_object11.h"
#include "psxsdk/libetc.h"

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
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[62];
} func_801AD420_task;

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD758);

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD93C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADAA4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADBC0);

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADEBC);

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE038);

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

void func_801AE818(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE820);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE980);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEA0C);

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEC74);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AECB8);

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

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED80);

static void func_801AEDC4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEDE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEDE8);

void func_801AEEB4(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEEBC);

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
