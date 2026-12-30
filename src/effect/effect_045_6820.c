/**
 * @file effect_045_6820.c
 * @brief Stare
 */
#include "common.h"
#include "effect/effect_045.h"
#include "effect/effect_045_6820.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_045_5784.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"

void func_801A78BC(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801A7394(EffectEntity *entity);

void func_801A6FD8(EffectEntity *entity);

void func_801A738C(EffectEntity *entity);

static void func_801A7370(EffectEntity *entity);

void func_801A7334(EffectEntity *entity);

void func_801A72E0(EffectEntity *entity);

void func_801A729C(EffectEntity *entity);

/**
 * The 0x2D0-byte task that func_801A6820 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[143];
} func_801A6AF4_arg0;

s32 func_801A6898(func_801A745C_arg0 *arg0);

static s32 func_801A7674(EffectEntity *entity);

void func_801A766C(EffectEntity *entity);

static void func_801A7644(EffectEntity *entity);

static void func_801A7604(EffectEntity *entity);

static void func_801A7584(EffectEntity *entity);

void func_801A7530(EffectEntity *entity);

void func_801A71E4(EffectEntity *entity);

static void func_801A7188(EffectEntity *entity);

void func_801A715C(EffectEntity *entity);

static void func_801A7100(EffectEntity *entity);

static void func_801A70B4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A6F30(EffectEntity *entity);

void func_801A6EE8(EffectEntity *entity);

static void func_801A6E38(EffectEntity *entity);

void func_801A6D90(EffectEntity *entity);

static void func_801A6C8C(EffectEntity *entity);

void func_801A6B58(EffectEntity *entity);

static func_801A745C_arg0 *func_801A6820(EffectEntity *entity, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s32 arg4, s32 arg5);

static func_801A745C_arg0 *func_801A6820(EffectEntity *entity, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s32 arg4, s32 arg5) {
    func_801A745C_arg0 *task = effectSpawnTask(&D_801D20F0, arg1, 0x2D0, entity);

    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return task;
}

s32 func_801A6898(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801D13D0;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801A5A3C, (EffectDrawRequest *)&req);
}

void func_801A69C8(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D13D0;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801A5A3C, (EffectDrawRequest *)&req);
}

void func_801A6AF4(EffectEntity *entity) {
    func_801A6AF4_arg0 *task = (func_801A6AF4_arg0 *)entity;
    func_801A5A3C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D13D0;
    effectPoseWalk(task->unk94, func_801A5A3C, (EffectDrawRequest *)&req);
}

#ifdef NON_MATCHING
void func_801A6B58(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    MATRIX m;
    SVECTOR offset;
    BattleEffectSlot *slot = &D_800EF2D0[task->unk2C];

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    task->unk60.vx = 0xF00;
    task->unk60.vy = slot->facing;
    if (task->unk8A == 0) {
        func_800B3960(slot, 21, 0, &task->unk1C);
    } else {
        func_800B3960(slot, 22, 0, &task->unk1C);
    }
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, task->unk60.vy);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -64;
    ApplyMatrixSV(&m, &offset, &offset);
    task->unk1C.vx += offset.vx;
    task->unk1C.vy += offset.vy;
    task->unk1C.vz += offset.vz;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -128;
    func_801A6898(task);
    task->unk29++;
}
#else
INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_6820", func_801A6B58);
#endif

static void func_801A6C8C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    MATRIX m;
    SVECTOR offset;
    BattleEffectSlot *slot = &D_800EF2D0[task->unk2C];

    if (task->unk8A == 0) {
        func_800B3960(slot, 21, 0, &task->unk1C);
    } else {
        func_800B3960(slot, 22, 0, &task->unk1C);
    }
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, task->unk60.vy);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -64;
    ApplyMatrixSV(&m, &offset, &offset);
    task->unk1C.vx += offset.vx;
    task->unk1C.vy += offset.vy;
    task->unk1C.vz += offset.vz;
    if (func_801A6898(task) == 0) {
        task->flags |= EFFECT_FLAG_STOP;
        task->unk29++;
    }
}

void func_801A6D90(EffectEntity *entity) {
}

static s32 func_801A6D98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6B58, func_801A6C8C, func_801A6D90 };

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

static void func_801A6E38(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slots;

    if (task->unk24 >= 15) {
        slots = D_800EF2D0;
        effectPoseInit(task->unk74, task->unk94, task->unk78);
        func_800B3960(&slots[task->unk2D], 0xF1, 0, &task->unk1C);
        task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
        task->unk88 = -128;
        func_801A6898(task);
        task->unk29++;
    }
}

void func_801A6EE8(EffectEntity *entity) {
    if (func_801A6898((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6F30(EffectEntity *entity) {
}

static s32 func_801A6F38(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6E38, func_801A6EE8, func_801A6F30 };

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

void func_801A6FD8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801A7B80, sizeof(D_801A7B80_Struct));
    D_801A7B80->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801A7B80->unk0.vx = 0;
    D_801A7B80->unk0.vy = 0;
    D_801A7B80->unk0.vz = 0;
    delta.vx = D_801A7B80->unk8.vx - D_801A7B80->unk0.vx;
    delta.vz = D_801A7B80->unk8.vz - D_801A7B80->unk0.vz;
    D_801A7B80->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801A70B4(EffectEntity *entity) {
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

static void func_801A7100(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A715C(EffectEntity *entity) {
    if (entity->unk024 >= 41) {
        entity->pc++;
    }
}

static void func_801A7188(EffectEntity *entity) {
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

void func_801A71E4(EffectEntity *entity) {
}

static s32 func_801A71EC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A70B4, func_801A7100, func_801A715C,
                                  func_801A7188, func_801A71E4 };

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

void func_801A729C(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801A72E0(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801A7B84, 0, 128);
        entity->pc++;
    }
}

void func_801A7334(EffectEntity *entity) {
    if (D_801A7B80->unk46 >= 32) {
        D_801A7B80->unk48 = 1;
        entity->pc++;
    }
}

static void func_801A7370(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A738C(EffectEntity *entity) {
}

s32 func_801A7394(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A729C, func_801A72E0, func_801A7334, func_801A7370, func_801A738C };

    func_801A026C(entity);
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

void func_801A744C(EffectEntity *entity) {
}

void func_801A7454(EffectEntity *entity) {
    s32 count = D_801A7B80->unk40;

    if (count == 1) {
        func_801A6820(entity, func_801A6D98, &D_801D2120, 0x1C4, 0, 0)->unk8A = 0;
        func_801A6820(entity, func_801A6D98, &D_801D2120, 0x1C4, 0, 0)->unk8A = count;
        func_801A6820(entity, func_801A6F38, &D_801D3D94, 0x23C, count, 0);
        effectSpawnTask(&D_801D1870, func_801A71EC, 48, entity);
    }
}

void func_801A7530(EffectEntity *entity) {
    func_801A6FD8(entity);
    effectSpawnTask(&D_801D0EC0, func_801A7394, 0x48, entity);
    entity->pc++;
}

static void func_801A7584(EffectEntity *entity) {
    if (D_801A7B80->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

static void func_801A7604(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A7B80->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A7644(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A766C(EffectEntity *entity) {
}

static s32 func_801A7674(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A7530, func_801A7584, func_801A7604,
                                  func_801A7644, func_801A766C };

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

static void func_801A7734(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A7748(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A775C(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A7784(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D13C0, func_801A7674, 0x58, entity);
    entity->pc++;
}

static void func_801A77DC(EffectEntity *entity) {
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

static void func_801A783C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A7850(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A7878(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A788C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A78A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A78BC(EffectEntity *entity) {
}

s32 func_801A78C4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A7734, func_801A7748, func_801A775C, func_801A7784, func_801A77DC,
        func_801A783C, func_801A7850, func_801A7878, func_801A788C, func_801A78A0,
        func_801A78BC
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801D0D6C = (u8 *)view;
    D_801D0D68 = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D1170;
        D_801D116C = (s32)D_801D1178;
    } else {
        g_effectPrimCursor = D_801D1174;
        D_801D116C = (s32)D_801D117C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D13C0);
    entity->unk05E += func_800B2B68(&D_801D0EC0);
    entity->unk05E += func_800B2B68(&D_801D1870);
    func_801A5784(&D_800F02C8, &D_801D0D40);
    entity->unk05E += func_800B2B68(&D_801D20F0);
    entity->unk05E += func_800B2B68(&D_801D1150);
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
