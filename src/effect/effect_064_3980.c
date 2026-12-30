/**
 * @file effect_064_3980.c
 * @brief Griever Tail Falling Off
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_064_3980.h"
#include "effect/gte_func_801A459C.h"
#include "effect/effect_064_2990.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"

#define FUNC_801A499C_MASK_7FFF 0x7FFF
#define FUNC_801A3DB4_TPAGE_FLAG_8000 0x8000

typedef struct {
    /** 0x0 */ s16 *unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
} func_801A499C_arg0;

static void func_801A4A48(EffectMesh *arg0, func_801A499C_arg0 *arg1);

static void func_801A499C(func_801A499C_arg0 *arg0);

POLY_F4 *func_801A5C44(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

static s32 func_801A5084(s32 arg0, s32 arg1);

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

void func_801A46F4(BattleEffectSlot *arg0, func_801A3980_arg1 *arg1);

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
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A459C_point *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A459C_point unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ func_801A3980_arg1 *unk4C;
    /** 0x50 */ u8 pad50[0x98 - 0x50];
} func_801A3DB4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ func_801A3980_arg1 *unk10;
    /** 0x14 */ func_801A3980_arg1 *unk14;
    /** 0x18 */ s16 *unk18;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A567C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ u8 *unk1C;
    /** 0x20 */ s32 unk20[350];
} func_801A4B74_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ u8 pad14[0x18 - 0x14];
    /** 0x018 */ func_801A3980_arg1 unk18[71];
} func_801A5DB4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6150_arg0;

typedef struct {
    /** 0x00000 */ func_801A567C_arg0 unk0[18];
    /** 0x00318 */ func_801A5DB4_arg0 unk318;
    /** 0x007A0 */ func_801A4B74_arg0 unk7A0[16];
    /** 0x06120 */ func_801A4DFC_arg0 unk6120[128];
    /** 0x06F20 */ u8 unk6F20[2][0x10000];
    /** 0x26F20 */ SVECTOR unk26F20[0];
} D_801AFB1C_data;

typedef struct {
    /** 0x0 */ EffectPoseModel *unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ u8 unk8[4];
} D_801AAED8_Entry;

extern D_801AAED8_Entry D_801AAED8[];

extern u8 D_801A6438[];

extern u8 D_801A65EC[];

extern u8 D_801A6A0C[];

extern BattleSpriteAnim *D_801A6ED4[];

extern EffectAnimSet *D_801AAEF0;

extern func_800B2A84_List D_801AAF08;

extern func_800B2A84_List D_801AAF18;

extern func_800B2A84_List D_801AAF28;

extern func_800B2A84_List D_801AAF38;

extern func_801A6150_arg0 D_801AAF48;

extern D_801AFB1C_data *D_801AAF68;

extern D_801AFB1C_data D_801AFB1C;

extern s16 D_801AF0EC[];
extern s16 D_801AF388[];
extern s16 D_801AF40C[];
extern s16 D_801AF490[];
extern s16 D_801AF514[];
extern s16 D_801AF598[];
extern s16 D_801AF61C[];
extern s16 D_801AF6A0[];
extern s16 D_801AF724[];
extern s16 D_801AF7A8[];
extern s16 D_801AF82C[];
extern s16 D_801AF890[];
extern s16 D_801AF8F4[];
extern s16 D_801AF928[];
extern s16 D_801AF98C[];
extern s16 D_801AF9F0[];
extern s16 D_801AFA54[];
extern s16 D_801AFAB8[];

void func_801A459C(s16 **arg0, func_801A459C_point **arg1, func_801A3DB4_arg0 *arg2, u8 arg3);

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

static void *func_801A3DB4(func_801A3DB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A459C_point *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        if (!(tri->tpage & FUNC_801A3DB4_TPAGE_FLAG_8000)) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) < 0x10 && !(arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) && arg0->unk1C[0].unk7 == arg0->unk1C[1].unk7 && arg0->unk1C[0].unk7 == arg0->unk1C[2].unk7) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = arg0->unk14 | code;
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                addPrim(&arg1[arg0->unk44 >> arg2], ft3);
                ft3++;
            }
        }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        if (!(quad->tpage & FUNC_801A3DB4_TPAGE_FLAG_8000)) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) < 0x10 && !(arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) && arg0->unk1C[0].unk7 == arg0->unk1C[1].unk7 && arg0->unk1C[0].unk7 == arg0->unk1C[2].unk7 && arg0->unk1C[0].unk7 == arg0->unk1C[3].unk7) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = arg0->unk14 | code;
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                addPrim(&arg1[arg0->unk44 >> arg2], ft4);
                ft4++;
            }
        }
        }
        quad++;
    }
    return ft4;
}

static void *func_801A4368(EffectMesh *arg0, func_801A3DB4_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A459C_point *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    MATRIX *mtx;
    s32 joint;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 bit;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = *stream++;
                if (arg1->unk4C[joint].unk0.pad < 0x80) {
                    mtx = &joints[joint].mtx;
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A459C(&stream, &out, arg1, arg1->unk4C[joint].unk0.pad);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out++->unk6 = FUNC_801A459C_POINT_UNK6_FLAG_10;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A3DB4(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A459C(s16 **arg0, func_801A459C_point **arg1, func_801A3DB4_arg0 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A459C_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 <= 0) {
            point->unk6 = FUNC_801A459C_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C[0].unk6 = 0;
            arg2->unk1C[0].unk7 = arg3;
            if (arg2->unk1C[0].unk0 < arg2->unkC) {
                arg2->unk1C[0].unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C[0].unk0 >= arg2->unk10) {
                arg2->unk1C[0].unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C[0].unk2 < arg2->unkE) {
                arg2->unk1C[0].unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C[0].unk2 >= arg2->unk12) {
                arg2->unk1C[0].unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C[0];
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

#ifdef NON_MATCHING
void func_801A46F4(BattleEffectSlot *arg0, func_801A3980_arg1 *arg1) {
    func_801A3DB4_arg0 *work = func_800B3698(sizeof(func_801A3DB4_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A3980_arg1 *pose;
    MATRIX *mtx;
    s32 i;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    func_801A3980(attachment, arg1);
    skeleton = attachment->mesh->skeleton;
    joint = skeleton->joints;
    pose = arg1;
    for (i = 0; i < skeleton->count; pose++, joint++, i++) {
        mtx = &joint->mtx;
        CompMatrix(&arg0->mtx, mtx, mtx);
        mtx->t[0] += pose->unk0.vx;
        mtx->t[1] += pose->unk0.vy;
        mtx->t[2] += pose->unk0.vz;
        CompMatrix(&D_800F02C8, mtx, mtx);
    }
    work->unk4C = arg1;
    work->unk10 = 320;
    work->unkC = 0;
    work->unkE = 0;
    work->unk12 = 216;
    work->unk4 = (func_801A459C_point *)D_800F085C;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A4368(attachment->mesh, work, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_801A3980(attachment, arg1);
    func_800B36B8(sizeof(func_801A3DB4_arg0));
}
#else
INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A46F4);
#endif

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

static void func_801A499C(func_801A499C_arg0 *arg0) {
    EffectMeshTri *triangle = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;

    while (--arg0->unk4 != 0xFFFF) {
        triangle->tpage &= FUNC_801A499C_MASK_7FFF;
        triangle++;
    }
    quad = (EffectMeshQuad *)triangle;
    while (--arg0->unk6 != 0xFFFF) {
        quad->tpage &= FUNC_801A499C_MASK_7FFF;
        quad++;
    }
}

static void func_801A4A48(EffectMesh *arg0, func_801A499C_arg0 *arg1) {
    u32 *part = arg0->parts;
    s32 parts = *part++;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            stream++;
            count = *stream++;
            stream += count * 3;
        }
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
        arg1->unk4 = *stream++;
        arg1->unk6 = *stream;
        stream += 5;
        arg1->unk0 = stream;
        func_801A499C(arg1);
    }
}

static void func_801A4B34(BattleEffectSlot *arg0) {
    struct EffectAttachment *attachment = &arg0->unk060;
    func_801A499C_arg0 *work = func_800B3698(sizeof(func_801A499C_arg0));

    func_801A4A48(attachment->mesh, work);
    func_800B36B8(sizeof(func_801A499C_arg0));
}

static s32 func_801A4B74(func_801A4B74_arg0 *arg0) {
    func_801A2B24_arg2 req;

    req.unk40 = D_801AAF68->unk26F20;
    effectMatrixSetRotY(arg0->unk14, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20.vx = req.unk20.vy = req.unk20.vz = arg0->unkC.pad;
    req.unk20.pad = 1;
    req.unk34 = arg0->unk16;
    req.unk30 = arg0->unk1C;
    req.unk38 = arg0->unkC;
    req.unk36 = arg0->unk18 << 6;
    if (effectPoseWalk(arg0->unk20, func_801A2B24, (EffectDrawRequest *)&req) == 0) {
        return 2;
    }
    arg0->unk18++;
    return 0;
}

static s16 *func_801A4C70(s16 *arg0, BattleEffectSlot *arg1, func_801A3980_arg1 *arg2, s32 arg3) {
    SVECTOR unused; // never used, but the match needs its stack space
    func_801A4B74_arg0 *task;
    s32 joint = *arg0++;
    s32 offset = *arg0++;
    s32 index = *arg0++;
    s32 scale = *arg0++;
    s32 angle = *arg0++;
    s32 depth = *arg0++;

    task = func_800B2A84(&D_801AAF08, func_801A4B74);
    if (task != NULL) {
        func_801A3980(&arg1->unk060, arg2);
        func_800B3960(arg1, joint, offset, &task->unkC);
        arg2 += joint;
        task->unkC.vx += arg2->unk0.vx;
        if (arg3 != 0) {
            task->unkC.vy = 0;
        } else {
            task->unkC.vy += arg2->unk0.vy;
        }
        task->unkC.vz += arg2->unk0.vz;
        task->unkC.pad = scale;
        task->unk14 = angle;
        task->unk16 = depth;
        task->unk18 = 0;
        task->unk1C = D_801AAED8[index].unk8;
        func_800BC420(&arg1->unk060);
        effectPoseInit(D_801AAED8[index].unk0, task->unk20, D_801AAED8[index].unk4);
    }
    return arg0;
}

#ifdef NON_MATCHING
s32 func_801A4DFC(func_801A4DFC_arg0 *arg0) {
    BattleSpritePrim *work;
    s32 frames;
    s32 result;

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -0x400);
    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = D_801A6ED4[arg0->unk15];
    frames = (s16)work->anim->frameCount;
    work->frame = arg0->unk14;
    work->flags = 0;
    D_801AAF5C = func_800C9E10(work, D_800FA5E8->ot, 2, D_801AAF5C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk16 << 2;
    arg0->unkC.vy += arg0->unk17 << 2;
    result = ++arg0->unk14 < frames ? 0 : 2;
    arg0->unkC.vz += arg0->unk18 << 2;
    arg0->unk16 += arg0->unk19;
    arg0->unk17 += arg0->unk1A;
    arg0->unk17 += arg0->unk1A;
    return result;
}
#else
INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4DFC);
#endif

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

static s32 func_801A5084(s32 arg0, s32 arg1) {
    return arg0 != 0 ? ((rand() * arg0) >> 15) + arg1 : arg1;
}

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

#ifdef NON_MATCHING
void func_801A542C(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    y = D_801AAF6C[arg0 & 0xFFF].unk0;
    x = D_801AAF6C[arg0 & 0xFFF].unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A542C);
#endif

static void func_801A5480(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    MATRIX a;
    MATRIX b;

    func_801A53B8(arg0, arg2, &a);
    func_801A542C(arg1, &b);
    gte_MulMatrix0(&a, &b, arg3);
}

static s16 *func_801A55CC(s16 *arg0) {
    POLY_F4 *poly = D_801AAF5C;

    D_801AAF5C = poly + 1;
    poly->x1 = poly->x3 = 320;
    poly->y0 = poly->y1 = poly->x2 = poly->x0 = 0;
    poly->y2 = poly->y3 = 216;
    poly->r0 = *arg0++;
    poly->g0 = *arg0++;
    poly->b0 = *arg0++;
    setPolyF4(poly);
    setSemiTrans(poly, 1);
    addPrim(&D_800FA5E8->frontOT[3], poly);
    return arg0;
}

static s32 func_801A567C(func_801A567C_arg0 *arg0) {
    s16 *stream = arg0->unk18;
    func_801A3980_arg1 *pose = arg0->unk14;

next:
    switch (*stream++) {
    case 0x1100:
        return 2;
    case 0x1000:
        pose->unk0.vx = *stream++;
        pose->unk0.vy = *stream++;
        pose->unk0.vz = *stream++;
        break;
    case 0x1001:
        pose->unk0.vx += *stream++;
        pose->unk0.vy += *stream++;
        pose->unk0.vz += *stream++;
        break;
    case 0x1002:
        arg0->unk1C.vx = *stream++;
        arg0->unk1C.vy = *stream++;
        arg0->unk1C.vz = *stream++;
        break;
    case 0x1003:
        arg0->unk1C.vx += *stream++;
        arg0->unk1C.vy += *stream++;
        arg0->unk1C.vz += *stream++;
        break;
    case 0x1004:
        pose->unk0.vx += arg0->unk1C.vx;
        pose->unk0.vy += arg0->unk1C.vy;
        pose->unk0.vz += arg0->unk1C.vz;
        break;
    case 0x100A:
        pose->unk0.pad = *stream++;
        break;
    case 0x1010:
        pose->unk8.vx = *stream++;
        pose->unk8.vy = *stream++;
        pose->unk8.vz = *stream++;
        break;
    case 0x1011:
        pose->unk8.vx += *stream++;
        pose->unk8.vy += *stream++;
        pose->unk8.vz += *stream++;
        break;
    case 0x1012:
        arg0->unk24.vx = *stream++;
        arg0->unk24.vy = *stream++;
        arg0->unk24.vz = *stream++;
        break;
    case 0x1013:
        arg0->unk24.vx += *stream++;
        arg0->unk24.vy += *stream++;
        arg0->unk24.vz += *stream++;
        break;
    case 0x1014:
        pose->unk8.vx += arg0->unk24.vx;
        pose->unk8.vy += arg0->unk24.vy;
        pose->unk8.vz += arg0->unk24.vz;
        break;
    case 0x1080:
        *pose = arg0->unk10[*stream++];
        break;
    case 0x1081:
        pose->unk0 = arg0->unk10[*stream++].unk0;
        break;
    case 0x1082:
        pose->unk8 = arg0->unk10[*stream++].unk8;
        break;
    case 0x1090:
        pose->unk0.pad = 0x80;
        break;
    case 0x10A0:
        stream = func_801A4C70(stream, arg0->unkC, arg0->unk10, 0);
        break;
    case 0x10A1:
        stream = func_801A4C70(stream, arg0->unkC, arg0->unk10, 1);
        break;
    case 0x10A8:
        stream = func_801A4F30(stream, arg0->unkC, arg0->unk10);
        break;
    case 0x10A9:
        stream = func_801A50D8(stream, arg0->unkC, arg0->unk10);
        break;
    case 0x10B0:
        stream = func_801A55CC(stream);
        break;
    case 0x10F0:
        if (stream[0] != 0) {
            stream[0]--;
            stream++;
            stream += stream[1] - 2;
        } else {
            stream[0] = stream[1];
            stream += 3;
        }
        break;
    case 0x10FF:
    default:
        arg0->unk18 = stream;
        return 0;
    }
    goto next;
}

static void func_801A5BB8(BattleEffectSlot *arg0, func_801A3980_arg1 *arg1, s16 *arg2) {
    func_801A567C_arg0 *task = func_800B2A84(&D_801AAF18, func_801A567C);

    effectFillWords((s32 *)&task->unk14, 0, 8);
    task->unkC = arg0;
    task->unk10 = arg1;
    task->unk14 = &arg1[*arg2++];
    task->unk18 = arg2;
}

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

static s32 func_801A5DB4(func_801A5DB4_arg0 *arg0) {
    func_801A2B24_arg2 req;
    u32 frame;

    req.unk20.pad = 0;
    req.unk40 = D_801AAF68->unk26F20;
    if (arg0->unkC >= 170) {
        D_801AAEF4->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801AAEF4->unk07C = 3;
        func_801A4B34(D_801AAEF4);
        D_801AAEF4->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    if (arg0->unkC == 0) {
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF0EC);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF388);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF40C);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF490);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF514);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF598);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF61C);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF6A0);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF724);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF7A8);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF82C);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF890);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF8F4);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF928);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF98C);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AF9F0);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AFA54);
        func_801A5BB8(D_801AAEF4, arg0->unk18, D_801AFAB8);
    }
    frame = arg0->unkC - 19;
    if (frame < 4) {
        D_801AAF5C = func_801A5D00(frame, 255, 255, 255, 0, 1, 3, D_801AAF5C);
    }
    frame = arg0->unkC - 24;
    if (frame < 4) {
        D_801AAF5C = func_801A5D00(frame, 255, 255, 255, 0, 1, 3, D_801AAF5C);
    }
    frame = arg0->unkC - 43;
    if (frame < 4) {
        D_801AAF5C = func_801A5D00(frame, 255, 255, 255, 0, 1, 3, D_801AAF5C);
    }
    if (arg0->unkC >= 0) {
        func_801A46F4(D_801AAEF4, arg0->unk18);
        D_801AAEF4->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801A65EC, 0, 0x80);
    }
    if (arg0->unkC == 166) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A6150(func_801A6150_arg0 *arg0) {
    func_801A5DB4_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AAF5C = D_801AAF68->unk6F20[0];
    } else {
        arg0->unk10 = 1;
        D_801AAF5C = D_801AAF68->unk6F20[1];
    }
    // Two ifs: joined with &&, gcc tests both fields as one word.
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AAF28, &D_801AAF68->unk318, sizeof(func_801A5DB4_arg0), 1);
            func_800B2A00(&D_801AAF18, D_801AAF68->unk0, sizeof(func_801A567C_arg0), 18);
            func_800B2A00(&D_801AAF08, D_801AAF68->unk7A0, sizeof(func_801A4B74_arg0), 16);
            func_800B2A00(&D_801AAEF8, D_801AAF68->unk6120, sizeof(func_801A4DFC_arg0), 128);
            task = func_800B2A84(&D_801AAF28, func_801A5DB4);
            effectFillWords((s32 *)&task->unkC, 0, 0x11F);
            task->unk10 = startVibration(D_801A6A0C, 1, 0x80);
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801AAF28);
        func_801A3980(&D_801AAEF4->unk060, D_801AAF68->unk318.unk18);
        func_800B2B68(&D_801AAF18);
        func_800B2B68(&D_801AAF08);
        func_800B2B68(&D_801AAEF8);
        func_800BC420(&D_801AAEF4->unk060);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A6330(EffectAnimSet *arg0) {
    BattleEffectSlot *slot;
    func_801A6150_arg0 *task;

    func_800BB084(&D_801AFB1C);
    D_801AAF68 = &D_801AFB1C;
    D_801AAEF0 = arg0;
    slot = D_801AAEF4 = &D_800EF2D0[arg0->slot];
    slot->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    slot->unk07C = -1;
    func_800B2A00(&D_801AAF38, &D_801AAF48, sizeof(D_801AAF48), 1);
    task = func_800B2A84(&D_801AAF38, func_801A6150);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    func_800C3BE0(D_801A6438);
    return &D_801AAF38;
}
