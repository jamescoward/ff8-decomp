/**
 * @file effect_115_2F44.c
 * @brief Float
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_115_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_115_2F44.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ s32 unk14[186];
    /** 0x2FC */ s32 unk2FC[155];
} func_801A2F44_arg0;

typedef struct {
    /** 0x0000 */ func_801A2F44_arg0 unk0[3];
    /** 0x1038 */ SVECTOR unk1038[36];
    /** 0x1158 */ u8 unk1158[2][0x18000];
} D_801A8128_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3188_arg0;

extern EffectPoseModel D_801A3414;
extern EffectPoseModel D_801A53FC;
extern u8 D_801A75BC[];
extern u8 D_801A7F88[];
extern func_800B2A84_List D_801A8100;
extern func_800B2A84_List D_801A8110;
extern SVECTOR D_801A8120;
extern D_801A8128_Struct D_801A8128;
extern EffectAnimSet *D_801D9280;
extern func_801A3188_arg0 D_801D9290;
extern D_801A8128_Struct *D_801D92A8;

s32 func_801A2F44(func_801A2F44_arg0 *arg0);
s32 func_801A3188(func_801A3188_arg0 *arg0);

s32 func_801A2F44(func_801A2F44_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR head;
    SVECTOR pos;
    SVECTOR dir;

    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk10, &pos);
        func_800C4784(D_801A7F88, 1, &pos);
    }
    req.unk20.vy = req.unk20.vz = req.unk20.vx = ((arg0->unk10->unk026 >> 1) + 0x800) >> 2;
    req.unk20.pad = 1;
    effectMatrixSetRotY(-arg0->unk10->facing, &req.unk0);
    func_800B3960(arg0->unk10, FUNC_800B3960_UNK_F1, 0, &pos);
    req.unk0.t[0] = pos.vx;
    req.unk0.t[2] = pos.vz;
    req.unk0.t[1] = arg0->unk10->unk024;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk30 = 0;
    req.unk34 = D_801D92A8->unk1038;
    effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req);
    if (arg0->unkC >= 12) {
        effectMatrixSetRotY(-arg0->unk10->facing, &req.unk0);
        func_800B3960(arg0->unk10, FUNC_800B3960_UNK_F0, 0, &head);
        req.unk0.t[0] = head.vx;
        req.unk0.t[1] = head.vy;
        req.unk0.t[2] = head.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        ApplyMatrixSV(&req.unk0, &D_801A8120, &dir);
        req.unk30 = (dir.vz * (arg0->unk10->unk026 + 0x800)) >> 15;
        SetTransMatrix(&req.unk0);
        effectPoseWalk(arg0->unk2FC, func_801A21E4, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 64) {
        func_800BFE1C(D_801D9280->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 70) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3188(func_801A3188_arg0 *arg0) {
    func_801A2F44_arg0 *task;
    BattleEffectSlot *target;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D92A4 = D_801D92A8->unk1158[0];
    } else {
        arg0->unk10 = 1;
        D_801D92A4 = D_801D92A8->unk1158[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A8100, D_801D92A8->unk0, sizeof(D_801D92A8->unk0[0]), 3);
        }
        if (arg0->unkE <= D_801D9280->anims->unk011) {
            target = &D_800EF2D0[D_801D9280->anims[arg0->unkE].parts->half[0].unk0];
            task = func_800B2A84(&D_801A8100, func_801A2F44);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2F44_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = target;
                effectPoseInit(&D_801A3414, task->unk14, sizeof(task->unk14));
                effectPoseInit(&D_801A53FC, task->unk2FC, sizeof(task->unk2FC));
                arg0->unkE++;
            }
        }
    }
    running = func_800B2B68(&D_801A8100);
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A335C(EffectAnimSet *arg0) {
    func_801A3188_arg0 *task;

    D_801D92A8 = &D_801A8128;
    D_801D9280 = arg0;
    func_800B2A00(&D_801A8110, &D_801D9290, sizeof(D_801D9290), 1);
    task = func_800B2A84(&D_801A8110, func_801A3188);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A75BC);
        func_800BB084(&D_801A8128);
    }
    return &D_801A8110;
}
