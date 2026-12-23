/**
 * @file effect_299_2F18.c
 * @brief Micro Missiles (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_299_20E0.h"
#include "effect/effect_299_2F18.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A309C_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A3A00_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A318C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ s32 unk30[69];
} func_801A3290_arg0;

// Only the rotation of the matrix is used; the fields from 0x14 on lie over its translation.
typedef union {
    /** 0x00 */ MATRIX mtx;
    struct {
        /** 0x00 */ u8 pad0[0x14];
        /** 0x14 */ s16 unk14;
        /** 0x16 */ s16 unk16;
        /** 0x18 */ SVECTOR unk18;
    } parts;
} func_801A33B0_arg0_UnkC;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ func_801A33B0_arg0_UnkC unkC;
    /** 0x02C */ SVECTOR unk2C;
    /** 0x034 */ s32 unk34[502];
} func_801A33B0_arg0;

typedef struct {
    /** 0x0000 */ func_801A318C_arg0 unk0[96];
    /** 0x0D80 */ func_801A3290_arg0 unkD80[6];
    /** 0x1518 */ func_801A33B0_arg0 unk1518[6];
    /** 0x4560 */ EffectMesh unk4560;
    /** 0x4570 */ u8 pad4570[0x10];
    /** 0x4580 */ SVECTOR unk4580[64];
    /** 0x4780 */ u8 unk4780[2][0x10000];
} D_801AB310_Struct;

extern func_800B3B54_arg2 D_801A3F0C;
extern BattleSpriteAnim D_801A5A80;
extern BattleSpriteAnim D_801A5BC4;
extern BattleSpriteAnim D_801A5D08;
extern EffectPoseModel D_801A5E94;
extern EffectPoseModel D_801A8428;
extern EffectPoseModel D_801A96FC;
extern u8 D_801AAD54[];
extern u8 D_801AB0E8[];
extern EffectAnimSet *D_801AB28C;
extern BattleEffectSlot *D_801AB290;
extern func_800B2A84_List D_801AB294;
extern func_800B2A84_List D_801AB2A4;
extern func_800B2A84_List D_801AB2B4;
extern func_800B2A84_List D_801AB2C4;
extern func_801A3A00_arg0 D_801AB2D4;
extern D_801AB310_Struct *D_801AB30C;
extern D_801AB310_Struct D_801AB310;

s32 func_801A318C(func_801A318C_arg0 *arg0);
s32 func_801A3290(func_801A3290_arg0 *arg0);
s32 func_801A33B0(func_801A33B0_arg0 *arg0);
s32 func_801A3A00(func_801A3A00_arg0 *arg0);

void func_801A2F18(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AB290->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

void func_801A2FA8(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

void func_801A3030(s32 arg0, s32 arg1, SVECTOR *arg2) {
    arg2->vx = (rsin(arg0) * arg1) >> 12;
    arg2->vz = (-rcos(arg0) * arg1) >> 12;
}

s32 func_801A309C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A309C_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A309C_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A309C_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A309C_scratch));
    return 0;
}

s32 func_801A318C(func_801A318C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 1024, -256);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AB2E8;
    prim->anim = &D_801A5A80;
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

s32 func_801A3290(func_801A3290_arg0 *arg0) {
    func_801A21E4_arg2 req;
    BattleSpritePrim *prim;
    void **head;
    s32 running;

    CompMatrix(&D_800F02C8, &arg0->unk10, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801AB30C->unk4580;
    running = effectPoseWalk(arg0->unk30, func_801A21E4, (EffectDrawRequest *)&req);
    if (arg0->unkC < 14) {
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = 0x1800;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        SetRotMatrix(&req.unk0);
        SetTransMatrix(&req.unk0);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        head = &D_801AB2E8;
        prim->anim = &D_801A5D08;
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

s32 func_801A33B0(func_801A33B0_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR dir;
    VECTOR delta;
    MATRIX m;
    BattleSpritePrim *prim;
    func_801A3290_arg0 *task;
    func_801A318C_arg0 *spark;
    s32 time;
    s32 angle;
    s32 dist;
    s32 frame;
    s32 i;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    m.m[0][0] = m.m[1][1] = m.m[2][2] = ONE;
    m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
    time = arg0->unkC.parts.unk18.pad - 2448;
    for (frame = 11; frame != -1; frame--) {
        if (time >= 0 && time < ONE) {
            dist = (time * arg0->unkC.parts.unk14) >> 12;
            dir.vy = (-(rsin(time >> 1) * dist) >> 12) * (ONE - rcos(time >> 2)) >> 12;
            dir.vz = (time * dist) >> 12;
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
            prim->anim = &D_801A5BC4;
            prim->frame = frame;
            prim->flags = 0;
            D_801AB2E8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801AB2E8);
        }
        time += 204;
        if (time >= ONE) {
            break;
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    time = arg0->unkC.parts.unk18.pad;
    if (time <= ONE) {
        dist = (time * arg0->unkC.parts.unk14) >> 12;
        dir.vy = (-(rsin(time >> 1) * dist) >> 12) * (ONE - rcos(time >> 2)) >> 12;
        dir.vz = (time * dist) >> 12;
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
        req.unk24 = D_801AB30C->unk4580;
        effectPoseWalk(arg0->unk34, func_801A21E4, (EffectDrawRequest *)&req);
    }
    arg0->unkC.parts.unk18.pad += arg0->unk2C.pad;
    if (arg0->unkC.parts.unk18.pad >= ONE && arg0->unkC.parts.unk16 != -1) {
        task = func_800B2A84(&D_801AB2A4, func_801A3290);
        if (task != NULL) {
            task->unkC = 0;
            delta.vy = 0;
            func_800B51F8(&delta, &task->unk10);
            task->unk10.t[0] = arg0->unk2C.vx;
            task->unk10.t[1] = arg0->unk2C.vy;
            task->unk10.t[2] = arg0->unk2C.vz;
            if (arg0->unkC.parts.unk16 < 2) {
                effectPoseInit(&D_801A8428, task->unk30, 0xA0);
                if (arg0->unkC.parts.unk16 == 0) {
                    func_800C2AB0(&D_800EF2D0[D_801AB28C->anims->parts->half[0].unk0], 5);
                } else {
                    func_800BFE1C(D_801AB28C->anims->parts);
                }
            } else {
                effectPoseInit(&D_801A96FC, task->unk30, sizeof(task->unk30));
            }
        }
        for (i = 16; i != 0; i--) { // the match needs the count to go down
            spark = func_800B2A84(&D_801AB294, func_801A318C);
            if (spark != NULL) {
                spark->unkC = arg0->unk2C;
                spark->unkC.pad = 0;
                angle = rand();
                func_801A2FA8(angle, rand(), &spark->unk14);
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
    return arg0->unkC.parts.unk18.pad >= 6544 ? 2 : 0;
}

s32 func_801A3A00(func_801A3A00_arg0 *arg0) {
    SVECTOR from;
    SVECTOR offset;
    SVECTOR to;
    VECTOR delta;
    MATRIX m;
    BattleEffectSlot *target;
    func_801A33B0_arg0 *task;
    s32 running;
    s32 blasts;
    s32 sparks;
    s32 time;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AB2E8 = D_801AB30C->unk4780[0];
    } else {
        arg0->unk10 = 1;
        D_801AB2E8 = D_801AB30C->unk4780[1];
    }
    if (arg0->unkC == 1) {
        func_800B2A00(&D_801AB2B4, D_801AB30C->unk1518, sizeof(D_801AB30C->unk1518[0]), 6);
        func_800B2A00(&D_801AB2A4, D_801AB30C->unkD80, sizeof(D_801AB30C->unkD80[0]), 6);
        func_800B2A00(&D_801AB294, D_801AB30C->unk0, sizeof(D_801AB30C->unk0[0]), 96);
        func_800B3B54(D_801AB290, &D_801AB30C->unk4560, &D_801A3F0C);
        func_800C2AB0(D_801AB290, 2);
    }
    time = arg0->unkC - 10;
    if (time >= 0 && time < 24 && (time & 3) == 0) {
        i = (u32)time >> 2;
        target = &D_800EF2D0[D_801AB28C->anims->parts->half[0].unk0];
        func_800C6DEC(D_801AB290, &from);
        func_801A3030(-D_801AB290->facing, 300, &offset);
        from.vx += offset.vx;
        from.vz += offset.vz;
        from.vy = D_801AB290->unk024 - 620;
        task = func_800B2A84(&D_801AB2B4, func_801A33B0);
        task->unkC.parts.unk18 = task->unk2C = from;
        task->unkC.parts.unk18.pad = task->unk2C.pad = 204;
        while (func_801A309C(target, (rand() * target->unk060.mesh->skeleton->count) >> 15, &to) != 0) {
        }
        if (i % 3 == 1) {
            to.vx += (rand() & 0x7FF) - 1024;
            to.vz += (rand() & 0x7FF) - 1024;
            to.vy = target->unk024;
            task->unkC.parts.unk16 = 2;
        } else if (i == 5) {
            task->unkC.parts.unk16 = 1;
        } else {
            task->unkC.parts.unk16 = 0;
        }
        delta.vx = from.vx - to.vx;
        delta.vy = to.vy - from.vy;
        delta.vz = to.vz - from.vz;
        task->unkC.parts.unk14 = func_800B51F8(&delta, &m);
        effectPoseInit(&D_801A5E94, task->unk34, sizeof(task->unk34));
        effectMatrixSetRotZ((i - 3) * 256 + 128, &task->unkC.mtx);
        MulMatrix0(&m, &task->unkC.mtx, &task->unkC.mtx);
    }
    if (arg0->unkC >= 10) {
        running = func_800B2B68(&D_801AB2B4);
        if (running == 0 && arg0->unkE == 0) {
            arg0->unkE = 1;
        }
        blasts = func_800B2B68(&D_801AB2A4);
        sparks = func_800B2B68(&D_801AB294);
        if (arg0->unkC == 10) {
            func_800C4764(D_801AB0E8, 0, 128);
        }
    }
    if (arg0->unkE != 0 && running == 0 && blasts == 0 && sparks == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3E3C(EffectAnimSet *arg0) {
    func_801A3A00_arg0 *task;

    func_800BB084(&D_801AB310);
    D_801AB30C = &D_801AB310;
    D_801AB28C = arg0;
    D_801AB290 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB2C4, &D_801AB2D4, sizeof(D_801AB2D4), 1);
    task = func_800B2A84(&D_801AB2C4, func_801A3A00);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AAD54);
    return &D_801AB2C4;
}
