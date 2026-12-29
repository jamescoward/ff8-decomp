/**
 * @file effect_272_45A4.c
 * @brief LV Down
 */
#include "common.h"
#include "effect/effect_272_45A4.h"
#include "effect/effect_272_32E8.h"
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
    /** 0x2C */ s32 unk2C[308];
} func_801A4874_arg0; /* 0x4FC */

typedef struct {
    /** 0x000 */ func_801A4874_arg0 unk0[1];
    /** 0x4FC */ union {
        /** 0x4FC */ u8 unk0[2][0x10000];
        /** 0x4FC */ SVECTOR vertices[1];
    } unk4FC;
} D_801A9F00_data;

extern D_801A9F00_data *D_801CA420;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4968_arg0;

extern func_801A4968_arg0 D_801CA40C;

extern BattleEffectSlot *D_801CA404;

extern EffectAnimSet *D_801CA400;

extern D_801A9F00_data D_801A9F00;

extern func_800B2A84_List D_801A9EF0;

extern u8 D_801A9530[];

s32 func_801A4968(func_801A4968_arg0 *arg0);

typedef struct {
    /** 0x00 */ s16 unk0[3];
    /** 0x06 */ s16 unk6[3];
} func_801A47B4_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ func_801A47B4_arg1 unk14;
} func_801A45A4_arg0; /* 0x20 */

extern EffectPoseModel D_801A4C7C;

extern u8 D_801A93B4[];

extern func_800B2A84_List D_801A9EE0;

static void func_801A45A4(func_801A45A4_arg0 *arg0, struct EffectAttachment *arg1) {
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

static void func_801A47B4(BattleEffectSlot *arg0, func_801A47B4_arg1 *arg1) {
    func_801A45A4_arg0 *work = func_800B3698(sizeof(func_801A45A4_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;

    func_800BD1B4(attachment, &arg0->mtx);
    work->unk14.unk0[0] = work->unk14.unk0[1] = work->unk14.unk0[2] = 0x7FFF;
    work->unk14.unk6[0] = work->unk14.unk6[1] = work->unk14.unk6[2] = -0x7FFF;
    func_801A45A4(work, attachment);
    *arg1 = work->unk14;
    func_800B36B8(sizeof(func_801A45A4_arg0));
    func_800BC420(attachment);
}

static s32 func_801A4874(func_801A4874_arg0 *arg0) {
    func_801A35A0_arg2 req;

    req.unk20 = D_801CA420->unk4FC.vertices;
    req.unk18 = -arg0->unk10->unk026 >> 4;
    req.unk8 = arg0->unk1C;
    req.unk8.pad = 1;
    req.unk0 = arg0->unk14;
    req.unk1C = -arg0->unkC;
    if (effectPoseWalk(arg0->unk2C, func_801A35A0, (EffectDrawRequest *)&req) == 0) {
        func_800BFE1C(D_801CA400->anims->parts);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4968(func_801A4968_arg0 *arg0) {
    func_801A47B4_arg1 bounds;
    func_801A4874_arg0 *task;
    s32 depth;
    s32 live;
    u8 index;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CA3FC = D_801CA420->unk4FC.unk0[0];
    } else {
        arg0->unk10 = 1;
        D_801CA3FC = D_801CA420->unk4FC.unk0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A9EE0, D_801CA420->unk0, sizeof(func_801A4874_arg0), 1);
        }
        task = func_800B2A84(&D_801A9EE0, func_801A4874);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4874_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        index = arg0->unkE;
        task->unkE = index;
        task->unk10 = &D_800EF2D0[D_801CA400->anims[index].parts->half[0].unk0];
        func_801A47B4(task->unk10, &bounds);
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
        effectPoseInit(&D_801A4C7C, task->unk2C, sizeof(task->unk2C));
        arg0->unkE++;
        func_800C4764(D_801A93B4, 0, 128);
    }
    func_801A32E8(&D_800F02C8, &D_801A9EC0);
    live = func_800B2B68(&D_801A9EE0);
    if (arg0->unkF != 0 && live == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4BAC(EffectAnimSet *arg0) {
    func_801A4968_arg0 *task;

    func_800BB084(&D_801A9F00);
    D_801CA420 = &D_801A9F00;
    D_801CA400 = arg0;
    D_801CA404 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9EF0, &D_801CA40C, sizeof(D_801CA40C), 1);
    task = func_800B2A84(&D_801A9EF0, func_801A4968);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A9530);
    return &D_801A9EF0;
}
