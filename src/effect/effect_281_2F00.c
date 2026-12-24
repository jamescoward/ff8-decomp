/**
 * @file effect_281_2F00.c
 * @brief Shotgun
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_281_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_281_2F00.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
} func_801A3108_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[78];
} func_801A3210_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ s32 unk14[131];
} func_801A3298_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3678_arg0;

typedef struct {
    /** 0x0000 */ func_801A3108_arg0 unk0[128];
    /** 0x1400 */ func_801A3210_arg0 unk1400[6];
    /** 0x1BC8 */ func_801A3298_arg0 unk1BC8;
    /** 0x1DE8 */ SVECTOR unk1DE8[70];
    /** 0x2018 */ u8 unk2018[2][0x10000];
} D_801A8424_Struct;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A3018_scratch;

extern BattleSpriteAnim D_801A39A4;
extern BattleSpriteAnim D_801A3AB4;
extern EffectPoseModel D_801A3BA4;
extern EffectPoseModel D_801A56B4;
extern u8 D_801A8198[];
extern u8 D_801A82CC[];
extern EffectAnimSet *D_801A8378;
extern BattleEffectSlot *D_801A837C;
extern func_800B2A84_List D_801A8380;
extern func_800B2A84_List D_801A8390;
extern func_800B2A84_List D_801A83A0;
extern func_800B2A84_List D_801A83B0;
extern func_801A3678_arg0 D_801A83C0;
extern MATRIX D_801A83D8;
extern MATRIX D_801A83F8;
extern SVECTOR D_801A8418;
extern D_801A8424_Struct *D_801A8420;
extern D_801A8424_Struct D_801A8424;

void func_801A2F00(SVECTOR *arg0, VECTOR *arg1);
void func_801A2F90(s32 arg0, s32 arg1, SVECTOR *arg2);
s32 func_801A3018(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2);
s32 func_801A3108(func_801A3108_arg0 *arg0);
s32 func_801A3210(func_801A3210_arg0 *arg0);
s32 func_801A3298(func_801A3298_arg0 *arg0);
s32 func_801A3678(func_801A3678_arg0 *arg0);

void func_801A2F00(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A837C->unk060.mesh->skeleton->joints;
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

s32 func_801A3018(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A3018_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A3018_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A3018_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A3018_scratch));
    return 0;
}

s32 func_801A3108(func_801A3108_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unk10, 800, -200);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk10.pad;
    prim->flags = 0;
    D_801A83D4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801A83D4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vy += arg0->unk20.vy;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unk10.pad++;
    return arg0->unk10.pad >= arg0->unk18.pad ? 2 : 0;
}

s32 func_801A3210(func_801A3210_arg0 *arg0) {
    func_801A21E4_arg2 req;

    D_801A83F8.t[0] = arg0->unkC.vx;
    D_801A83F8.t[1] = arg0->unkC.vy;
    D_801A83F8.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &D_801A83F8, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801A8420->unk1DE8;
    return effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3298(func_801A3298_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR dir;
    func_801A3108_arg0 *spark;
    func_801A3108_arg0 *part;
    func_801A3210_arg0 *task;
    s32 frame = arg0->unkC;
    s32 angle;
    s32 speed;
    s32 turn;
    s32 scale;
    s32 i;

    if (frame >= 0 && frame < 14) {
        func_801A2F00(&D_801A8418, (VECTOR *)D_801A83D8.t);
        CompMatrix(&D_800F02C8, &D_801A83D8, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801A8420->unk1DE8;
        effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req);
        if (frame >= 1 && frame < 3) {
            for (i = 16; i != 0; i--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801A8380, func_801A3108);
                if (spark == NULL) {
                    break;
                }
                spark->unk10.vx = D_801A83D8.t[0];
                spark->unk10.vy = D_801A83D8.t[1];
                spark->unk10.vz = D_801A83D8.t[2];
                angle = rand();
                speed = rand() & 0x7F;
                dir.vx = (rsin(angle) * speed) >> 12;
                dir.vy = (rcos(angle) * speed) >> 12;
                dir.vz = -(rand() & 0x7F) - 128;
                spark->unk10.pad = 0;
                spark->unk18.pad = 8;
                spark->unkC = &D_801A3AB4;
                ApplyMatrixSV(&D_801A83D8, &dir, &spark->unk18);
                spark->unk20.vx = -spark->unk18.vx >> 3;
                spark->unk20.vy = -spark->unk18.vy >> 3;
                spark->unk20.vz = -spark->unk18.vz >> 3;
            }
        }
    }
    if (frame == 1) {
        func_800C6D3C(0, 1, 0, 0x60);
    }
    frame = arg0->unkC - 4;
    if (frame >= 0 && frame < 8) {
        task = func_800B2A84(&D_801A8390, func_801A3210);
        if (task != NULL) {
            while (func_801A3018(arg0->unk10, (rand() * arg0->unk10->unk060.mesh->skeleton->count) >> 15, &task->unkC) != 0) {
            }
            task->unkC.pad = 0;
            effectPoseInit(&D_801A3BA4, task->unk14, sizeof(task->unk14));
            for (i = 8; i != 0; i--) { // the match needs the count to go down
                part = func_800B2A84(&D_801A8380, func_801A3108);
                if (part == NULL) {
                    break;
                }
                part->unk10 = task->unkC;
                turn = rand();
                func_801A2F90(turn, rand(), &part->unk18);
                scale = (rand() & 0x3F) + 32;
                part->unk18.vx = (part->unk18.vx * scale) >> 11;
                part->unk18.vy = (part->unk18.vy * scale) >> 11;
                part->unk18.vz = (part->unk18.vz * scale) >> 11;
                part->unk10.pad = 0;
                part->unk18.pad = 10;
                part->unkC = &D_801A39A4;
                part->unk20.vx = -part->unk18.vx >> 3;
                part->unk20.vy = -part->unk18.vy >> 3;
                part->unk20.vz = -part->unk18.vz >> 3;
            }
        }
    }
    if (arg0->unkC == 2) {
        func_800C4764(D_801A82CC, 0, 128);
    }
    arg0->unkC++;
    if (arg0->unkC >= 14) {
        func_800BFE1C(D_801A8378->anims->parts);
        return 2;
    }
    return 0;
}

s32 func_801A3678(func_801A3678_arg0 *arg0) {
    VECTOR dir;
    func_801A3298_arg0 *task;
    s32 running;
    s32 count;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A83D4 = D_801A8420->unk2018[0];
    } else {
        arg0->unk10 = 1;
        D_801A83D4 = D_801A8420->unk2018[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A83A0, &D_801A8420->unk1BC8, sizeof(D_801A8420->unk1BC8), 1);
            func_800B2A00(&D_801A8390, D_801A8420->unk1400, sizeof(D_801A8420->unk1400[0]), 6);
            func_800B2A00(&D_801A8380, D_801A8420->unk0, sizeof(D_801A8420->unk0[0]), 128);
            task = func_800B2A84(&D_801A83A0, func_801A3298);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3298_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = &D_800EF2D0[D_801A8378->anims->parts->half[0].unk0];
            effectPoseInit(&D_801A56B4, task->unk14, sizeof(task->unk14));
            dir.vx = task->unk10->pos.vx - D_801A837C->pos.vx;
            dir.vz = D_801A837C->pos.vz - task->unk10->pos.vz;
            dir.vy = 0;
            func_800B51F8(&dir, &D_801A83D8);
            dir.vx = -dir.vx;
            dir.vz = -dir.vz;
            func_800B51F8(&dir, &D_801A83F8);
        }
    }
    if (arg0->unkF != 0) {
        func_800BD1B4(&D_801A837C->unk060, &D_801A837C->mtx);
        running = func_800B2B68(&D_801A83A0);
        func_800BC420(&D_801A837C->unk060);
        func_800B2B68(&D_801A8390);
        count = func_800B2B68(&D_801A8380);
        if (arg0->unkF != 0 && running == 0 && count == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A38D4(EffectAnimSet *arg0) {
    func_801A3678_arg0 *task;

    func_800BB084(&D_801A8424);
    D_801A8420 = &D_801A8424;
    D_801A8378 = arg0;
    D_801A837C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A83B0, &D_801A83C0, sizeof(D_801A83C0), 1);
    task = func_800B2A84(&D_801A83B0, func_801A3678);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8198);
    return &D_801A83B0;
}
