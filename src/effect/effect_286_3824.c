/**
 * @file effect_286_3824.c
 * @brief Mini Pulse Cannon
 */
#include "common.h"
#include "effect/effect_286_3824.h"
#include "effect/effect_286_2990.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle/bc_object10.h"
#include "battle/bc_object14.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3A2C_arg0;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A393C_scratch;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[139];
    /** 0x248 */ s32 unk248[86];
    /** 0x3A0 */ s32 unk3A0[169];
    /** 0x644 */ s32 unk644[36];
} func_801A3B0C_arg0; /* 0x6D4 */

#define D_801B0618_UNK0_COUNT 32

typedef struct {
    /** 0x0000 */ func_801A3A2C_arg0 unk0[D_801B0618_UNK0_COUNT];
    /** 0x0480 */ func_801A3B0C_arg0 unk480[1];
    /** 0x0B54 */ SVECTOR unkB54[144];
    /** 0x0FD4 */ u8 unkFD4[2][0x10000];
} D_801B061C_data;

extern D_801B061C_data D_801B061C;

extern D_801B061C_data *D_801B0618;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A401C_arg0;

extern func_801A401C_arg0 D_801B05F8;

extern func_800B2A84_List D_801B05E8;

extern BattleEffectSlot *D_801B05C4;

extern EffectAnimSet *D_801B05C0;

extern u8 D_801B0294[];

s32 func_801A401C(func_801A401C_arg0 *arg0);

extern BattleSpriteAnim D_801A431C;

extern EffectPoseModel D_801A453C;

extern EffectPoseModel D_801A8978;

extern EffectPoseModel D_801A9708;

extern EffectPoseModel D_801AC360;

extern u8 D_801B0120[];

extern func_800B2A84_List D_801B05C8;

extern func_800B2A84_List D_801B05D8;

extern SVECTOR D_801B0610;

void func_801A3824(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B05C4->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

static void func_801A38B4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

s32 func_801A393C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A393C_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A393C_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A393C_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A393C_scratch));
    return 0;
}

s32 func_801A3A2C(func_801A3A2C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B060C;
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk14.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk14.pad++;
    return arg0->unk14.pad >= arg0->unk1C.pad ? 2 : 0;
}

static s32 func_801A3B0C(func_801A3B0C_arg0 *arg0) {
    func_801A2A94_arg2 req;
    VECTOR offset;
    VECTOR scale;
    MATRIX m;
    VECTOR aim;
    MATRIX hit;
    func_801A3A2C_arg0 *mote;
    s32 angle;
    s32 speed;
    s32 length;
    u32 phase;
    s32 i;

    phase = arg0->unkC - 25;
    if (phase < 42) {
        func_801A3824(&D_801B0610, &offset);
        m.t[0] = offset.vx;
        m.t[1] = offset.vy;
        m.t[2] = offset.vz;
        effectMatrixSetRotY(D_801B05C4->facing, &m);
        if (phase < 8) {
            i = 2;
            SetRotMatrix(&m);
            do {
                mote = func_800B2A84(&D_801B05C8, func_801A3A2C);
                if (mote == NULL) {
                    break;
                }
                mote->unkC = &D_801A431C;
                angle = (i << 11) + (rand() & 0x3F) - 32 + (phase << 8);
                speed = (rand() & 0x3FF) + 512;
                mote->unk14.vx = (rsin(angle) * speed) >> 12;
                mote->unk14.vy = (rcos(angle) * speed) >> 12;
                mote->unk14.vz = (rand() & 0xFF) - 128;
                gte_ldv0(&mote->unk14);
                gte_mvmva(1, 0, 0, 3, 0);
                gte_stsv(&mote->unk14);
                mote->unk1C.pad = 10;
                mote->unk1C.vx = -mote->unk14.vx / 10;
                mote->unk1C.vy = -mote->unk14.vy / 10;
                mote->unk1C.vz = -mote->unk14.vz / 10;
                mote->unk14.vx += m.t[0];
                mote->unk14.vy += m.t[1];
                mote->unk14.vz += m.t[2];
                mote->unk14.pad = 0;
                mote->unk10 = 1200;
            } while (--i != 0);
        }
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk20 = -32;
        req.unk22 = 0;
        req.unk24 = D_801B0618->unkB54;
        effectPoseWalk(arg0->unk1C, func_801A2A94, (EffectDrawRequest *)&req);
        offset.vx = arg0->unk14.vx - offset.vx;
        offset.vz = offset.vz - arg0->unk14.vz;
        if (phase < 14) {
            offset.vy = offset.vy - arg0->unk10->unk024;
        } else if (phase < 24) {
            offset.vy = (offset.vy - arg0->unk10->unk024) * (s32)(24 - phase) / 10;
        } else {
            offset.vy = 0;
        }
        length = func_800B51F8(&offset, &m);
        if (phase >= 27) {
            length >>= 1;
        } else if (phase >= 15) {
            length >>= 2;
        } else {
            length = ONE;
        }
        scale.vx = scale.vy = ONE;
        scale.vz = length;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk22 = (phase << 5) & 0x7F;
        effectPoseWalk(arg0->unk248, func_801A2A94, (EffectDrawRequest *)&req);
    }
    phase = arg0->unkC - 49;
    if (phase < 20) {
        func_801A3824(&D_801B0610, &aim);
        aim.vx = aim.vx - arg0->unk14.vx;
        aim.vz = arg0->unk14.vz - aim.vz;
        aim.vy = 0;
        func_800B51F8(&aim, &hit);
        hit.t[0] = arg0->unk14.vx;
        hit.t[1] = arg0->unk14.vy;
        hit.t[2] = arg0->unk14.vz;
        CompMatrix(&D_800F02C8, &hit, &req.unk0);
        effectPoseWalk(arg0->unk3A0, func_801A2A94, (EffectDrawRequest *)&req);
        hit.t[1] = arg0->unk10->unk024;
        CompMatrix(&D_800F02C8, &hit, &req.unk0);
        req.unk20 = -128;
        req.unk22 = 0;
        req.unk24 = D_801B0618->unkB54;
        effectPoseWalk(arg0->unk644, func_801A2A94, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 24) {
        func_800C4764(D_801B0120, 0, 128);
    }
    if (arg0->unkC == 53) {
        func_800BFE1C(D_801B05C0->anims->parts);
    }
    return ++arg0->unkC > 68 ? 2 : 0;
}

s32 func_801A401C(func_801A401C_arg0 *arg0) {
    func_801A3B0C_arg0 *task;
    s32 live;
    s32 motes;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B060C = D_801B0618->unkFD4[0];
    } else {
        arg0->unk10 = 1;
        D_801B060C = D_801B0618->unkFD4[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B05D8, D_801B0618->unk480, sizeof(func_801A3B0C_arg0), 1);
            func_800B2A00(&D_801B05C8, D_801B0618->unk0, sizeof(func_801A3A2C_arg0), D_801B0618_UNK0_COUNT);
            task = func_800B2A84(&D_801B05D8, func_801A3B0C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3B0C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = &D_800EF2D0[D_801B05C0->anims->parts->half[0].unk0];
            effectPoseInit(&D_801A9708, task->unk1C, sizeof(task->unk1C));
            effectPoseInit(&D_801AC360, task->unk248, sizeof(task->unk248));
            effectPoseInit(&D_801A453C, task->unk3A0, sizeof(task->unk3A0));
            effectPoseInit(&D_801A8978, task->unk644, sizeof(task->unk644));
            func_800C6DEC(task->unk10, &task->unk14);
        }
    }
    if (arg0->unkF != 0) {
        func_800BD1B4(&D_801B05C4->unk060, &D_801B05C4->mtx);
        live = func_800B2B68(&D_801B05D8);
        if (live == 0) {
            D_801B05C4->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        func_800BC420(&D_801B05C4->unk060);
        motes = func_800B2B68(&D_801B05C8);
        if (arg0->unkF != 0 && live == 0 && motes == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A424C(EffectAnimSet *arg0) {
    func_801A401C_arg0 *task;

    func_800BB084(&D_801B061C);
    D_801B0618 = &D_801B061C;
    D_801B05C0 = arg0;
    D_801B05C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B05E8, &D_801B05F8, sizeof(D_801B05F8), 1);
    task = func_800B2A84(&D_801B05E8, func_801A401C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801B0294);
    return &D_801B05E8;
}
