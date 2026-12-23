/**
 * @file effect_284_2F00.c
 * @brief Micro Missiles
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_284_20E0.h"
#include "effect/effect_284_2F00.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A3084_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3984_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3174_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ s32 unk30[69];
} func_801A3278_arg0;

// Only the rotation of the matrix is used; the fields from 0x14 on lie over its translation.
typedef union {
    /** 0x00 */ MATRIX mtx;
    struct {
        /** 0x00 */ u8 pad0[0x14];
        /** 0x14 */ s16 unk14;
        /** 0x16 */ s16 unk16;
        /** 0x18 */ SVECTOR unk18;
    } parts;
} func_801A3398_arg0_UnkC;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ func_801A3398_arg0_UnkC unkC;
    /** 0x02C */ SVECTOR unk2C;
    /** 0x034 */ s32 unk34[505];
} func_801A3398_arg0;

typedef struct {
    /** 0x0000 */ func_801A3174_arg0 unk0[96];
    /** 0x0D80 */ func_801A3278_arg0 unkD80[6];
    /** 0x1518 */ func_801A3398_arg0 unk1518[6];
    /** 0x45A8 */ SVECTOR unk45A8[64];
    /** 0x47A8 */ u8 unk47A8[2][0x10000];
} D_801A9584_Struct;

extern BattleSpriteAnim D_801A3E94;
extern BattleSpriteAnim D_801A3FD8;
extern BattleSpriteAnim D_801A411C;
extern EffectPoseModel D_801A42A8;
extern EffectPoseModel D_801A683C;
extern EffectPoseModel D_801A7B10;
extern u8 D_801A9168[];
extern u8 D_801A935C[];
extern EffectAnimSet *D_801A9500;
extern BattleEffectSlot *D_801A9504;
extern func_800B2A84_List D_801A9508;
extern func_800B2A84_List D_801A9518;
extern func_800B2A84_List D_801A9528;
extern func_800B2A84_List D_801A9538;
extern func_801A3984_arg0 D_801A9548;
extern D_801A9584_Struct *D_801A9580;
extern D_801A9584_Struct D_801A9584;

s32 func_801A3174(func_801A3174_arg0 *arg0);
s32 func_801A3278(func_801A3278_arg0 *arg0);
s32 func_801A3398(func_801A3398_arg0 *arg0);
s32 func_801A3984(func_801A3984_arg0 *arg0);

void func_801A2F00(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A9504->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

void func_801A2F90(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

void func_801A3018(s32 arg0, s32 arg1, SVECTOR *arg2) {
    arg2->vx = (rsin(arg0) * arg1) >> 12;
    arg2->vz = (-rcos(arg0) * arg1) >> 12;
}

s32 func_801A3084(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A3084_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A3084_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A3084_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A3084_scratch));
    return 0;
}

s32 func_801A3174(func_801A3174_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 1024, -256);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A955C;
    prim->anim = &D_801A3E94;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

s32 func_801A3278(func_801A3278_arg0 *arg0) {
    func_801A21E4_arg2 req;
    BattleSpritePrim *prim;
    void **head;
    s32 running;

    CompMatrix(&D_800F02C8, &arg0->unk10, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801A9580->unk45A8;
    running = effectPoseWalk(arg0->unk30, func_801A21E4, (EffectDrawRequest *)&req);
    if (arg0->unkC < 14) {
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        SetRotMatrix(&req.unk0);
        SetTransMatrix(&req.unk0);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        head = &D_801A955C;
        prim->anim = &D_801A411C;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
        func_800B36B8(sizeof(BattleSpritePrim));
    } else if (running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3398(func_801A3398_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR dir;
    VECTOR delta;
    MATRIX m;
    BattleSpritePrim *prim;
    func_801A3278_arg0 *task;
    func_801A3174_arg0 *spark;
    s32 time;
    s32 angle;
    s32 dist;
    s32 frame;
    s32 half;
    s32 i;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    m.m[0][0] = m.m[1][1] = m.m[2][2] = ONE;
    m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
    time = arg0->unkC.parts.unk18.pad - 1224;
    for (frame = 11; frame != -1; frame--) {
        if (time >= 0 && time < ONE) {
            angle = time >> 1;
            dist = (time * arg0->unkC.parts.unk14) >> 12;
            dir.vy = -(rsin(angle) * dist) >> 12;
            dir.vz = -(rcos(angle) * dist) >> 12;
            dir.vx = 0;
            gte_SetRotMatrix(&arg0->unkC.mtx);
            gte_ldv0(&dir);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stlvnl(req.unk0.t);
            req.unk0.t[0] += arg0->unkC.parts.unk18.vx;
            req.unk0.t[1] += arg0->unkC.parts.unk18.vy;
            req.unk0.t[2] += arg0->unkC.parts.unk18.vz;
            ApplyMatrixLV(&D_800F02C8, (VECTOR *)req.unk0.t, (VECTOR *)m.t);
            m.t[0] += D_800F02C8.t[0];
            m.t[1] += D_800F02C8.t[1];
            m.t[2] += D_800F02C8.t[2];
            gte_SetRotMatrix(&m);
            gte_SetTransMatrix(&m);
            prim->anim = &D_801A3FD8;
            prim->frame = frame;
            prim->flags = 0;
            D_801A955C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801A955C);
        }
        time += 102;
        if (time >= ONE) {
            break;
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    time = arg0->unkC.parts.unk18.pad;
    if (time <= ONE) {
        half = arg0->unkC.parts.unk18.pad >> 1;
        dist = (time * arg0->unkC.parts.unk14) >> 12;
        dir.vy = -(rsin(half) * dist) >> 12;
        dir.vz = -(rcos(half) * dist) >> 12;
        dir.vx = 0;
        ApplyMatrix(&arg0->unkC.mtx, &dir, (VECTOR *)req.unk0.t);
        req.unk0.t[0] += arg0->unkC.parts.unk18.vx;
        req.unk0.t[1] += arg0->unkC.parts.unk18.vy;
        req.unk0.t[2] += arg0->unkC.parts.unk18.vz;
        delta.vx = req.unk0.t[0] - arg0->unk2C.vx;
        delta.vz = arg0->unk2C.vz - req.unk0.t[2];
        if (delta.vz <= 0) {
            delta.vy = arg0->unk2C.vy - req.unk0.t[1];
        } else {
            delta.vy = req.unk0.t[1] - arg0->unk2C.vy;
        }
        arg0->unk2C.vx = req.unk0.t[0];
        arg0->unk2C.vy = req.unk0.t[1];
        arg0->unk2C.vz = req.unk0.t[2];
        func_800B51F8(&delta, &req.unk0);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = 0;
        req.unk24 = D_801A9580->unk45A8;
        effectPoseWalk(arg0->unk34, func_801A21E4, (EffectDrawRequest *)&req);
    }
    arg0->unkC.parts.unk18.pad += arg0->unk2C.pad;
    if (arg0->unkC.parts.unk18.pad >= ONE && arg0->unkC.parts.unk16 != -1) {
        task = func_800B2A84(&D_801A9518, func_801A3278);
        if (task != NULL) {
            task->unkC = 0;
            delta.vy = 0;
            func_800B51F8(&delta, &task->unk10);
            task->unk10.t[0] = arg0->unk2C.vx;
            task->unk10.t[1] = arg0->unk2C.vy;
            task->unk10.t[2] = arg0->unk2C.vz;
            if (arg0->unkC.parts.unk16 == 0) {
                effectPoseInit(&D_801A683C, task->unk30, 0xA0);
                func_800C2AB0(&D_800EF2D0[D_801A9500->anims->parts->half[0].unk0], 4);
            } else {
                effectPoseInit(&D_801A7B10, task->unk30, sizeof(task->unk30));
            }
        }
        for (i = 16; i != 0; i--) { // the match needs the count to go down
            spark = func_800B2A84(&D_801A9508, func_801A3174);
            if (spark != NULL) {
                spark->unkC = arg0->unk2C;
                spark->unkC.pad = 0;
                angle = rand();
                func_801A2F90(angle, rand(), &spark->unk14);
                gte_lddp((rand() & 0x3F) + 128);
                gte_ldsv(&spark->unk14);
                gte_gpf1();
                gte_stsv(&spark->unk14);
                spark->unk1C.vx = -spark->unk14.vx >> 4;
                spark->unk1C.vy = -spark->unk14.vy >> 4;
                spark->unk1C.vz = -spark->unk14.vz >> 4;
            }
        }
        arg0->unkC.parts.unk16 = -1;
    }
    return arg0->unkC.parts.unk18.pad >= 5320 ? 2 : 0;
}

s32 func_801A3984(func_801A3984_arg0 *arg0) {
    SVECTOR from;
    SVECTOR to;
    VECTOR delta;
    MATRIX m;
    BattleEffectSlot *target;
    func_801A3398_arg0 *task;
    s32 running;
    s32 blasts;
    s32 sparks;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A955C = D_801A9580->unk47A8[0];
    } else {
        arg0->unk10 = 1;
        D_801A955C = D_801A9580->unk47A8[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A9528, D_801A9580->unk1518, sizeof(D_801A9580->unk1518[0]), 6);
            func_800B2A00(&D_801A9518, D_801A9580->unkD80, sizeof(D_801A9580->unkD80[0]), 6);
            func_800B2A00(&D_801A9508, D_801A9580->unk0, sizeof(D_801A9580->unk0[0]), 96);
            target = &D_800EF2D0[D_801A9500->anims->parts->half[0].unk0];
            func_801A3018(D_801A9504->facing, -500, &from);
            from.vx += D_801A9504->pos.vx;
            from.vz += D_801A9504->pos.vz;
            from.vy = D_801A9504->unk024 - 1000;
            for (i = 0; i < 6; i++) {
                task = func_800B2A84(&D_801A9528, func_801A3398);
                task->unkC.parts.unk18 = task->unk2C = from;
                task->unkC.parts.unk18.pad = task->unk2C.pad = ONE / (i * 4 + 20);
                while (func_801A3084(target, (rand() * target->unk060.mesh->skeleton->count) >> 15, &to) != 0) {
                }
                if (i % 3 == 1) {
                    to.vx += (rand() & 0x7FF) - 1024;
                    to.vz += (rand() & 0x7FF) - 1024;
                    to.vy = target->unk024;
                    task->unkC.parts.unk16 = i % 3;
                } else {
                    task->unkC.parts.unk16 = 0;
                }
                delta.vx = from.vx - to.vx;
                delta.vy = from.vy - to.vy;
                delta.vz = to.vz - from.vz;
                task->unkC.parts.unk14 = func_800B51F8(&delta, &m);
                effectPoseInit(&D_801A42A8, task->unk34, sizeof(task->unk34));
                effectMatrixSetRotZ(i * 256 - 640, &task->unkC.mtx);
                MulMatrix0(&m, &task->unkC.mtx, &task->unkC.mtx);
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A9528);
        if (running == 0 && arg0->unkF == 1) {
            func_800BFE1C(D_801A9500->anims->parts);
            arg0->unkF = 2;
        }
        blasts = func_800B2B68(&D_801A9518);
        sparks = func_800B2B68(&D_801A9508);
    }
    if (arg0->unkC == 2) {
        func_800C4764(D_801A935C, 0, 128);
    }
    if (arg0->unkF != 0 && running == 0 && blasts == 0 && sparks == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3DC4(EffectAnimSet *arg0) {
    func_801A3984_arg0 *task;

    func_800BB084(&D_801A9584);
    D_801A9580 = &D_801A9584;
    D_801A9500 = arg0;
    D_801A9504 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9538, &D_801A9548, sizeof(D_801A9548), 1);
    task = func_800B2A84(&D_801A9538, func_801A3984);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9168);
    return &D_801A9538;
}
