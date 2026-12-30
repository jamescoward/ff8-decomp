#include "common.h"
#include "effect/effect_290_3408.h"
#include "effect/lib/fill.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_290.h"
#include "effect/effect_290_247C.h"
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
#include "psxsdk/libc.h"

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

extern s32 D_801AA754;

typedef struct {
    /** 0x0 */ SVECTOR unk0; // its pad says how the joint is drawn
    /** 0x8 */ SVECTOR unk8;
} func_801A3CC8_arg1; /* 0x10 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ u16 unk8;
} func_801A4444_uv; /* 0xC */

typedef struct {
    /** 0x00 */ SVECTOR unk0; // its pad counts the frames left
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 *unk18;
    /** 0x1C */ func_801A4444_uv unk1C[8];
} func_801A42F4_ret; /* 0x7C */

typedef struct {
    /** 0x0 */ SVECTOR unk0; // its pad counts the frames left
    /** 0x8 */ s8 unk8;
    /** 0x9 */ s8 unk9;
    /** 0xA */ s8 unkA;
    /** 0xB */ u8 padB[0x1];
} func_801A43DC_ret; /* 0xC */

#define FUNC_801A42F4_COUNT 0xC0
#define FUNC_801A43DC_COUNT 0x80

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x0010 */ s32 unk10;
    /** 0x0014 */ CVECTOR unk14;
    /** 0x0018 */ func_801A3CC8_arg1 unk18[28];
    /** 0x01D8 */ func_801A42F4_ret unk1D8[FUNC_801A42F4_COUNT];
    /** 0x5ED8 */ func_801A43DC_ret unk5ED8[FUNC_801A43DC_COUNT];
    /** 0x64D8 */ func_801A42F4_ret *unk64D8;
    /** 0x64DC */ func_801A43DC_ret *unk64DC;
    /** 0x64E0 */ s32 unk64E0[0x110 / 4];
    /** 0x65F0 */ s32 unk65F0[0x22C / 4];
    /** 0x681C */ s32 unk681C[0xC8 / 4];
} func_801A69E0_arg0; /* 0x68E4 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ func_801A3CC8_arg1 *unkC;
    /** 0x10 */ s16 *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A5BF8_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
} func_801A614C_arg0; /* 0x18 */

typedef struct {
    /** 0x000 */ func_801A614C_arg0 unk0;
    /** 0x018 */ u8 pad18[0x128 - 0x18];
} D_801AEB30_unk6F0; /* 0x128 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[0x110 / 4];
} func_801A6324_arg0; /* 0x124 */

typedef struct {
    /** 0x00000 */ func_801A5BF8_arg0 unk0[28];
    /** 0x003F0 */ func_801A614C_arg0 unk3F0[32];
    /** 0x006F0 */ D_801AEB30_unk6F0 unk6F0[16];
    /** 0x01970 */ func_801A6324_arg0 unk1970[3];
    /** 0x01CDC */ func_801A69E0_arg0 unk1CDC[1];
    /** 0x085C0 */ D_801AE8E0_Struct unk85C0;
    /** 0x085C8 */ D_801AE8E0_Entry unk85C8[8];
    /** 0x08608 */ u8 unk8608[2][0xC000];
    /** 0x20608 */ u8 unk20608[4];
    /** 0x2060C */ SVECTOR unk2060C[1];
} D_801AEB30_data;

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
    /** 0x28 */ func_801A42F4_ret *unk28;
    /** 0x2C */ func_801A4444_uv *unk2C;
    /** 0x30 */ func_801A69E0_arg0 *unk30;
    /** 0x34 */ SVECTOR unk34[6];
    /** 0x64 */ VECTOR unk64;
    /** 0x74 */ VECTOR unk74;
    /** 0x84 */ VECTOR unk84;
} func_801A4444_arg0; /* 0x94 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A4444_arg0 unk20;
} func_801A4E78_work; /* 0xB4 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A3CC8_work; /* 0x60 */

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0x4];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ func_801A4444_uv *unk44;
} func_801A57EC_arg0; /* 0x48 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A57EC_arg0 unk20;
} func_801A5880_work; /* 0x68 */

typedef struct {
    /** 0x0 */ u32 unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
} func_801A5454_triangle; /* 0xC */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801AA760_Entry;

#define EFFECT_MESH_INDEX_MASK 0xFFF
#define EFFECT_MESH_TPAGE_ABE 0x200

// The halfword behind a joint's rotation, which MATRIX doesn't use, says how the joint is drawn.
typedef union {
    MATRIX mtx;
    s16 halves[16];
} func_801A4BCC_matrix;

#define FUNC_801A4BCC_MATRIX_MARK 9

extern u8 D_801AA280[];
extern u8 D_801AA5AC[];
extern s32 D_801A72E4[];
extern s32 D_801A739C[];
extern s32 D_801A7454[];
extern s32 D_801A750C[];
extern BattleSpriteAnim D_801A75C4;
extern BattleSpriteAnim D_801A7730;
extern BattleSpriteAnim D_801A78DC;
extern BattleSpriteAnim D_801A7A3C;
extern EffectPoseModel D_801A7B9C;
extern EffectPoseModel D_801A87A8;
extern EffectPoseModel D_801A9600;
extern func_800B2A84_List D_801AA6DC;
extern func_800B2A84_List D_801AA6EC;
extern func_800B2A84_List D_801AA6FC;
extern func_800B2A84_List D_801AA70C;
extern func_800B2A84_List D_801AA71C;
extern u8 D_801AA758[];
extern D_801AA760_Entry D_801AA760[];
extern u16 D_801AE6E0[];
extern s16 D_801AE8E4[];
extern s16 D_801AE900[];
extern s16 D_801AE940[];
extern s16 D_801AE980[];
extern s16 D_801AE9E8[];
extern s16 D_801AE9F8[];
extern s16 D_801AEA08[];
extern s16 D_801AEA18[];
extern s16 D_801AEA28[];
extern s16 D_801AEA38[];
extern s16 D_801AEA48[];
extern s16 D_801AEA58[];
extern s16 D_801AEAC0[];
extern s16 D_801AEAD0[];
extern s16 D_801AEAE0[];
extern s16 D_801AEAF0[];
extern s16 D_801AEB00[];
extern s16 D_801AEB10[];
extern s16 D_801AEB20[];
extern D_801AEB30_data D_801AEB30;
extern D_801AEB30_data *D_801AA75C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6E2C_arg0;

extern func_801A6E2C_arg0 D_801AA73C;
extern func_800B2A84_List D_801AA72C;
extern BattleEffectSlot *D_801AA6D8;
extern EffectAnimSet *D_801AA6D4;
extern u8 D_801AA1C0[];

static s32 func_801A6E2C(func_801A6E2C_arg0 *arg0);

static s32 func_801A42C8(void);
static void *func_801A3408(func_801A3408_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A393C(EffectMesh *arg0, func_801A3408_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4);
static void func_801A3B70(s16 **arg0, func_801A3B70_point **arg1, func_801A3408_arg0 *arg2, u8 arg3);
static void func_801A3CC8(struct EffectAttachment *arg0, func_801A3CC8_arg1 *arg1);
void func_801A40FC(BattleEffectSlot *arg0, func_801A3CC8_arg1 *arg1);
static func_801A42F4_ret *func_801A42F4(func_801A69E0_arg0 *arg0);
static func_801A43DC_ret *func_801A43DC(func_801A69E0_arg0 *arg0);
void func_801A4444(func_801A4444_arg0 *arg0, func_801A42F4_ret *arg1);
static void func_801A4800(func_801A4444_arg0 *arg0);
static void func_801A4BCC(EffectMesh *arg0, func_801A4444_arg0 *arg1);
void func_801A4DF0(s16 **arg0, SVECTOR **arg1, func_801A4444_arg0 *arg2);
static s16 *func_801A4E78(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2);
static s16 *func_801A5120(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2);
static s32 func_801A614C(func_801A614C_arg0 *arg0);
static s32 func_801A6238(func_801A614C_arg0 *arg0);
static s32 func_801A6324(func_801A6324_arg0 *arg0);
static void func_801A5240(s32 arg0, s16 arg1, MATRIX *arg2);
void func_801A52B4(s32 arg0, MATRIX *arg1);
static void func_801A5308(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3);
void *func_801A5454(func_801A57EC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A57EC(func_801A57EC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A5880(func_801A69E0_arg0 *arg0);
static void func_801A5B10(func_801A69E0_arg0 *arg0);
static s32 func_801A5BF8(func_801A5BF8_arg0 *arg0);
static void func_801A60D4(s16 *arg0);
static void *func_801A63F0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A67DC(BattleSpritePrim *arg0, func_801A43DC_ret *arg1);
static void func_801A6938(func_801A69E0_arg0 *arg0);
static s32 func_801A69E0(func_801A69E0_arg0 *arg0);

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
INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A40FC);
#endif

static s32 func_801A42C8(void) {

    D_801AA754 = (D_801AA754 * 128 - D_801AA754 - D_801AA754 - D_801AA754 + 14) & 0x7FFF;
    return D_801AA754;
}

static func_801A42F4_ret *func_801A42F4(func_801A69E0_arg0 *arg0) {
    func_801A42F4_ret *entry = arg0->unk64D8;
    s32 i;

    if (entry->unk0.pad == 0) {
found:
        arg0->unk64D8 = entry < &arg0->unk1D8[FUNC_801A42F4_COUNT - 1] ? entry + 1 : arg0->unk1D8;
        switch (func_801A42C8() >> 13) {
        case 0:
            entry->unk18 = D_801A72E4;
            break;
        case 1:
            entry->unk18 = D_801A739C;
            break;
        case 2:
            entry->unk18 = D_801A7454;
            break;
        case 3:
            entry->unk18 = D_801A750C;
            break;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = FUNC_801A42F4_COUNT, entry = arg0->unk1D8; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

static func_801A43DC_ret *func_801A43DC(func_801A69E0_arg0 *arg0) {
    func_801A43DC_ret *entry = arg0->unk64DC;
    s32 i;

    if (entry->unk0.pad == 0) {
found:
        if (entry >= &arg0->unk5ED8[FUNC_801A43DC_COUNT - 1]) {
            arg0->unk64DC = arg0->unk5ED8;
        } else {
            arg0->unk64DC = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = arg0->unk5ED8, i = FUNC_801A43DC_COUNT; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void func_801A4444(func_801A4444_arg0 *arg0, func_801A42F4_ret *arg1) {
    VECTOR square;
    func_801A43DC_ret *spark;
    s32 shift;
    s32 side;
    s32 sum;
    s32 length;

    arg1->unk0 = arg0->unk34[0];
    arg1->unk0.pad = (func_800CEC38() >> 12) + 16;
    arg0->unk64.vx = arg0->unk34[0].vx - arg0->unk34[1].vx;
    arg0->unk64.vy = arg0->unk34[0].vy - arg0->unk34[1].vy;
    arg0->unk64.vz = arg0->unk34[0].vz - arg0->unk34[1].vz;
    arg0->unk74.vx = arg0->unk34[2].vx - arg0->unk34[0].vx;
    arg0->unk74.vy = arg0->unk34[2].vy - arg0->unk34[0].vy;
    arg0->unk74.vz = arg0->unk34[2].vz - arg0->unk34[0].vz;
    gte_ldopv1(&arg0->unk64);
    gte_ldopv2(&arg0->unk74);
    gte_op0();
    gte_stlvnl(&arg0->unk84);
    side = arg0->unk84.vy < 0 ? -arg0->unk84.vy : arg0->unk84.vy;
    shift = arg0->unk84.vx < 0 ? -arg0->unk84.vx : arg0->unk84.vx;
    if (shift < side) {
        shift = side;
    }
    side = arg0->unk84.vz < 0 ? -arg0->unk84.vz : arg0->unk84.vz;
    if (shift < side) {
        shift = side;
    }
    gte_ldlzc(shift);
    arg1->unk10 = func_801A42C8();
    arg1->unk12 = func_801A42C8();
    arg1->unk14 = (func_801A42C8() >> 5) - 0x200;
    arg1->unk16 = (func_801A42C8() >> 5) - 0x200;
    gte_stlzc(&shift);
    if (shift < 18) {
        shift = 18 - shift;
        arg0->unk84.vx >>= shift;
        arg0->unk84.vz >>= shift;
        arg0->unk84.vy >>= shift;
    }
    gte_ldlvl(&arg0->unk84);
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
    length = (D_801AE6E0[length] << ((31 - shift) >> 1)) >> 12;
    arg1->unk8.vx = arg0->unk84.vx * arg0->unk1C / length;
    arg1->unk8.vz = arg0->unk84.vz * arg0->unk1C / length;
    arg1->unk8.vy = arg0->unk84.vy * arg0->unk1C / length;
    spark = func_801A43DC(arg0->unk30);
    if (spark != NULL) {
        spark->unk0 = arg0->unk34[0];
        spark->unk0.pad = 12;
        spark->unk8 = arg1->unk8.vx >> 2;
        spark->unk9 = arg1->unk8.vy >> 2;
        spark->unkA = arg1->unk8.vz >> 2;
    }
    arg1->unk8.vy -= arg0->unk1C * 2;
    arg1->unk8.pad = arg0->unk20 + ((func_800CEC38() * arg0->unk20) >> 15);
}
#else
INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4444);
#endif

static void func_801A4800(func_801A4444_arg0 *arg0) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    func_801A4444_uv *uv;
    func_801A42F4_ret *spark;

    for (; --arg0->unk8 != 0xFFFF; tri++) {
        arg0->unk34[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk34[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk34[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if (((u8)arg0->unk34[0].pad | (u8)arg0->unk34[1].pad | (u8)arg0->unk34[2].pad) == 0) {
            if (arg0->unk18 == 0) {
                if (arg0->unk24 < func_800CEC38()) {
                    continue;
                }
                if (arg0->unk14-- <= 0) {
                    return;
                }
                arg0->unk18 = 8;
                spark = func_801A42F4(arg0->unk30);
                arg0->unk28 = spark;
                if (spark == NULL) {
                    arg0->unk14 = 0;
                    return;
                }
                arg0->unk2C = spark->unk1C;
                func_801A4444(arg0, spark);
            }
            uv = arg0->unk2C++;
            arg0->unk18--;
            uv->unk0 = tri->uv0;
            uv->unk4 = *(s32 *)&tri->uv1;
            uv->unk8 = tri->uv2;
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (; --arg0->unkA != 0xFFFF; quad++) {
        arg0->unk34[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk34[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk34[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk34[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if (((u8)arg0->unk34[0].pad | (u8)arg0->unk34[1].pad | (u8)arg0->unk34[2].pad | (u8)arg0->unk34[3].pad) == 0) {
            if (arg0->unk18 == 0) {
                if (arg0->unk24 < func_800CEC38()) {
                    continue;
                }
                if (arg0->unk14-- <= 0) {
                    return;
                }
                arg0->unk18 = 8;
                spark = func_801A42F4(arg0->unk30);
                arg0->unk28 = spark;
                if (spark == NULL) {
                    arg0->unk14 = 0;
                    return;
                }
                arg0->unk2C = spark->unk1C;
                func_801A4444(arg0, spark);
            }
            uv = arg0->unk2C++;
            arg0->unk18--;
            uv->unk0 = quad->uv0;
            uv->unk4 = *(s32 *)&quad->uv1;
            uv->unk8 = quad->uv2;
        }
    }
}

static void func_801A4BCC(EffectMesh *arg0, func_801A4444_arg0 *arg1) {
    s16 *stream;
    SVECTOR *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A4BCC_matrix *matrix;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 marked;
    s32 bit;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk10 & bit) {
            while (1) {
                marked = 0;
                out = arg1->unk4;
                groups = *stream++;
                for (j = 0; j < groups; j++) {
                    matrix = (func_801A4BCC_matrix *)&joints[*stream++].mtx;
                    if (matrix->halves[FUNC_801A4BCC_MATRIX_MARK] != 0) {
                        gte_SetRotMatrix(matrix);
                        gte_SetTransMatrix(matrix);
                        func_801A4DF0(&stream, &out, arg1);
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
                func_801A4800(arg1);
                if (arg1->unk14 <= 0) {
                    return;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
void func_801A4DF0(s16 **arg0, SVECTOR **arg1, func_801A4444_arg0 *arg2) {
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
INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4DF0);
#endif

static s16 *func_801A4E78(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2) {
    func_801A4E78_work *work = func_800B3698(sizeof(func_801A4E78_work));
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
    work->unk20.unk30 = D_801AA75C->unk1CDC;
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
        ((func_801A4BCC_matrix *)&mark->mtx)->halves[FUNC_801A4BCC_MATRIX_MARK] = 0;
        mark++;
    }
    mark = drawn->joints;
    while ((joint = *arg0++) != -1) {
        ((func_801A4BCC_matrix *)&mark[joint].mtx)->halves[FUNC_801A4BCC_MATRIX_MARK] = 1;
        arg2[joint].unk0.pad = 2;
    }
    work->unk20.unk14 = *arg0++;
    work->unk20.unk1C = *arg0++;
    work->unk20.unk20 = *arg0++;
    work->unk20.unk24 = *arg0++;
    func_801A4BCC(attachment->mesh, &work->unk20);
    func_800BC420(attachment);
    if (work->unk20.unk18 > 0) {
        work->unk20.unk28->unk0.pad = 0;
        work->unk20.unk30->unk64D8 = work->unk20.unk28;
    }
    func_800B36B8(sizeof(func_801A4E78_work));
    return arg0;
}

static s16 *func_801A5120(s16 *arg0, BattleEffectSlot *arg1, func_801A3CC8_arg1 *arg2) {
    SVECTOR unused; // never used, but the match needs its stack space
    func_801A6324_arg0 *task;
    s32 joint = *arg0++;
    s32 offset = *arg0++;
    s32 scale;

    arg0++;
    scale = *arg0++;
    task = func_800B2A84(&D_801AA70C, func_801A6324);
    if (task != NULL) {
        func_801A3CC8(&arg1->unk060, arg2);
        func_800B3960(arg1, joint, offset, &task->unkC);
        arg2 += joint;
        task->unkC.vx += arg2->unk0.vx;
        task->unkC.vy += arg2->unk0.vy;
        task->unkC.vz += arg2->unk0.vz;
        task->unkC.pad = scale;
        func_800BC420(&arg1->unk060);
        effectPoseInit(&D_801A7B9C, task->unk14, sizeof(task->unk14));
    }
    return arg0;
}

static void func_801A5240(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801AA760_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801AA760[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

#ifdef NON_MATCHING
void func_801A52B4(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    y = D_801AA760[arg0 & 0xFFF].unk0;
    x = D_801AA760[arg0 & 0xFFF].unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A52B4);
#endif

static void func_801A5308(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    MATRIX a;
    MATRIX b;

    func_801A5240(arg0, arg2, &a);
    func_801A52B4(arg1, &b);
    gte_MulMatrix0(&a, &b, arg3);
}

#ifdef NON_MATCHING
void *func_801A5454(func_801A57EC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_F3 *flat;
    DR_TPAGE *mode;
    u32 *verts = arg0->unk4;
    u32 *ot;
    func_801A5454_triangle *triangle;
    s32 *model = arg0->unkC;
    s32 count = *model;
    s32 reject;
    POLY_FT3 *poly = arg3;
    s32 i;

    arg0->unkC = model + 1;
    triangle = (func_801A5454_triangle *)arg0->unkC;
    for (i = 0; i < count; i++, triangle++, arg0->unk44++) {
        gte_ldv3(&verts[triangle->unk4], &verts[triangle->unk6], &verts[triangle->unk8]);
        gte_rtpt();
        *(s32 *)&poly->r0 = *(s32 *)&arg0->unk40;
        gte_stflg(&arg0->unk1C);
        if (!(arg0->unk1C & 0x60000)) {
            gte_nclip();
            *(s32 *)&poly->u0 = arg0->unk44->unk0;
            *(s32 *)&poly->u1 = arg0->unk44->unk4;
            *(u16 *)&poly->u2 = arg0->unk44->unk8;
            gte_stopz(&arg0->unk10);
            if (arg0->unk10 >= 0) {
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_avsz3();
                reject = (u16)poly->x0 > 320;
                if ((u16)poly->x1 > 320) {
                    reject |= 2;
                }
                if ((u16)poly->x2 > 320) {
                    reject |= 4;
                }
                if ((u16)poly->y0 > 216) {
                    reject |= 0x10;
                }
                if ((u16)poly->y1 > 216) {
                    reject |= 0x20;
                }
                if ((u16)poly->y2 > 216) {
                    reject |= 0x40;
                }
                if ((reject & 7) != 7 && (reject & 0x70) != 0x70) {
                    gte_stotz(&arg0->unk18);
                    if (arg0->unk8 != ONE) {
                        setlen(poly, 7);
                        setcode(poly, 0x26);
                        ot = &arg1[arg0->unk18 >> arg2];
                        addPrim(ot, poly);
                        poly++;
                        flat = (POLY_F3 *)poly;
                        poly = (POLY_FT3 *)(flat + 1);
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x2);
                        *(s32 *)&flat->r0 = *(s32 *)&arg0->unk40;
                        setlen(flat, 4);
                        setcode(flat, 0x22);
                        addPrim(ot, flat);
                        mode = (DR_TPAGE *)poly;
                        poly = (POLY_FT3 *)(mode + 1);
                        setDrawTPage(mode, 0, 1, 0x40);
                        addPrim(ot, mode);
                    } else {
                        setPolyFT3(poly);
                        addPrim(&arg1[arg0->unk18 >> arg2], poly);
                        poly++;
                    }
                }
            }
        }
    }
    arg0->unkC = (s32 *)triangle;
    return poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5454);
#endif

static void *func_801A57EC(func_801A57EC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *model;
    s32 *head;
    s32 offset;

    model = arg0->unk0;
    head = model;
    model += 2;
    arg0->unk4 = (u32 *)model;
    offset = head[0];
    arg0->unk40.r = arg0->unk40.g = arg0->unk40.b = 0x80;
    arg0->unkC = (s32 *)((u8 *)head + offset); // the offset is in bytes
    gte_lddp(arg0->unk8);
    gte_ldcv(&arg0->unk40);
    gte_gpf1();
    gte_stcv(&arg0->unk40);
    return func_801A5454(arg0, arg1, arg2, arg3);
}

static void func_801A5880(func_801A69E0_arg0 *arg0) {
    func_801A5880_work *work = func_800B3698(sizeof(func_801A5880_work));
    func_801A42F4_ret *shard;
    s32 i;

    // The match needs the count to go down.
    for (shard = arg0->unk1D8, i = FUNC_801A42F4_COUNT - 1; i != -1; shard++, i--) {
        if (shard->unk0.pad != 0) {
            func_801A5308(shard->unk10, shard->unk12, shard->unk8.pad, &work->unk0);
            work->unk0.t[0] = shard->unk0.vx;
            work->unk0.t[1] = shard->unk0.vy;
            work->unk0.t[2] = shard->unk0.vz;
            gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk0);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            work->unk20.unk0 = shard->unk18;
            if (shard->unk0.pad >= 8) {
                work->unk20.unk8 = ONE;
            } else {
                work->unk20.unk8 = shard->unk0.pad << 9;
            }
            work->unk20.unk44 = shard->unk1C;
            D_801AA750 = func_801A57EC(&work->unk20, D_800FA5E8->ot, 2, D_801AA750);
        }
    }
    func_800B36B8(sizeof(func_801A5880_work));
}

static void func_801A5B10(func_801A69E0_arg0 *arg0) {
    func_801A42F4_ret *shard = arg0->unk1D8;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801A42F4_COUNT - 1; i != -1; i--) {
        if (shard->unk0.pad != 0) {
            shard->unk0.pad--;
            if (shard->unk0.pad == 0) {
                arg0->unk64D8 = shard;
            } else {
                shard->unk10 += shard->unk14;
                shard->unk12 += shard->unk16;
                shard->unk0.vx += shard->unk8.vx;
                shard->unk0.vz += shard->unk8.vz;
                shard->unk0.vy += shard->unk8.vy;
                shard->unk8.vy += 20;
                if (shard->unk0.vy > 0) {
                    shard->unk8.vy = -shard->unk8.vy >> 1;
                    shard->unk14 = -shard->unk14;
                    shard->unk16 = -shard->unk16;
                }
            }
        }
        shard++;
    }
}

static s32 func_801A5BF8(func_801A5BF8_arg0 *arg0) {
    s16 *stream = arg0->unk10;
    func_801A3CC8_arg1 *pose = arg0->unkC;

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
        arg0->unk14.vx = *stream++;
        arg0->unk14.vy = *stream++;
        arg0->unk14.vz = *stream++;
        break;
    case 0x1003:
        arg0->unk14.vx += *stream++;
        arg0->unk14.vy += *stream++;
        arg0->unk14.vz += *stream++;
        break;
    case 0x1004:
        pose->unk0.vx += arg0->unk14.vx;
        pose->unk0.vy += arg0->unk14.vy;
        pose->unk0.vz += arg0->unk14.vz;
        if (pose->unk0.vy > 0) {
            pose->unk0.vy = 0;
            arg0->unk14.vy = (arg0->unk14.vy >> 2) - arg0->unk14.vy;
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
        arg0->unk1C.vx = *stream++;
        arg0->unk1C.vy = *stream++;
        arg0->unk1C.vz = *stream++;
        break;
    case 0x1013:
        arg0->unk1C.vx += *stream++;
        arg0->unk1C.vy += *stream++;
        arg0->unk1C.vz += *stream++;
        break;
    case 0x1014:
        pose->unk8.vx += arg0->unk1C.vx;
        pose->unk8.vy += arg0->unk1C.vy;
        pose->unk8.vz += arg0->unk1C.vz;
        break;
    case 0x1080:
        *pose = D_801AA75C->unk1CDC[0].unk18[*stream++];
        break;
    case 0x1081:
        pose->unk0 = D_801AA75C->unk1CDC[0].unk18[*stream++].unk0;
        break;
    case 0x1082:
        pose->unk8 = D_801AA75C->unk1CDC[0].unk18[*stream++].unk8;
        break;
    case 0x1090:
        stream = func_801A4E78(stream, D_801AA6D8, D_801AA75C->unk1CDC[0].unk18);
        break;
    case 0x10A0:
        stream = func_801A5120(stream, D_801AA6D8, D_801AA75C->unk1CDC[0].unk18);
        break;
    case 0x10F0:
        if (stream[0] != 0) {
            stream[0]--;
            stream++;
            stream += stream[0] - 2;
        } else {
            stream += 2;
        }
        break;
    case 0x10FF:
    default:
        arg0->unk10 = stream;
        return 0;
    }
    goto next;
}

static void func_801A60D4(s16 *arg0) {
    func_801A5BF8_arg0 *task = func_800B2A84(&D_801AA6DC, func_801A5BF8);

    effectFillWords((s32 *)&task->unkC, 0, 6);
    task->unkC = &D_801AA75C->unk1CDC[0].unk18[*arg0++];
    task->unk10 = arg0;
}

static s32 func_801A614C(func_801A614C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x800, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AA750;
    prim->anim = &D_801A75C4;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk15;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

static s32 func_801A6238(func_801A614C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x1770, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AA750;
    prim->anim = &D_801A7A3C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk15;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 13 ? 2 : 0;
}

static s32 func_801A6324(func_801A6324_arg0 *arg0) {
    func_801A2610_arg2 req;

    req.unk34 = D_801AA75C->unk2060C;
    req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20.vx = req.unk20.vy = req.unk20.vz = arg0->unkC.pad;
    req.unk20.pad = 1;
    req.unk30 = -0x80;
    return effectPoseWalk(arg0->unk14, func_801A2610, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static void *func_801A63F0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

static void func_801A67DC(BattleSpritePrim *arg0, func_801A43DC_ret *arg1) {
    s32 offset;
    SVECTOR unused; // never used, but the match needs its stack space

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg1->unk0);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = ONE;
    // The match needs a byte offset added to the address as a number.
    offset = (12 - arg1->unk0.pad) * sizeof(s16);
    arg0->sprites = (BattleSprite *)((u8 *)arg0->anim + ((BattleSpriteAnim *)((intrptr_t)arg0->anim + offset))->offsets[0]);
    arg0->spriteCount = *(s32 *)arg0->sprites;
    arg0->sprites = (BattleSprite *)((s32 *)arg0->sprites + 1);
    D_801AA750 = func_801A63F0(arg0, D_800FA5E8->ot, 2, D_801AA750);
    arg1->unk0.pad--;
    arg1->unk0.vx += arg1->unk8 << 2;
    arg1->unk0.vy += arg1->unk9 << 2;
    arg1->unk0.vz += arg1->unkA << 2;
}

static void func_801A6938(func_801A69E0_arg0 *arg0) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    func_801A43DC_ret *spark;
    s32 i;

    work->anim = &D_801A78DC;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] =
        work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (spark = arg0->unk5ED8, i = FUNC_801A43DC_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad != 0) {
            func_801A67DC(work, spark);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A69E0(func_801A69E0_arg0 *arg0) {
    func_801A614C_arg0 *flare;
    func_801A2610_arg2 req;
    SVECTOR pos;
    SVECTOR pos2;
    SVECTOR pos3;
    BattleSpritePrim *prim;
    func_801A614C_arg0 *task;
    s32 i;

    req.unk20.pad = 0;
    req.unk34 = D_801AA75C->unk2060C;
    if (arg0->unkC >= 90) {
        return 2;
    }
    if (arg0->unkC < 16) {
        func_800B3960(D_801AA6D8, 0, 0, &pos);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy - 1000;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk30 = -0x200;
        effectPoseWalk(arg0->unk64E0, func_801A2610, (EffectDrawRequest *)&req);
        func_800C96E4(&pos, 0x4000, -0x400);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801A7730;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        D_801AA750 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801AA750);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if ((u32)(arg0->unkC - 20) < 22) {
        func_800B3960(D_801AA6D8, 1, 0x400, &pos2);
        effectMatrixSetRotY(0x800, &req.unk0);
        req.unk0.t[0] = pos2.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos2.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk30 = 0;
        effectPoseWalk(arg0->unk65F0, func_801A2610, (EffectDrawRequest *)&req);
        effectPoseWalk(arg0->unk681C, func_801A2610, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC < 20) {
        LoadAverageCol(&arg0->unk14.r, D_801AA758, ONE - (arg0->unkC << 12) / 20, (arg0->unkC << 12) / 20, &D_801AA6D8->unk02C.cv.r);
        D_801AA6D8->unk02C.cv.cd = 0x32;
    }
    if (arg0->unkC >= 0) {
        func_801A40FC(D_801AA6D8, arg0->unk18);
        D_801AA6D8->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC >= 30) {
        D_801AA6D8->flags |= BATTLE_SLOT_FLAG_UNK08;
    }
    func_801A5880(arg0);
    func_801A6938(arg0);
    if (arg0->unkC == 0) {
        func_800C4764(D_801AA280, 0, 0x80);
    } else if (arg0->unkC == 0x56) {
        stopVibration(arg0->unk10);
    }
    if (arg0->unkC < 25) {
        flare = func_800B2A84(&D_801AA6FC, func_801A6238);
        func_800B3960(D_801AA6D8, 0, 0, &pos3);
        if (flare != NULL) {
            flare->unkC = pos3;
            flare->unkC.pad = 0;
            flare->unk14 = rand() | 0xF0;
            flare->unk15 = -(rand() & 0xF) - 0x20;
            flare->unk16 = -(rand() & 0xF) - 0x10;
        }
        for (i = 2; i != 0; i--) {
            task = func_800B2A84(&D_801AA6EC, func_801A614C);
            if (task != NULL) {
                task->unkC.vx = pos3.vx + (rand() & 0x1FF) - 0x100;
                task->unkC.vy = pos3.vy + (rand() & 0x1FF) - 0x100;
                task->unkC.vz = pos3.vz + (rand() & 0x1FF) - 0x100;
                task->unkC.pad = 0;
                task->unk14 = rand() | 0xF0;
                task->unk15 = -(rand() & 0x3F) - 0x3F;
                task->unk16 = -(rand() & 0xF) - 0x10;
            }
        }
    }
    func_801A5B10(arg0);
    arg0->unkC++;
    return 0;
}

static s32 func_801A6E2C(func_801A6E2C_arg0 *arg0) {
    func_801A69E0_arg0 *task;
    s32 busy;

    if (arg0->unk10 != 0) {
        D_801AA750 = D_801AA75C->unk8608[0];
        arg0->unk10 = 0;
    } else {
        D_801AA750 = D_801AA75C->unk8608[1];
        arg0->unk10 = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_8009B0F8(0xF0);
            func_800B2A00(&D_801AA71C, D_801AA75C->unk1CDC, sizeof(func_801A69E0_arg0), 1);
            func_800B2A00(&D_801AA70C, D_801AA75C->unk1970, sizeof(func_801A6324_arg0), 3);
            func_800B2A00(&D_801AA6FC, D_801AA75C->unk6F0, sizeof(D_801AEB30_unk6F0), 16);
            func_800B2A00(&D_801AA6EC, D_801AA75C->unk3F0, sizeof(func_801A614C_arg0), 32);
            func_800B2A00(&D_801AA6DC, D_801AA75C->unk0, sizeof(func_801A5BF8_arg0), 28);
            task = func_800B2A84(&D_801AA71C, func_801A69E0);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A69E0_arg0) - sizeof(func_800B2A84_Node)) / 4);
            task->unk10 = startVibration(D_801AA5AC, 1, 0x80);
            task->unk14 = D_801AA6D8->unk02C.cv;
            task->unk64D8 = task->unk1D8;
            task->unk64DC = task->unk5ED8;
            effectPoseInit(&D_801A7B9C, task->unk64E0, sizeof(task->unk64E0));
            effectPoseInit(&D_801A9600, task->unk65F0, sizeof(task->unk65F0));
            effectPoseInit(&D_801A87A8, task->unk681C, sizeof(task->unk681C));
            func_801A60D4(D_801AE8E4);
            func_801A60D4(D_801AE900);
            func_801A60D4(D_801AE940);
            func_801A60D4(D_801AE980);
            func_801A60D4(D_801AE9E8);
            func_801A60D4(D_801AE9F8);
            func_801A60D4(D_801AEA08);
            func_801A60D4(D_801AEA18);
            func_801A60D4(D_801AEA28);
            func_801A60D4(D_801AEA38);
            func_801A60D4(D_801AEA48);
            func_801A60D4(D_801AEA58);
            func_801A60D4(D_801AEAC0);
            func_801A60D4(D_801AEAD0);
            func_801A60D4(D_801AEAE0);
            func_801A60D4(D_801AEAF0);
            func_801A60D4(D_801AEB00);
            func_801A60D4(D_801AEB10);
            func_801A60D4(D_801AEB20);
            D_801AA6D8->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            func_801A0020(&D_801AA75C->unk85C0);
        }
    }
    if (arg0->unkF != 0) {
        busy = func_800B2B68(&D_801AA71C);
        func_800B2B68(&D_801AA6DC);
        func_800B2B68(&D_801AA70C);
        func_800B2B68(&D_801AA6FC);
        func_800B2B68(&D_801AA6EC);
    }
    if (arg0->unkC == 0x50) {
        func_801A0128(0x168, D_801AA75C->unk20608, 0);
    }
    if (arg0->unkF != 0) {
        func_801A0160();
        if (busy == 0) {
            if (func_801A0294(0) != 0) {
                D_801AA6D8->flags &= ~BATTLE_SLOT_FLAG_UNK08;
                return 2;
            }
            return 0;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A7204(EffectAnimSet *arg0) {
    func_801A6E2C_arg0 *task;

    func_800BB084(&D_801AEB30);
    D_801AA75C = &D_801AEB30;
    D_801AA6D4 = arg0;
    D_801AA6D8 = &D_800EF2D0[arg0->slot];
    D_801AA6D8->flags = (D_801AA6D8->flags & ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08)) | BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801AA72C, &D_801AA73C, sizeof(D_801AA73C), 1);
    task = func_800B2A84(&D_801AA72C, func_801A6E2C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801AA1C0);
    return &D_801AA72C;
}
