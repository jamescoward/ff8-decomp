/**
 * @file effect_271_3DF4.c
 * @brief LV Up
 */
#include "common.h"
#include "effect/effect_271_3DF4.h"
#include "effect/effect_271_2B74.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object14.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ VECTOR unk1C;
    /** 0x2C */ s32 unk2C[296];
} func_801A40C4_arg0; /* 0x4CC */

typedef struct {
    /** 0x000 */ func_801A40C4_arg0 unk0[1];
    /** 0x4CC */ union {
        /** 0x4CC */ u8 unk0[2][0x10000];
        /** 0x4CC */ SVECTOR vertices[1];
    } unk4CC;
} D_801A96FC_data;

extern D_801A96FC_data *D_801C9BEC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A41B4_arg0;

extern func_801A41B4_arg0 D_801C9BD8;

extern BattleEffectSlot *D_801C9BD0;

extern EffectAnimSet *D_801C9BCC;

extern D_801A96FC_data D_801A96FC;

extern func_800B2A84_List D_801A96EC;

extern u8 D_801A8D2C[];

s32 func_801A41B4(func_801A41B4_arg0 *arg0);

typedef struct {
    /** 0x00 */ s16 unk0[3];
    /** 0x06 */ s16 unk6[3];
} func_801A4004_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ func_801A4004_arg1 unk14;
} func_801A3DF4_arg0; /* 0x20 */

extern EffectPoseModel D_801A44C8;

extern u8 D_801A8BF0[];

extern func_800B2A84_List D_801A96DC;

static void func_801A3DF4(func_801A3DF4_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *part = mesh->parts;
    s32 parts;
    s32 groups;
    s32 count;

    parts = *part++;
    // The match needs the three loops to count down.
    while (--parts != -1) {
        arg0->unk4 = (s16 *)((u8 *)mesh->parts + *part++);
        groups = *arg0->unk4++;
        while (--groups != -1) {
            arg0->unk8 = &joints[*arg0->unk4++].mtx;
            gte_SetRotMatrix(arg0->unk8);
            gte_SetTransMatrix(arg0->unk8);
            count = *arg0->unk4++;
            while (--count != -1) {
                gte_func_801A459C(arg0->unk4);
                gte_rt();
                arg0->unk4 += 3;
                gte_stsv(&arg0->unkC);
                if (arg0->unk14.unk0[0] > arg0->unkC.vx) {
                    arg0->unk14.unk0[0] = arg0->unkC.vx;
                }
                if (arg0->unk14.unk6[0] < arg0->unkC.vx) {
                    arg0->unk14.unk6[0] = arg0->unkC.vx;
                }
                if (arg0->unk14.unk0[1] > arg0->unkC.vy) {
                    arg0->unk14.unk0[1] = arg0->unkC.vy;
                }
                if (arg0->unk14.unk6[1] < arg0->unkC.vy) {
                    arg0->unk14.unk6[1] = arg0->unkC.vy;
                }
                if (arg0->unk14.unk0[2] > arg0->unkC.vz) {
                    arg0->unk14.unk0[2] = arg0->unkC.vz;
                }
                if (arg0->unk14.unk6[2] < arg0->unkC.vz) {
                    arg0->unk14.unk6[2] = arg0->unkC.vz;
                }
            }
        }
    }
}

static void func_801A4004(BattleEffectSlot *arg0, func_801A4004_arg1 *arg1) {
    func_801A3DF4_arg0 *work = func_800B3698(sizeof(func_801A3DF4_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;

    func_800BD1B4(attachment, &arg0->mtx);
    work->unk14.unk0[0] = work->unk14.unk0[1] = work->unk14.unk0[2] = 0x7FFF;
    work->unk14.unk6[0] = work->unk14.unk6[1] = work->unk14.unk6[2] = -0x7FFF;
    func_801A3DF4(work, attachment);
    *arg1 = work->unk14;
    func_800B36B8(sizeof(func_801A3DF4_arg0));
    func_800BC420(attachment);
}

static s32 func_801A40C4(func_801A40C4_arg0 *arg0) {
    func_801A2E2C_arg2 req;

    req.unk20 = D_801C9BEC->unk4CC.vertices;
    req.unk18 = -arg0->unk10->unk026 >> 4;
    req.unk8 = arg0->unk1C;
    req.unk8.pad = 1;
    req.unk0 = arg0->unk14;
    req.unk1C = arg0->unkC;
    if (effectPoseWalk(arg0->unk2C, func_801A2E2C, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801C9BCC->anims->parts);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A41B4(func_801A41B4_arg0 *arg0) {
    func_801A4004_arg1 bounds;
    func_801A40C4_arg0 *task;
    s32 depth;
    s32 live;
    u8 index;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801C9BC8 = D_801C9BEC->unk4CC.unk0[0];
    } else {
        arg0->unk10 = 1;
        D_801C9BC8 = D_801C9BEC->unk4CC.unk0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A96DC, D_801C9BEC->unk0, sizeof(func_801A40C4_arg0), 1);
        }
        task = func_800B2A84(&D_801A96DC, func_801A40C4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A40C4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        index = arg0->unkE;
        task->unkE = index;
        task->unk10 = &D_800EF2D0[D_801C9BCC->anims[index].parts->half[0].unk0];
        func_801A4004(task->unk10, &bounds);
        func_800C6DEC(task->unk10, &task->unk14);
        task->unk14.vy = (bounds.unk0[1] + bounds.unk6[1]) >> 1;
        task->unk1C.vy = bounds.unk6[1] - bounds.unk0[1];
        task->unk1C.vx = bounds.unk6[0] - bounds.unk0[0];
        task->unk1C.vz = bounds.unk6[2] - bounds.unk0[2];
        if (task->unk1C.vx < task->unk1C.vz) {
            task->unk1C.vx = task->unk1C.vz;
        } else {
            task->unk1C.vz = task->unk1C.vx;
        }
        if (task->unk1C.vy > task->unk1C.vx) {
            task->unk1C.vx = task->unk1C.vz = task->unk1C.vy;
        }
        effectPoseInit(&D_801A44C8, task->unk2C, sizeof(task->unk2C));
        arg0->unkE++;
        func_800C4764(D_801A8BF0, 0, 128);
    }
    func_801A2B74(&D_800F02C8, &D_801A96BC);
    live = func_800B2B68(&D_801A96DC);
    if (arg0->unkF != 0 && live == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A43F8(EffectAnimSet *arg0) {
    func_801A41B4_arg0 *task;

    func_800BB084(&D_801A96FC);
    D_801C9BEC = &D_801A96FC;
    D_801C9BCC = arg0;
    D_801C9BD0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A96EC, &D_801C9BD8, sizeof(D_801C9BD8), 1);
    task = func_800B2A84(&D_801A96EC, func_801A41B4);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A8D2C);
    return &D_801A96EC;
}
