/**
 * @file effect_055_64D0.c
 * @brief Aqua Breath
 */
#include "common.h"
#include "effect/effect_055_64D0.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_055.h"
#include "effect/lib/step.h"
#include "effect/lib/common.h"
#include "psxsdk/libetc.h"
#include "effect/effect_055_1D44.h"
#include "effect/effect_055_50D8.h"
#include "effect/lib/func_801A520C.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/lib/rotz.h"

static void func_801A8418(EffectEntity *entity);

static void func_801A83C4(EffectEntity *entity);

static s32 func_801A7EAC(EffectEntity *entity);

static s32 func_801A78CC(EffectEntity *entity);

static void func_801A7278(EffectEntity *entity);

static s32 func_801A717C(EffectEntity *entity);

static void func_801A712C(EffectEntity *entity);

static void func_801A70D0(EffectEntity *entity);

static void func_801A7070(EffectEntity *entity);

static void func_801A6FDC(EffectEntity *entity);

static void func_801A6EB4(SVECTOR *arg0, s16 arg1);

static void func_801A6D0C(s32 *arg0, s32 *arg1, s16 arg2, s16 arg3);

static void func_801A6940(BattleEffectSlot *slot, SVECTOR *arg1, s16 arg2);

// The 0x154-byte tasks that func_801A7328, func_801A78CC and func_801A7EAC step. From 0x58 on they keep a matrix,
// vectors and angles where EffectEntity has other fields.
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
} func_801A7328_arg0; /* 0x154 */

s32 func_801A8570(EffectEntity *entity);

void func_801A6A10(EffectEntity *entity);

static void func_801A67F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A8C0C(EffectEntity *entity);

static void func_801A8BF0(EffectEntity *entity);

static void func_801A8BDC(EffectEntity *entity);

static void func_801A8BC8(EffectEntity *entity);

static void func_801A8BA0(EffectEntity *entity);

static void func_801A8B8C(EffectEntity *entity);

static void func_801A8B2C(EffectEntity *entity);

static void func_801A8AD4(EffectEntity *entity);

static void func_801A8AAC(EffectEntity *entity);

static void func_801A8A98(EffectEntity *entity);

static void func_801A8A84(EffectEntity *entity);

extern SVECTOR D_801D54E4;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A64D0_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

static void func_801A6664(SVECTOR *arg0);

static s32 func_801A89C4(EffectEntity *entity);

void func_801A89BC(EffectEntity *entity);

static void func_801A8994(EffectEntity *entity);

static void func_801A8954(EffectEntity *entity);

static void func_801A8878(EffectEntity *entity);

void func_801A8824(EffectEntity *entity);

void func_801A6C54(EffectEntity *entity);

static void func_801A6BF8(EffectEntity *entity);

void func_801A6BCC(EffectEntity *entity);

static void func_801A6B70(EffectEntity *entity);

static void func_801A6B24(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A831C(EffectEntity *entity);

static void func_801A80F0(EffectEntity *entity);

static void func_801A8060(EffectEntity *entity);

void func_801A7D88(EffectEntity *entity);

static void func_801A7BA0(EffectEntity *entity);

static void func_801A7A6C(EffectEntity *entity);

void func_801A77A8(EffectEntity *entity);

static void func_801A75D8(EffectEntity *entity);

static void func_801A7558(EffectEntity *entity);

static s32 func_801A7328(func_801A7328_arg0 *arg0);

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
        D_801D54E4.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801D54E4.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801D54E4, &scratch->unk20, &scratch->unk30);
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
        if (++D_801D54EC >= 63) {
            D_801D54EC = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D54EC < 0) {
            D_801D54EC = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D54EE += 0x100;
        if (D_801D54EE > ONE) {
            D_801D54EE = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D54EE -= 0x100;
        if (D_801D54EE < 0) {
            D_801D54EE = 0;
        }
    }
    func_801A67F4(arg0, D_801D54EC, D_801D54EE);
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

    effectZeroWords(D_801A8F08, sizeof(D_801A8F08_Struct));
    func_801A1D44(&D_801A8F08->unk8);
    D_801A8F08->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801A8F08->unk8.vx - D_801A8F08->unk0.vx;
    delta.vz = D_801A8F08->unk8.vz - D_801A8F08->unk0.vz;
    D_801A8F08->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
    D_801A8F08->unk3C = func_801A20A0(entity);
    if (D_801A8F08->unk3C < 0x1000) {
        D_801A8F08->unk3C = 0x1000;
    } else if (D_801A8F08->unk3C > 0x2000) {
        D_801A8F08->unk3C = 0x2000;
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

    func_800B3960(slot, 24, ONE, arg0);
    pos.vx = 0;
    pos.vy = 176;
    pos.vz = -32;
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

static void func_801A6FDC(EffectEntity *entity) {
    func_801A51EC_arg0 *task = (func_801A51EC_arg0 *)entity;
    BattleEffectSlot *slot;

    task->unk4C = D_801A9860;
    task->unk30.vx = task->unk30.vy = task->unk30.vz = D_801A8F08->unk3C;
    slot = &D_800EF2D0[entity->unk02C];
    task->unk44.vy = slot->facing;
    func_801A6EB4(&entity->pos, entity->unk02C);
    task->unk50 = ONE;
    entity->pc++;
}

static void func_801A7070(EffectEntity *entity) {
    func_801A6EB4(&entity->pos, entity->unk02C);
    entity->unk050 -= 0x200;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->unk05C = 15;
        entity->pc++;
    }
}

static void func_801A70D0(EffectEntity *entity) {
    func_801A6EB4(&entity->pos, entity->unk02C);
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
}

static void func_801A712C(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7174(EffectEntity *entity) {
}

static s32 func_801A717C(EffectEntity *entity) {
    func_801A51EC_arg0 *task = (func_801A51EC_arg0 *)entity;
    EffectHandler handlers[5] = { func_801A6FDC, func_801A7070, func_801A70D0, func_801A712C, func_801A7174 };

    handlers[entity->pc](entity);
    task->unk54 = (task->unk54 + 0xA0) & 0xFFF;
    task->unk58 = (task->unk58 + 0xA0) & 0xFFF;
    func_801A6D0C(D_801AC1C8, task->unk4C, task->unk54, task->unk58);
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

static void func_801A7278(EffectEntity *entity) {
    entity->unk04C = &D_801A9134;
    entity->unk056 = -0x10;
    entity->unk052 = 12;
    ((func_801A7328_arg0 *)entity)->unk152 = -D_801A8F08->unk3C / 12;
    entity->pc++;
}

static void func_801A72D8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7320(EffectEntity *entity) {
}

static s32 func_801A7328(func_801A7328_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A7278, func_801A72D8, func_801A7320 };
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
        arg0->unk4C = D_801D54F0[i];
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

static void func_801A7558(EffectEntity *entity) {
    MATRIX *m = &((func_801A7328_arg0 *)entity)->unk58;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    effectMatrixIdentity(m);
    effectMatrixRotY(m, slot->facing);
    entity->pc++;
}

static void func_801A75D8(EffectEntity *entity) {
    func_801A7328_arg0 *task;
    SVECTOR angle;
    s32 i;

    func_801A6EB4(&entity->pos, entity->unk02C);
    task = effectSpawnTask(&D_801DA7F0, func_801A7328, sizeof(func_801A7328_arg0), entity);
    for (i = 0; i < 4; i++) {
        angle.vy = rand() % 768 - 384;
        angle.vx = rand() % 384 - 192;
        task->unkC0[i] = ((func_801A7328_arg0 *)entity)->unk58;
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

void func_801A77A8(EffectEntity *entity) {
}

static s32 func_801A77B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7558, func_801A75D8, func_801A77A8 };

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

static void func_801A7850(EffectEntity *entity) {
    entity->unk04C = &D_801A9554;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801A787C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A78C4(EffectEntity *entity) {
}

static s32 func_801A78CC(EffectEntity *entity) {
    func_801A7328_arg0 *task = (func_801A7328_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A7850, func_801A787C, func_801A78C4 };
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

static void func_801A7A6C(EffectEntity *entity) {
    MATRIX *m;
    BattleEffectSlot *from;
    BattleEffectSlot *to;

    if (entity->unk024 >= 4) {
        m = &((func_801A7328_arg0 *)entity)->unk58;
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

static void func_801A7BA0(EffectEntity *entity) {
    MATRIX m;
    SVECTOR angle;
    SVECTOR velocity;
    func_801A7328_arg0 *task;
    s32 i;

    if ((entity->unk024 + entity->unk02D) & 1) {
        task = effectSpawnTask(&D_801DA7F0, func_801A78CC, sizeof(func_801A7328_arg0), entity);
        func_801A6940(&D_800EF2D0[entity->unk02D], task->unk80, 2);
        for (i = 0; i < 2; i++) {
            angle.vx = (rand() & 0x1FF) + 0xE00;
            angle.vy = (rand() & 0x3FF) - 0x200;
            m = ((func_801A7328_arg0 *)entity)->unk58;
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

void func_801A7D88(EffectEntity *entity) {
}

static s32 func_801A7D90(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7A6C, func_801A7BA0, func_801A7D88 };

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

static void func_801A7E30(EffectEntity *entity) {
    entity->unk04C = &D_801A9294;
    entity->unk056 = -0x10;
    entity->unk052 = 12;
    entity->pc++;
}

static void func_801A7E5C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7EA4(EffectEntity *entity) {
}

static s32 func_801A7EAC(EffectEntity *entity) {
    func_801A7328_arg0 *task = (func_801A7328_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A7E30, func_801A7E5C, func_801A7EA4 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        entity->pos = task->unk80[i];
        entity->unk04C = D_801D5500[i];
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

static void func_801A8060(EffectEntity *entity) {
    MATRIX *m;
    BattleEffectSlot *slot;

    if (entity->unk024 >= 20) {
        m = &((func_801A7328_arg0 *)entity)->unk58;
        slot = &D_800EF2D0[entity->unk02C];
        effectMatrixIdentity(m);
        effectMatrixRotY(m, slot->facing);
        entity->pc++;
    }
}

static void func_801A80F0(EffectEntity *entity) {
    MATRIX m;
    SVECTOR angle;
    SVECTOR velocity;
    func_801A7328_arg0 *task;
    s32 i;

    if ((entity->unk024 + entity->unk02D) & 1) {
        task = effectSpawnTask(&D_801DA7F0, func_801A7EAC, sizeof(func_801A7328_arg0), entity);
        func_801A6940(&D_800EF2D0[entity->unk02D], task->unk80, 4);
        for (i = 0; i < 4; i++) {
            task->unk80[i].vx += -0x200 + (rand() & 0x3FF);
            task->unk80[i].vy += -0x300 + (rand() & 0x3FF);
            task->unk80[i].vz += -0x100 + (rand() & 0x1FF);
            angle.vx = rand() & 0xFFF;
            angle.vy = rand() & 0xFFF;
            m = ((func_801A7328_arg0 *)entity)->unk58;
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

void func_801A831C(EffectEntity *entity) {
}

static s32 func_801A8324(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8060, func_801A80F0, func_801A831C };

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

static void func_801A83C4(EffectEntity *entity) {
    effectSpawnTask(&D_801DA7F0, func_801A6C5C, sizeof(func_801A7328_arg0), entity);
    entity->unk040.vz = 1;
    entity->pc++;
}

static void func_801A8418(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0 && func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801A8478(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801A8F0C, 0, 128);
        entity->pc++;
    }
}

void func_801A84CC(EffectEntity *entity) {
    if (D_801A8F08->unk46 >= 51) {
        D_801A8F08->unk48 = 1;
        entity->pc++;
    }
}

void func_801A8508(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801A854C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8568(EffectEntity *entity) {
}

s32 func_801A8570(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A83C4, func_801A8418, func_801A8478, func_801A84CC,
                                  func_801A8508, func_801A854C, func_801A8568 };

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

void func_801A863C(EffectEntity *entity) {
}

void func_801A8644(EffectEntity *entity) {
    EffectEntity *task;
    s32 i;

    if (D_801A8F08->unk40 == 1) {
        effectSpawnTask(&D_801DA980, func_801A717C, sizeof(func_801A51EC_arg0), entity);
        effectSpawnTask(&D_801DA7F0, func_801A77B0, sizeof(func_801A7328_arg0), entity);
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801DA7F0, func_801A7D90, sizeof(func_801A7328_arg0), entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801DA7F0, func_801A8324, sizeof(func_801A7328_arg0), entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
    }
}

void func_801A8824(EffectEntity *entity) {
    func_801A6A10(entity);
    effectSpawnTask(&D_801D5670, func_801A8570, 0x48, entity);
    entity->pc++;
}

static void func_801A8878(EffectEntity *entity) {
    s32 i;

    if (D_801A8F08->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

static void func_801A8954(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A8F08->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A8994(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A89BC(EffectEntity *entity) {
}

static s32 func_801A89C4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8824, func_801A8878, func_801A8954,
                                  func_801A8994, func_801A89BC };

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

static void func_801A8A84(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8A98(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8AAC(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A8AD4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D5B70, func_801A89C4, 0x58, entity);
    entity->pc++;
}

static void func_801A8B2C(EffectEntity *entity) {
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

static void func_801A8B8C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BA0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8BC8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BDC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BF0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8C0C(EffectEntity *entity) {
}

s32 func_801A8C14(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8A84, func_801A8A98, func_801A8AAC, func_801A8AD4, func_801A8B2C,
        func_801A8B8C, func_801A8BA0, func_801A8BC8, func_801A8BDC, func_801A8BF0,
        func_801A8C0C
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D551C = view;
    D_801D5518 = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D5918;
        D_801D5914 = D_801D5920;
    } else {
        g_effectPrimCursor = D_801D591C;
        D_801D5914 = D_801D5924;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D5B70);
    entity->unk05E += func_800B2B68(&D_801D5670);
    entity->unk05E += func_800B2B68(&D_801DA7F0);
    entity->unk05E += func_800B2B68(&D_801DA980);
    entity->unk05E += func_800B2B68(&D_801D5900);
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
