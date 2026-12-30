/**
 * @file effect_004_3A14.c
 * @brief Double
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/effect_004_3A14.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/lib/sprite.h"
#include "effect/effect_004_08F0.h"
#include "effect/effect_004_33F0.h"
#include "psxsdk/libc.h"

// These tasks have their own layout from 0x30 on, where EffectEntity has other fields.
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
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ s16 unk68;
    /** 0x6A */ s16 unk6A;
} func_801A4304_task; /* 0x6C */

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
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ CVECTOR unk48;
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ u8 pad66[0x68 - 0x66];
} func_801A4E8C_task; /* 0x68 */

static s32 func_801A4304(EffectEntity *entity);

static s32 func_801A442C(EffectEntity *entity);

static s32 func_801A46AC(EffectEntity *entity);

static s32 func_801A4E8C(EffectEntity *entity);

static s32 func_801A4FB0(EffectEntity *entity);

void func_801A5740(EffectEntity *arg0);

void func_801A534C(EffectEntity *arg0);

void func_801A5300(EffectEntity *entity);

void func_801A52BC(EffectEntity *entity);

void func_801A5278(EffectEntity *entity);

void func_801A5234(EffectEntity *entity);

void func_801A51F0(EffectEntity *entity);

s32 func_801A551C(EffectEntity *entity);

s32 func_801A5354(EffectEntity *entity);

static void func_801A3A14(EffectEntity *entity) {
    MATRIX m;
    BattleSpritePrim *prim;

    if (((func_801A4E8C_task *)entity)->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, ((func_801A4E8C_task *)entity)->unk40.vy);
    effectMatrixRotX(&m, ((func_801A4E8C_task *)entity)->unk40.vx);
    m.t[0] = ((func_801A4E8C_task *)entity)->unk1C.vx;
    m.t[1] = ((func_801A4E8C_task *)entity)->unk1C.vy;
    m.t[2] = ((func_801A4E8C_task *)entity)->unk1C.vz;
    ScaleMatrix(&m, &((func_801A4E8C_task *)entity)->unk30);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = ((func_801A4E8C_task *)entity)->unk4C;
    prim->frame = ((func_801A4E8C_task *)entity)->unk50;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = ((func_801A4E8C_task *)entity)->unk48;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

void func_801A3B20(EffectEntity *entity, BattleSpriteAnim *anim,
                   CVECTOR *colour) {
    MATRIX m;
    void **head;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&m);
    effectMatrixRotX(&m, 0x400);
    m.t[0] = entity->pos.vx;
    m.t[1] = 0;
    m.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &g_effectPrimCursor;
    prim->anim = anim;
    prim->frame = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = *colour;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
}

static void func_801A3C10(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

static void func_801A3C40(EffectEntity *entity) {
    func_801A4304_task *task = effectSpawnTask(&D_801D4A94, func_801A4304, sizeof(func_801A4304_task), entity);

    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk44.vy = 0x199;
    task->unk4C = D_801A6340;
    task->unk50 = 0x800;
    task->unk30.vx = ONE;
    task->unk30.vy = ONE;
    task->unk30.vz = ONE;
    task->unk40.r = 255;
    task->unk40.g = 255;
    task->unk40.b = 255;
}

static void func_801A3CD4(EffectEntity *entity) {
    func_801A33F0_task *task;

    if (!(entity->animSet->anims[entity->unk02A].parts->half[0].unk3 & 4)) {
        task = effectSpawnTask(&D_801C9854, func_801A33F0, sizeof(func_801A33F0_task), entity);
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

static void func_801A3DB0(EffectEntity *entity) {
    func_801A4304_task *task;

    if (entity->unk024 == 0 || entity->unk024 == 2) {
        task = effectSpawnTask(&D_801D4A94, func_801A442C, sizeof(func_801A4304_task), entity);
        effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
        task->unk1C.vy -= 0x280;
        task->unk44.vy = 0x199;
        task->unk4C = D_801A70EC;
        task->unk50 = 0;
        task->unk30.vx = ONE;
        task->unk30.vy = ONE;
        task->unk30.vz = ONE;
        task->unk40.r = 0;
        task->unk40.g = 0;
        task->unk40.b = 0;
    }
}

static void func_801A3E54(EffectEntity *entity) {
    func_801A4304_task *task = effectSpawnTask(&D_801D4A94, func_801A46AC, sizeof(func_801A4304_task), entity);

    task->unk62 = ONE;
    task->unk64 = 0;
    task->unk5E = ((func_801A4304_task *)entity)->unk5E;
    task->unk6A = ((func_801A4304_task *)entity)->unk6A;
    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk54 = task->unk1C;
    task->unk5C = ((func_801A4304_task *)entity)->unk5C;
    task->unk44.vy = ((func_801A4304_task *)entity)->unk5C;
    task->unk6A = ((func_801A4304_task *)entity)->unk6A;
    task->unk4C = D_801A5CB0;
    task->unk50 = ONE;
    task->unk30.vx = 16;
    task->unk30.vy = 16;
    task->unk30.vz = 16;
}

static void func_801A3F40(EffectEntity *entity, s16 arg1) {
    SVECTOR pos;
    MATRIX m;
    func_801A4E8C_task *task;
    s32 i;
    s16 seat;

    if (entity->unk024 >= 2 && entity->unk024 < 5) {
        for (i = 0; i < 5; i++) {
            seat = (entity->unk024 * 5 + i) % 5;
            task = effectSpawnTask(&D_801CF624, func_801A4E8C, sizeof(func_801A4E8C_task), entity);
            task->unk4C = &D_801A5BAC;
            task->unk52 = 7;
            task->unk30.vx = ONE;
            task->unk30.vy = ONE;
            task->unk30.vz = ONE;
            switch (arg1) {
            case 0:
                pos.vx = rand() % 768 - 384;
                pos.vy = 0;
                pos.vz = -0x2C0;
                task->unk40.vy = seat * (ONE / 5);
                break;
            case 1:
                pos.vx = rand() % 320 + 0x160;
                pos.vy = 0;
                pos.vz = 0;
                task->unk40.vy = seat * (ONE / 5) + 0x266;
                break;
            }
            effectMatrixIdentity(&m);
            effectMatrixRotY(&m, task->unk40.vy);
            ApplyMatrixSV(&m, &pos, &pos);
            task->unk1C.vx += pos.vx;
            task->unk1C.vy += pos.vy;
            task->unk1C.vz += pos.vz;
        }
    }
}

static void func_801A418C(EffectEntity *entity) {
    SVECTOR pos;
    MATRIX m; // unused, like pos; the original's stack frame has room for them
    func_801A4E8C_task *task;
    s32 i;

    if (entity->unk024 >= 0 && entity->unk024 < 7) {
        for (i = 0; i < 1; i++) {
            task = effectSpawnTask(&D_801CF624, func_801A4FB0, sizeof(func_801A4E8C_task), entity);
            task->unk58 = task->unk1C;
            task->unk4C = &D_801A5A4C;
            task->unk60 = (rand() & 0x1FF) + 0x200;
            task->unk40.vy = rand() & 0xFFF;
            task->unk52 = 12;
            task->unk30.vx = ONE;
            task->unk30.vy = ONE;
            task->unk30.vz = ONE;
        }
    }
}

static void func_801A426C(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_UNK02;
    ((func_801A4304_task *)entity)->unk50 -= 0x200;
    if (((func_801A4304_task *)entity)->unk50 <= 0) {
        ((func_801A4304_task *)entity)->unk50 = 0;
        ((func_801A4304_task *)entity)->unk40.r = 0;
        ((func_801A4304_task *)entity)->unk40.g = 0;
        ((func_801A4304_task *)entity)->unk40.b = 0;
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A42B0(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk50 += 0x300;
    if (((func_801A4304_task *)entity)->unk50 >= ONE) {
        ((func_801A4304_task *)entity)->unk50 = ONE;
        ((func_801A4304_task *)entity)->flags &= ~EFFECT_FLAG_UNK02;
        ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        ((func_801A4304_task *)entity)->pc++;
    }
}

void func_801A42FC(EffectEntity *entity) {
}

static s32 func_801A4304(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A426C, func_801A42B0, func_801A42FC };

    handlers[entity->pc](entity);
    func_801A3760(entity);
    if (entity->flags & EFFECT_FLAG_UNK02) {
        func_801A3F40(entity, 0);
        func_801A3DB0(entity);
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
    ((func_801A4304_task *)entity)->unk68 += 0x200;
    ((func_801A4304_task *)entity)->unk50 += 0x200;
    if (((func_801A4304_task *)entity)->unk50 >= ONE) {
        ((func_801A4304_task *)entity)->unk50 = ONE;
        ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_STOP;
        ((func_801A4304_task *)entity)->pc++;
    }
}

void func_801A4424(EffectEntity *entity) {
}

static s32 func_801A442C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A43D4, func_801A4424 };

    handlers[entity->pc](entity);
    func_801A385C((EffectPointSet *)D_801A6C1C, (EffectPointSet *)D_801A6E84, (EffectPointSet *)D_801A70EC, ((func_801A4304_task *)entity)->unk68);
    func_801A3760(entity);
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

static void func_801A44EC(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk30.vx += 0x200;
    ((func_801A4304_task *)entity)->unk30.vz += 0x200;
    ((func_801A4304_task *)entity)->unk50 -= 0x400;
    if (((func_801A4304_task *)entity)->unk50 <= 0) {
        ((func_801A4304_task *)entity)->unk30.vx = 0x800;
        ((func_801A4304_task *)entity)->unk30.vz = 0x800;
        ((func_801A4304_task *)entity)->unk50 = 0;
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A453C(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk30.vy += 0x400;
    if (((func_801A4304_task *)entity)->unk30.vy >= ONE) {
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A4570(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk30.vy += 0x400;
    if (((func_801A4304_task *)entity)->unk30.vy >= 0x1800) {
        ((func_801A4304_task *)entity)->unk30.vy = 0x1800;
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A45A4(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk30.vy -= 0x400;
    ((func_801A4304_task *)entity)->unk30.vx += 0x400;
    ((func_801A4304_task *)entity)->unk30.vz += 0x400;
    if (((func_801A4304_task *)entity)->unk30.vy <= ONE) {
        ((func_801A4304_task *)entity)->unk30.vx = ONE;
        ((func_801A4304_task *)entity)->unk30.vy = ONE;
        ((func_801A4304_task *)entity)->unk30.vz = ONE;
        if (((func_801A4304_task *)entity)->unk5E == 0) {
            ((func_801A4304_task *)entity)->unk60 = 1;
        } else {
            ((func_801A4304_task *)entity)->unk14->unk058 = 1;
        }
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A461C(EffectEntity *entity) {
    if (((func_801A4304_task *)entity)->unk14->unk058 == 2) {
        ((func_801A4304_task *)entity)->unk60 = 3;
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A464C(EffectEntity *entity) {
    if (((func_801A4304_task *)entity)->unk60 == 0) {
        ((func_801A4304_task *)entity)->unk50 += 0x200;
        if (((func_801A4304_task *)entity)->unk50 >= ONE) {
            ((func_801A4304_task *)entity)->unk50 = ONE;
            ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_STOP;
            ((func_801A4304_task *)entity)->pc++;
        }
    }
}

void func_801A46A4(EffectEntity *entity) {
}

static s32 func_801A46AC(EffectEntity *entity) {
    EffectHandler handlers[7] = {
        func_801A44EC, func_801A453C, func_801A4570, func_801A45A4, func_801A461C, func_801A464C, func_801A46A4
    };
    s16 angle;
    s32 x;
    s32 z;

    handlers[entity->pc](entity);
    switch (((func_801A4304_task *)entity)->unk60) {
    case 0:
        break;
    case 1:
        ((func_801A4304_task *)entity)->unk64 = 1;
        ((func_801A4304_task *)entity)->unk50 = 0x400;
        ((func_801A4304_task *)entity)->unk40.r = 255;
        ((func_801A4304_task *)entity)->unk40.g = 255;
        ((func_801A4304_task *)entity)->unk40.b = 255;
        ((func_801A4304_task *)entity)->unk60++;
        break;
    case 2:
        ((func_801A4304_task *)entity)->unk50 -= 0x100;
        if (((func_801A4304_task *)entity)->unk50 <= 0) {
            ((func_801A4304_task *)entity)->unk50 = 0;
            ((func_801A4304_task *)entity)->unk40.r = 0;
            ((func_801A4304_task *)entity)->unk40.g = 0;
            ((func_801A4304_task *)entity)->unk40.b = 0;
            ((func_801A4304_task *)entity)->unk64 = 0;
            ((func_801A4304_task *)entity)->unk60 = 0;
        }
        break;
    case 3:
        ((func_801A4304_task *)entity)->unk64 = 1;
        ((func_801A4304_task *)entity)->unk50 = 0x800;
        ((func_801A4304_task *)entity)->unk40.r = 255;
        ((func_801A4304_task *)entity)->unk40.g = 255;
        ((func_801A4304_task *)entity)->unk40.b = 255;
        ((func_801A4304_task *)entity)->unk60++;
        break;
    case 4:
        ((func_801A4304_task *)entity)->unk50 -= 0x200;
        if (((func_801A4304_task *)entity)->unk50 <= 0) {
            ((func_801A4304_task *)entity)->unk50 = 0;
            ((func_801A4304_task *)entity)->unk40.r = 0;
            ((func_801A4304_task *)entity)->unk40.g = 0;
            ((func_801A4304_task *)entity)->unk40.b = 0;
            ((func_801A4304_task *)entity)->unk64 = 0;
            ((func_801A4304_task *)entity)->unk60 = 0;
        }
        break;
    }
    angle = (((func_801A4304_task *)entity)->unk5C + ((func_801A4304_task *)entity)->unk66) & 0xFFF;
    ((func_801A4304_task *)entity)->unk5C = angle;
    ((func_801A4304_task *)entity)->unk44.vy = (((func_801A4304_task *)entity)->unk44.vy + 0x140) & 0xFFF;
    x = rsin(angle) * ((func_801A4304_task *)entity)->unk62 / (ONE * 4);
    z = rcos(((func_801A4304_task *)entity)->unk5C) * ((func_801A4304_task *)entity)->unk62 / (ONE * 4);
    entity->pos = ((func_801A4304_task *)entity)->unk54;
    entity->pos.vx += x;
    entity->pos.vz += z;
    if (((func_801A4304_task *)entity)->unk64 == 1) {
        ((func_801A4304_task *)entity)->unk4C = D_801A5F10;
        func_801A3760(entity);
        ((func_801A4304_task *)entity)->unk4C = D_801A5CB0;
    }
    func_801A3760(entity);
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

static void func_801A4910(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_UNK02;
    ((func_801A4304_task *)entity)->unk50 -= 0x200;
    if (((func_801A4304_task *)entity)->unk50 <= 0) {
        ((func_801A4304_task *)entity)->unk50 = 0;
        ((func_801A4304_task *)entity)->pc++;
    }
}

static void func_801A4948(EffectEntity *entity) {
    ((func_801A4304_task *)entity)->unk30.vx -= 0x200;
    ((func_801A4304_task *)entity)->unk30.vy -= 0x200;
    ((func_801A4304_task *)entity)->unk30.vz -= 0x200;
    ((func_801A4304_task *)entity)->unk50 += 0x200;
    if (((func_801A4304_task *)entity)->unk50 >= ONE) {
        ((func_801A4304_task *)entity)->unk50 = ONE;
        ((func_801A4304_task *)entity)->unk30.vx = 16;
        ((func_801A4304_task *)entity)->unk30.vy = 16;
        ((func_801A4304_task *)entity)->unk30.vz = 16;
        ((func_801A4304_task *)entity)->flags &= ~EFFECT_FLAG_UNK02;
        ((func_801A4304_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        ((func_801A4304_task *)entity)->pc++;
    }
}

void func_801A49C4(EffectEntity *entity) {
}

static s32 func_801A49CC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4910, func_801A4948, func_801A49C4 };

    handlers[entity->pc](entity);
    ((func_801A4304_task *)entity)->unk44.vy = (((func_801A4304_task *)entity)->unk44.vy + 0x140) & 0xFFF;
    entity->pos = ((func_801A4304_task *)entity)->unk54;
    entity->pos.vx += rsin(((func_801A4304_task *)entity)->unk5C) / 4;
    entity->pos.vz += rcos(((func_801A4304_task *)entity)->unk5C) / 4;
    if (entity->flags & EFFECT_FLAG_UNK02) {
        if (entity->unk024 == 3) {
            func_801A3E54(entity);
        }
        func_801A418C(entity);
    }
    func_801A3760(entity);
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

static void func_801A4B24(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r += 4;
    ((func_801A4E8C_task *)entity)->unk48.g += 4;
    ((func_801A4E8C_task *)entity)->unk48.b += 4;
    if (((func_801A4E8C_task *)entity)->unk48.r >= 32) {
        ((func_801A4E8C_task *)entity)->pc++;
    }
}

static void func_801A4B6C(EffectEntity *entity) {
    if (((func_801A4E8C_task *)entity)->unk14->unk058 == 2) {
        ((func_801A4E8C_task *)entity)->unk64 = 3;
        ((func_801A4E8C_task *)entity)->pc++;
    }
}

static void func_801A4B9C(EffectEntity *entity) {
    if (((func_801A4E8C_task *)entity)->unk64 == 0) {
        ((func_801A4E8C_task *)entity)->unk48.r -= 4;
        ((func_801A4E8C_task *)entity)->unk48.g -= 4;
        ((func_801A4E8C_task *)entity)->unk48.b -= 4;
        if (((func_801A4E8C_task *)entity)->unk48.r == 0) {
            ((func_801A4E8C_task *)entity)->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
            ((func_801A4E8C_task *)entity)->pc++;
        }
    }
}

void func_801A4BF8(EffectEntity *entity) {
}

static s32 func_801A4C00(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4B24, func_801A4B6C, func_801A4B9C, func_801A4BF8 };

    handlers[entity->pc](entity);
    switch (((func_801A4E8C_task *)entity)->unk64) {
    case 0:
        break;
    case 1:
    case 3:
        ((func_801A4E8C_task *)entity)->unk48.r = 64;
        ((func_801A4E8C_task *)entity)->unk48.g = 64;
        ((func_801A4E8C_task *)entity)->unk48.b = 64;
        ((func_801A4E8C_task *)entity)->unk64++;
        break;
    case 2:
    case 4:
        ((func_801A4E8C_task *)entity)->unk48.r -= 4;
        ((func_801A4E8C_task *)entity)->unk48.g -= 4;
        ((func_801A4E8C_task *)entity)->unk48.b -= 4;
        if (((func_801A4E8C_task *)entity)->unk48.r <= 32) {
            ((func_801A4E8C_task *)entity)->unk64 = 0;
        }
        break;
    }
    entity->pos = ((func_801A4E8C_task *)entity)->unk58;
    entity->pos.vx += rsin(((func_801A4E8C_task *)entity)->unk62) / 4;
    entity->pos.vz += rcos(((func_801A4E8C_task *)entity)->unk62) / 4;
    func_801A3B20(entity, &D_801A5C88, &((func_801A4E8C_task *)entity)->unk48);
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

static void func_801A4DB4(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 24;
    ((func_801A4E8C_task *)entity)->unk48.g = 24;
    ((func_801A4E8C_task *)entity)->unk48.b = 24;
    ((func_801A4E8C_task *)entity)->pc++;
}

static void func_801A4DD4(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 48;
    ((func_801A4E8C_task *)entity)->unk48.g = 48;
    ((func_801A4E8C_task *)entity)->unk48.b = 48;
    ((func_801A4E8C_task *)entity)->pc++;
}

static void func_801A4DF4(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 64;
    ((func_801A4E8C_task *)entity)->unk48.g = 64;
    ((func_801A4E8C_task *)entity)->unk48.b = 64;
    ((func_801A4E8C_task *)entity)->pc++;
}

static void func_801A4E14(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A4E28(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 48;
    ((func_801A4E8C_task *)entity)->unk48.g = 48;
    ((func_801A4E8C_task *)entity)->unk48.b = 48;
    ((func_801A4E8C_task *)entity)->pc++;
}

static void func_801A4E48(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 24;
    ((func_801A4E8C_task *)entity)->unk48.g = 24;
    ((func_801A4E8C_task *)entity)->unk48.b = 24;
    ((func_801A4E8C_task *)entity)->pc++;
}

static void func_801A4E68(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk48.r = 0;
    ((func_801A4E8C_task *)entity)->unk48.g = 0;
    ((func_801A4E8C_task *)entity)->unk48.b = 0;
    ((func_801A4E8C_task *)entity)->flags |= EFFECT_FLAG_STOP;
}

void func_801A4E84(EffectEntity *entity) {
}

static s32 func_801A4E8C(EffectEntity *entity) {
    EffectHandler handlers[8] = {
        func_801A4DB4, func_801A4DD4, func_801A4DF4, func_801A4E14,
        func_801A4E28, func_801A4E48, func_801A4E68, func_801A4E84
    };
    s32 step;

    handlers[entity->pc](entity);
    ((func_801A4E8C_task *)entity)->unk40.vx = rand() & 0xFFF;
    step = rand();
    ((func_801A4E8C_task *)entity)->unk50 = (((func_801A4E8C_task *)entity)->unk50 + (step % 7 + 1)) & 7;
    func_801A3A14(entity);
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

static s32 func_801A4FB0(EffectEntity *entity) {
    ((func_801A4E8C_task *)entity)->unk40.vy = (((func_801A4E8C_task *)entity)->unk40.vy + 0x60) & 0xFFF;
    if (((func_801A4E8C_task *)entity)->unk48.r < 128) {
        ((func_801A4E8C_task *)entity)->unk48.r += 32;
        ((func_801A4E8C_task *)entity)->unk48.g += 32;
        ((func_801A4E8C_task *)entity)->unk48.b += 32;
    }
    ((func_801A4E8C_task *)entity)->unk60 -= 0x60;
    if (((func_801A4E8C_task *)entity)->unk60 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    entity->pos = ((func_801A4E8C_task *)entity)->unk58;
    func_801A08F0(entity, ((func_801A4E8C_task *)entity)->unk60, ((func_801A4E8C_task *)entity)->unk40.vy);
    effectDrawSprite(entity);
    func_801A3C10(entity);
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

static void func_801A50C4(EffectEntity *entity, s32 arg1, s16 arg2, s16 arg3) {
    func_801A4304_task *task;
    func_801A4E8C_task *sprite;

    task = effectSpawnTask(&D_801D4A94, func_801A49CC, sizeof(func_801A4304_task), entity);
    effectSlotAnchor0((EffectEntity *)task, &task->unk1C);
    task->unk1C.vy -= 0x280;
    task->unk54 = task->unk1C;
    task->unk4C = D_801A6130;
    task->unk50 = ONE;
    task->unk5E = arg3;
    task->unk6A = arg2;
    task->unk5C = arg1 & 0xFFF;
    task->unk30.vx = ONE;
    task->unk30.vy = ONE;
    task->unk30.vz = ONE;
    sprite = effectSpawnTask(&D_801CF624, func_801A4C00, sizeof(func_801A4E8C_task), entity);
    effectSlotAnchor0((EffectEntity *)sprite, &sprite->unk1C);
    sprite->unk58 = sprite->unk1C;
    sprite->unk62 = arg1 & 0xFFF;
}

void func_801A51F0(EffectEntity *entity) {
    func_801A50C4(entity, 0, 0, 0);
    entity->pc++;
}

void func_801A5234(EffectEntity *entity) {
    func_801A50C4(entity, ONE / 5, 0, 0);
    entity->pc++;
}

void func_801A5278(EffectEntity *entity) {
    func_801A50C4(entity, ONE / 5 * 2, 0, 0);
    entity->pc++;
}

void func_801A52BC(EffectEntity *entity) {
    func_801A50C4(entity, ONE / 5 * 3, 0, 0);
    entity->pc++;
}

void func_801A5300(EffectEntity *entity) {
    func_801A50C4(entity, ONE / 5 * 4, 0, 1);
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A534C(EffectEntity *arg0) {
}

s32 func_801A5354(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A51F0, func_801A5234, func_801A5278, func_801A52BC,
        func_801A5300, func_801A534C
    };

    handlers[arg0->pc](arg0);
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

static void func_801A540C(EffectEntity *entity) {
    effectSpawnTask(&D_801CA4D4, func_801A5354, 0x40, entity);
    entity->pc++;
}

static void func_801A545C(EffectEntity *entity) {
    if (entity->unk024 >= 19) {
        entity->unk010->unk063 = 0;
        func_801A3CD4(entity);
        entity->pc++;
    }
}

static void func_801A54B0(EffectEntity *entity) {
    func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A5514(EffectEntity *entity) {
}

s32 func_801A551C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A540C, func_801A545C, func_801A54B0, func_801A5514 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A5974, 0, 0x80);
    }
    switch (entity->unk058) {
    case 0:
        break;
    case 1:
        func_800C6D3C(0, 1, 2, 0x80);
        func_801A3C40(entity);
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

static void func_801A5654(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5668(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C9AC4, func_801A551C, 0x5C, entity);
    entity->pc++;
}

static void func_801A56C0(EffectEntity *entity) {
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

static void func_801A5710(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5740(EffectEntity *arg0) {
}

s32 func_801A5748(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A5654, func_801A5668, func_801A56C0, func_801A5710,
        func_801A5740
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801C9868;
    } else {
        g_effectPrimCursor = D_801C986C;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801C9AC4);
    arg0->unk05E += func_800B2B68(&D_801CA4D4);
    arg0->unk05E += func_800B2B68(&D_801CF624);
    arg0->unk05E += func_800B2B68(&D_801D4A94);
    arg0->unk05E += func_800B2B68(&D_801C9854);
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
