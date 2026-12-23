/**
 * @file effect_282_3168.c
 * @brief Evil-Eye
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_282_20E0.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_282_3168.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ BattleEffectSlot *unk14;
    /** 0x18 */ s32 unk18[96];
} func_801A33D0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ s32 unk1C[338];
} func_801A3510_arg0;

typedef struct {
    /** 0x0000 */ func_801A3320_arg0 unk0[128];
    /** 0x0A00 */ func_801A33D0_arg0 unkA00[3];
    /** 0x0EC8 */ func_801A3510_arg0 unkEC8;
    /** 0x142C */ SVECTOR unk142C[64];
    /** 0x162C */ u8 unk162C[2][0x10000];
} D_801A8178_Struct;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A3230_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3734_arg0;

extern BattleSpriteAnim D_801A3A74;
extern EffectPoseModel D_801A3C20;
extern EffectPoseModel D_801A5514;
extern u8 D_801A7F0C[];
extern u8 D_801A8024[];
extern EffectAnimSet *D_801A80E4;
extern BattleEffectSlot *D_801A80E8;
extern func_800B2A84_List D_801A80EC;
extern func_800B2A84_List D_801A80FC;
extern func_800B2A84_List D_801A810C;
extern func_800B2A84_List D_801A811C;
extern func_801A3734_arg0 D_801A812C;
extern s32 D_801A8144;
extern s32 D_801A8148;
extern SVECTOR D_801A814C;
extern D_801A8178_Struct *D_801A8154;
extern D_801A8178_Struct D_801A8178;

s32 func_801A3320(func_801A3320_arg0 *arg0);
s32 func_801A33D0(func_801A33D0_arg0 *arg0);
s32 func_801A3510(func_801A3510_arg0 *arg0);
s32 func_801A3734(func_801A3734_arg0 *arg0);

void func_801A3168(SVECTOR *arg0, VECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A80E8->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801A80E8->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

s32 func_801A3230(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A3230_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A3230_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A3230_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A3230_scratch));
    return 0;
}

s32 func_801A3320(func_801A3320_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A8140;
    prim->anim = &D_801A3A74;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vy -= 10;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A33D0(func_801A33D0_arg0 *arg0) {
    func_801A2398_arg2 req;
    func_801A3320_arg0 *task;
    s32 running;
    s32 i;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801A8154->unk142C;
    running = effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req);
    if (running == 0) {
        return 2;
    }
    if (running < 28 && (running & 3) == 0) {
        for (i = 1; i != 0; i--) { // the match needs the count to go down
            task = func_800B2A84(&D_801A80EC, func_801A3320);
            if (task == NULL) {
                break;
            }
            while (func_801A3230(arg0->unk14, (rand() * arg0->unk14->unk060.mesh->skeleton->count) >> 15, &task->unkC) != 0) {
            }
            task->unkC.pad = 0;
        }
    }
    return 0;
}

s32 func_801A3510(func_801A3510_arg0 *arg0) {
    func_801A2398_arg2 req;
    func_801A33D0_arg0 *task;
    u32 time;
    s32 i;

    if (arg0->unkC >= 42) {
        D_801A8148 = (49 - arg0->unkC) * 0x113;
    } else {
        D_801A8148 = 0x898;
    }
    time = arg0->unkC - 2;
    if (time < 26) {
        effectMatrixSetRotY(-D_801A80E8->facing, &req.unk0);
        func_801A3168(&D_801A814C, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801A8154->unk142C;
        effectPoseWalk(arg0->unk1C, func_801A2398, (EffectDrawRequest *)&req);
    }
    if (time == 3) {
        func_800C6D3C(0, 1, 0, 0x60);
    }
    if (arg0->unkC == 2) {
        func_800C4764(D_801A7F0C, 0, 128);
    }
    if (arg0->unkC == 10) {
        for (i = 0; i < arg0->unkE; i++) {
            task = func_800B2A84(&D_801A80FC, func_801A33D0);
            if (task != NULL) {
                task->unk14 = arg0->unk10[i];
                func_800B3960(task->unk14, FUNC_800B3960_UNK_F1, 0, &task->unkC);
                task->unkC.pad = 0;
                effectPoseInit(&D_801A3C20, task->unk18, sizeof(task->unk18));
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC >= 49) {
        func_800C00D8(D_801A80E4->anims->parts, D_801A80E4->anims->unk010);
        D_801A8148 = 0;
        return 2;
    }
    return 0;
}

s32 func_801A3734(func_801A3734_arg0 *arg0) {
    func_801A3510_arg0 *task;
    s32 running;
    s32 hits;
    s32 sparks;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A8140 = D_801A8154->unk162C[0];
    } else {
        arg0->unk10 = 1;
        D_801A8140 = D_801A8154->unk162C[1];
    }
    D_801A8148 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A810C, &D_801A8154->unkEC8, sizeof(D_801A8154->unkEC8), 1);
            func_800B2A00(&D_801A80FC, D_801A8154->unkA00, sizeof(D_801A8154->unkA00[0]), 3);
            func_800B2A00(&D_801A80EC, D_801A8154->unk0, sizeof(D_801A8154->unk0[0]), 128);
            task = func_800B2A84(&D_801A810C, func_801A3510);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3510_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801A80E4->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk10[i] = &D_800EF2D0[D_801A80E4->anims->parts[i].half[0].unk0];
            }
            effectPoseInit(&D_801A5514, task->unk1C, sizeof(task->unk1C));
        }
    }
    if (arg0->unkF != 0) {
        func_801A20E0(&D_800F02C8, &D_801A8158);
        running = func_800B2B68(&D_801A810C);
        hits = func_800B2B68(&D_801A80FC);
        sparks = func_800B2B68(&D_801A80EC);
    }
    func_800C6DB4(D_801A8148, 0);
    if (arg0->unkF != 0 && running == 0 && hits == 0 && sparks == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A39A0(EffectAnimSet *arg0) {
    func_801A3734_arg0 *task;

    func_800BB084(&D_801A8178);
    D_801A8154 = &D_801A8178;
    D_801A8144 = rand();
    D_801A80E4 = arg0;
    D_801A80E8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A811C, &D_801A812C, sizeof(D_801A812C), 1);
    task = func_800B2A84(&D_801A811C, func_801A3734);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8024);
    return &D_801A811C;
}
