/**
 * @file effect_064_3980.c
 * @brief Griever Tail Falling Off
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_064_3980.h"
#include "effect/gte_func_801A459C.h"

POLY_F4 *func_801A5C44(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

s32 func_801A5084(s32 arg0, s32 arg1);

extern func_800B2A84_List D_801AAEF8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
} func_801A4DFC_arg0;

s32 func_801A4DFC(func_801A4DFC_arg0 *arg0);

void func_801A542C(s32 arg0, MATRIX *arg1);

static void func_801A53B8(s32 arg0, s16 arg1, MATRIX *arg2);

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR unk8;
} func_801A3980_arg1;

static void func_801A3980(struct EffectAttachment *arg0, func_801A3980_arg1 *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A3980_work;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801AAF6C_Entry;

extern D_801AAF6C_Entry D_801AAF6C[];

extern BattleEffectSlot *D_801AAEF4;

#define FUNC_801A459C_POINT_UNK6_FLAG_1 0x1
#define FUNC_801A459C_POINT_UNK6_FLAG_2 0x2
#define FUNC_801A459C_POINT_UNK6_FLAG_4 0x4
#define FUNC_801A459C_POINT_UNK6_FLAG_8 0x8
#define FUNC_801A459C_POINT_UNK6_FLAG_10 0x10

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A459C_point;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ func_801A459C_point unk1C;
} func_801A459C_arg2;

static void func_801A3980(struct EffectAttachment *arg0, func_801A3980_arg1 *arg1) {
    MATRIX rotations[80];
    VECTOR scales[80];
    func_801A3980_work *work = func_800B3698(sizeof(func_801A3980_work));
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    EffectJoint *parent;
    VECTOR *scale;
    s32 index;
    s32 i;

    joints = skeleton->joints;
    if (!(*(u16 *)skeleton & 0x100)) {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            if (joint->unk000 == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                ScaleMatrix(&work->unk0, &work->unk40);
                joint->mtx = work->unk0;
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            index = joint->unk000;
            if (index == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                func_800BC3B8(&work->unk0, &work->unk40, &rotations[i]);
                scales[i].vx = joint->unk004.pad * 4;
                scales[i].vy = joint->unk00C * 4;
                scales[i].vz = joint->unk00E * 4;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[index];
                work->unk50.vx = 0;
                work->unk50.vy = 0;
                work->unk50.vz = parent->unk002;
                ApplyMatrix(&parent->mtx, &work->unk50, &work->unk40);
                joint->mtx.t[0] = work->unk40.vx + parent->mtx.t[0];
                joint->mtx.t[1] = work->unk40.vy + parent->mtx.t[1];
                joint->mtx.t[2] = work->unk40.vz + parent->mtx.t[2];
                MulMatrix0(&rotations[index], &work->unk0, &rotations[i]);
                scale = &scales[index];
                scales[i].vx = (scale->vx * joint->unk004.pad) >> 10;
                scales[i].vy = (scale->vy * joint->unk00C) >> 10;
                scales[i].vz = (scale->vz * joint->unk00E) >> 10;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
            }
        }
    }
    func_800B36B8(sizeof(func_801A3980_work));
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A3DB4);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4368);

void func_801A459C(s16 **arg0, func_801A459C_point **arg1, func_801A459C_arg2 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A459C_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C.unk0);
        gte_stszotz(&arg2->unk1C.unk4);
        if (arg2->unk1C.unk4 <= 0) {
            point->unk6 = FUNC_801A459C_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C.unk6 = 0;
            arg2->unk1C.unk7 = arg3;
            if (arg2->unk1C.unk0 < arg2->unkC) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C.unk0 >= arg2->unk10) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C.unk2 < arg2->unkE) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C.unk2 >= arg2->unk12) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C;
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A46F4);

void func_801A48C4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801AAEF4->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A499C);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4B34);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4C70);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4DFC);

static s16 *func_801A4F30(s16 *arg0, BattleEffectSlot *arg1, func_801A3980_arg1 *arg2) {
    func_801A4DFC_arg0 *task;
    s32 joint;
    s32 offset;

    if (*arg0++ == 0) {
        task = func_800B2A84(&D_801AAEF8, func_801A4DFC);
    }
    if (task != NULL) {
        func_801A3980(&arg1->unk060, arg2);
        joint = *arg0++;
        offset = *arg0++;
        func_800B3960(arg1, joint, offset, &task->unkC);
        arg2 += joint;
        task->unkC.vx += arg2->unk0.vx;
        task->unkC.vy += arg2->unk0.vy;
        task->unkC.vz += arg2->unk0.vz;
        task->unk14 = 0;
        task->unk15 = *arg0++;
        task->unkC.pad = *arg0++;
        task->unk16 = *arg0++;
        task->unk17 = *arg0++;
        task->unk18 = *arg0++;
        task->unk19 = *arg0++;
        task->unk1A = *arg0++;
        task->unk1B = *arg0++;
    } else {
        arg0 += 10;
    }
    return arg0;
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5084);

static s16 *func_801A50D8(s16 *arg0, BattleEffectSlot *arg1, func_801A3980_arg1 *arg2) {
    SVECTOR pos;
    func_801A4DFC_arg0 *task;
    s32 kind = *arg0++;
    s32 joint = *arg0++;
    s32 offset = *arg0++;
    s32 anim = *arg0++;
    s32 scale = *arg0++;
    s32 count = *arg0++;
    s32 rangeX = *arg0++;
    s32 minX = *arg0++;
    s32 rangeY = *arg0++;
    s32 minY = *arg0++;
    s32 rangeZ = *arg0++;
    s32 minZ = *arg0++;
    s32 range16 = *arg0++;
    s32 min16 = *arg0++;
    s32 range17 = *arg0++;
    s32 min17 = *arg0++;
    s32 range18 = *arg0++;
    s32 min18 = *arg0++;
    s32 range19 = *arg0++;
    s32 min19 = *arg0++;
    s32 range1A = *arg0++;
    s32 min1A = *arg0++;
    s32 range1B = *arg0++;
    s32 min1B = *arg0++;

    func_801A3980(&arg1->unk060, arg2);
    func_800B3960(arg1, joint, offset, &pos);
    arg2 += joint;
    pos.vx += arg2->unk0.vx;
    pos.vy += arg2->unk0.vy;
    pos.vz += arg2->unk0.vz;

    while (--count != -1) {
        if (kind == 0) {
            task = func_800B2A84(&D_801AAEF8, func_801A4DFC);
        }
        if (task == NULL) {
            break;
        }
        task->unkC.vx = pos.vx + func_801A5084(rangeX, minX);
        task->unkC.vy = pos.vy + func_801A5084(rangeY, minY);
        task->unkC.vz = pos.vz + func_801A5084(rangeZ, minZ);
        task->unk14 = 0;
        task->unk15 = anim;
        task->unkC.pad = scale;
        task->unk16 = func_801A5084(range16, min16);
        task->unk17 = func_801A5084(range17, min17);
        task->unk18 = func_801A5084(range18, min18);
        task->unk19 = func_801A5084(range19, min19);
        task->unk1A = func_801A5084(range1A, min1A);
        task->unk1B = func_801A5084(range1B, min1B);
    }
    return arg0;
}

static void func_801A53B8(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801AAF6C_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801AAF6C[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A542C);

static void func_801A5480(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    MATRIX a;
    MATRIX b;

    func_801A53B8(arg0, arg2, &a);
    func_801A542C(arg1, &b);
    gte_MulMatrix0(&a, &b, arg3);
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A55CC);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A567C);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5BB8);

POLY_F4 *func_801A5C44(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A5D00(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A5C44(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A5C44(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A5C44(arg1, arg2, arg3, ONE, arg7);
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5DB4);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A6150);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A6330);
