#include "common.h"
#include "effect/effect_308_3408.h"
#include "effect/lib/fill.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_308.h"
#include "effect/effect_308_247C.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A3B70_POINT_UNK6_FLAG_10 0x10
#define FUNC_801A3B70_POINT_UNK6_FLAG_8 0x8
#define FUNC_801A3B70_POINT_UNK6_FLAG_4 0x4
#define FUNC_801A3B70_POINT_UNK6_FLAG_2 0x2
#define FUNC_801A3B70_POINT_UNK6_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A3B70_point;

extern s32 D_801ABCB0;

typedef struct {
    /** 0x0 */ SVECTOR unk0; // its pad says how the joint is drawn
    /** 0x8 */ SVECTOR unk8;
} func_801A3CC8_arg1; /* 0x10 */

typedef struct {
    /** 0x0 */ SVECTOR unk0; // its pad counts the frames left
    /** 0x8 */ s8 unk8;
    /** 0x9 */ s8 unk9;
    /** 0xA */ s8 unkA;
    /** 0xB */ s8 unkB;
} func_801A42F4_ret; /* 0xC */

#define FUNC_801A42F4_COUNT 0x80

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ CVECTOR unk14[3];
    /** 0x020 */ func_801A3CC8_arg1 unk20[3][45];
    /** 0x890 */ func_801A42F4_ret unk890[FUNC_801A42F4_COUNT];
    /** 0xE90 */ func_801A42F4_ret *unkE90;
} func_801A661C_arg0; /* 0xE94 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ func_801A3CC8_arg1 *unk10;
    /** 0x14 */ func_801A3CC8_arg1 *unk14;
    /** 0x18 */ s16 *unk18;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A5978_arg0; /* 0x2C */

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
} func_801A513C_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18[(0x190 - 0x18) / 4];
} func_801A4F18_arg0; /* 0x190 */

typedef struct {
    /** 0x00000 */ func_801A5978_arg0 unk0[45];
    /** 0x007BC */ func_801A513C_arg0 unk7BC[64];
    /** 0x00EBC */ func_801A4F18_arg0 unkEBC[8];
    /** 0x01B3C */ func_801A661C_arg0 unk1B3C[1];
    /** 0x029D0 */ D_801AFE3C_Struct unk29D0;
    /** 0x029D8 */ D_801AFE3C_Entry unk29D8[8];
    /** 0x02A18 */ u8 unk2A18[2][0x10000];
    /** 0x22A18 */ SVECTOR unk22A18[1];
} D_801B01E0_data;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A3B70_point *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A3B70_point unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ func_801A3CC8_arg1 *unk4C;
    /** 0x50 */ u8 pad50[0x98 - 0x50];
} func_801A3408_arg0; /* 0x98 */

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ func_801A661C_arg0 *unk28;
    /** 0x2C */ SVECTOR unk2C[6];
    /** 0x5C */ VECTOR unk5C;
    /** 0x6C */ VECTOR unk6C;
    /** 0x7C */ VECTOR unk7C;
} func_801A435C_arg0; /* 0x8C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A435C_arg0 unk20;
} func_801A4C9C_work; /* 0xAC */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A3CC8_work; /* 0x60 */

typedef struct {
    /** 0x0 */ void *unk0;
    /** 0x4 */ s32 unk4;
} D_801ABC20_Entry;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801ABCBC_Entry;

#define EFFECT_MESH_INDEX_MASK 0xFFF
#define EFFECT_MESH_TPAGE_ABE 0x200

// The halfword behind a joint's rotation, which MATRIX doesn't use, says how the joint is drawn.
typedef union {
    MATRIX mtx;
    s16 halves[16];
} func_801A49F0_matrix;

#define FUNC_801A49F0_MATRIX_MARK 9

extern u8 D_801A6E54[];
extern u8 D_801A7130[];
extern BattleSpriteAnim D_801A7544;
extern BattleSpriteAnim D_801A785C;
extern BattleSpriteAnim *D_801A7B1C[];
extern D_801ABC20_Entry D_801ABC20[];
extern func_800B2A84_List D_801ABC48;
extern func_800B2A84_List D_801ABC58;
extern func_800B2A84_List D_801ABC68;
extern func_800B2A84_List D_801ABC78;
extern D_801ABCBC_Entry D_801ABCBC[];
extern u16 D_801AFC3C[];
extern s16 D_801AFE40[];
extern s16 D_801AFFD4[];
extern s16 D_801B00D4[];
extern D_801B01E0_data D_801B01E0;
extern D_801B01E0_data *D_801ABCB8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A69B8_arg0;

extern func_801A69B8_arg0 D_801ABC98;
extern func_800B2A84_List D_801ABC88;
extern BattleEffectSlot *D_801ABC44;
extern u8 D_801ABCB4[];
extern EffectAnimSet *D_801ABC40;
extern u8 D_801A6D34[];

static s32 func_801A69B8(func_801A69B8_arg0 *arg0);

static s32 func_801A42C8(void);
static void *func_801A3408(func_801A3408_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A393C(EffectMesh *arg0, func_801A3408_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4);
static void func_801A3B70(s16 **arg0, func_801A3B70_point **arg1, func_801A3408_arg0 *arg2, u8 arg3);
static void func_801A3CC8(struct EffectAttachment *arg0, func_801A3CC8_arg1 *arg1);
void func_801A40FC(BattleEffectSlot *arg0, func_801A3CC8_arg1 *arg1);
static func_801A42F4_ret *func_801A42F4(func_801A661C_arg0 *arg0);
static void func_801A46BC(func_801A435C_arg0 *arg0);
static void func_801A49F0(EffectMesh *arg0, func_801A435C_arg0 *arg1);
void func_801A4C14(s16 **arg0, SVECTOR **arg1, func_801A435C_arg0 *arg2);
static s16 *func_801A4C9C(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2);
static s32 func_801A4F18(func_801A4F18_arg0 *arg0);
static s16 *func_801A4FC8(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2, s32 arg3);
s32 func_801A513C(func_801A513C_arg0 *arg0);
static s16 *func_801A5270(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2);
static s32 func_801A53C4(s32 arg0, s32 arg1);
static s16 *func_801A5418(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2);
static void func_801A56B4(s32 arg0, s16 arg1, MATRIX *arg2);
void func_801A5728(s32 arg0, MATRIX *arg1);
static void func_801A577C(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3);
static s32 func_801A5978(func_801A5978_arg0 *arg0);
static void *func_801A6018(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A6404(BattleSpritePrim *arg0, func_801A42F4_ret *arg1);
static void func_801A6580(func_801A661C_arg0 *arg0);
void func_801A435C(func_801A435C_arg0 *arg0);
static s16 *func_801A58C8(s16 *arg0);
static void func_801A5ED0(BattleEffectSlot *arg0, func_801A3CC8_arg1 *arg1, s16 *arg2);
static POLY_F4 *func_801A5F5C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);
static s32 func_801A661C(func_801A661C_arg0 *arg0);

static void *func_801A3408(func_801A3408_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3B70_point *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) < 0x10 && !(arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6)) {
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
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) < 0x10 && !(arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6)) {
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
        quad++;
    }
    return ft4;
}

static void *func_801A393C(EffectMesh *arg0, func_801A3408_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A3B70_point *out;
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
                if (arg1->unk4C[joint].unk0.pad < 2) {
                    mtx = &joints[joint].mtx;
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A3B70(&stream, &out, arg1, arg1->unk4C[joint].unk0.pad);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out++->unk6 = FUNC_801A3B70_POINT_UNK6_FLAG_10;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A3408(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

static void func_801A3B70(s16 **arg0, func_801A3B70_point **arg1, func_801A3408_arg0 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A3B70_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 <= 0) {
            point->unk6 = FUNC_801A3B70_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C[0].unk6 = 0;
            arg2->unk1C[0].unk7 = arg3;
            if (arg2->unk1C[0].unk0 < arg2->unkC) {
                arg2->unk1C[0].unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C[0].unk0 >= arg2->unk10) {
                arg2->unk1C[0].unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C[0].unk2 < arg2->unkE) {
                arg2->unk1C[0].unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C[0].unk2 >= arg2->unk12) {
                arg2->unk1C[0].unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C[0];
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

static void func_801A3CC8(struct EffectAttachment *arg0, func_801A3CC8_arg1 *arg1) {
    MATRIX rotations[80];
    VECTOR scales[80];
    func_801A3CC8_work *work = func_800B3698(sizeof(func_801A3CC8_work));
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
    func_800B36B8(sizeof(func_801A3CC8_work));
}

#ifdef NON_MATCHING
void func_801A40FC(BattleEffectSlot *arg0, func_801A3CC8_arg1 *arg1) {
    func_801A3408_arg0 *work = func_800B3698(sizeof(func_801A3408_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A3CC8_arg1 *pose;
    MATRIX *mtx;
    s32 i;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    func_801A3CC8(attachment, arg1);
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
    work->unk4 = (func_801A3B70_point *)D_800F085C;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A393C(attachment->mesh, work, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3408_arg0));
}
#else
INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A40FC);
#endif

static s32 func_801A42C8(void) {

    D_801ABCB0 = (D_801ABCB0 * 128 - D_801ABCB0 - D_801ABCB0 - D_801ABCB0 + 14) & 0x7FFF;
    return D_801ABCB0;
}

static func_801A42F4_ret *func_801A42F4(func_801A661C_arg0 *arg0) {
    func_801A42F4_ret *entry = arg0->unkE90;
    s32 i;

    if (entry->unk0.pad == 0) {
found:
        if (entry >= &arg0->unk890[FUNC_801A42F4_COUNT - 1]) {
            arg0->unkE90 = arg0->unk890;
        } else {
            arg0->unkE90 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = arg0->unk890, i = FUNC_801A42F4_COUNT; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void func_801A435C(func_801A435C_arg0 *arg0) {
    SVECTOR speed;
    VECTOR square;
    func_801A42F4_ret *spark;
    s32 shift;
    s32 side;
    s32 sum;
    s32 length;

    arg0->unk5C.vx = arg0->unk2C[0].vx - arg0->unk2C[1].vx;
    arg0->unk5C.vy = arg0->unk2C[0].vy - arg0->unk2C[1].vy;
    arg0->unk5C.vz = arg0->unk2C[0].vz - arg0->unk2C[1].vz;
    arg0->unk6C.vx = arg0->unk2C[2].vx - arg0->unk2C[0].vx;
    arg0->unk6C.vy = arg0->unk2C[2].vy - arg0->unk2C[0].vy;
    arg0->unk6C.vz = arg0->unk2C[2].vz - arg0->unk2C[0].vz;
    gte_ldopv1(&arg0->unk5C);
    gte_ldopv2(&arg0->unk6C);
    gte_op0();
    gte_stlvnl(&arg0->unk7C);
    side = arg0->unk7C.vy < 0 ? -arg0->unk7C.vy : arg0->unk7C.vy;
    shift = arg0->unk7C.vx < 0 ? -arg0->unk7C.vx : arg0->unk7C.vx;
    if (shift < side) {
        shift = side;
    }
    side = arg0->unk7C.vz < 0 ? -arg0->unk7C.vz : arg0->unk7C.vz;
    if (shift < side) {
        shift = side;
    }
    gte_ldlzc(shift);
    gte_stlzc(&shift);
    if (shift < 18) {
        shift = 18 - shift;
        arg0->unk7C.vx >>= shift;
        arg0->unk7C.vz >>= shift;
        arg0->unk7C.vy >>= shift;
    }
    gte_ldlvl(&arg0->unk7C);
    gte_SQR(0);
    // The original adds the three up without storing them, for which the SDK has no macro.
    gte_stlvnl(&square);
    sum = square.vx + square.vy + square.vz;
    gte_ldlzc(sum);
    gte_stlzc(&shift);
    shift &= ~1;
    if (shift - 24 > 0) {
        length = sum << (shift - 24);
    } else {
        length = sum >> (24 - shift);
    }
    length = (D_801AFC3C[length] << ((31 - shift) >> 1)) >> 12;
    if (length <= 0) {
        return;
    }
    speed.vx = arg0->unk7C.vx * arg0->unk1C / length;
    speed.vz = arg0->unk7C.vz * arg0->unk1C / length;
    speed.vy = arg0->unk7C.vy * arg0->unk1C / length;
    spark = func_801A42F4(arg0->unk28);
    if (spark == NULL) {
        return;
    }
    spark->unk0 = arg0->unk2C[0];
    if (func_801A42C8() > 12000) {
        spark->unkB = 0;
        spark->unk0.pad = 12;
        spark->unk8 = speed.vx >> 2;
        spark->unk9 = speed.vy >> 2;
        spark->unkA = speed.vz >> 2;
    } else {
        spark->unkB = 1;
        spark->unk0.pad = 11;
        spark->unk8 = speed.vx;
        spark->unk9 = speed.vy;
        spark->unkA = speed.vz;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A435C);
#endif

static void func_801A46BC(func_801A435C_arg0 *arg0) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;

    for (; --arg0->unk8 != 0xFFFF; tri++) {
        arg0->unk2C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk2C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk2C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if (((u8)arg0->unk2C[0].pad | (u8)arg0->unk2C[1].pad | (u8)arg0->unk2C[2].pad) == 0) {
            if (arg0->unk18 == 0) {
                if (arg0->unk24 < func_800CEC38()) {
                    continue;
                }
                if (arg0->unk14-- <= 0) {
                    return;
                }
                arg0->unk18 = 8;
                func_801A435C(arg0);
            }
            arg0->unk18--;
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (; --arg0->unkA != 0xFFFF; quad++) {
        arg0->unk2C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk2C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk2C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk2C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if (((u8)arg0->unk2C[0].pad | (u8)arg0->unk2C[1].pad | (u8)arg0->unk2C[2].pad | (u8)arg0->unk2C[3].pad) == 0) {
            if (arg0->unk18 == 0) {
                if (arg0->unk24 < func_800CEC38()) {
                    continue;
                }
                if (arg0->unk14-- <= 0) {
                    return;
                }
                arg0->unk18 = 8;
                func_801A435C(arg0);
            }
            arg0->unk18--;
        }
    }
}

static void func_801A49F0(EffectMesh *arg0, func_801A435C_arg0 *arg1) {
    s16 *stream;
    s16 *start;
    SVECTOR *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A49F0_matrix *matrix;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 marked;
    s32 bit;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        start = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk10 & bit) {
            while (1) {
                marked = 0;
                stream = start;
                out = arg1->unk4;
                groups = *stream++;
                for (j = 0; j < groups; j++) {
                    matrix = (func_801A49F0_matrix *)&joints[*stream++].mtx;
                    if (matrix->halves[FUNC_801A49F0_MATRIX_MARK] != 0) {
                        gte_SetRotMatrix(matrix);
                        gte_SetTransMatrix(matrix);
                        func_801A4C14(&stream, &out, arg1);
                        marked = 1;
                    } else {
                        count = *stream++;
                        stream += count * 3;
                        // The match needs the loop to count down.
                        while (--count != -1) {
                            out->pad = 1;
                            out++;
                        }
                    }
                }
                if (marked == 0) {
                    break;
                }
                stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
                arg1->unk8 = *stream++;
                arg1->unkA = *stream++;
                stream += 4;
                arg1->unk0 = stream;
                func_801A46BC(arg1);
                if (arg1->unk14 <= 0) {
                    return;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
void func_801A4C14(s16 **arg0, SVECTOR **arg1, func_801A435C_arg0 *arg2) {
    s16 *stream = *arg0;
    SVECTOR *out = *arg1;
    s32 count;

    count = *stream++;
    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        out->pad = 0;
        gte_stsv(out);
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A4C14);
#endif

static s16 *func_801A4C9C(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2) {
    func_801A4C9C_work *work = func_800B3698(sizeof(func_801A4C9C_work));
    struct EffectAttachment *attachment = &arg1->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *part;
    EffectSkeleton *drawn;
    EffectJoint *mark;
    func_801A3CC8_arg1 *pose;
    MATRIX *mtx;
    s32 joint;
    s32 count;
    s32 i;

    work->unk20.unk18 = 0;
    work->unk20.unk28 = D_801ABCB8->unk1B3C;
    work->unk20.unk4 = (SVECTOR *)D_800F085C;
    work->unk20.unkC = arg1->unk028.word;
    work->unk20.unk10 = arg1->unk07C;
    func_801A3CC8(attachment, arg2);
    skeleton = attachment->mesh->skeleton;
    part = skeleton->joints;
    pose = arg2;
    for (i = 0; i < skeleton->count; pose++, part++, i++) {
        mtx = &part->mtx;
        CompMatrix(&arg1->mtx, mtx, mtx);
        if (pose->unk8.pad != 0) {
            RotMatrix(&pose->unk8, &work->unk0);
            MulMatrix0(&work->unk0, mtx, mtx);
        }
        mtx->t[0] += pose->unk0.vx;
        mtx->t[1] += pose->unk0.vy;
        mtx->t[2] += pose->unk0.vz;
    }
    drawn = attachment->mesh->skeleton;
    mark = drawn->joints;
    count = drawn->count;
    // The match needs the loop to count down.
    while (--count != -1) {
        ((func_801A49F0_matrix *)&mark->mtx)->halves[FUNC_801A49F0_MATRIX_MARK] = 0;
        mark++;
    }
    mark = drawn->joints;
    while ((joint = *arg0++) != -1) {
        ((func_801A49F0_matrix *)&mark[joint].mtx)->halves[FUNC_801A49F0_MATRIX_MARK] = 1;
        arg2[joint].unk0.pad = 2;
    }
    work->unk20.unk14 = *arg0++;
    work->unk20.unk1C = *arg0++;
    work->unk20.unk20 = *arg0++;
    work->unk20.unk24 = *arg0++;
    func_801A49F0(attachment->mesh, &work->unk20);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A4C9C_work));
    return arg0;
}

static s32 func_801A4F18(func_801A4F18_arg0 *arg0) {
    func_801A2610_arg2 req;

    req.unk34 = D_801ABCB8->unk22A18;
    effectMatrixSetRotY(arg0->unk14, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20.vx = req.unk20.vy = req.unk20.vz = arg0->unkC.pad;
    req.unk20.pad = 1;
    req.unk30 = arg0->unk16;
    return effectPoseWalk(arg0->unk18, func_801A2610, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static s16 *func_801A4FC8(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2, s32 arg3) {
    SVECTOR unused; // never used, but the match needs its stack space
    func_801A4F18_arg0 *task;
    s32 joint = *arg0++;
    s32 offset = *arg0++;
    s32 index = *arg0++;
    s32 scale = *arg0++;
    s32 angle = *arg0++;
    s32 depth = *arg0++;

    task = func_800B2A84(&D_801ABC68, func_801A4F18);
    if (task != NULL) {
        func_801A3CC8(&arg1->unk060, arg2);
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
        func_800BC420(&arg1->unk060);
        effectPoseInit(D_801ABC20[index].unk0, task->unk18, D_801ABC20[index].unk4);
    }
    return arg0;
}

#ifdef NON_MATCHING
s32 func_801A513C(func_801A513C_arg0 *arg0) {
    BattleSpritePrim *work;
    s32 frames;
    s32 result;

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -0x400);
    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = D_801A7B1C[arg0->unk15];
    frames = (s16)work->anim->frameCount;
    work->frame = arg0->unk14;
    work->flags = 0;
    D_801ABCAC = func_800C9E10(work, D_800FA5E8->ot, 2, D_801ABCAC);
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
INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A513C);
#endif

static s16 *func_801A5270(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2) {
    func_801A513C_arg0 *task;
    s32 joint;
    s32 offset;

    if (*arg0++ == 0) {
        task = func_800B2A84(&D_801ABC58, func_801A513C);
    }
    if (task != NULL) {
        func_801A3CC8(&arg1->unk060, arg2);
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

static s32 func_801A53C4(s32 arg0, s32 arg1) {
    return arg0 != 0 ? ((func_801A42C8() * arg0) >> 15) + arg1 : arg1;
}

static s16 *func_801A5418(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2) {
    SVECTOR pos;
    func_801A513C_arg0 *task;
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
    s32 shift = *arg0++;

    func_801A3CC8(&arg1->unk060, arg2);
    func_800B3960(arg1, joint, offset, &pos);
    arg2 += joint;
    pos.vx += arg2->unk0.vx;
    pos.vy += arg2->unk0.vy;
    pos.vz += arg2->unk0.vz;
    // The match needs the loop to count down.
    while (--count != -1) {
        if (kind == 0) {
            task = func_800B2A84(&D_801ABC58, func_801A513C);
        }
        if (task == NULL) {
            break;
        }
        task->unkC.vx = pos.vx + func_801A53C4(rangeX, minX);
        task->unkC.vy = pos.vy + func_801A53C4(rangeY, minY);
        task->unkC.vz = pos.vz + func_801A53C4(rangeZ, minZ);
        task->unk14 = 0;
        task->unk15 = anim;
        task->unkC.pad = scale;
        task->unk16 = func_801A53C4(range16, min16);
        task->unk17 = func_801A53C4(range17, min17);
        task->unk18 = func_801A53C4(range18, min18);
        task->unk19 = task->unk16 >> shift;
        task->unk1A = task->unk17 >> shift;
        task->unk1B = task->unk18 >> shift;
    }
    return arg0;
}

static void func_801A56B4(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801ABCBC_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801ABCBC[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

#ifdef NON_MATCHING
void func_801A5728(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    y = D_801ABCBC[arg0 & 0xFFF].unk0;
    x = D_801ABCBC[arg0 & 0xFFF].unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5728);
#endif

static void func_801A577C(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    MATRIX a;
    MATRIX b;

    func_801A56B4(arg0, arg2, &a);
    func_801A5728(arg1, &b);
    gte_MulMatrix0(&a, &b, arg3);
}

static s16 *func_801A58C8(s16 *arg0) {
    POLY_F4 *poly = D_801ABCAC;

    D_801ABCAC = poly + 1;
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

static s32 func_801A5978(func_801A5978_arg0 *arg0) {
    s16 *stream = arg0->unk18;
    func_801A3CC8_arg1 *pose = arg0->unk14;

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
        if (pose->unk0.vy > 0) {
            pose->unk0.vy = 0;
            arg0->unk1C.vy = (arg0->unk1C.vy >> 2) - arg0->unk1C.vy;
        }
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
        stream = func_801A4C9C(stream, arg0->unkC, arg0->unk10);
        break;
    case 0x10A0:
        stream = func_801A4FC8(stream, arg0->unkC, arg0->unk10, 0);
        break;
    case 0x10A1:
        stream = func_801A4FC8(stream, arg0->unkC, arg0->unk10, 1);
        break;
    case 0x10A8:
        stream = func_801A5270(stream, arg0->unkC, arg0->unk10);
        break;
    case 0x10A9:
        stream = func_801A5418(stream, arg0->unkC, arg0->unk10);
        break;
    case 0x10B0:
        stream = func_801A58C8(stream);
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

static void func_801A5ED0(BattleEffectSlot *arg0, func_801A3CC8_arg1 *arg1, s16 *arg2) {
    func_801A5978_arg0 *task = func_800B2A84(&D_801ABC48, func_801A5978);

    effectFillWords((s32 *)&task->unk14, 0, 8);
    task->unkC = arg0;
    task->unk10 = arg1;
    task->unk14 = &arg1[*arg2++];
    task->unk18 = arg2;
}

static POLY_F4 *func_801A5F5C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static void *func_801A6018(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        // The match needs these two cleared again.
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        // The sprite's first two words are laid out like the packet's colour and texture words.
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (0x20000 | 0x40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

static void func_801A6404(BattleSpritePrim *arg0, func_801A42F4_ret *arg1) {
    BattleSpriteAnim *anim;
    s32 *sprites;
    s32 left;
    u16 *offsets;
    SVECTOR unused; // never used, but the match needs its stack space

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg1->unk0);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = ONE;
    if (arg1->unkB == 0) {
        anim = &D_801A785C;
    } else {
        anim = &D_801A7544;
    }
    arg0->anim = anim;
    left = arg1->unk0.pad + 1;
    offsets = anim->offsets;
    sprites = (s32 *)((u8 *)anim + offsets[anim->frameCount - left]);
    arg0->sprites = (BattleSprite *)sprites;
    arg0->spriteCount = *sprites;
    arg0->sprites = (BattleSprite *)(sprites + 1);
    D_801ABCAC = func_801A6018(arg0, D_800FA5E8->ot, 2, D_801ABCAC);
    arg1->unk0.pad--;
    arg1->unk0.vx += arg1->unk8 << 2;
    arg1->unk0.vy += arg1->unk9 << 2;
    arg1->unk0.vz += arg1->unkA << 2;
}

static void func_801A6580(func_801A661C_arg0 *arg0) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    func_801A42F4_ret *spark;
    s32 i;

    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] =
        work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (spark = arg0->unk890, i = FUNC_801A42F4_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad != 0) {
            func_801A6404(work, spark);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A661C(func_801A661C_arg0 *arg0) {
    s32 j;
    func_801A2610_arg2 req;
    s32 fade;
    s32 ratio;
    u32 fraction;
    s32 level;
    s32 i;
    u32 frame;

    req.unk20.pad = 0;
    req.unk34 = D_801ABCB8->unk22A18;
    if (arg0->unkC < 8) {
        fade = (arg0->unkC * 575) >> 1;
    } else if (arg0->unkC >= 0x67) {
        fade = ((0x6E - arg0->unkC) * 575) >> 1;
    } else {
        fade = 0x8FC;
    }
    func_800C6DB4(fade, 0);
    if (arg0->unkC >= 0x6E) {
        D_801ABC44[0].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801ABC44[1].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801ABC44[2].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801ABC44[0].unk02C.cv = arg0->unk14[0];
        D_801ABC44[1].unk02C.cv = arg0->unk14[1];
        D_801ABC44[2].unk02C.cv = arg0->unk14[2];
        func_800C6DB4(0, 0);
        return 2;
    }
    if (arg0->unkC < 20) {
        ratio = (arg0->unkC << 12) / 20;
        for (i = 0; i < 3; i++) {
            LoadAverageCol(&arg0->unk14[i].r, D_801ABCB4, ONE - ratio, ratio, &D_801ABC44[i].unk02C.cv.r);
            D_801ABC44[i].unk02C.cv.cd = 0x32;
        }
    }
    frame = arg0->unkC;
    if (frame < 0x56) {
        for (j = 0; j < 3; j++) {
            func_801A40FC(&D_801ABC44[j], arg0->unk20[j]);
            D_801ABC44[j].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
    frame = arg0->unkC - 0x46;
    if (frame < 16) {
        level = (frame << 12) / 16;
        D_801ABCAC = func_801A5F5C(255, 255, 255, level, D_801ABCAC);
        if (frame == 15) {
            D_801ABC48.unk0 = D_801ABC48.unk4 = NULL;
            D_801ABC58.unk0 = D_801ABC58.unk4 = NULL;
            D_801ABC68.unk0 = D_801ABC68.unk4 = NULL;
        }
    }
    frame = arg0->unkC - 0x56;
    if (frame < 1000) {
        if (frame < 16) {
            fraction = (frame << 12) / 16;
            D_801ABCAC = func_801A5F5C(255, 255, 255, ONE - fraction, D_801ABCAC);
        }
    } else {
        func_801A6580(arg0);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A6E54, 0, 0x80);
    } else if (arg0->unkC == 0x6A) {
        stopVibration(arg0->unk10);
    } else if (arg0->unkC == 0x67) {
        func_801A0128(0x168, D_801ABCB8->unk2A18[0], 1);
        func_801A0128(0x169, D_801ABCB8->unk2A18[0], 0);
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A69B8(func_801A69B8_arg0 *arg0) {
    func_801A661C_arg0 *task;
    s32 busy;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801ABCAC = D_801ABCB8->unk2A18[0];
    } else {
        arg0->unk10 = 1;
        D_801ABCAC = D_801ABCB8->unk2A18[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_8009B0F8(0xF0);
            func_800B2A00(&D_801ABC78, D_801ABCB8->unk1B3C, sizeof(func_801A661C_arg0), 1);
            func_800B2A00(&D_801ABC68, D_801ABCB8->unkEBC, sizeof(func_801A4F18_arg0), 8);
            func_800B2A00(&D_801ABC58, D_801ABCB8->unk7BC, sizeof(func_801A513C_arg0), 64);
            func_800B2A00(&D_801ABC48, D_801ABCB8->unk0, sizeof(func_801A5978_arg0), 45);
            task = func_800B2A84(&D_801ABC78, func_801A661C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A661C_arg0) - sizeof(func_800B2A84_Node)) / 4);
            task->unk10 = startVibration(D_801A7130, 1, 0x80);
            task->unk14[0] = D_801ABC44[0].unk02C.cv;
            task->unk14[1] = D_801ABC44[1].unk02C.cv;
            task->unk14[2] = D_801ABC44[2].unk02C.cv;
            task->unkE90 = task->unk890;
            func_801A5ED0(&D_801ABC44[0], task->unk20[0], D_801AFE40);
            func_801A5ED0(&D_801ABC44[1], task->unk20[1], D_801AFFD4);
            func_801A5ED0(&D_801ABC44[2], task->unk20[2], D_801B00D4);
            func_801A0020(&D_801ABCB8->unk29D0);
        }
    }
    if (arg0->unkF != 0) {
        busy = func_800B2B68(&D_801ABC78);
        func_800B2B68(&D_801ABC48);
        func_800B2B68(&D_801ABC68);
        func_800B2B68(&D_801ABC58);
    }
    if (arg0->unkF != 0) {
        func_801A0160();
        if (busy == 0) {
            if (func_801A0294(1) != 0) {
                func_800C6DB4(0, 0);
                return 2;
            }
            return 0;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A6C58(EffectAnimSet *arg0) {
    func_801A69B8_arg0 *task;

    func_800BB084(&D_801B01E0);
    D_801ABCB8 = &D_801B01E0;
    D_801ABC40 = arg0;
    D_801ABC44 = &D_800EF2D0[arg0->slot];
    D_801ABC44->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    func_800B2A00(&D_801ABC88, &D_801ABC98, sizeof(D_801ABC98), 1);
    task = func_800B2A84(&D_801ABC88, func_801A69B8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6D34);
    return &D_801ABC88;
}
