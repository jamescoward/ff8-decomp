/**
 * @file effect_072_64D0.c
 * @brief Aqua Breath (Quistis)
 */
#include "common.h"
#include "effect/effect_072_64D0.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_072.h"
#include "effect/lib/step.h"
#include "effect/lib/common.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "effect/effect_072_1D44.h"
#include "effect/lib/rotz.h"
#include "effect/effect_072_50D8.h"
#include "effect/lib/func_801A520C.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object11.h"

static void func_801A6EB4(SVECTOR *arg0, s16 arg1);

static s32 func_801A831C(EffectEntity *entity);

static s32 func_801A7D88(EffectEntity *entity);

static s32 func_801A77A8(EffectEntity *entity);

static s32 func_801A7174(EffectEntity *entity);

void func_801A85C8(EffectEntity *entity);

static void func_801A85AC(EffectEntity *entity);

void func_801A8568(EffectEntity *entity);

void func_801A852C(EffectEntity *entity);

void func_801A84D8(EffectEntity *entity);

static void func_801A8478(EffectEntity *entity);

static void func_801A83BC(EffectEntity *entity);

static s32 func_801A7EA4(EffectEntity *entity);

void func_801A7E9C(EffectEntity *entity);

static void func_801A7E54(EffectEntity *entity);

static void func_801A7E28(EffectEntity *entity);

static s32 func_801A78C4(EffectEntity *entity);

static void func_801A6940(BattleEffectSlot *slot, SVECTOR *arg1, s16 arg2);

void func_801A78BC(EffectEntity *entity);

static void func_801A7874(EffectEntity *entity);

static void func_801A7848(EffectEntity *entity);

void func_801A7318(EffectEntity *entity);

static void func_801A72D0(EffectEntity *entity);

static void func_801A7270(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x4C - 0x2A];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ u8 pad50[0x58 - 0x50];
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ SVECTOR unk80[4];
    /** 0xA0 */ SVECTOR unkA0[4];
    /** 0xC0 */ MATRIX unkC0[4];
    /** 0x140 */ s16 unk140[4];
    /** 0x148 */ s16 unk148[4];
    /** 0x150 */ s16 unk150;
    /** 0x152 */ s16 unk152;
} func_801A7320_arg0;

static s32 func_801A7320(func_801A7320_arg0 *arg0);

void func_801A716C(EffectEntity *entity);

static void func_801A7124(EffectEntity *entity);

static void func_801A70C8(EffectEntity *entity);

static void func_801A7068(EffectEntity *entity);

static void func_801A6FD4(EffectEntity *entity);

static void func_801A6D0C(s32 *arg0, s32 *arg1, s16 arg2, s16 arg3);

s32 func_801A85D0(EffectEntity *entity);

void func_801A6A10(EffectEntity *entity);

static void func_801A67F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A8C6C(EffectEntity *entity);

static void func_801A8C50(EffectEntity *entity);

static void func_801A8C3C(EffectEntity *entity);

static void func_801A8C28(EffectEntity *entity);

static void func_801A8C00(EffectEntity *entity);

static void func_801A8BEC(EffectEntity *entity);

static void func_801A8B8C(EffectEntity *entity);

static void func_801A8B34(EffectEntity *entity);

static void func_801A8B0C(EffectEntity *entity);

static void func_801A8AF8(EffectEntity *entity);

static void func_801A8AE4(EffectEntity *entity);

extern SVECTOR D_801D55B4;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A64D0_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

static void func_801A6664(SVECTOR *arg0);

static s32 func_801A8A24(EffectEntity *entity);

void func_801A8A1C(EffectEntity *entity);

static void func_801A89F4(EffectEntity *entity);

static void func_801A89B4(EffectEntity *entity);

void func_801A88D8(EffectEntity *entity);

void func_801A8884(EffectEntity *entity);

void func_801A6C54(EffectEntity *entity);

static void func_801A6BF8(EffectEntity *entity);

void func_801A6BCC(EffectEntity *entity);

static void func_801A6B70(EffectEntity *entity);

static void func_801A6B24(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A8314(EffectEntity *entity);

void func_801A80E8(EffectEntity *entity);

void func_801A8058(EffectEntity *entity);

void func_801A7D80(EffectEntity *entity);

void func_801A7B98(EffectEntity *entity);

void func_801A7A64(EffectEntity *entity);

void func_801A77A0(EffectEntity *entity);

void func_801A75D0(EffectEntity *entity);

void func_801A7550(EffectEntity *entity);

s32 func_801A64D0(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A64D0_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A64D0_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joint = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        if (arg1 & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            arg1 &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint += arg1;
    if (joint->unk000 >= 0) {
        D_801D55B4.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801D55B4.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801D55B4, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A64D0_scratch));
    return 0;
}

static void func_801A6664(SVECTOR *arg0) {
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

static void func_801A67F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801A6664(&pos);
}

void func_801A682C(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D55BC >= 63) {
            D_801D55BC = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D55BC < 0) {
            D_801D55BC = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D55BE += 0x100;
        if (D_801D55BE > ONE) {
            D_801D55BE = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D55BE -= 0x100;
        if (D_801D55BE < 0) {
            D_801D55BE = 0;
        }
    }
    func_801A67F4(arg0, D_801D55BC, D_801D55BE);
}

static void func_801A6940(BattleEffectSlot *slot, SVECTOR *arg1, s16 arg2) {
    s16 count = slot->unk060.mesh->skeleton->count;
    s32 i;
    s32 id;

    for (i = 0; i < arg2; i++) {
        id = rand() % count;
        func_800B3960(slot, id, rand() & 0xFFF, arg1);
        arg1++;
    }
}

void func_801A6A10(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801A8F68, sizeof(D_801A8F68_Struct));
    func_801A1D44(&D_801A8F68->unk8);
    D_801A8F68->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801A8F68->unk8.vx - D_801A8F68->unk0.vx;
    delta.vz = D_801A8F68->unk8.vz - D_801A8F68->unk0.vz;
    D_801A8F68->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
    D_801A8F68->unk3C = func_801A20A0(entity);
    if (D_801A8F68->unk3C < 0x1000) {
        D_801A8F68->unk3C = 0x1000;
    } else if (D_801A8F68->unk3C > 0x2000) {
        D_801A8F68->unk3C = 0x2000;
    }
}

static void func_801A6B24(EffectEntity *entity) {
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

static void func_801A6B70(EffectEntity *entity) {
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

void func_801A6BCC(EffectEntity *entity) {
    if (entity->unk024 >= 41) {
        entity->pc++;
    }
}

static void func_801A6BF8(EffectEntity *entity) {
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

void func_801A6C54(EffectEntity *entity) {
}

static s32 func_801A6C5C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A6B24, func_801A6B70, func_801A6BCC,
                                  func_801A6BF8, func_801A6C54 };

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

static void func_801A6D0C(s32 *arg0, s32 *arg1, s16 arg2, s16 arg3) {
    SVECTOR in;
    SVECTOR out;
    MATRIX m;
    s32 count;
    s32 i;
    s32 angle;
    s32 scale;
    SVECTOR *src;
    SVECTOR *dst;

    arg0++;
    count = *arg0;
    src = (SVECTOR *)(arg0 + 1);
    dst = (SVECTOR *)(arg1 + 2);
    effectMatrixIdentity(&m);
    effectMatrixRotZ(&m, arg3);
    for (i = 0; i < count; i++) {
        angle = src->vz / 2;
        angle += arg2;
        angle &= 0xFFF;
        scale = src->vz * 0x500 / ONE;
        in = *src;
        gte_SetRotMatrix(&m);
        gte_ldv0(&in);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&out);
        out.vx += rsin(angle) * scale / ONE;
        *dst = out;
        src++;
        dst++;
    }
}

static void func_801A6EB4(SVECTOR *arg0, s16 arg1) {
    MATRIX m;
    SVECTOR pos;
    BattleEffectSlot *slot = &D_800EF2D0[arg1];

    func_800B3960(slot, 0xF0, 0, arg0);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, slot->facing);
    gte_SetRotMatrix(&m);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&pos);
    arg0->vx += pos.vx;
    arg0->vy += pos.vy;
    arg0->vz += pos.vz;
}

static void func_801A6FD4(EffectEntity *entity) {
    func_801A51EC_arg0 *task = (func_801A51EC_arg0 *)entity;
    BattleEffectSlot *slot;

    task->unk4C = D_801A98C4;
    task->unk30.vx = task->unk30.vy = task->unk30.vz = D_801A8F68->unk3C;
    slot = &D_800EF2D0[entity->unk02C];
    task->unk44.vy = slot->facing;
    func_801A6EB4(&entity->pos, entity->unk02C);
    task->unk50 = ONE;
    entity->pc++;
}

static void func_801A7068(EffectEntity *entity) {
    func_801A6EB4(&entity->pos, entity->unk02C);
    entity->unk050 -= 0x200;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->unk05C = 15;
        entity->pc++;
    }
}

static void func_801A70C8(EffectEntity *entity) {
    func_801A6EB4(&entity->pos, entity->unk02C);
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
}

static void func_801A7124(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A716C(EffectEntity *entity) {
}

static s32 func_801A7174(EffectEntity *entity) {
    func_801A51EC_arg0 *task = (func_801A51EC_arg0 *)entity;
    EffectHandler handlers[5] = { func_801A6FD4, func_801A7068, func_801A70C8, func_801A7124, func_801A716C };

    handlers[entity->pc](entity);
    task->unk54 = (task->unk54 + 0xA0) & 0xFFF;
    task->unk58 = (task->unk58 + 0xA0) & 0xFFF;
    func_801A6D0C(D_801AC22C, task->unk4C, task->unk54, task->unk58);
    task->unk5E = (task->unk5E + 8) & 0x7F;
    func_801A51EC(task);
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

static void func_801A7270(EffectEntity *entity) {
    entity->unk04C = &D_801A9198;
    entity->unk056 = -0x10;
    entity->unk052 = 12;
    ((func_801A7320_arg0 *)entity)->unk152 = -D_801A8F68->unk3C / 12;
    entity->pc++;
}

static void func_801A72D0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7318(EffectEntity *entity) {
}

static s32 func_801A7320(func_801A7320_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A7270, func_801A72D0, func_801A7318 };
    SVECTOR pos;
    MATRIX m;
    s32 i;

    handlers[arg0->unk29]((EffectEntity *)arg0);
    arg0->unk150 += 16;
    for (i = 0; i < 4; i++) {
        arg0->unk148[i] = (arg0->unk148[i] + 0x100) & 0xFFF;
        arg0->unk140[i] += arg0->unk152;
        pos.vx = 0;
        pos.vy = arg0->unk150;
        pos.vz = arg0->unk140[i];
        m = arg0->unkC0[i];
        effectMatrixRotZ(&m, arg0->unk148[i]);
        gte_SetRotMatrix(&m);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&arg0->unk1C);
        arg0->unk1C.vx += arg0->unk78.vx;
        arg0->unk1C.vy += arg0->unk78.vy;
        arg0->unk1C.vz += arg0->unk78.vz;
        arg0->unk4C = D_801D55C0[i];
        func_801A5AD8((EffectEntity *)arg0);
    }
    arg0->unk24++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->unk28 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801A7550(EffectEntity *entity) {
    MATRIX *m = &((func_801A7320_arg0 *)entity)->unk58;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    effectMatrixIdentity(m);
    effectMatrixRotY(m, slot->facing);
    entity->pc++;
}

void func_801A75D0(EffectEntity *entity) {
    func_801A7320_arg0 *task;
    SVECTOR angle;
    s32 i;

    func_801A6EB4(&entity->pos, entity->unk02C);
    task = effectSpawnTask(&D_801DC434, func_801A7320, sizeof(func_801A7320_arg0), entity);
    for (i = 0; i < 4; i++) {
        angle.vy = rand() % 768 - 384;
        angle.vx = rand() % 384 - 192;
        task->unkC0[i] = ((func_801A7320_arg0 *)entity)->unk58;
        task->unk78 = entity->pos;
        effectMatrixRotY(&task->unkC0[i], angle.vy);
        effectMatrixRotX(&task->unkC0[i], angle.vx);
        task->unk148[i] = rand() & 0xFFF;
    }
    if (entity->unk024 >= 16) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A77A0(EffectEntity *entity) {
}

static s32 func_801A77A8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7550, func_801A75D0, func_801A77A0 };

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

static void func_801A7848(EffectEntity *entity) {
    entity->unk04C = &D_801A95B8;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801A7874(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A78BC(EffectEntity *entity) {
}

static s32 func_801A78C4(EffectEntity *entity) {
    func_801A7320_arg0 *task = (func_801A7320_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A7848, func_801A7874, func_801A78BC };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 2; i++) {
        entity->pos = task->unk80[i];
        func_801A5AD8(entity);
        task->unkA0[i].vy += 80;
        task->unkA0[i].vx -= task->unkA0[i].vx / 8;
        task->unkA0[i].vy -= task->unkA0[i].vy / 8;
        task->unkA0[i].vz -= task->unkA0[i].vz / 8;
        task->unk80[i].vx += task->unkA0[i].vx / 16;
        task->unk80[i].vy += task->unkA0[i].vy / 16;
        task->unk80[i].vz += task->unkA0[i].vz / 16;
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

void func_801A7A64(EffectEntity *entity) {
    MATRIX *m;
    BattleEffectSlot *from;
    BattleEffectSlot *to;

    if (entity->unk024 >= 4) {
        m = &((func_801A7320_arg0 *)entity)->unk58;
        from = &D_800EF2D0[entity->unk02C];
        to = &D_800EF2D0[entity->unk02D];
        effectMatrixIdentity(m);
        effectMatrixRotY(m, from->facing);
        switch (rand() % 3) {
        case 0:
            func_800C2BD0(to, 4);
            break;
        case 1:
            func_800C2BD0(to, 5);
            break;
        case 2:
            func_800C2BD0(to, 6);
            break;
        }
        entity->pc++;
    }
}

void func_801A7B98(EffectEntity *entity) {
    MATRIX m;
    SVECTOR angle;
    SVECTOR velocity;
    func_801A7320_arg0 *task;
    s32 i;

    if ((entity->unk024 + entity->unk02D) & 1) {
        task = effectSpawnTask(&D_801DC434, func_801A78C4, sizeof(func_801A7320_arg0), entity);
        func_801A6940(&D_800EF2D0[entity->unk02D], task->unk80, 2);
        for (i = 0; i < 2; i++) {
            angle.vx = (rand() & 0x1FF) + 0xE00;
            angle.vy = (rand() & 0x3FF) - 0x200;
            m = ((func_801A7320_arg0 *)entity)->unk58;
            effectMatrixRotY(&m, angle.vy);
            effectMatrixRotX(&m, angle.vx);
            velocity.vx = 0;
            velocity.vy = 0;
            velocity.vz = -(rand() & 0x7FF) - 0x400;
            gte_SetRotMatrix(&m);
            gte_ldv0(&velocity);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&task->unkA0[i]);
        }
    }
    if (entity->unk024 >= 18) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7D80(EffectEntity *entity) {
}

static s32 func_801A7D88(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7A64, func_801A7B98, func_801A7D80 };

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

static void func_801A7E28(EffectEntity *entity) {
    entity->unk04C = &D_801A92F8;
    entity->unk056 = -0x10;
    entity->unk052 = 12;
    entity->pc++;
}

static void func_801A7E54(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7E9C(EffectEntity *entity) {
}

static s32 func_801A7EA4(EffectEntity *entity) {
    func_801A7320_arg0 *task = (func_801A7320_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A7E28, func_801A7E54, func_801A7E9C };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        entity->pos = task->unk80[i];
        entity->unk04C = D_801D55D0[i];
        func_801A5AD8(entity);
        task->unkA0[i].vx -= task->unkA0[i].vx / 8;
        task->unkA0[i].vy -= task->unkA0[i].vy / 8;
        task->unkA0[i].vz -= task->unkA0[i].vz / 8;
        task->unk80[i].vx += task->unkA0[i].vx / 16;
        task->unk80[i].vy += task->unkA0[i].vy / 16;
        task->unk80[i].vz += task->unkA0[i].vz / 16;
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

void func_801A8058(EffectEntity *entity) {
    MATRIX *m;
    BattleEffectSlot *slot;

    if (entity->unk024 >= 20) {
        m = &((func_801A7320_arg0 *)entity)->unk58;
        slot = &D_800EF2D0[entity->unk02C];
        effectMatrixIdentity(m);
        effectMatrixRotY(m, slot->facing);
        entity->pc++;
    }
}

void func_801A80E8(EffectEntity *entity) {
    MATRIX m;
    SVECTOR angle;
    SVECTOR velocity;
    func_801A7320_arg0 *task;
    s32 i;

    if ((entity->unk024 + entity->unk02D) & 1) {
        task = effectSpawnTask(&D_801DC434, func_801A7EA4, sizeof(func_801A7320_arg0), entity);
        func_801A6940(&D_800EF2D0[entity->unk02D], task->unk80, 4);
        for (i = 0; i < 4; i++) {
            task->unk80[i].vx += -0x200 + (rand() & 0x3FF);
            task->unk80[i].vy += -0x300 + (rand() & 0x3FF);
            task->unk80[i].vz += -0x100 + (rand() & 0x1FF);
            angle.vx = rand() & 0xFFF;
            angle.vy = rand() & 0xFFF;
            m = ((func_801A7320_arg0 *)entity)->unk58;
            effectMatrixRotY(&m, angle.vy);
            effectMatrixRotX(&m, angle.vx);
            velocity.vx = 0;
            velocity.vy = 0;
            velocity.vz = -(rand() & 0x3FF);
            gte_SetRotMatrix(&m);
            gte_ldv0(&velocity);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&task->unkA0[i]);
        }
    }
    if (entity->unk024 >= 28) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A8314(EffectEntity *entity) {
}

static s32 func_801A831C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8058, func_801A80E8, func_801A8314 };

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

static void func_801A83BC(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    effectSpawnTask(&D_801DC434, func_801A6C5C, sizeof(func_801A7320_arg0), entity);
    func_800B3B54(slot, &D_801DC5F4, &D_801D55E0);
    func_800C2AB0(slot, 1);
    slot->facing = D_801A8F68->unk4A;
    entity->unk040.vz = 4;
    entity->pc++;
}

static void func_801A8478(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0 && func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801A84D8(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801A8F6C, 0, 128);
        entity->pc++;
    }
}

void func_801A852C(EffectEntity *entity) {
    if (D_801A8F68->unk46 >= 36) {
        D_801A8F68->unk48 = 1;
        entity->pc++;
    }
}

void func_801A8568(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801A85AC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A85C8(EffectEntity *entity) {
}

s32 func_801A85D0(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A83BC, func_801A8478, func_801A84D8, func_801A852C,
                                  func_801A8568, func_801A85AC, func_801A85C8 };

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

void func_801A869C(EffectEntity *entity) {
}

void func_801A86A4(EffectEntity *entity) {
    EffectEntity *task;
    s32 i;

    if (D_801A8F68->unk40 == 1) {
        effectSpawnTask(&D_801DC5C4, func_801A7174, sizeof(func_801A51EC_arg0), entity);
        effectSpawnTask(&D_801DC434, func_801A77A8, sizeof(func_801A7320_arg0), entity);
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801DC434, func_801A7D88, sizeof(func_801A7320_arg0), entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801DC434, func_801A831C, sizeof(func_801A7320_arg0), entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
    }
}

void func_801A8884(EffectEntity *entity) {
    func_801A6A10(entity);
    effectSpawnTask(&D_801D72B4, func_801A85D0, 0x48, entity);
    entity->pc++;
}

void func_801A88D8(EffectEntity *entity) {
    s32 i;

    if (D_801A8F68->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

static void func_801A89B4(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A8F68->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A89F4(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8A1C(EffectEntity *entity) {
}

static s32 func_801A8A24(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8884, func_801A88D8, func_801A89B4,
                                  func_801A89F4, func_801A8A1C };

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

static void func_801A8AE4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8AF8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8B0C(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A8B34(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D77B4, func_801A8A24, 0x58, entity);
    entity->pc++;
}

static void func_801A8B8C(EffectEntity *entity) {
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

static void func_801A8BEC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8C00(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8C28(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8C3C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8C50(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8C6C(EffectEntity *entity) {
}

s32 func_801A8C74(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8AE4, func_801A8AF8, func_801A8B0C, func_801A8B34, func_801A8B8C,
        func_801A8BEC, func_801A8C00, func_801A8C28, func_801A8C3C, func_801A8C50,
        func_801A8C6C
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D7160 = view;
    D_801D715C = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D755C;
        D_801D7558 = D_801D7564;
    } else {
        g_effectPrimCursor = D_801D7560;
        D_801D7558 = D_801D7568;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D77B4);
    entity->unk05E += func_800B2B68(&D_801D72B4);
    entity->unk05E += func_800B2B68(&D_801DC434);
    entity->unk05E += func_800B2B68(&D_801DC5C4);
    entity->unk05E += func_800B2B68(&D_801D7544);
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
