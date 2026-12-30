/**
 * @file effect_087_12D2C.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "effect/effect_087_12D2C.h"
#include "effect/effect_087_ED38.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/effect_087.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/lib/step.h"
#include "psxsdk/libc.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"
#include "effect/lib/particle.h"
#include "effect/effect_087_5150.h"
#include "effect/effect_087_6550.h"
#include "effect/lib/func_801A29E8.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B3E64_task;

void func_801B6504(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

#define EFFECT_FRAME_ODD 0x1

extern func_801B16DC_arg0 D_801E8528;

extern func_801B16DC_arg0 D_801E84A0;

static s32 func_801B6230(EffectEntity *entity);

void func_801B3F48(EffectEntity *entity);

void func_801B3E64(EffectEntity *entity);

void func_801B3E38(EffectEntity *entity);

void func_801B3D98(EffectEntity *entity);

void func_801B3A7C(EffectEntity *entity);

void func_801B6228(EffectEntity *entity);

void func_801B6200(EffectEntity *entity);

void func_801B61C0(EffectEntity *entity);

void func_801B6140(EffectEntity *entity);

void func_801B60C8(EffectEntity *entity);

extern func_801B16DC_arg0 D_801E8130;

// The 0x98-byte tasks: they start like the record that func_801A5150 draws, and have a battle slot at 0x8C, where
// EffectEntity has a halfword.
typedef struct {
    /** 0x00 */ func_801A5150_arg0 unk0;
    /** 0x54 */ u8 pad54[0x7C - 0x54];
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0x8C - 0x84];
    /** 0x8C */ BattleEffectSlot *unk8C;
    /** 0x90 */ u8 pad90[0x96 - 0x90];
    /** 0x96 */ s16 unk96;
} func_801B35AC_task;

extern func_801B16DC_arg0 D_801E8178;

extern func_801B16DC_arg0 D_801E81C0;

extern func_801B16DC_arg0 D_801E8208;

extern func_801B16DC_arg0 D_801E8250;

extern func_801B16DC_arg0 D_801E8298;

extern func_801B16DC_arg0 D_801E8318;

extern func_801B16DC_arg0 D_801E83A8;

extern func_801B16DC_arg0 D_801E8360;

extern func_801B16DC_arg0 D_801E83F0;

extern func_801B16DC_arg0 D_801E8438;

extern s32 D_801B6FD0[];

extern s32 D_801B9A70[];

extern s32 D_801B9E08[];

extern s32 D_801BA140[];

extern s16 D_801E8570[];

extern s16 D_801E857C[];

extern s16 D_801E977C[];

extern EffectMesh D_801F15BC;

extern func_800B3B54_arg2 D_801E8588;

extern EffectPoseModel D_801F29E4;

extern u8 D_801B695C[];

extern u8 D_801B6BC0[];

extern u8 D_801F3714[];

extern u8 D_801F15DC[];

extern func_800BB368_out D_801F0BBC[];

extern func_801B235C_arg1 D_801E3220;

static void func_801B45CC(func_801B235C_arg0 *arg0);

s32 func_801B5F90(EffectEntity *entity);

void func_801B2D2C(EffectEntity *entity) {
    SVECTOR delta;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[entity->unk02D]);

    effectZeroWords(D_801B6958, sizeof(D_801B6958_Struct));
    D_801B6958->unk8 = target->pos;
    D_801B6958->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801B6958->unk8.vx - D_801B6958->unk0.vx;
    delta.vz = D_801B6958->unk8.vz - D_801B6958->unk0.vz;
    D_801B6958->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
    D_801B6958->unk4E = target->unk026;
}

void func_801B2E60(EffectEntity *entity) {
    func_801B16AC();
    D_801E3218->unkE8 = D_800EF2D0[entity->unk02C].facing;
    entity->pc++;
}

void func_801B2ED0(EffectEntity *entity) {
    func_801B1190();
    if (func_801A0374(1) != 0) {
        func_801B16DC(&D_801E8130, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B2F2C(EffectEntity *entity) {
    if (D_801E979C == 0 && func_801B1190() == 1) {
        func_801B16DC(&D_801E8178, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B2F94(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (D_801E979C == 0 && func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (rand() & 1) {
            func_801B16DC(&D_801E81C0, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E8208, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B302C(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8250, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E8298, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B30A8(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8318, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E83A8, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B3124(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8360, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B3194(EffectEntity *entity) {
    SVECTOR pos;

    if (func_801B1190() == 1) {
        pos = D_801B6958->unk18->parts.unk148;
        pos.vy = 0;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E83F0, &pos, 0);
        } else {
            func_801B16DC(&D_801E8438, &pos, 0);
        }
        entity->pc++;
    }
}

void func_801B323C(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E84A0, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B3294(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E8528, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

static void func_801B32EC(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        entity->pc++;
    }
}

void func_801B3330(EffectEntity *entity) {
    if (func_801A0374(3) != 0) {
        entity->pc++;
    }
}

void func_801B3374(EffectEntity *entity) {
    func_801B16D4();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B33B4(EffectEntity *entity) {
}

s32 func_801B33BC(EffectEntity *entity) {
    EffectHandler handlers[14] = {
        func_801B2E60, func_801B2ED0, func_801B2F2C, func_801B2F94, func_801B302C, func_801B30A8, func_801B3124,
        func_801B3194, func_801B323C, func_801B3294, func_801B32EC, func_801B3330, func_801B3374, func_801B33B4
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

void func_801B3488(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = D_801B6FD0;
    task->unk0.unk30.vy = 4096;
    task->unk0.unk30.vx = 2048;
    task->unk0.unk30.vz = 2048;
    task->unk0.unk52 = -512;
    task->unk0.unk50 = ONE;
    func_800B3960(task->unk8C, FUNC_800B3960_UNK_F1, 0, &task->unk0.unk1C);
    task->unk0.unk1C.vy = 0;
    task->unk0.pc++;
}

void func_801B34FC(EffectEntity *arg0) {
    arg0->unk050 -= 0x200;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3530(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        entity->pc++;
    }
}

void func_801B355C(EffectEntity *entity) {
    entity->unk050 += 512;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B35A4(EffectEntity *entity) {
}

s32 func_801B35AC(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[5] = { func_801B3488, func_801B34FC, func_801B3530, func_801B355C, func_801B35A4 };
    SVECTOR pos;

    handlers[entity->pc](entity);
    task->unk0.unk44.vy = (task->unk0.unk44.vy + 256) & 0xFFF;
    func_800B3960(task->unk8C, 29, 0, &pos);
    task->unk0.unk30.vy = -pos.vy;
    func_801A5150(&task->unk0);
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

void func_801B3694(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = rand() & 1 ? D_801B9A70 : D_801B9E08;
    task->unk0.unk30.vy = task->unk0.unk30.vx = task->unk0.unk30.vz = rand() % 4095 + 256;
    task->unk96 = -(rand() & 0x3F) - 64;
    task->unk0.pc++;
}

void func_801B373C(EffectEntity *entity) {
    if (entity->unk024 >= 0x19) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3770(EffectEntity *entity) {
}

s32 func_801B3778(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[3] = { func_801B3694, func_801B373C, func_801B3770 };

    handlers[entity->pc](entity);
    task->unk0.unk44.vx = (task->unk0.unk44.vx + task->unk96) & 0xFFF;
    task->unk7C.vy += 512;
    task->unk0.unk1C.vx += task->unk7C.vx / 16;
    task->unk0.unk1C.vy += task->unk7C.vy / 16;
    task->unk0.unk1C.vz += task->unk7C.vz / 16;
    func_801A5150(&task->unk0);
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

void func_801B3894(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = D_801BA140;
    task->unk0.unk30.vy = task->unk0.unk30.vx = task->unk0.unk30.vz = rand() % 2047 + 2048;
    task->unk96 = -(rand() & 0x3F) - 64;
    task->unk0.pc++;
}

void func_801B3924(EffectEntity *entity) {
    if (entity->unk024 >= 0x10) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3958(EffectEntity *entity) {
}

s32 func_801B3960(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[3] = { func_801B3894, func_801B3924, func_801B3958 };

    handlers[entity->pc](entity);
    task->unk0.unk44.vx = (task->unk0.unk44.vx + task->unk96) & 0xFFF;
    task->unk7C.vy += 1024;
    task->unk0.unk1C.vx += task->unk7C.vx / 16;
    task->unk0.unk1C.vy += task->unk7C.vy / 16;
    task->unk0.unk1C.vz += task->unk7C.vz / 16;
    func_801A5150(&task->unk0);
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

void func_801B3A7C(EffectEntity *entity) {
    func_801B35AC_task *task;
    s32 i;
    s16 count;
    s16 angle;
    s16 dist;

    if (entity->unk024 >= 6) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    count = D_801E8570[entity->unk024];
    for (i = 0; i < count; i++) {
        angle = rand() & 0xFFF;
        dist = rand() & 0x3FF;
        dist += 256;
        task = effectSpawnTask(&D_801EFACC, func_801B3778, sizeof(func_801B35AC_task), entity);
        task->unk0.unk1C = entity->pos;
        task->unk0.unk1C.vx += rsin(angle) * dist / 4096;
        task->unk0.unk1C.vz += rcos(angle) * dist / 4096;
        dist = rand() & 0x3FF;
        dist += 768;
        task->unk7C.vy = -3584 - (rand() & 0xFFF);
        task->unk7C.vx = rsin(angle) * dist / 4096;
        task->unk7C.vz = rcos(angle) * dist / 4096;
        task->unk0.unk44.vy = angle;
    }
    count = D_801E857C[entity->unk024];
    for (i = 0; i < count; i++) {
        angle = rand() & 0xFFF;
        dist = rand() & 0x3FF;
        dist += 256;
        task = effectSpawnTask(&D_801EFACC, func_801B3960, sizeof(func_801B35AC_task), entity);
        task->unk0.unk1C = entity->pos;
        task->unk0.unk1C.vx += rsin(angle) * dist / 4096;
        task->unk0.unk1C.vz += rcos(angle) * dist / 4096;
        dist = rand() & 0x3FF;
        dist += 768;
        task->unk7C.vy = -4096 - (rand() & 0xFFF);
        task->unk7C.vx = rsin(angle) * dist / 4096;
        task->unk7C.vz = rcos(angle) * dist / 4096;
        task->unk0.unk44.vy = angle;
    }
}

void func_801B3D98(EffectEntity *entity) {
}

static s32 func_801B3DA0(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B3A7C, func_801B3D98 };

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

void func_801B3E38(EffectEntity *entity) {
    entity->unk04C = &D_801B6D48;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B3E64(EffectEntity *entity) {
    func_801B3E64_task *task = (func_801B3E64_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B3F48(EffectEntity *entity) {
}

static s32 func_801B3F50(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3E38, func_801B3E64, func_801B3F48 };

    handlers[entity->pc](entity);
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

void func_801B3FF8(func_801B235C_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B3E64_task *task;
    MATRIX mtx;
    SVECTOR unused; // never used, but the frame only has the original's size with it
    s32 count = 2;
    s32 i;

    if (arg1 < 4) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801ECB3C, func_801B3F50, sizeof(func_801B3E64_task), &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &task->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &task->unk1C);
            break;
        case 2:
        case 4:
            func_800B3960(slot, 28, 0, &task->unk1C);
            break;
        case 3:
        case 5:
            func_800B3960(slot, 29, 0, &task->unk1C);
            break;
        }
        if (arg1 < 4) {
            task->unk1C.vx += (rand() & 0xFF) - 128;
            task->unk1C.vz += (rand() & 0xFF) - 128;
            task->unk1C.vy = 0;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = (rand() & 0xFFF) + 512;
        } else {
            task->unk1C.vx += (rand() & 0x7F) - 64;
            task->unk1C.vz += (rand() & 0x7F) - 64;
            task->unk1C.vy = task->unk1C.vy * ((rand() & 0x3F) | 0xC0) / 256;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = 0;
        }
        ApplyMatrixSV(&mtx, &task->unk78, &task->unk78);
    }
}

void func_801B429C(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    s32 count;
    MATRIX mtx;
    SVECTOR unused; // never used, but the frame only has the original's size with it
    func_801B3E64_task *task;
    s32 i;

    for (i = 0, count = 1; i < count; i++) {
        task = effectSpawnTask(&D_801ECB3C, func_801B3F50, sizeof(func_801B3E64_task), &arg0->entity);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
        task->unk1C.vy = 0;
        task->unk1C.vx += (rand() & 0xFF) - 128;
        task->unk1C.vz += (rand() & 0xFF) - 128;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, rand() & 0xFFF);
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = (rand() & 0x7FF) + 512;
        ApplyMatrixSV(&mtx, &task->unk78, &task->unk78);
    }
}

static void func_801B43DC(func_801B235C_arg0 *arg0) {
    func_801A6770_arg1 bounds;
    SVECTOR pos;

    bounds.unk0 = bounds.unk2 = bounds.unk4 = 0x7FFF;
    bounds.unk6 = bounds.unk8 = bounds.unkA = -0x7FFF;
    func_801A6770(D_801B9A70, &bounds);
    pos = arg0->parts.unk30.pos;
    pos.vy = 0;
    func_801A6868(&pos, &bounds);
}

#ifdef NON_MATCHING
void func_801B4460(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, u16 arg8, s16 arg9) {
    POLY_FT4 *prim = g_effectPrimCursor;
    s16 right;
    s16 bottom;

    setPolyFT4(prim);
    if (arg9 == 1) {
        setcode(prim, 0x2E);
    }
    prim->tpage = getTPage(2, 0, arg2, arg3);
    prim->u0 = prim->u2 = arg6;
    if ((s16)arg6 + (s16)arg4 >= 256) {
        right = 255;
    } else {
        right = arg4 + arg6;
    }
    prim->u1 = prim->u3 = right;
    prim->v0 = prim->v1 = arg7;
    if ((s16)arg7 + (s16)arg5 >= 256) {
        bottom = 255;
    } else {
        bottom = arg5 + arg7;
    }
    prim->v2 = prim->v3 = bottom;
    prim->x1 = prim->x3 = arg0 + arg4;
    prim->y2 = prim->y3 = arg1 + arg5;
    prim->y0 = prim->y1 = arg1;
    prim->x0 = prim->x2 = arg0;
    prim->r0 = prim->g0 = prim->b0 = arg8;
    AddPrim(D_800FA5E8, prim);
    prim++;
    g_effectPrimCursor = prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_12D2C", func_801B4460);
#endif

static void func_801B45BC(void) {
    MATRIX unusedMtx; // never used, but the frame only has the original's size with it
    SVECTOR unusedVec;
}

static void func_801B45CC(func_801B235C_arg0 *arg0) {
    MATRIX unusedMtx; // never used, but the frame only has the original's size with it
    SVECTOR unusedVec;
    BattleEffectSlot *slot = &arg0->parts.unk30;

    arg0->parts.unk16A += arg0->parts.unk16C;
    arg0->parts.unk168 += arg0->parts.unk16A;
    if (arg0->parts.unk168 >= ONE) {
        arg0->parts.unk168 = ONE;
        slot->pos = arg0->parts.unk148;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + (arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk168 / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + (arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk168 / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + (arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk168 / 4096;
    }
    slot->pos.vy += arg0->parts.unk16E;
}

static void func_801B46F0(func_801B235C_arg0 *arg0, s16 arg1) {
    MATRIX mtx;
    SVECTOR pos;
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    BattleEffectSlot *link;
    BattleEffectSlot *first;

    if (arg1 == 0) {
        arg0->parts.unk16A += arg0->parts.unk16C;
        arg0->parts.unk168 += arg0->parts.unk16A;
    } else {
        arg0->parts.unk168 = D_801E977C[arg0->parts.unk174];
        if (arg0->parts.unk168 != ONE) {
            arg0->parts.unk174++;
        }
    }
    if (arg0->parts.unk168 >= ONE) {
        arg0->parts.unk168 = ONE;
        slot->pos = arg0->parts.unk148;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + (arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk168 / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + (arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk168 / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + (arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk168 / 4096;
    }
    slot->pos.vy += arg0->parts.unk16E;
    target->unkC = (3072 - slot->unkC) & 0xFFF;
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, slot->facing);
    effectMatrixRotX(&mtx, (s16)slot->unkC + 1024);
    pos = arg0->parts.unk160;
    ApplyMatrixSV(&mtx, &arg0->parts.unk160, &pos);
    target->pos.vx = target->mtx.t[0] = slot->pos.vx + pos.vx;
    target->pos.vy = target->mtx.t[1] = slot->pos.vy + pos.vy;
    target->pos.vz = target->mtx.t[2] = slot->pos.vz + pos.vz;
    RotMatrixYXZ((SVECTOR *)&target->unkC, &target->mtx);
    link = target;
    first = link;
    do {
        if (link->flags & BATTLE_SLOT_FLAG_UNK02) {
            link->pos = target->pos;
            *(SVECTOR *)&link->unkC = *(SVECTOR *)&target->unkC;
            link->mtx = target->mtx;
        }
        link = link->unk08C;
    } while (link != first && link != NULL);
}

static void func_801B4A20(func_801B235C_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    MATRIX mtx;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, slot->facing);
    arg0->parts.unk124.vx = 0;
    arg0->parts.unk124.vy = 0;
    arg0->parts.unk124.vz = arg1;
    ApplyMatrixSV(&mtx, &arg0->parts.unk124, &arg0->parts.unk124);
}

static void func_801B4A8C(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;

    slot->facing &= 0xFFF;
    if (slot->facing > 2048) {
        slot->facing = (slot->facing + 16) & 0xFFF;
        if (slot->facing < 2048) {
            slot->facing = 0;
        }
    } else if (slot->facing < 2048) {
        slot->facing = (slot->facing - 16) & 0xFFF;
        if (slot->facing > 2048) {
            slot->facing = 0;
        }
    }
}

void func_801B4AF8(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);

    D_801B6958->unk18 = arg0;
    func_800B3B54(owner, &D_801F15BC, &D_801E8588);
    func_800C2AB0(owner, 1);
    arg0->entity.flags |= EFFECT_FLAG_DONE;
    slot->pos = D_801B6958->unk0;
    arg0->parts.unk150 = *(SVECTOR *)&target->unkC;
    arg0->parts.unk158 = target->pos;
    slot->facing = D_801B6958->unk4A;
    target->facing = (D_801B6958->unk4A + 2048) & 0xFFF;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    arg0->entity.pc++;
}

void func_801B4C68(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    MATRIX mtx;
    SVECTOR pos;

    if (arg0->entity.unk024 >= 15) {
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, target->facing);
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = target->unk038 / 2 - 1024;
        ApplyMatrixSV(&mtx, &pos, &pos);
        arg0->parts.unk148 = target->pos;
        arg0->parts.unk148.vy = 0;
        arg0->parts.unk148.vx += pos.vx;
        arg0->parts.unk148.vy += pos.vy;
        arg0->parts.unk148.vz += pos.vz;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = -8192;
        ApplyMatrixSV(&mtx, &pos, &pos);
        arg0->parts.unk140 = arg0->parts.unk148;
        arg0->parts.unk140.vx += pos.vx;
        arg0->parts.unk140.vy += pos.vy;
        arg0->parts.unk140.vz += pos.vz;
        slot->pos = arg0->parts.unk140;
        arg0->parts.unk168 = 0;
        arg0->parts.unk16A = 0xBB;
        arg0->parts.unk16C = 0;
        arg0->parts.unk16E = 0;
        arg0->parts.unk170 = -512;
        arg0->parts.unk172 = 46;
        arg0->entity.flags &= ~EFFECT_FLAG_DONE;
        func_801B241C(&arg0->entity, 0);
        arg0->entity.pc++;
    }
}

void func_801B4E60(func_801B235C_arg0 *arg0) {
    if (D_801E979C != 0) {
        return;
    }
    arg0->parts.unk170 += arg0->parts.unk172;
    arg0->parts.unk16E += arg0->parts.unk170;
    if (arg0->parts.unk16E > 0) {
        arg0->parts.unk16E = 0;
    }
    func_801B45CC(arg0);
    func_801B2450(&arg0->entity);
    if (arg0->entity.unk136 >= 20) {
        func_801B241C(&arg0->entity, 10);
        arg0->entity.pc++;
    }
}

void func_801B4EF4(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801AFEDC_arg0 *task;

    arg0->parts.unk170 += arg0->parts.unk172;
    arg0->parts.unk16E += arg0->parts.unk170;
    if (arg0->parts.unk16E > 0) {
        arg0->parts.unk16E = 0;
    }
    func_801B45CC(arg0);
    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 1);
        task = (func_801AFEDC_arg0 *)func_801AFC08(&arg0->entity, func_801B00B8, &D_801F29E4, 176, 0, 0);
        task->unk240 = slot;
        task->unk8A = 0;
        func_801B43DC(arg0);
        func_800C4764(D_801B695C, 0, 128);
        arg0->entity.pc++;
    }
}

void func_801B4FC8(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    MATRIX mtx;
    SVECTOR pos;

    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 2);
        arg0->parts.unk140 = slot->pos;
        func_800B3960(target, FUNC_800B3960_UNK_F1, 0, &arg0->parts.unk148);
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, target->facing);
        pos.vx = 0;
        pos.vy = 512;
        pos.vz = target->unk038 / 2;
        ApplyMatrixSV(&mtx, &pos, &pos);
        arg0->parts.unk148.vx += pos.vx;
        arg0->parts.unk148.vy += pos.vy;
        arg0->parts.unk148.vz += pos.vz;
        arg0->parts.unk168 = 0;
        arg0->parts.unk16A = 0x801;
        arg0->parts.unk16C = 0;
        arg0->entity.pc++;
    }
}

void func_801B5114(func_801B235C_arg0 *arg0) {
    EffectDrawScript *script;
    s32 i;

    func_801B45CC(arg0);
    if (arg0->entity.unk136 == 1) {
        for (i = 0; i < 4; i++) {
            script = effectStartChildScript(&arg0->entity, func_801B1EDC, D_801F15DC, 0, 5, 4);
            script->unk2A0 = i;
        }
    }
    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

void func_801B51E0(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    func_801B35AC_task *child;
    func_801AFEDC_arg0 *task;
    MATRIX mtx;

    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 4);
        slot->unkC = 3072;
        slot->pos.vy -= 512;
        arg0->parts.unk148 = slot->pos;
        arg0->parts.unk140 = arg0->parts.unk148;
        arg0->parts.unk148.vy = -6144;
        arg0->parts.unk168 = 0;
        arg0->parts.unk174 = 0;
        arg0->parts.unk160.vx = target->pos.vx - slot->pos.vx;
        arg0->parts.unk160.vy = target->pos.vy - slot->pos.vy;
        arg0->parts.unk160.vz = target->pos.vz - slot->pos.vz;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, 4096 - slot->facing);
        ApplyMatrixSV(&mtx, &arg0->parts.unk160, &arg0->parts.unk160);
        child = effectSpawnTask(&D_801EFACC, func_801B35AC, sizeof(func_801B35AC_task), &arg0->entity);
        child->unk8C = slot;
        task = (func_801AFEDC_arg0 *)func_801AFC08(&arg0->entity, func_801B00B8, &D_801F29E4, 176, 0, 0);
        task->unk240 = slot;
        task->unk8A = 1;
        arg0->parts.unk134 = 8;
        func_801B46F0(arg0, 1);
        arg0->entity.pc++;
    }
}

void func_801B53A4(func_801B235C_arg0 *arg0) {
    func_801B46F0(arg0, 1);
    func_801B2450(&arg0->entity);
    if (--arg0->parts.unk134 <= 0) {
        arg0->parts.unk134 = 0;
        arg0->entity.pc++;
    }
}

void func_801B5404(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    SVECTOR pos;

    arg0->parts.unk176 -= 128;
    if (arg0->parts.unk176 < -767) {
        arg0->parts.unk176 = -768;
    }
    slot->unkC += arg0->parts.unk176;
    if ((s16)slot->unkC < 0) {
        slot->unkC &= 0xFFF;
        arg0->parts.unk134++;
    }
    slot->unkC &= 0xFFF;
    if (arg0->parts.unk134 >= 4) {
        slot->unkC = 0;
        func_801B241C(&arg0->entity, 5);
        arg0->parts.unk160.vz += 256;
        pos = arg0->parts.unk140;
        arg0->parts.unk140 = arg0->parts.unk148;
        arg0->parts.unk148 = pos;
        arg0->parts.unk148.vy = 0;
        arg0->parts.unk168 = 0;
        arg0->parts.unk16A = 0;
        arg0->parts.unk16C = 0xC0;
        arg0->entity.pc++;
    } else {
        func_801B46F0(arg0, 1);
    }
    func_801B2450(&arg0->entity);
    func_801B45BC();
}

void func_801B5594(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);
    func_801AFEDC_arg0 *task;
    EffectEntity *child;

    func_801B2450(&arg0->entity);
    func_801B46F0(arg0, 0);
    if (arg0->parts.unk168 == ONE) {
        func_801B241C(&arg0->entity, 6);
        task = (func_801AFEDC_arg0 *)func_801AFC08(&arg0->entity, func_801B0234, (EffectPoseModel *)D_801E9928->unk124[1], 428, 1, 0);
        task->unk240 = slot;
        child = effectSpawnTask(&D_801EFACC, func_801B3DA0, sizeof(func_801B35AC_task), &arg0->entity);
        child->pos = slot->pos;
        child->pos.vy = 0;
        func_800C4764(D_801B6BC0, 0, 128);
        arg0->entity.pc++;
    }
}

void func_801B56AC(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 11);
        arg0->parts.unk140 = slot->pos;
        arg0->parts.unk148 = owner->pos;
        arg0->parts.unk168 = 0;
        arg0->parts.unk16A = 0x125;
        arg0->parts.unk16C = 0;
        arg0->parts.unk16E = 0;
        arg0->parts.unk170 = -512;
        arg0->parts.unk172 = 73;
        arg0->entity.pc++;
    }
}

void func_801B5788(func_801B235C_arg0 *arg0) {
    arg0->parts.unk170 += arg0->parts.unk172;
    arg0->parts.unk16E += arg0->parts.unk170;
    if (arg0->parts.unk16E > 0) {
        arg0->parts.unk16E = 0;
    }
    func_801B45CC(arg0);
    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 7);
        arg0->entity.pc++;
    }
}

void func_801B5808(func_801B235C_arg0 *arg0) {
    arg0->parts.unk170 += arg0->parts.unk172;
    arg0->parts.unk16E += arg0->parts.unk170;
    if (arg0->parts.unk16E > 0) {
        arg0->parts.unk16E = 0;
    }
    func_801B45CC(arg0);
    func_801B2450(&arg0->entity);
    if (arg0->entity.unk136 >= 10) {
        func_801B241C(&arg0->entity, 12);
        arg0->entity.pc++;
    }
}

void func_801B5890(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[arg0->entity.unk02D]);

    arg0->parts.unk170 += arg0->parts.unk172;
    arg0->parts.unk16E += arg0->parts.unk170;
    if (arg0->parts.unk16E > 0) {
        arg0->parts.unk16E = 0;
    }
    func_801B45CC(arg0);
    if (func_801B24EC(&arg0->entity) == 1) {
        *(SVECTOR *)&target->unkC = arg0->parts.unk150;
        target->pos = arg0->parts.unk158;
        func_801B241C(&arg0->entity, 8);
        func_800C2AB0(owner, 2);
        arg0->entity.pc++;
    }
}

void func_801B59B8(func_801B235C_arg0 *arg0) {
    if (func_801B24EC(&arg0->entity) == 1) {
        func_801B241C(&arg0->entity, 9);
        func_801B4A20(arg0, 256);
        arg0->entity.pc++;
    }
}

void func_801B5A10(func_801B235C_arg0 *arg0) {
    func_801B4A8C(arg0);
    func_801B4A20(arg0, 256);
    func_801B2450(&arg0->entity);
    if (arg0->entity.unk136 >= 18) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B5A78(func_801B235C_arg0 *arg0) {
}

s32 func_801B5A80(func_801B235C_arg0 *arg0) {
    BattleEffectSlot *slot;
    BattleEffectSlot *slot2;
    func_800BB368_out *out;
    void (*handlers[17])(func_801B235C_arg0 *) = {
        func_801B4AF8, func_801B4C68, func_801B4E60, func_801B4EF4, func_801B4FC8, func_801B5114,
        func_801B51E0, func_801B53A4, func_801B5404, func_801B5594, func_801B56AC, func_801B5788,
        func_801B5808, func_801B5890, func_801B59B8, func_801B5A10, func_801B5A78
    };

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vx += arg0->parts.unk124.vx;
    slot->pos.vy += arg0->parts.unk124.vy;
    slot->pos.vz += arg0->parts.unk124.vz;
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        // The match needs the table in a local of its own.
        out = D_801F0BBC;
        g_effectPrimCursor = (void *)func_801B254C(arg0, out, (s32)g_effectPrimCursor);
        if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
            if (slot->unk060.unk00C.unk0.b == 1) {
                if (slot->unk060.unk00C.unk6 < 6) {
                    func_801B429C(arg0);
                } else if (slot->unk060.unk00C.unk6 >= 16) {
                    if (slot->unk060.unk00C.unk6 & 1) {
                        func_801B3FF8(arg0, 2);
                    } else {
                        func_801B3FF8(arg0, 3);
                    }
                }
            } else if (slot->unk060.unk00C.unk0.b == 8) {
                if (slot->unk060.unk00C.unk6 < 6) {
                    func_801B429C(arg0);
                }
            }
        }
    }
    D_800F1A30 = arg0->parts.unk30.mtx;
    slot2 = &arg0->parts.unk30;
    slot2->mtx.t[0] = slot2->pos.vx;
    slot2->mtx.t[1] = slot2->pos.vy;
    slot2->mtx.t[2] = slot2->pos.vz;
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801B5CBC(EffectEntity *entity) {
    func_800BB084(D_801F3714);
    func_800BD594();
    effectSpawnTask(&D_801ECB3C, func_801B33BC, 144, entity);
    if (func_801A028C(1) != 0) {
        entity->pc++;
    }
}

void func_801B5D30(EffectEntity *entity) {
    if (func_801A0354(1) != 0) {
        entity->pc++;
    }
}

static void func_801B5D74(EffectEntity *entity) {
    if (func_801B04E0() == 1) {
        entity->pc++;
    }
}

void func_801B5DB8(EffectEntity *entity) {
    if (D_801B6958->unk46 >= 28) {
        if (D_801E9928->unk166 == 0) {
            func_801B02D4(0);
            entity->pc++;
        } else {
            func_801B02D4(1);
        }
    }
}

void func_801B5E34(EffectEntity *entity) {
    if (func_801A028C(2) != 0) {
        entity->pc++;
    }
}

void func_801B5E78(EffectEntity *entity) {
    if (func_801A0354(2) != 0) {
        entity->pc++;
    }
}

void func_801B5EBC(EffectEntity *entity) {
    if (D_801B6958->unk46 >= 72) {
        D_801B6958->unk48 = 1;
        entity->pc++;
    }
}

void func_801B5EF8(EffectEntity *entity) {
    if (func_801A028C(3) != 0) {
        entity->pc++;
    }
}

void func_801B5F3C(EffectEntity *entity) {
    if (func_801A0354(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B5F88(EffectEntity *entity) {
}

s32 func_801B5F90(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_801B5CBC, func_801B5D30, func_801B5D74, func_801B5DB8, func_801B5E34,
        func_801B5E78, func_801B5EBC, func_801B5EF8, func_801B5F3C, func_801B5F88
    };

    func_801A02D0(entity);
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

void func_801B6064(EffectEntity *entity) {
}

void func_801B606C(EffectEntity *entity) {
    if (D_801B6958->unk40 == 1) {
        func_801B235C(effectSpawnTask(&D_801EFC5C, func_801B5A80, sizeof(func_801B235C_arg0), entity), &D_801E3220, 3);
    }
}

void func_801B60C8(EffectEntity *entity) {
    func_801B2D2C(entity);
    func_801B0534();
    effectSpawnTask(&D_801E999C, func_801B0944, 48, entity);
    effectSpawnTask(&D_801E9AEC, func_801B5F90, 72, entity);
    entity->pc++;
}

void func_801B6140(EffectEntity *entity) {
    if (D_801B6958->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B61C0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B6958->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B6200(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6228(EffectEntity *entity) {
}

static s32 func_801B6230(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B60C8, func_801B6140, func_801B61C0,
                                  func_801B6200, func_801B6228 };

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

static void func_801B62F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6304(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6318(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E97AC;
        D_801E97AC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E97AC;
        D_801E97AC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B6388(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801EAAAC, func_801B6230, 0x58, entity);
    entity->pc++;
}

static void func_801B63E0(EffectEntity *entity) {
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

static void func_801B6440(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6454(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B647C(EffectEntity *entity) {
    func_800B2FF8(D_801BA1A0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B64C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B64E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6504(EffectEntity *entity) {
}

s32 func_801B650C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B62F0, func_801B6304, func_801B6318, func_801B6388, func_801B63E0,
        func_801B6440, func_801B6454, func_801B647C, func_801B64C0, func_801B64E8,
        func_801B6504
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801EA854;
        D_801EA850 = (s32)D_801EA85C;
    } else {
        g_effectPrimCursor = D_801EA858;
        D_801EA850 = (s32)D_801EA860;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801EAAAC);
    entity->unk05E += func_800B2B68(&D_801E9AEC);
    entity->unk05E += func_800B2B68(&D_801E999C);
    entity->unk05E += func_800B2B68(&D_801EFC5C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801ECB3C);
    entity->unk05E += func_800B2B68(&D_801EFACC);
    entity->unk05E += func_800B2B68(&D_801F0A9C);
    entity->unk05E += func_800B2B68(&D_801E9D7C);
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
