/**
 * @file effect_276_3320.c
 * @brief X-ATM092 Death
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/pose.h"
#include "effect/effect_276_20E0.h"
#include "effect/gte_func_801A459C.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_276_3320.h"
#include "battle/bc_object14.h"
#include "battle/bc_object13.h"
#include "peripherals/vibration.h"
#include "battle/bc_object1.h"

#define FUNC_801A3A78_FLAG_1 0x1
#define FUNC_801A3A78_FLAG_2 0x2
#define FUNC_801A3A78_FLAG_4 0x4
#define FUNC_801A3A78_FLAG_8 0x8
#define FUNC_801A3A78_FLAG_10 0x10

#define FUNC_801A693C_FLAG_2 0x2
#define FUNC_801A693C_FLAG_4 0x4
#define FUNC_801A693C_FLAG_8 0x8
#define FUNC_801A693C_FLAG_10 0x10
#define FUNC_801A693C_FLAG_20 0x20
#define FUNC_801A693C_FLAG_40 0x40
#define FUNC_801A693C_FLAG_80 0x80

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A70CC_arg0;

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A3A78_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A3A78_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A3A78_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
} func_801A3320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ SVECTOR unkE;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ s32 unk18[73];
} func_801A3F4C_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A4460_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A596C_ret_unk24;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10[4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x2];
    /** 0x24 */ func_801A596C_ret_unk24 unk24[4];
    /** 0x3C */ u8 unk3C[2];
    /** 0x3E */ u16 unk3E;
    /** 0x40 */ u8 unk40[2];
    /** 0x42 */ u16 unk42;
    /** 0x44 */ u8 unk44[2];
    /** 0x46 */ u8 unk46[2];
} func_801A596C_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE[55];
    /** 0x45 */ u8 pad45[0x3];
    /** 0x48 */ u8 *unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ func_801A596C_ret *unk50;
    /** 0x54 */ func_801A596C_ret unk54[128];
} func_801A596C_arg0;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5;
} func_801A5924_arg0_unk16;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ func_801A5924_arg0_unk16 unk16[16];
    /** 0x76 */ u8 pad76[0x2];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ SVECTOR *unk7C;
} func_801A5924_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ func_801A5924_arg0 *unk10;
} func_801A54F8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_801A3E54_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
} func_801A41CC_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4C90_arg0_unk1C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR *unk10;
    /** 0x14 */ SVECTOR *unk14;
    /** 0x18 */ EffectMesh *unk18;
    /** 0x1C */ func_801A4C90_arg0_unk1C unk1C[8];
} func_801A4C90_arg0;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ func_801A596C_arg0 *unk20;
    /** 0x24 */ SVECTOR unk24[6];
    /** 0x54 */ SVECTOR unk54[7];
    /** 0x8C */ MATRIX *unk8C;
    /** 0x90 */ MATRIX *unk90;
} func_801A5A00_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ func_801A5A00_arg0 unk18;
} func_801A6618_work;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A3320_arg0 unk20;
    /** 0x68 */ u8 pad68[0x4];
} func_801A3BC0_work;

// The halfword behind a joint's rotation, which MATRIX doesn't use, says how the joint is drawn.
typedef union {
    MATRIX mtx;
    s16 halves[16];
} func_801A3854_matrix;

#define FUNC_801A3854_MATRIX_MARK 9

typedef struct {
    /** 0x0000 */ func_801A3E54_arg0 unk0[64];
    /** 0x0700 */ func_801A3E54_arg0 unk700[42];
    /** 0x0B98 */ func_801A41CC_arg0 unkB98[32];
    /** 0x0E98 */ func_801A3F4C_arg0 unkE98[3];
    /** 0x124C */ func_801A4C90_arg0 unk124C[32];
    /** 0x1BCC */ func_801A54F8_arg0 unk1BCC[5];
    /** 0x1C30 */ func_801A596C_arg0 unk1C30;
    /** 0x4084 */ SVECTOR unk4084[80];
    /** 0x4304 */ s16 unk4304[8];
    /** 0x4314 */ u8 unk4314[2][0x10000];
} D_801AE304_Struct;

extern BattleSpriteAnim D_801A7490;
extern BattleSpriteAnim D_801A763C;
extern BattleSpriteAnim D_801A77B4;
extern func_800B2A84_List D_801A96EC;
extern func_800B2A84_List D_801A96FC;
extern func_800B2A84_List D_801A970C;
extern func_800B2A84_List D_801A971C;
extern func_800B2A84_List D_801A96DC;
extern EffectPoseModel D_801A7954;
extern func_800B2A84_List D_801A972C;
extern func_800B2A84_List D_801A973C;
extern u8 D_801AA184[][128];
extern u8 D_801A9068[];
extern u8 D_801A9248[];
extern u8 D_801A9598[];
extern func_801A5924_arg0 D_801A9EE4;
extern func_801A5924_arg0 D_801A9F64;
extern func_801A5924_arg0 D_801A9FE4;
extern func_801A5924_arg0 D_801AA064;
extern func_801A5924_arg0 D_801AA0E4;
extern func_800B2A84_List D_801A974C;
extern SVECTOR D_801A975C[7];
extern u16 D_801AE104[];
extern D_801AE304_Struct D_801AE304;
extern EffectAnimSet *D_801D6B24;
extern BattleEffectSlot *D_801D6B28;
extern func_801A70CC_arg0 D_801D6B34;
extern s32 D_801D6B4C;
extern D_801AE304_Struct *D_801D6B50;

void *func_801A3854(EffectMesh *arg0, func_801A3320_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4);
void func_801A3A78(s16 **arg0, func_801A3A78_vertex **arg1, func_801A3320_arg0 *arg2);
void func_801A4674(func_801A4460_arg0 *arg0);
void func_801A48BC(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
s32 func_801A4C90(func_801A4C90_arg0 *arg0);
void func_801A5A00(func_801A5A00_arg0 *arg0);
void func_801A6590(s16 **arg0, SVECTOR **arg1, func_801A5A00_arg0 *arg2);
void func_801A407C(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3);
s32 func_801A4C64(void);
s32 func_801A54F8(func_801A54F8_arg0 *arg0);
void func_801A6618(BattleEffectSlot *arg0, func_801A5924_arg0_unk16 *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_801A693C(func_801A596C_arg0 *arg0);
s32 func_801A70CC(func_801A70CC_arg0 *arg0);
void func_801A6384(EffectMesh *arg0, func_801A5A00_arg0 *arg1);
s32 func_801A5240(EffectMesh *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_801A3BC0(BattleEffectSlot *arg0, u8 *arg1);

void *func_801A3320(func_801A3320_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3A78_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0])) {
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
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0] | arg0->unk1C[3].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0] & arg0->unk1C[3].unk6[0])) {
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

void *func_801A3854(EffectMesh *arg0, func_801A3320_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A3A78_vertex *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A3854_matrix *matrix;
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
                matrix = (func_801A3854_matrix *)&joints[*stream++].mtx;
                if (matrix->halves[FUNC_801A3854_MATRIX_MARK] == 0) {
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    func_801A3A78(&stream, &out, arg1);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        *(s16 *)out->unk6 = FUNC_801A3A78_FLAG_10;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A3320(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A3A78(s16 **arg0, func_801A3A78_vertex **arg1, func_801A3320_arg0 *arg2) {
    func_801A3A78_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 == 0) {
            // Both bytes of unk6 are stored as one halfword.
            *(s16 *)out->unk6 = FUNC_801A3A78_FLAG_10;
        } else {
            *(u16 *)arg2->unk1C[0].unk6 = 0;
            if (arg2->unk1C[0].unk0.vx < arg2->unkC) {
                *(u16 *)arg2->unk1C[0].unk6 = FUNC_801A3A78_FLAG_1;
            } else if (arg2->unk1C[0].unk0.vx >= arg2->unk10) {
                *(u16 *)arg2->unk1C[0].unk6 = FUNC_801A3A78_FLAG_2;
            }
            if (arg2->unk1C[0].unk0.vy < arg2->unkE) {
                *(u16 *)arg2->unk1C[0].unk6 |= FUNC_801A3A78_FLAG_4;
            } else if (arg2->unk1C[0].unk0.vy >= arg2->unk12) {
                *(u16 *)arg2->unk1C[0].unk6 |= FUNC_801A3A78_FLAG_8;
            }
            *out = arg2->unk1C[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A3BC0(BattleEffectSlot *arg0, u8 *arg1) {
    struct EffectAttachment *attach;
    func_801A3BC0_work *work = func_800B3698(sizeof(func_801A3BC0_work));
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    s32 count;
    u8 id;

    attach = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 16, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk4 = (func_801A3A78_vertex *)D_800F085C;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    skeleton = attach->mesh->skeleton;
    joint = skeleton->joints;
    // The match needs both loops to count down.
    count = skeleton->count;
    while (--count != -1) {
        ((func_801A3854_matrix *)&joint->mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 0;
        joint++;
    }
    joint = skeleton->joints;
    count = skeleton->count;
    while (--count != -1) {
        id = *arg1++;
        if (id != 0xFF) {
            ((func_801A3854_matrix *)&joint[id].mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 1;
        }
    }
    D_800FA5F0 = (s32)func_801A3854(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801A3BC0_work));
}

s32 func_801A3D5C(func_801A3E54_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, arg0->unk1A, -(arg0->unk1A >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A7490;
    prim->frame = arg0->unkC.pad >> 1;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unk16 += 16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A3E54(func_801A3E54_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, arg0->unk1A, -(arg0->unk1A >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A763C;
    prim->frame = arg0->unkC.pad >> 1;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unk16 -= 5;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 28 ? 2 : 0;
}

s32 func_801A3F4C(func_801A3F4C_arg0 *arg0) {
    func_801A2398_arg2 req;

    req.unk0 = arg0->unkE;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE.pad;
    req.unk18 = -0x80;
    req.unk1C = D_801D6B50->unk4084;
    effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req);
    arg0->unkC++;
    return arg0->unkC >= 16 ? 2 : 0;
}

s32 func_801A3FE8(BattleEffectSlot *arg0, s32 arg1) {
    EffectMesh *mesh = arg0->unk060.mesh;
    u32 *parts = mesh->parts;
    s32 count = *parts++;
    s16 *stream;
    s32 groups;
    s32 joint;
    s32 points;
    s32 total = 0;
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *parts);
        parts++;
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            joint = *stream++;
            points = *stream++;
            if (joint == arg1) {
                total += points;
            }
            stream += points * 3;
        }
    }
    return total;
}

void func_801A407C(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    EffectMesh *mesh = arg0->unk060.mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 partCount = *offset++;
    s32 groupCount;
    s32 vertexCount;
    s32 i;
    s32 j;
    s32 index;
    s16 *stream;
    MATRIX *matrix;

    for (i = 0; i < partCount; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *offset++);
        groupCount = *stream++;
        for (j = 0; j < groupCount; j++) {
            index = *stream++;
            vertexCount = *stream++;
            if (index == arg1) {
                if (arg2 < vertexCount) {
                    matrix = &joints[arg1].mtx;
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    stream += arg2 * 3;
                    gte_func_801A459C(stream);
                    gte_rt();
                    gte_stsv(arg3);
                    return;
                }
                arg2 -= vertexCount;
            }
            stream += vertexCount * 3;
        }
    }
}

s32 func_801A41CC(func_801A41CC_arg0 *arg0) {
    BattleSpritePrim *prim;
    func_801A3E54_arg0 *part;
    void **head;
    s32 count;
    s32 frame;
    u32 offset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A77B4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (arg0->unkC == 5) {
        count = arg0->unkF & 0xF;
        frame = arg0->unkF >> 4;
        while (--count != -1) {
            part = func_800B2A84(&D_801A96EC, func_801A3E54);
            if (part != NULL) {
                part->unkC = arg0->unk10;
                offset = func_801A4C64() & 0xFF;
                part->unkC.vy = part->unkC.vy - 0x80 - offset;
                part->unkC.pad = frame;
                part->unk14 = (func_801A4C64() & 0x7F) - 0x40;
                part->unk18 = (func_801A4C64() & 0x7F) - 0x40;
                part->unk16 = -50;
                part->unk1A = (func_801A4C64() & 0x7FF) + 0x1000;
            }
        }
    }
    arg0->unkC += arg0->unkE;
    return arg0->unkC >= 14 ? 2 : 0;
}

void func_801A4368(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A41CC_arg0 *part;
    s32 total = func_801A3FE8(D_801D6B28, arg0);

    while (--arg4 != -1) {
        part = func_800B2A84(&D_801A96FC, func_801A41CC);
        if (part == NULL) {
            break;
        }
        func_801A407C(D_801D6B28, arg0, func_801A4C64() * total >> 15, &part->unk10);
        part->unk10.pad = arg2 << 6;
        part->unkC = 0;
        part->unkE = arg3;
        part->unkF = arg5;
    }
}

void func_801A4460(func_801A4460_arg0 *arg0, func_801A4460_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AA184[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = (arg1->unk0.pad << 5) / (arg0->unk0.vz + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

#ifdef NON_MATCHING
void func_801A4674(func_801A4460_arg0 *arg0) {
    DVECTOR step;
    func_801A4460_arg0 *point;
    func_801A4460_arg0 *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 depth;
    s32 color;
    s32 value;
    s32 i;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    point = arg0;
    for (i = 0; i < 8; i++) {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0.vx);
        gte_stszotz(&depth);
        point->unk0.vz = depth;
        point++;
    }
    point = arg0 + 1;
    func_801A4460(arg0, point, NULL, &step);
    for (i = 0; i < 6; i++) {
        func_801A4460(point, point + 1, &step, &step);
        point++;
    }
    func_801A4460(point, NULL, &step, NULL);
    point = arg0;
    for (i = 0; i < 7; i++) {
        next = point + 1;
        if (point->unk0.vz > 0 && next->unk0.vz > 0) {
            poly = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point->unk0.vx;
            value = *(s32 *)&point->unk8;
            setUV4(poly, 8, 192, 56, 192, 8, 192, 56, 192);
            poly->clut = getClut(320, 243);
            poly->tpage = getTPage(1, 1, 640, 256);
            *(s32 *)&poly->x1 = value;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk0.vx;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk8;
            color = point->unkE;
            color = (color << 16) | (color << 8) | color;
            *(s32 *)&poly->r1 = color;
            *(s32 *)&poly->r0 = color;
            color = next->unkE;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            color = (color << 16) | (color << 8) | color;
            *(s32 *)&poly->r3 = color;
            *(s32 *)&poly->r2 = color;
            ot = &D_800FA5E8->ot[(point->unk0.vz + next->unk0.vz) >> 3];
            addPrim(ot, poly);
        }
        point = next;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4674);
#endif

#ifdef NON_MATCHING
void func_801A48BC(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR corners[3];
    VECTOR edge0;
    VECTOR edge1;
    VECTOR normal;
    VECTOR squares;
    s32 zeros;
    MATRIX *mtx;
    s32 largest;
    s32 length;
    s32 shift;
    s32 half;
    s32 i;

    for (i = 0; i < 3; i++) {
        mtx = &arg0[arg1[i].pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg1[i]);
        gte_rt();
        gte_stsv(&corners[i]);
    }
    edge0.vx = corners[0].vx - corners[1].vx;
    edge0.vy = corners[0].vy - corners[1].vy;
    edge0.vz = corners[0].vz - corners[1].vz;
    edge1.vx = corners[2].vx - corners[0].vx;
    edge1.vy = corners[2].vy - corners[0].vy;
    edge1.vz = corners[2].vz - corners[0].vz;
    gte_ldopv1(&edge0);
    gte_ldopv2(&edge1);
    gte_op0();
    gte_stlvnl(&normal);
    largest = ABS(normal.vx);
    if (largest < ABS(normal.vy)) {
        largest = ABS(normal.vy);
    }
    if (largest < ABS(normal.vz)) {
        largest = ABS(normal.vz);
    }
    gte_ldlzc(largest);
    // The middle of the three corners: 21845 is a third of 65536.
    arg2->vx = ((corners[0].vx + corners[1].vx + corners[2].vx) * 21845) >> 16;
    arg2->vy = ((corners[0].vy + corners[1].vy + corners[2].vy) * 21845) >> 16;
    arg2->vz = ((corners[0].vz + corners[1].vz + corners[2].vz) * 21845) >> 16;
    gte_stlzc(&zeros);
    if (zeros < 18) {
        zeros = 18 - zeros;
        normal.vx >>= zeros;
        normal.vy >>= zeros;
        normal.vz >>= zeros;
    }
    gte_ldlvl(&normal);
    gte_SQR(0);
    gte_stlvnl(&squares);
    length = squares.vx + squares.vy + squares.vz;
    gte_ldlzc(length);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    shift = zeros - 24;
    half = (31 - zeros) >> 1;
    if (shift <= 0) {
        shift = length >> (24 - zeros);
    } else {
        shift = length << shift;
    }
    length = (D_801AE104[shift] << half) >> 12;
    arg3->vx = (normal.vx << 12) / length;
    arg3->vy = (normal.vy << 12) / length;
    arg3->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A48BC);
#endif

s32 func_801A4C64(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

s32 func_801A4C90(func_801A4C90_arg0 *arg0) {
    VECTOR unused; // the original stack frame has room for it
    SVECTOR from;
    SVECTOR to;
    SVECTOR fromSide;
    SVECTOR toSide;
    VECTOR diff;
    s32 zeros;
    EffectJoint *joints = arg0->unk18->skeleton->joints;
    func_801A4460_arg0 *points;
    func_801A4460_arg0 *point;
    func_801A4C90_arg0_unk1C *level;
    s32 length;
    s32 dist;
    s32 half;
    s32 value;
    s32 weight;
    s32 rest;
    s32 bend;
    s32 done;
    s32 i;

    func_801A48BC(joints, arg0->unk10, &from, &fromSide);
    func_801A48BC(joints, arg0->unk14, &to, &toSide);
    diff.vx = to.vx - from.vx;
    diff.vy = to.vy - from.vy;
    diff.vz = to.vz - from.vz;
    gte_ldlvl(&diff);
    gte_SQR(0);
    gte_stlvnl(&diff);
    dist = diff.vx + diff.vy + diff.vz;
    gte_ldlzc(dist);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    value = zeros - 24;
    half = (31 - zeros) >> 1;
    if (value <= 0) {
        value = dist >> (24 - zeros);
    } else {
        value = dist << value;
    }
    dist = D_801AE104[value] << half;
    length = dist >> 12;
    dist >>= arg0->unkE;
    gte_lddp(dist);
    gte_ldsv(&fromSide);
    gte_gpf1();
    gte_stsv(&fromSide);
    gte_ldsv(&toSide);
    gte_gpf1();
    gte_stsv(&toSide);
    fromSide.vx += from.vx;
    fromSide.vy += from.vy;
    fromSide.vz += from.vz;
    toSide.vx += to.vx;
    toSide.vy += to.vy;
    toSide.vz += to.vz;
    points = func_800B3698(8 * sizeof(func_801A4460_arg0));
    points[0].unk0 = from;
    points[0].unk0.pad = arg0->unk1C[0].unk0;
    points[0].unkE = arg0->unk1C[0].unk2;
    points[7].unk0 = to;
    points[7].unk0.pad = arg0->unk1C[7].unk0;
    points[7].unkE = arg0->unk1C[7].unk2;
    point = &points[1];
    level = &arg0->unk1C[1];
    for (i = 1; i < 7; point++, i++, level++) {
        SVECTOR fromBlend;
        SVECTOR toBlend;

        weight = (i << 12) / 7;
        rest = 0x1000 - weight;
        gte_lddp(rest);
        gte_ldsv(&from);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&fromSide);
        gte_gpl1();
        gte_stsv(&fromBlend);
        gte_lddp(weight);
        gte_ldsv(&to);
        gte_gpf1();
        gte_lddp(rest);
        gte_ldsv(&toSide);
        gte_gpl1();
        gte_stsv(&toBlend);
        gte_lddp(rest);
        gte_ldsv(&fromBlend);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&toBlend);
        gte_gpl1();
        gte_stsv(&point->unk0);
        point->unk0.pad = level->unk0;
        point->unkE = level->unk2;
    }
    point = &points[1];
    for (i = 1; i < 7; i++, point++) {
        bend = (D_801D6B50->unk4304[i] * length) >> 12;
        point->unk0.vx += ((func_801A4C64() - 0x4000) * bend) >> 18;
        point->unk0.vy += ((func_801A4C64() - 0x4000) * bend) >> 18;
        point->unk0.vz += ((func_801A4C64() - 0x4000) * bend) >> 18;
    }
    func_801A4674(points);
    func_800B36B8(8 * sizeof(func_801A4460_arg0));
    if (arg0->unkC >= 10) {
        level = arg0->unk1C;
        for (i = 0, done = 0; i < 8; i++, level++) {
            level->unk2 -= (0x1400 - D_801D6B50->unk4304[i]) >> arg0->unkF;
            if (level->unk2 < 0) {
                level->unk2 = 0;
            } else {
                done++;
            }
        }
        if (done < 2) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A5240(EffectMesh *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    SVECTOR *from = &arg1[arg2 * 3];
    SVECTOR *to = &arg1[arg3 * 3];
    func_801A4C90_arg0 *task;
    func_801A4C90_arg0_unk1C *entry;
    s32 dx = from[0].vx + from[1].vx + from[2].vx;
    s32 dy = from[0].vy + from[1].vy + from[2].vy;
    s32 dz = from[0].vz + from[1].vz + from[2].vz;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    x = to[0].vx + to[1].vx + to[2].vx;
    y = to[0].vy + to[1].vy + to[2].vy;
    z = to[0].vz + to[1].vz + to[2].vz;
    dx -= x;
    if (dx < 0) {
        dx = -dx;
    }
    dy -= y;
    if (dy < 0) {
        dy = -dy;
    }
    dz -= z;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 256 && dy < 256 && dz < 256) {
        return 0;
    }
    task = func_800B2A84(&D_801A971C, func_801A4C90);
    if (task != NULL) {
        entry = task->unk1C;
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unk10 = from;
        task->unk14 = to;
        task->unk18 = arg0;
        for (i = 0; i < 8; i++, entry++) {
            entry->unk0 = (u32)(rsin(i * 2048 / 7) * 65) >> 10;
            entry->unk2 = 128;
            entry->unk4 = 0;
        }
    }
    return 1;
}

void func_801A5420(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801D6B28->unk060.mesh->skeleton->joints;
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

s32 func_801A54F8(func_801A54F8_arg0 *arg0) {
    SVECTOR pos;
    func_801A5924_arg0 *script = arg0->unk10;
    func_801A3E54_arg0 *spark;
    func_801A3F4C_arg0 *puff;
    s32 from;
    s32 to;
    s32 step;
    s32 chance;
    s32 i;
    u32 time;

    if (arg0->unkC < script->unk0) {
        // The match needs the loop to count down.
        i = script->unk1;
        while (--i != -1) {
        pick: // the match needs this jump
            from = (func_801A4C64() * script->unk78) >> 15;
            do {
                to = (func_801A4C64() * script->unk78) >> 15;
            } while (from == to);
            if (func_801A5240(D_801D6B28->unk060.mesh, script->unk7C, from, to, 12, 7) == 0) {
                goto pick;
            }
        }
    }
    if (arg0->unkC >= script->unk2 >> 1 && arg0->unkC < script->unk2) {
        func_801A5924_arg0_unk16 *entry;

        for (entry = script->unk16; entry->unk0 != 0xFF; entry++) {
            chance = entry->unk4;
            if ((func_801A4C64() & 0xFF) < chance) {
                func_801A4368(entry->unk0 & 0x7F, entry->unk2, entry->unk5, 2, 1, 0);
            }
        }
    }
    step = arg0->unkC + 4;
    time = step - script->unk2;
    if (time < 4) {
        func_801A5924_arg0_unk16 *entry;

        time = 3 - time;
        for (entry = script->unk16; entry->unk0 != 0xFF; entry++) {
            if (entry->unk1 != 0 && entry->unk1 < time) {
                func_801A4368(entry->unk0 & 0x7F, entry->unk2, entry->unk3, 1, 1, script->unk15);
            }
        }
        if (script->unk14 != 0xFF) {
            i = (func_801A4C64() & 3) + 6;
            func_801A5420(script->unk14, 0, &pos);
            pos.pad = 0;
            // The match needs the count to go down.
            do {
                spark = func_800B2A84(&D_801A96DC, func_801A3D5C);
                if (spark != NULL) {
                    spark->unkC = pos;
                    spark->unk14 = (func_801A4C64() & 0x1FF) - 0x100;
                    spark->unk18 = (func_801A4C64() & 0x1FF) - 0x100;
                    spark->unk16 = (func_801A4C64() & 0x1FF) - 300;
                    spark->unk1A = (func_801A4C64() & 0x7FF) + 0x800;
                }
                i--;
            } while (i != 0);
        }
    }
    if (arg0->unkC == script->unk2) {
        func_801A5924_arg0_unk16 *entry;

        for (entry = script->unk16; entry->unk0 != 0xFF; entry++) {
            if (entry->unk0 < 0x80) {
                *D_801D6B50->unk1C30.unk48++ = entry->unk0;
            }
        }
        if (script->unkE != 0) {
            func_801A6618(D_801D6B28, script->unk16, script->unkE, script->unk10, script->unk12);
        }
        if (script->unk15 == 0) {
            return 2;
        }
    }
    if (arg0->unkC == script->unk8) {
        puff = func_800B2A84(&D_801A970C, func_801A3F4C);
        if (puff != NULL) {
            func_801A5420(script->unk9, script->unkA, &puff->unkE);
            puff->unkE.pad = script->unkC;
            puff->unkC = 0;
            effectPoseInit(&D_801A7954, puff->unk18, sizeof(puff->unk18));
        }
    }
    if (script->unk3 != 0xFF && arg0->unkC == script->unk3) {
        func_800C6D3C(script->unk4, script->unk5, script->unk6, 0x80);
    }
    arg0->unkC++;
    return 0;
}

void func_801A5924(func_801A5924_arg0 *arg0) {
    func_801A54F8_arg0 *task = func_800B2A84(&D_801A972C, func_801A54F8);

    if (task != NULL) {
        task->unkC = 0;
        task->unk10 = arg0;
    }
}

func_801A596C_ret *func_801A596C(func_801A596C_arg0 *arg0) {
    func_801A596C_ret *entry = arg0->unk50;
    s32 i;

    if (entry->unk6 == 0) {
found:
        if (entry >= &arg0->unk54[127]) {
            arg0->unk50 = arg0->unk54;
        } else {
            arg0->unk50 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = arg0->unk54, i = 128; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

s32 func_801A59D4(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

void func_801A5A00(func_801A5A00_arg0 *arg0) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    func_801A596C_ret *entry;
    MATRIX *mtx;
    s32 x;
    s32 y;
    s32 z;
    s16 u;
    s16 v;

    // Both counts are u16 fields that count down in place, so 0xFFFF is one below 0.
    for (; --arg0->unk8 != 0xFFFF; tri++) {
        if (func_801A59D4() <= arg0->unk14) {
            arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
            if ((u8)arg0->unk24[0].pad | (u8)arg0->unk24[1].pad | (u8)arg0->unk24[2].pad) {
                continue;
            }
            entry = func_801A596C(arg0->unk20);
            if (entry == NULL) {
                arg0->unk18 = 0;
                return;
            }
            entry->unk0 = (arg0->unk24[0].vx + arg0->unk24[1].vx + arg0->unk24[2].vx) / 3;
            entry->unk2 = (arg0->unk24[0].vy + arg0->unk24[1].vy + arg0->unk24[2].vy) / 3;
            entry->unk4 = (arg0->unk24[0].vz + arg0->unk24[1].vz + arg0->unk24[2].vz) / 3;
            entry->unk6 = 1;
            mtx = &arg0->unk8C[func_801A59D4() & 0x3F];
            gte_SetRotMatrix(mtx);
            gte_ldv0(&arg0->unk54[0]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[0]);
            gte_ldv0(&arg0->unk54[1]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[1]);
            gte_ldv0(&arg0->unk54[2]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[2]);
            entry->unk8 = (func_801A59D4() & arg0->unk1C) - (arg0->unk1C >> 1);
            entry->unkC = (func_801A59D4() & arg0->unk1C) - (arg0->unk1C >> 1);
            entry->unkA = (func_801A59D4() & (arg0->unk1C >> 1)) - (arg0->unk1C >> 1) + (arg0->unk1C >> 3);
            entry->unkE = (func_801A59D4() & 7) + 12;
            *(s32 *)&entry->unk3C = tri->uv0;
            *(s32 *)&entry->unk40 = *(s32 *)&tri->uv1;
            *(u16 *)&entry->unk44 = tri->uv2;
            u = (entry->unk3C[0] + entry->unk40[0] + entry->unk44[0]) / 3;
            entry->unk3C[0] = ((entry->unk3C[0] - u) >> 1) + u;
            entry->unk40[0] = ((entry->unk40[0] - u) >> 1) + u;
            entry->unk44[0] = ((entry->unk44[0] - u) >> 1) + u;
            v = (entry->unk3C[1] + entry->unk40[1] + entry->unk44[1]) / 3;
            entry->unk3C[1] = ((entry->unk3C[1] - v) >> 1) + v;
            entry->unk40[1] = ((entry->unk40[1] - v) >> 1) + v;
            entry->unk44[1] = ((entry->unk44[1] - v) >> 1) + v;
            mtx = &arg0->unk90[func_801A59D4() & 0x3F];
            entry->unk10[0] = *(s32 *)&mtx->m[0][0];
            entry->unk10[1] = *(s32 *)&mtx->m[0][2];
            entry->unk10[2] = *(s32 *)&mtx->m[1][1];
            entry->unk10[3] = *(s32 *)&mtx->m[2][0];
            entry->unk20 = mtx->m[2][2];
            if (--arg0->unk18 <= 0) {
                return;
            }
        }
    }
    for (quad = (EffectMeshQuad *)tri; --arg0->unkA != 0xFFFF; quad++) {
        if (func_801A59D4() <= arg0->unk14) {
            arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
            if ((u8)arg0->unk24[0].pad | (u8)arg0->unk24[1].pad | (u8)arg0->unk24[2].pad | (u8)arg0->unk24[3].pad) {
                continue;
            }
            entry = func_801A596C(arg0->unk20);
            if (entry == NULL) {
                arg0->unk18 = 0;
                return;
            }
            x = (arg0->unk24[0].vx + arg0->unk24[1].vx + arg0->unk24[2].vx + arg0->unk24[3].vx) / 4;
            y = (arg0->unk24[0].vy + arg0->unk24[1].vy + arg0->unk24[2].vy + arg0->unk24[3].vy) / 4;
            z = (arg0->unk24[0].vz + arg0->unk24[1].vz + arg0->unk24[2].vz + arg0->unk24[3].vz) / 4;
            mtx = &arg0->unk8C[func_801A59D4() & 0x3F];
            gte_SetRotMatrix(mtx);
            gte_ldv0(&arg0->unk54[3]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[0]);
            gte_ldv0(&arg0->unk54[4]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[1]);
            gte_ldv0(&arg0->unk54[5]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[2]);
            gte_ldv0(&arg0->unk54[6]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&entry->unk24[3]);
            entry->unk0 = x;
            entry->unk2 = y;
            entry->unk4 = z;
            entry->unk6 = 2;
            entry->unk8 = (func_801A59D4() & 0x1FF) - 0x100;
            entry->unkC = (func_801A59D4() & 0x1FF) - 0x100;
            entry->unkA = (func_801A59D4() & 0xFF) - 200;
            entry->unkE = (func_801A59D4() & 7) + 12;
            *(s32 *)&entry->unk3C = quad->uv0;
            *(s32 *)&entry->unk40 = *(s32 *)&quad->uv1;
            *(u16 *)&entry->unk44 = quad->uv2;
            *(u16 *)&entry->unk46 = quad->uv3;
            u = (entry->unk3C[0] + entry->unk40[0] + entry->unk44[0] + entry->unk46[0]) / 4;
            entry->unk3C[0] = ((entry->unk3C[0] - u) >> 1) + u;
            entry->unk40[0] = ((entry->unk40[0] - u) >> 1) + u;
            entry->unk44[0] = ((entry->unk44[0] - u) >> 1) + u;
            entry->unk46[0] = ((entry->unk46[0] - u) >> 1) + u;
            v = (entry->unk3C[1] + entry->unk40[1] + entry->unk44[1] + entry->unk46[1]) / 4;
            entry->unk3C[1] = ((entry->unk3C[1] - v) >> 1) + v;
            entry->unk40[1] = ((entry->unk40[1] - v) >> 1) + v;
            entry->unk44[1] = ((entry->unk44[1] - v) >> 1) + v;
            entry->unk46[1] = ((entry->unk46[1] - v) >> 1) + v;
            mtx = &arg0->unk90[func_801A59D4() & 0x3F];
            entry->unk10[0] = *(s32 *)&mtx->m[0][0];
            entry->unk10[1] = *(s32 *)&mtx->m[0][2];
            entry->unk10[2] = *(s32 *)&mtx->m[1][1];
            entry->unk10[3] = *(s32 *)&mtx->m[2][0];
            entry->unk20 = mtx->m[2][2];
            if (--arg0->unk18 <= 0) {
                return;
            }
        }
    }
}

void func_801A6384(EffectMesh *arg0, func_801A5A00_arg0 *arg1) {
    s16 *stream;
    SVECTOR *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A3854_matrix *matrix;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if (arg1->unk10 & (1 << i)) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                matrix = (func_801A3854_matrix *)&joints[*stream++].mtx;
                if (matrix->halves[FUNC_801A3854_MATRIX_MARK] != 0) {
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    func_801A6590(&stream, &out, arg1);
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
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            func_801A5A00(arg1);
            if (arg1->unk18 <= 0) {
                return;
            }
        }
    }
}

#ifdef NON_MATCHING
void func_801A6590(s16 **arg0, SVECTOR **arg1, func_801A5A00_arg0 *arg2) {
    s16 *stream = *arg0;
    SVECTOR *out = *arg1;
    s32 count;
    s32 i;

    count = *stream++;
    for (i = 0; i < count; i++) {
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
INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6590);
#endif

void func_801A6618(BattleEffectSlot *arg0, func_801A5924_arg0_unk16 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_801A6618_work *work = func_800B3698(sizeof(func_801A6618_work));
    struct EffectAttachment *attach;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    MATRIX *mtx;
    SVECTOR *from;
    SVECTOR *to;
    s32 count;
    s32 i;

    work->unk18.unk14 = arg2;
    work->unk18.unk18 = arg3;
    work->unk18.unk1C = arg4;
    work->unk18.unk20 = &D_801D6B50->unk1C30;
    // The match needs the four loops below to count down.
    for (i = 7, from = D_801A975C, to = work->unk18.unk54; i != 0; i--) {
        *to++ = *from++;
    }
    mtx = D_801D6B48;
    work->unk18.unk8C = mtx;
    for (i = 64; i != 0; i--, mtx++) {
        work->unk0.vx = func_801A59D4();
        work->unk0.vy = func_801A59D4();
        work->unk0.vz = func_801A59D4();
        RotMatrix(&work->unk0, mtx);
        work->unk8.vx = work->unk8.vy = work->unk8.vz = (func_801A59D4() & 0xFFF) + 0x2000;
        ScaleMatrix(mtx, &work->unk8);
    }
    work->unk18.unk90 = mtx;
    for (i = 64; i != 0; i--, mtx++) {
        work->unk0.vx = (func_801A59D4() & 0x1FF) - 0x100;
        work->unk0.vy = (func_801A59D4() & 0x1FF) - 0x100;
        work->unk0.vz = (func_801A59D4() & 0x1FF) - 0x100;
        RotMatrix(&work->unk0, mtx);
        work->unk8.vx = work->unk8.vy = work->unk8.vz = 0xF81 - (func_801A59D4() & 0xFF);
        ScaleMatrix(mtx, &work->unk8);
    }
    work->unk18.unk4 = (SVECTOR *)D_800F085C;
    work->unk18.unkC = arg0->unk028.word;
    work->unk18.unk10 = arg0->unk07C;
    attach = &arg0->unk060;
    skeleton = attach->mesh->skeleton;
    joint = skeleton->joints;
    count = skeleton->count;
    while (--count != -1) {
        ((func_801A3854_matrix *)&joint->mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 0;
        joint++;
    }
    joint = skeleton->joints;
    for (; arg1->unk0 != 0xFF; arg1++) {
        ((func_801A3854_matrix *)&joint[arg1->unk0 & 0x7F].mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 1;
    }
    func_801A6384(attach->mesh, &work->unk18);
    func_800B36B8(sizeof(func_801A6618_work));
}

POLY_F4 *func_801A6880(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

s32 func_801A693C(func_801A596C_arg0 *arg0) {
    SVECTOR *pos;
    func_801A596C_ret *entry;
    func_801A596C_ret_unk24 *corner;
    POLY_FT4 *poly;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    s32 clip;
    u32 time;
    u32 level;
    s32 i;

    if (arg0->unkC >= 144) {
        return 2;
    }
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    pos = func_800B3698(sizeof(SVECTOR));
    for (entry = arg0->unk54, i = 127; i != -1; entry++, i--) {
        poly = D_801D6B48;
        if (entry->unk6 == 0) {
            continue;
        }
        pos->vx = entry->unk0 + entry->unk24[0].unk0;
        pos->vy = entry->unk2 + entry->unk24[0].unk2;
        pos->vz = entry->unk4 + entry->unk24[0].unk4;
        gte_ldv0(pos);
        pos->vx = entry->unk0 + entry->unk24[1].unk0;
        pos->vy = entry->unk2 + entry->unk24[1].unk2;
        pos->vz = entry->unk4 + entry->unk24[1].unk4;
        gte_ldv1(pos);
        pos->vx = entry->unk0 + entry->unk24[2].unk0;
        pos->vy = entry->unk2 + entry->unk24[2].unk2;
        pos->vz = entry->unk4 + entry->unk24[2].unk4;
        gte_ldv2(pos);
        gte_rtpt();
        *(s32 *)&poly->u0 = *(s32 *)entry->unk3C;
        *(s32 *)&poly->u1 = *(s32 *)entry->unk40;
        *(u16 *)&poly->u2 = *(u16 *)entry->unk44;
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        // Read unsigned, a point left of the screen or above it is past the other edge too.
        clip = (u16)poly->x0 > 320;
        if ((u16)poly->x1 > 320) {
            clip |= FUNC_801A693C_FLAG_2;
        }
        if ((u16)poly->x2 > 320) {
            clip |= FUNC_801A693C_FLAG_4;
        }
        if ((u16)poly->y0 > 216) {
            clip |= FUNC_801A693C_FLAG_10;
        }
        if ((u16)poly->y1 > 216) {
            clip |= FUNC_801A693C_FLAG_20;
        }
        if ((u16)poly->y2 > 216) {
            clip |= FUNC_801A693C_FLAG_40;
        }
        if (entry->unk6 == 2) {
            pos->vx = entry->unk0 + entry->unk24[3].unk0;
            pos->vy = entry->unk2 + entry->unk24[3].unk2;
            pos->vz = entry->unk4 + entry->unk24[3].unk4;
            gte_ldv0(pos);
            gte_rtps();
            *(u16 *)&poly->u3 = *(u16 *)entry->unk46;
            gte_stsxy(&poly->x3);
            gte_avsz4();
            if ((u16)poly->x3 > 320) {
                clip |= FUNC_801A693C_FLAG_8;
            }
            if ((u16)poly->y3 > 216) {
                clip |= FUNC_801A693C_FLAG_80;
            }
            if ((clip & 0xF) == 0xF || (clip & 0xF0) == 0xF0) {
                continue;
            }
            gte_stotz(pos);
            if (pos->vx <= 0) {
                continue;
            }
            setlen(poly, 9);
            *(s32 *)&poly->r0 = 0x2CF0F0F0;
            D_801D6B48 = (POLY_FT4 *)D_801D6B48 + 1;
        } else {
            gte_avsz3();
            if ((clip & 7) == 7 || (clip & 0x70) == 0x70) {
                continue;
            }
            setlen(poly, 7);
            *(s32 *)&poly->r0 = 0x24F0F0F0;
            gte_stotz(pos);
            if (pos->vx <= 0) {
                continue;
            }
            D_801D6B48 = (POLY_FT3 *)D_801D6B48 + 1;
        }
        addPrim(&D_800FA5E8->unk0000[pos->vx >> 2], poly);
    }
    func_800B36B8(sizeof(SVECTOR));
    time = arg0->unkC - 100;
    if (time < 16) {
        level = (time << 12) / 16;
        D_801D6B48 = func_801A6880(255, 255, 255, level, D_801D6B48);
    }
    time = arg0->unkC - 124;
    // The match needs the two tests apart.
    if (time < 1000) {
        if (time < 20) {
            D_801D6B48 = func_801A6880(255, 255, 255, ONE - (time << 12) / 20, D_801D6B48);
        }
    }
    if (arg0->unkC >= 116 && arg0->unkC < 124) {
        D_801D6B48 = func_801A6880(255, 255, 255, ONE, D_801D6B48);
    }
    if (arg0->unkC < 109) {
        func_801A3BC0(D_801D6B28, arg0->unkE);
    }
    D_801D6B28->flags |= BATTLE_SLOT_FLAG_UNK04;
    if (arg0->unkC == 0) {
        func_800C4764(D_801A9248, 0, 128);
    } else if (arg0->unkC == 140) {
        stopVibration(arg0->unk4C);
    }
    for (i = 128, entry = arg0->unk54; i != 0; entry++, i--) {
        if (entry->unk6 == 0) {
            continue;
        }
        if (--entry->unkE == 0) {
remove:
            entry->unk6 = 0;
            arg0->unk50 = entry;
            continue;
        }
        gte_SetRotMatrix(entry->unk10);
        gte_ldv0(&entry->unk24[0]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&entry->unk24[0]);
        corner = &entry->unk24[1];
        gte_func_801A459C(corner);
        gte_mvmva(1, 0, 0, 3, 0);
        // The original compares the first vector, a word and a halfword at a time.
        if (*(s32 *)&entry->unk24[0] == 0 && entry->unk24[0].unk4 == 0) {
            goto remove;
        }
        gte_stsv(corner);
        gte_ldv0(&entry->unk24[2]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&entry->unk24[2]);
        gte_func_801A459C(&entry->unk24[3]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&entry->unk24[3]);
        entry->unk0 += entry->unk8;
        entry->unk2 += entry->unkA;
        entry->unk4 += entry->unkC;
        entry->unkA += 30;
        if (entry->unk2 >= 0) {
            entry->unkA = -entry->unkA;
        }
    }
    if (arg0->unkC == 0) {
        func_801A5924(&D_801AA064);
    } else if (arg0->unkC == 12) {
        func_801A5924(&D_801A9F64);
    } else if (arg0->unkC == 38) {
        func_801A5924(&D_801A9EE4);
    } else if (arg0->unkC == 50) {
        func_801A5924(&D_801A9FE4);
    } else if (arg0->unkC == 65) {
        func_801A5924(&D_801AA0E4);
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A70CC(func_801A70CC_arg0 *arg0) {
    func_801A596C_arg0 *task;
    u8 *id;
    s32 trails;
    s32 steps;
    s32 i;

    if (arg0->unk10) {
        arg0->unk10 = 0;
        D_801D6B48 = D_801D6B50->unk4314[0];
    } else {
        arg0->unk10 = 1;
        D_801D6B48 = D_801D6B50->unk4314[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_8009B0F8(0xF0);
            func_800B2A00(&D_801A96DC, D_801D6B50->unk0, sizeof(D_801D6B50->unk0[0]), 64);
            func_800B2A00(&D_801A96EC, D_801D6B50->unk700, sizeof(D_801D6B50->unk700[0]), 42);
            func_800B2A00(&D_801A96FC, D_801D6B50->unkB98, sizeof(D_801D6B50->unkB98[0]), 32);
            func_800B2A00(&D_801A970C, D_801D6B50->unkE98, sizeof(D_801D6B50->unkE98[0]), 3);
            func_800B2A00(&D_801A973C, &D_801D6B50->unk1C30, sizeof(D_801D6B50->unk1C30), 1);
            func_800B2A00(&D_801A972C, D_801D6B50->unk1BCC, sizeof(D_801D6B50->unk1BCC[0]), 5);
            func_800B2A00(&D_801A971C, D_801D6B50->unk124C, sizeof(D_801D6B50->unk124C[0]), 32);
            task = func_800B2A84(&D_801A973C, func_801A693C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk4C = startVibration(D_801A9598, 1, 0x80);
            task->unk50 = task->unk54;
            task->unk48 = task->unkE;
            // The match needs the count to go down.
            for (i = 55, id = task->unkE; i != 0; i--) {
                *id++ = 0xFF;
            }
            for (i = 0; i < 8; i++) {
                D_801D6B50->unk4304[i] = rsin(i * 2048 / 7);
            }
        }
    }
    if (arg0->unkF) {
        func_800BD1B4(&D_801D6B28->unk060, &D_801D6B28->mtx);
        func_800B2B68(&D_801A972C);
        trails = func_800B2B68(&D_801A971C);
        func_800BC420(&D_801D6B28->unk060);
        func_800B2B68(&D_801A970C);
        func_800B2B68(&D_801A96FC);
        func_800B2B68(&D_801A96EC);
        func_800B2B68(&D_801A96DC);
        steps = func_800B2B68(&D_801A973C);
        // The match needs unkF tested again.
        if (arg0->unkF && steps == 0 && trails == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A73AC(EffectAnimSet *arg0) {
    func_801A70CC_arg0 *task;

    func_800BB084(&D_801AE304);
    D_801D6B50 = &D_801AE304;
    D_801D6B4C = 0;
    D_801D6B24 = arg0;
    D_801D6B28 = &D_800EF2D0[arg0->slot];
    D_801D6B28->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A974C, &D_801D6B34, sizeof(D_801D6B34), 1);
    task = func_800B2A84(&D_801A974C, func_801A70CC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9068);
    return &D_801A974C;
}
