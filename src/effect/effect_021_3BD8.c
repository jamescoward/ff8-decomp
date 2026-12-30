/**
 * @file effect_021_3BD8.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_021_3BD8.h"
#include "effect/lib/sprite.h"
#include "effect/lib/common.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object14.h"
#include "effect/lib/step.h"
#include "effect/effect_021.h"
#include "effect/effect_021_3370.h"
#include "effect/effect_021_3994.h"
#include "psxsdk/libc.h"

// This task has its own layout from 0x30 on, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ EffectEntity *unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ CVECTOR unk5C;
    /** 0x60 */ CVECTOR unk60;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ s16 unk68;
    /** 0x6A */ s16 unk6A;
    /** 0x6C */ s16 unk6C;
    /** 0x6E */ s16 unk6E;
    /** 0x70 */ s16 unk70;
    /** 0x72 */ s16 unk72;
    /** 0x74 */ s16 unk74;
    /** 0x76 */ s16 unk76;
    /** 0x78 */ s16 unk78;
    /** 0x7A */ u8 pad7A[0x7C - 0x7A];
} func_801A42A0_task; /* 0x7C */

static s32 func_801A42A0(EffectEntity *entity);

static s32 func_801A4448(EffectEntity *entity);

static s32 func_801A471C(EffectEntity *entity);

static s32 func_801A4EFC(EffectEntity *entity);

static s32 func_801A507C(EffectEntity *entity);

static s32 func_801A5288(EffectEntity *entity);

void func_801A59F8(EffectEntity *arg0);

void func_801A5280(EffectEntity *entity);

void func_801A5224(EffectEntity *entity);

void func_801A5194(EffectEntity *entity);

void func_801A5600(EffectEntity *entity);

void func_801A5590(EffectEntity *entity);

void func_801A5528(EffectEntity *entity);

void func_801A54C0(EffectEntity *entity);

void func_801A545C(EffectEntity *entity);

s32 func_801A57C8(EffectEntity *entity);

s32 func_801A5608(EffectEntity *entity);

static void func_801A3BD8(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

static void func_801A3C08(EffectEntity *entity) {
    func_801A3370_task *task;

    if (!(entity->animSet->anims[entity->unk02A].parts->half[0].unk3 & 4)) {
        task = effectSpawnTask(&D_801C9CF4, func_801A3370, sizeof(func_801A3370_task), entity);
        effectSlotAnchorMid((EffectEntity *)task, &task->unk1C);
        task->unk38 = task->unk1C;
        task->unk40 = 576;
        task->unk42 = 288;
        task->unk44 = 320;
        task->unk46 = 244;
        task->unk48 = 0;
        task->unk4A = 32;
        task->unk4C = 40;
        task->unk4E = 16;
    }
}

static void func_801A3CE4(EffectEntity *entity, s16 arg1) {
    SVECTOR pos;
    MATRIX m;
    func_801A4EFC_task *task;
    s32 i;
    s16 seat;

    if (entity->unk024 >= 2 && entity->unk024 < 5) {
        for (i = 0; i < 4; i++) {
            seat = (entity->unk024 * 4 + i) % 4;
            task = effectSpawnTask(&D_801D0104, func_801A4EFC, sizeof(func_801A4EFC_task), entity);
            task->unk4C = &D_801A5E6C;
            task->unk52 = 7;
            task->unk30.vx = ONE;
            task->unk30.vy = ONE;
            task->unk30.vz = ONE;
            switch (arg1) {
            case 0:
                pos.vx = rand() % 1024 - 512;
                pos.vy = 0;
                pos.vz = -0x2C0;
                task->unk40.vy = seat * (ONE / 4);
                break;
            case 1:
                pos.vx = rand() % 1024 - 512;
                pos.vy = 0;
                pos.vz = -0x2C0;
                task->unk40.vy = seat * (ONE / 4) + 0x200;
                break;
            }
            func_801A037C(&m);
            func_801A0544(&m, task->unk40.vy);
            ApplyMatrixSV(&m, &pos, &pos);
            task->unk1C.vx += pos.vx;
            task->unk1C.vy += pos.vy;
            task->unk1C.vz += pos.vz;
        }
    }
}

static void func_801A3ED4(EffectEntity *entity) {
    SVECTOR pos;
    MATRIX m; // unused, like pos; the original's stack frame has room for them
    func_801A4EFC_task *task;
    s32 i;

    if (entity->unk024 >= 0 && entity->unk024 < 7) {
        for (i = 0; i < 1; i++) {
            task = effectSpawnTask(&D_801D0104, func_801A507C, sizeof(func_801A4EFC_task), entity);
            task->unk58 = task->unk1C;
            task->unk4C = &D_801A5D0C;
            task->unk68 = (rand() & 0x1FF) + 0x200;
            task->unk40.vy = rand() & 0xFFF;
            task->unk52 = 12;
            task->unk30.vx = ONE;
            task->unk30.vy = ONE;
            task->unk30.vz = ONE;
        }
    }
}

static void func_801A3FB4(EffectEntity *entity) {
    func_801A42A0_task *task;

    if (entity->unk024 == 0) {
        task = effectSpawnTask(&D_801D61F4, func_801A4448, sizeof(func_801A42A0_task), entity);
        effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
        task->unk1C.vy -= 0x280;
        task->unk44.vy = 0;
        task->unk4C = D_801A6CA0;
        task->unk50 = 0;
        task->unk30.vx = ONE;
        task->unk30.vy = ONE;
        task->unk30.vz = ONE;
        task->unk40.r = 0;
        task->unk40.g = 0;
        task->unk40.b = 0;
    }
}

static void func_801A4048(EffectEntity *entity) {
    func_801A42A0_task *task = effectSpawnTask(&D_801D61F4, func_801A471C, sizeof(func_801A42A0_task), entity);

    task->unk6E = ONE;
    task->unk70 = 0;
    task->unk6A = ((func_801A42A0_task *)entity)->unk6A;
    task->unk76 = ((func_801A42A0_task *)entity)->unk76;
    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk54 = task->unk1C;
    task->unk68 = ((func_801A42A0_task *)entity)->unk68;
    task->unk44.vy = ((func_801A42A0_task *)entity)->unk68;
    task->unk76 = ((func_801A42A0_task *)entity)->unk76;
    task->unk4C = D_801A6230;
    task->unk50 = ONE;
    task->unk30.vx = 16;
    task->unk30.vy = 16;
    task->unk30.vz = 16;
}

static void func_801A4134(EffectEntity *entity) {
    func_801A42A0_task *task = effectSpawnTask(&D_801D61F4, func_801A42A0, sizeof(func_801A42A0_task), entity);

    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk44.vy = 0;
    task->unk4C = D_801A66B0;
    task->unk64 = 0x800;
    task->unk66 = 0;
    task->unk30.vx = ONE;
    task->unk30.vy = ONE;
    task->unk30.vz = ONE;
    task->unk5C.r = 255;
    task->unk5C.g = 255;
    task->unk5C.b = 255;
    task->unk60.r = 0;
    task->unk60.g = 0;
    task->unk60.b = 0;
}

static void func_801A41D4(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_UNK02;
    ((func_801A42A0_task *)entity)->unk64 -= 0x200;
    if (((func_801A42A0_task *)entity)->unk64 <= 0) {
        ((func_801A42A0_task *)entity)->unk64 = 0;
        ((func_801A42A0_task *)entity)->unk5C.r = 0;
        ((func_801A42A0_task *)entity)->unk5C.g = 0;
        ((func_801A42A0_task *)entity)->unk5C.b = 0;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A4218(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk78++;
    ((func_801A42A0_task *)entity)->unk64 = ((func_801A42A0_task *)entity)->unk50 = func_801A071C(((func_801A42A0_task *)entity)->unk78);
    ((func_801A42A0_task *)entity)->unk66 = ((func_801A42A0_task *)entity)->unk50 = func_801A06D0(((func_801A42A0_task *)entity)->unk78);
    if (((func_801A42A0_task *)entity)->unk78 >= 11) {
        ((func_801A42A0_task *)entity)->flags &= ~EFFECT_FLAG_UNK02;
        ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

void func_801A4298(EffectEntity *entity) {
}

static s32 func_801A42A0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A41D4, func_801A4218, func_801A4298 };

    handlers[entity->pc](entity);
    ((func_801A42A0_task *)entity)->unk40 = ((func_801A42A0_task *)entity)->unk5C;
    ((func_801A42A0_task *)entity)->unk4C = D_801A66B0;
    ((func_801A42A0_task *)entity)->unk50 = ((func_801A42A0_task *)entity)->unk64;
    func_801A36E0(entity);
    ((func_801A42A0_task *)entity)->unk40 = ((func_801A42A0_task *)entity)->unk60;
    ((func_801A42A0_task *)entity)->unk4C = D_801A7548;
    ((func_801A42A0_task *)entity)->unk50 = ((func_801A42A0_task *)entity)->unk66;
    func_801A36E0(entity);
    if (entity->flags & EFFECT_FLAG_UNK02) {
        func_801A3CE4(entity, 0);
        func_801A3CE4(entity, 1);
        func_801A3FB4(entity);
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

static void func_801A43D4(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk78++;
    ((func_801A42A0_task *)entity)->unk74 = ((func_801A42A0_task *)entity)->unk50 = func_801A071C(((func_801A42A0_task *)entity)->unk78);
    if (((func_801A42A0_task *)entity)->unk78 >= 11) {
        ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_STOP;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

void func_801A4440(EffectEntity *entity) {
}

static s32 func_801A4448(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A43D4, func_801A4440 };

    handlers[entity->pc](entity);
    func_801A37DC((EffectPointSet *)D_801A6A18, (EffectPointSet *)D_801A8330, (EffectPointSet *)D_801A6CA0, ((func_801A42A0_task *)entity)->unk74);
    func_801A36E0(entity);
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

static void func_801A4508(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk30.vx += 0x200;
    ((func_801A42A0_task *)entity)->unk30.vz += 0x200;
    ((func_801A42A0_task *)entity)->unk50 -= 0x400;
    if (((func_801A42A0_task *)entity)->unk50 <= 0) {
        ((func_801A42A0_task *)entity)->unk30.vx = 0x800;
        ((func_801A42A0_task *)entity)->unk30.vz = 0x800;
        ((func_801A42A0_task *)entity)->unk50 = 0;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A4558(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk30.vy += 0x400;
    if (((func_801A42A0_task *)entity)->unk30.vy >= ONE) {
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A458C(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk30.vy += 0x400;
    if (((func_801A42A0_task *)entity)->unk30.vy >= 0x1800) {
        ((func_801A42A0_task *)entity)->unk30.vy = 0x1800;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A45C0(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk30.vy -= 0x400;
    ((func_801A42A0_task *)entity)->unk30.vx += 0x400;
    ((func_801A42A0_task *)entity)->unk30.vz += 0x400;
    if (((func_801A42A0_task *)entity)->unk30.vy <= ONE) {
        ((func_801A42A0_task *)entity)->unk30.vx = ONE;
        ((func_801A42A0_task *)entity)->unk30.vy = ONE;
        ((func_801A42A0_task *)entity)->unk30.vz = ONE;
        if (((func_801A42A0_task *)entity)->unk6A == 0) {
            ((func_801A42A0_task *)entity)->unk6C = 1;
        } else {
            ((func_801A42A0_task *)entity)->unk14->unk058 = 1;
        }
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A4638(EffectEntity *entity) {
    if (((func_801A42A0_task *)entity)->unk14->unk058 == 2) {
        ((func_801A42A0_task *)entity)->unk6C = 3;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A4668(EffectEntity *entity) {
    func_801A4EFC_task *task;

    if (((func_801A42A0_task *)entity)->unk6C == 0) {
        if (((func_801A42A0_task *)entity)->unk50 <= 0xA00) {
            task = effectSpawnTask(&D_801D0104, func_801A5288, sizeof(func_801A4EFC_task), entity);
            task->unk4C = &D_801A5F48;
        }
        ((func_801A42A0_task *)entity)->unk50 += 0x200;
        if (((func_801A42A0_task *)entity)->unk50 >= ONE) {
            ((func_801A42A0_task *)entity)->unk50 = ONE;
            ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
            ((func_801A42A0_task *)entity)->pc++;
        }
    }
}

void func_801A4714(EffectEntity *entity) {
}

static s32 func_801A471C(EffectEntity *entity) {
    EffectHandler handlers[7] = {
        func_801A4508, func_801A4558, func_801A458C, func_801A45C0, func_801A4638, func_801A4668, func_801A4714
    };
    s16 angle;
    s32 x;
    s32 z;

    handlers[entity->pc](entity);
    switch (((func_801A42A0_task *)entity)->unk6C) {
    case 0:
        break;
    case 1:
        ((func_801A42A0_task *)entity)->unk70 = 1;
        ((func_801A42A0_task *)entity)->unk50 = 0x400;
        ((func_801A42A0_task *)entity)->unk40.r = 255;
        ((func_801A42A0_task *)entity)->unk40.g = 255;
        ((func_801A42A0_task *)entity)->unk40.b = 255;
        ((func_801A42A0_task *)entity)->unk6C++;
        break;
    case 2:
        ((func_801A42A0_task *)entity)->unk50 -= 0x100;
        if (((func_801A42A0_task *)entity)->unk50 <= 0) {
            ((func_801A42A0_task *)entity)->unk50 = 0;
            ((func_801A42A0_task *)entity)->unk40.r = 0;
            ((func_801A42A0_task *)entity)->unk40.g = 0;
            ((func_801A42A0_task *)entity)->unk40.b = 0;
            ((func_801A42A0_task *)entity)->unk70 = 0;
            ((func_801A42A0_task *)entity)->unk6C = 0;
        }
        break;
    case 3:
        ((func_801A42A0_task *)entity)->unk70 = 1;
        ((func_801A42A0_task *)entity)->unk50 = 0x800;
        ((func_801A42A0_task *)entity)->unk40.r = 255;
        ((func_801A42A0_task *)entity)->unk40.g = 255;
        ((func_801A42A0_task *)entity)->unk40.b = 255;
        ((func_801A42A0_task *)entity)->unk6C++;
        break;
    case 4:
        ((func_801A42A0_task *)entity)->unk50 -= 0x200;
        if (((func_801A42A0_task *)entity)->unk50 <= 0) {
            ((func_801A42A0_task *)entity)->unk50 = 0;
            ((func_801A42A0_task *)entity)->unk40.r = 0;
            ((func_801A42A0_task *)entity)->unk40.g = 0;
            ((func_801A42A0_task *)entity)->unk40.b = 0;
            ((func_801A42A0_task *)entity)->unk70 = 0;
            ((func_801A42A0_task *)entity)->unk6C = 0;
        }
        break;
    }
    angle = (((func_801A42A0_task *)entity)->unk68 + ((func_801A42A0_task *)entity)->unk72) & 0xFFF;
    ((func_801A42A0_task *)entity)->unk68 = angle;
    ((func_801A42A0_task *)entity)->unk44.vy = (((func_801A42A0_task *)entity)->unk44.vy + 0x140) & 0xFFF;
    x = rsin(angle) * ((func_801A42A0_task *)entity)->unk6E / (ONE * 4);
    z = rcos(((func_801A42A0_task *)entity)->unk68) * ((func_801A42A0_task *)entity)->unk6E / (ONE * 4);
    entity->pos = ((func_801A42A0_task *)entity)->unk54;
    entity->pos.vx += x;
    entity->pos.vz += z;
    if (((func_801A42A0_task *)entity)->unk70 == 1) {
        ((func_801A42A0_task *)entity)->unk4C = D_801A6490;
        func_801A36E0(entity);
        ((func_801A42A0_task *)entity)->unk4C = D_801A6230;
    }
    func_801A36E0(entity);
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

static void func_801A4980(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_UNK02;
    ((func_801A42A0_task *)entity)->unk50 -= 0x200;
    if (((func_801A42A0_task *)entity)->unk50 <= 0) {
        ((func_801A42A0_task *)entity)->unk50 = 0;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

static void func_801A49B8(EffectEntity *entity) {
    ((func_801A42A0_task *)entity)->unk30.vx -= 0x200;
    ((func_801A42A0_task *)entity)->unk30.vy -= 0x200;
    ((func_801A42A0_task *)entity)->unk30.vz -= 0x200;
    ((func_801A42A0_task *)entity)->unk50 += 0x200;
    if (((func_801A42A0_task *)entity)->unk50 >= ONE) {
        ((func_801A42A0_task *)entity)->unk50 = ONE;
        ((func_801A42A0_task *)entity)->unk30.vx = 16;
        ((func_801A42A0_task *)entity)->unk30.vy = 16;
        ((func_801A42A0_task *)entity)->unk30.vz = 16;
        ((func_801A42A0_task *)entity)->flags &= ~EFFECT_FLAG_UNK02;
        ((func_801A42A0_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        ((func_801A42A0_task *)entity)->pc++;
    }
}

void func_801A4A34(EffectEntity *entity) {
}

static s32 func_801A4A3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4980, func_801A49B8, func_801A4A34 };

    handlers[entity->pc](entity);
    ((func_801A42A0_task *)entity)->unk44.vy = (((func_801A42A0_task *)entity)->unk44.vy + 0x140) & 0xFFF;
    entity->pos = ((func_801A42A0_task *)entity)->unk54;
    entity->pos.vx += rsin(((func_801A42A0_task *)entity)->unk68) / 4;
    entity->pos.vz += rcos(((func_801A42A0_task *)entity)->unk68) / 4;
    if (entity->flags & EFFECT_FLAG_UNK02) {
        if (entity->unk024 == 3) {
            func_801A4048(entity);
        }
        func_801A3ED4(entity);
    }
    func_801A36E0(entity);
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

static void func_801A4B94(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r += 4;
    ((func_801A4EFC_task *)entity)->unk48.g += 4;
    ((func_801A4EFC_task *)entity)->unk48.b += 4;
    if (((func_801A4EFC_task *)entity)->unk48.r >= 32) {
        ((func_801A4EFC_task *)entity)->pc++;
    }
}

static void func_801A4BDC(EffectEntity *entity) {
    if (((func_801A4EFC_task *)entity)->unk14->unk058 == 2) {
        ((func_801A4EFC_task *)entity)->unk6C = 3;
        ((func_801A4EFC_task *)entity)->pc++;
    }
}

static void func_801A4C0C(EffectEntity *entity) {
    if (((func_801A4EFC_task *)entity)->unk6C == 0) {
        ((func_801A4EFC_task *)entity)->unk48.r -= 4;
        ((func_801A4EFC_task *)entity)->unk48.g -= 4;
        ((func_801A4EFC_task *)entity)->unk48.b -= 4;
        if (((func_801A4EFC_task *)entity)->unk48.r == 0) {
            ((func_801A4EFC_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
            ((func_801A4EFC_task *)entity)->pc++;
        }
    }
}

void func_801A4C68(EffectEntity *entity) {
}

static s32 func_801A4C70(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4B94, func_801A4BDC, func_801A4C0C, func_801A4C68 };

    handlers[entity->pc](entity);
    switch (((func_801A4EFC_task *)entity)->unk6C) {
    case 0:
        break;
    case 1:
    case 3:
        ((func_801A4EFC_task *)entity)->unk48.r = 64;
        ((func_801A4EFC_task *)entity)->unk48.g = 64;
        ((func_801A4EFC_task *)entity)->unk48.b = 64;
        ((func_801A4EFC_task *)entity)->unk6C++;
        break;
    case 2:
    case 4:
        ((func_801A4EFC_task *)entity)->unk48.r -= 4;
        ((func_801A4EFC_task *)entity)->unk48.g -= 4;
        ((func_801A4EFC_task *)entity)->unk48.b -= 4;
        if (((func_801A4EFC_task *)entity)->unk48.r <= 32) {
            ((func_801A4EFC_task *)entity)->unk6C = 0;
        }
        break;
    }
    entity->pos = ((func_801A4EFC_task *)entity)->unk58;
    entity->pos.vx += rsin(((func_801A4EFC_task *)entity)->unk6A) / 4;
    entity->pos.vz += rcos(((func_801A4EFC_task *)entity)->unk6A) / 4;
    func_801A3AA0(entity, &D_801A5FF8, &((func_801A4EFC_task *)entity)->unk48);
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

static void func_801A4E24(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 24;
    ((func_801A4EFC_task *)entity)->unk48.g = 24;
    ((func_801A4EFC_task *)entity)->unk48.b = 24;
    ((func_801A4EFC_task *)entity)->pc++;
}

static void func_801A4E44(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 48;
    ((func_801A4EFC_task *)entity)->unk48.g = 48;
    ((func_801A4EFC_task *)entity)->unk48.b = 48;
    ((func_801A4EFC_task *)entity)->pc++;
}

static void func_801A4E64(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 64;
    ((func_801A4EFC_task *)entity)->unk48.g = 64;
    ((func_801A4EFC_task *)entity)->unk48.b = 64;
    ((func_801A4EFC_task *)entity)->pc++;
}

static void func_801A4E84(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4E98(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 48;
    ((func_801A4EFC_task *)entity)->unk48.g = 48;
    ((func_801A4EFC_task *)entity)->unk48.b = 48;
    ((func_801A4EFC_task *)entity)->pc++;
}

static void func_801A4EB8(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 24;
    ((func_801A4EFC_task *)entity)->unk48.g = 24;
    ((func_801A4EFC_task *)entity)->unk48.b = 24;
    ((func_801A4EFC_task *)entity)->pc++;
}

static void func_801A4ED8(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r = 0;
    ((func_801A4EFC_task *)entity)->unk48.g = 0;
    ((func_801A4EFC_task *)entity)->unk48.b = 0;
    ((func_801A4EFC_task *)entity)->flags |= EFFECT_FLAG_STOP;
}

void func_801A4EF4(EffectEntity *entity) {
}

static s32 func_801A4EFC(EffectEntity *entity) {
    EffectHandler handlers[8] = {
        func_801A4E24, func_801A4E44, func_801A4E64, func_801A4E84,
        func_801A4E98, func_801A4EB8, func_801A4ED8, func_801A4EF4
    };
    s32 step;

    handlers[entity->pc](entity);
    ((func_801A4EFC_task *)entity)->unk40.vx = rand() & 0xFFF;
    step = rand();
    ((func_801A4EFC_task *)entity)->unk50 = (((func_801A4EFC_task *)entity)->unk50 + (step % 7 + 1)) & 7;
    func_801A3994(entity);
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

static void func_801A5020(EffectEntity *entity) {
    ((func_801A4EFC_task *)entity)->unk48.r += 32;
    ((func_801A4EFC_task *)entity)->unk48.g += 32;
    ((func_801A4EFC_task *)entity)->unk48.b += 32;
    if (((func_801A4EFC_task *)entity)->unk48.r >= 128) {
        ((func_801A4EFC_task *)entity)->unk48.r = 128;
        ((func_801A4EFC_task *)entity)->unk48.g = 128;
        ((func_801A4EFC_task *)entity)->unk48.b = 128;
        ((func_801A4EFC_task *)entity)->pc++;
    }
}

void func_801A5074(EffectEntity *entity) {
}

static s32 func_801A507C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A5020, func_801A5074 };

    handlers[entity->pc](entity);
    ((func_801A4EFC_task *)entity)->unk68 -= 0x60;
    if (((func_801A4EFC_task *)entity)->unk68 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
    }
    ((func_801A4EFC_task *)entity)->unk40.vy = (((func_801A4EFC_task *)entity)->unk40.vy + 0x60) & 0xFFF;
    entity->pos = ((func_801A4EFC_task *)entity)->unk58;
    func_801A0768(entity, ((func_801A4EFC_task *)entity)->unk68, ((func_801A4EFC_task *)entity)->unk40.vy);
    effectDrawSprite(entity);
    func_801A3BD8(entity);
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

void func_801A5194(EffectEntity *entity) {
    entity->pos = entity->unk018->pos;
    func_801A0804(entity, 128);
    ((func_801A4EFC_task *)entity)->unk52 = 4;
    ((func_801A4EFC_task *)entity)->unk48.r = 128;
    ((func_801A4EFC_task *)entity)->unk48.g = 128;
    ((func_801A4EFC_task *)entity)->unk48.b = 128;
    ((func_801A4EFC_task *)entity)->unk60.vy = -((rand() & 0x1F) + 8);
    entity->pc++;
}

void func_801A5224(EffectEntity *entity) {
    entity->pos.vy += ((func_801A4EFC_task *)entity)->unk60.vy;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5280(EffectEntity *entity) {
}

static s32 func_801A5288(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5194, func_801A5224, func_801A5280 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

static void func_801A5330(EffectEntity *entity, s32 arg1, s16 arg2, s16 arg3) {
    func_801A42A0_task *task;
    func_801A4EFC_task *sprite;

    task = effectSpawnTask(&D_801D61F4, func_801A4A3C, sizeof(func_801A42A0_task), entity);
    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk54 = task->unk1C;
    task->unk4C = D_801A6020;
    task->unk50 = ONE;
    task->unk6A = arg3;
    task->unk76 = arg2;
    task->unk68 = arg1 & 0xFFF;
    task->unk30.vx = ONE;
    task->unk30.vy = ONE;
    task->unk30.vz = ONE;
    sprite = effectSpawnTask(&D_801D0104, func_801A4C70, sizeof(func_801A4EFC_task), entity);
    effectSlotAnchor0((EffectEntity *)sprite, &sprite->unk1C);
    sprite->unk58 = sprite->unk1C;
    sprite->unk6A = arg1 & 0xFFF;
}

void func_801A545C(EffectEntity *entity) {
    if (entity->unk024 >= 0) {
        func_801A5330(entity, 0, 0, 0);
        func_801A5330(entity, 0x800, 0, 0);
        entity->pc++;
    }
}

void func_801A54C0(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        func_801A5330(entity, 0x200, 0, 0);
        func_801A5330(entity, 0xA00, 0, 0);
        entity->pc++;
    }
}

void func_801A5528(EffectEntity *entity) {
    if (entity->unk024 >= 6) {
        func_801A5330(entity, 0x400, 0, 0);
        func_801A5330(entity, 0xC00, 0, 0);
        entity->pc++;
    }
}

void func_801A5590(EffectEntity *entity) {
    if (entity->unk024 >= 9) {
        func_801A5330(entity, 0x600, 0, 0);
        func_801A5330(entity, 0xE00, 0, 1);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5600(EffectEntity *entity) {
}

s32 func_801A5608(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A545C, func_801A54C0, func_801A5528,
                                  func_801A5590, func_801A5600 };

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

static void func_801A56B8(EffectEntity *entity) {
    effectSpawnTask(&D_801CA974, func_801A5608, 0x40, entity);
    entity->pc++;
}

static void func_801A5708(EffectEntity *entity) {
    if (entity->unk024 >= 24) {
        entity->unk010->unk063 = 0;
        func_801A3C08(entity);
        entity->pc++;
    }
}

static void func_801A575C(EffectEntity *entity) {
    func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A57C0(EffectEntity *entity) {
}

s32 func_801A57C8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A56B8, func_801A5708, func_801A575C, func_801A57C0 };
    SVECTOR pos;

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        effectSlotAnchor1(entity, &pos);
        func_800C4764(D_801A5C34, 0, 0x80);
    }
    switch (entity->unk058) {
    case 0:
        break;
    case 1:
        func_800C6D3C(0, 1, 2, 0x80);
        func_801A4134(entity);
        entity->unk058++;
        break;
    case 2:
        entity->unk058 = 0;
        break;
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

static void func_801A590C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5920(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C9F64, func_801A57C8, 0x5C, entity);
    entity->pc++;
}

static void func_801A5978(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A59C8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A59F8(EffectEntity *arg0) {
}

s32 func_801A5A00(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A590C, func_801A5920, func_801A5978, func_801A59C8,
        func_801A59F8
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801C9D08;
    } else {
        g_effectPrimCursor = D_801C9D0C;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801C9F64);
    arg0->unk05E += func_800B2B68(&D_801CA974);
    arg0->unk05E += func_800B2B68(&D_801D0104);
    arg0->unk05E += func_800B2B68(&D_801D61F4);
    arg0->unk05E += func_800B2B68(&D_801C9CF4);
    arg0->unk05C++;
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}
