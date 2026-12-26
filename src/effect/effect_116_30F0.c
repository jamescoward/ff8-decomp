/**
 * @file effect_116_30F0.c
 * @brief Quezacotl Summon (Thunder Storm)
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_116.h"
#include "effect/effect_116_30F0.h"
#include "peripherals/vibration.h"

#define FUNC_80193F88_END (-1)
#define FUNC_80193FF0_END (-1)

#define FUNC_801951BC_INDEX_MASK 0xFFF

#define FUNC_801964F4_CLIP_LEFT 0x1
#define FUNC_801964F4_CLIP_RIGHT 0x2
#define FUNC_801964F4_CLIP_TOP 0x4
#define FUNC_801964F4_CLIP_BOTTOM 0x8
#define FUNC_801964F4_CLIP_DEPTH 0x10

#define FUNC_80196ED4_UNK14_7FFF 0x7FFF

#define FUNC_80198C34_UNK20_COUNT 16

#define D_801B2E98_COUNT 11

#define D_801B3670_SIZE 128

// func_801933A8 reads its request as this record instead of an EffectDrawRequest: it
// starts with a matrix where that one has two pointers. The pose walk only passes it on.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ SVECTOR *unk28;
} func_801933A8_arg2; /* 0x2C */

// func_8019389C reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. The pose walk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR *unk10;
} func_8019389C_arg2; /* 0x14 */

// The offsets in unk8 are in bytes, measured from the start of the struct.
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[0];
} func_801933A8_model;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_80193F88_arg1;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193FF0_arg1;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_80194264_colour; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_80194264_depth; /* 0x0C */

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80194264_anim; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80194264_depthKey; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_80194264_animKey; /* 0x14 */

// The pose state after its first two words is a run of channels of different types.
typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_80194264_colour *colour;
    func_80194264_depth *depth;
    func_80194264_anim *anim;
} func_80194264_slot;

// Both kinds of key start with the frame, followed by the values to copy into the channel.
typedef union {
    s32 *word;
    u16 *half;
    func_80194264_depthKey *depth;
    func_80194264_animKey *anim;
} func_80194264_table;

// The fields are byte offsets, measured from the start of the struct.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80194884_arg2; /* 0x14 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80194990_work; /* 0x4C */

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_80194A88_arg0; /* 0x10 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s8 unk28;
    /** 0x29 */ s8 unk29;
    /** 0x2A */ s8 unk2A;
    /** 0x2B */ u8 pad2B;
} func_80194F7C_arg0; /* 0x2C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_80195104_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 pad9;
    /** 0x0A */ s16 unkA;
} func_80196344_Unk4; /* 0x0C */

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_80196344_Unk4 *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ func_80196344_Unk4 unk1C[4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x54 - 0x50];
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u8 pad58[0x5C - 0x58];
    /** 0x5C */ CVECTOR unk5C;
    /** 0x60 */ u16 unk60;
    /** 0x62 */ u16 unk62;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ DR_TWIN unk74;
    /** 0x80 */ DR_TWIN unk80;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ s16 *unk90;
    /** 0x94 */ func_80196344_Unk4 *unk94;
    /** 0x98 */ POLY_FT3 *unk98;
    /** 0x9C */ DR_TWIN *unk9C;
} func_80196344_arg1; /* 0xA0 */

typedef struct {
    /** 0x00 */ u16 unk0[3];
    /** 0x06 */ u16 unk6;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801951BC_tri; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801951BC_quad; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ func_80196344_arg1 unk20;
} func_80196744_work; /* 0xC0 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ D_801B3648_Entry *unk18;
    /** 0x1C */ D_801B3648_Entry *unk1C;
} func_80196ED4_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ D_801B3648_Unk3C9FC *unk10;
    /** 0x14 */ D_801B3648_Unk3C9FC *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801977B4_arg0; /* 0x3C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0xE - 0xC];
    /** 0x0E */ s16 unkE;
} func_80198184_arg0; /* 0x10 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} func_80198C34_Unk14; /* 0x08 */

typedef struct {
    /** 0x00 */ SVECTOR unk0[3];
} func_80198C34_Unk18; /* 0x18 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
} func_80198C34_Unk20; /* 0x06 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ func_80198C34_Unk14 *unk14;
    /** 0x18 */ func_80198C34_Unk18 *unk18;
    /** 0x1C */ EffectMesh *unk1C;
    /** 0x20 */ func_80198C34_Unk20 unk20[FUNC_80198C34_UNK20_COUNT];
} func_80198C34_arg0; /* 0x80 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0xF - 0xE];
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_8019AFE0_arg0; /* 0x14 */

typedef struct {
    /** 0x0000 */ EffectPoseModel unk0;
    /** 0x0008 */ u8 pad8[0x2764 - 0x8];
    /** 0x2764 */ s32 unk2764[303];
} D_8019F4E8_Struct;

extern EffectPoseModel D_8019B3CC;

extern SVECTOR D_8019B3D4[];

extern EffectPoseModel D_8019BE7C;

extern EffectPoseModel D_8019E1F8;

extern D_8019F4E8_Struct D_8019F4E8;

extern EffectPoseModel D_801A38C8;

extern u8 D_801A7B44[];

extern EffectPoseModel D_801ABDC8;

extern s32 D_801AF01C[];

extern BattleSpriteAnim D_801B0B64;

extern u8 D_801B0C54[];

extern u8 D_801B0DEC[];

extern u8 D_801B10BC[];

extern u8 D_801B126C[];

extern u8 D_801B1490[];

extern BattleEffectSlot *D_801B1774;

extern func_800B2A84_List D_801B1778;

extern func_800B2A84_List D_801B1788;

extern func_800B2A84_List D_801B1798;

extern func_800B2A84_List D_801B17A8;

extern func_800B2A84_List D_801B17B8;

extern func_800B2A84_List D_801B17C8;

extern func_800B2A84_List D_801B17D8;

extern func_8019AFE0_arg0 D_801B17E8;

extern void *D_801B17FC;
extern s32 D_801B1800;
extern s32 D_801B1804;
extern s32 D_801B1808;
extern MATRIX D_801B180C;
extern s32 D_801B182C;
extern s32 D_801B1830;
extern u32 D_801B1834;
extern u32 D_801B1838;
extern u32 D_801B183C;
extern u32 D_801B1840;
extern u8 D_801B1844;

extern func_80198C34_Unk14 D_801B1848[];

extern func_80198C34_Unk18 D_801B1898[];

extern func_80198C34_Unk14 D_801B2858[];

extern func_80198C34_Unk18 D_801B2880[];

extern s16 D_801B2E98[D_801B2E98_COUNT];

extern s16 D_801B2EB0[];

extern MATRIX D_801B3650;

extern u8 D_801B3670[D_801B3670_SIZE][D_801B3670_SIZE];

extern u16 D_801B75F0[];

extern u16 D_801B77F0[];

extern D_801B3648_Struct D_801B87F4;

static void func_801933A8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

static void func_8019389C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

static void func_80193E08(EffectPoseModel *arg0, s32 *arg1, s32 arg2);

static void func_80193F88(s32 arg0, func_80193F88_arg1 *arg1, s16 *arg2);

static void func_80193FF0(s32 arg0, func_80193FF0_arg1 *arg1, s32 *arg2);

static s32 *func_80194058(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

static s32 func_80194264(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

static void func_80194884(BattleEffectSlot *arg0, EffectMesh *arg1, func_80194884_arg2 *arg2);

static void func_80194900(BattleEffectSlot *arg0, s16 arg1);

static void func_80194930(BattleEffectSlot *arg0);

static s32 func_80194990(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3);

static void func_80194A88(func_80194A88_arg0 *arg0, struct EffectAttachment *arg1);

static void func_80194B64(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3);

static void func_80194D10(s32 arg0, s32 arg1, MATRIX *arg2);

static void func_80194D74(s32 arg0);

static void func_80194DB8(u32 *arg0);

static void func_80194E4C(u32 *arg0);

static s32 func_80194F7C(func_80194F7C_arg0 *arg0);

static s32 func_80195104(func_80195104_arg0 *arg0);

static void func_801951BC(func_80196344_arg1 *arg0, u32 *arg1, s32 arg2);

static void func_80196344(EffectMesh *arg0, func_80196344_arg1 *arg1, u32 *arg2, s32 arg3);

void func_801964F4(func_80196344_arg1 *arg0);

static void func_80196744(BattleEffectSlot *arg0, s32 arg1, RECT *arg2, s32 arg3, s32 arg4, s32 arg5, CVECTOR *arg6);

static void func_801969AC(void);

static D_801B3648_Entry *func_801969F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

static void func_80196A6C(D_801B3648_Entry *arg0, D_801B3648_Entry *arg1, DVECTOR *arg2, DVECTOR *arg3);

static void func_80196C80(D_801B3648_Entry *arg0, s32 arg1);

s32 func_80196ED4(func_80196ED4_arg0 *arg0);

static void func_8019715C(s16 *arg0, s32 arg1);

static void func_80197248(s16 *arg0, s32 arg1);

static void func_8019727C(void);

static void func_801972C4(D_801B3648_Unk3C9FC *arg0, D_801B3648_Unk3C9FC *arg1, DVECTOR *arg2, DVECTOR *arg3);

static void func_801974D8(D_801B3648_Unk3C9FC *arg0, s32 arg1);

static D_801B3648_Unk3C9FC *func_801976D4(SVECTOR *arg0, s32 arg1);

static s32 func_80197788(void);

static s32 func_801977B4(func_801977B4_arg0 *arg0);

static D_801B3648_Unk3C9FC *func_80197FD0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);

static void func_80198184(func_80198184_arg0 *arg0, func_80198184_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3);

void func_80198398(func_80198184_arg0 *arg0);

void func_801985E0(EffectJoint *arg0, func_80198C34_Unk18 *arg1, SVECTOR *arg2, SVECTOR *arg3);

void func_80198988(EffectJoint *arg0, func_80198C34_Unk18 *arg1, s32 arg2, s32 arg3, SVECTOR *arg4, SVECTOR *arg5);

s32 func_80198C34(func_80198C34_arg0 *arg0);

static void func_80199278(EffectMesh *arg0, func_80198C34_Unk14 *arg1, func_80198C34_Unk18 *arg2, s32 arg3, s32 arg4, s32 arg5);

s32 func_80199390(func_80199390_arg0 *arg0);

s32 func_8019AFE0(func_8019AFE0_arg0 *arg0);

void func_801930F0(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_80193214(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801932A4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_801933A8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801933A8_arg2 *req = (func_801933A8_arg2 *)arg2;
    EffectPrimBuild *prim;
    func_80190FC0_arg0 *texPrim;
    func_801933A8_model *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(EffectPrimBuild));
    // EffectPartFn passes the pose state as an s32 array, and its first word holds the model's address.
    model = (func_801933A8_model *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    prim->stream = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else {
        func_801932A4((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unk28);
        prim->verts = (u32 *)req->unk28;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_80193214((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_801B3650);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] = scale.vx;
        m.t[1] = scale.vy;
        m.t[2] = scale.vz;
        if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_8000)) {
            MulMatrix2(&D_801B3650, &m);
        }
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        // These change nothing, but the original stores the three values a second time here.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_8000)) {
            MulMatrix2(&req->unk0, &m);
        }
    }
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMtx.m[0][0] = arg1->scale[0];
            scaleMtx.m[1][1] = arg1->scale[1];
            scaleMtx.m[2][2] = arg1->scale[2];
            scaleMtx.m[1][2] = 0;
            scaleMtx.m[0][2] = 0;
            scaleMtx.m[2][1] = 0;
            scaleMtx.m[0][1] = 0;
            scaleMtx.m[2][0] = 0;
            scaleMtx.m[1][0] = 0;
            MulMatrix(&m, &scaleMtx);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    if (req->unk24 != 0 && arg1->mesh == 0) {
        D_801B180C = m;
        texPrim = (func_80190FC0_arg0 *)prim; // func_80190FC0 reads the same memory with its own layout
        texPrim->unk14.x = texPrim->unk14.y = 0;
        texPrim->unk14.w = texPrim->unk14.h = 256;
        texPrim->unk1C.x = texPrim->unk1C.y = 128;
        texPrim->unk1C.w = 256;
        texPrim->unk1C.h = 128;
        texPrim->unk12 = (req->unk26 << 4) & 0x7F;
        D_801B17FC = func_80190FC0(texPrim, D_800FA5E8->ot, 2, D_801B17FC);
    } else {
        prim->unk018 = req->unk20;
        D_801B17FC = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801B17FC);
    }
    func_800B36B8(sizeof(EffectPrimBuild));
}

static void func_8019389C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_8019389C_arg2 *req = (func_8019389C_arg2 *)arg2;
    EffectPrimBuild *prim;
    func_80190FC0_arg0 *texPrim;
    func_801933A8_model *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX *view;
    MATRIX screen;
    MATRIX m;
    SVECTOR pos;
    VECTOR offset;
    SVECTOR unused; // never used, but the stack frame only matches the original with it

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(EffectPrimBuild));
    // EffectPartFn passes the pose state as an s32 array, and its first word holds the model's address.
    model = (func_801933A8_model *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    prim->stream = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else {
        func_801932A4((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unk10);
        prim->verts = (u32 *)req->unk10;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        view = &D_801B3650;
    } else {
        view = &D_800F02C8;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_80193214((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        offset.vx = pos.vx;
        offset.vy = pos.vy;
        offset.vz = pos.vz;
    } else {
        ApplyMatrix(view, &pos, &offset);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            screen.m[0][0] = arg1->scale[0];
            screen.m[1][1] = arg1->scale[1];
            screen.m[2][2] = arg1->scale[2];
            screen.m[1][2] = 0;
            screen.m[0][2] = 0;
            screen.m[2][1] = 0;
            screen.m[0][1] = 0;
            screen.m[2][0] = 0;
            screen.m[1][0] = 0;
            MulMatrix(&m, &screen);
        } else {
            m.m[0][0] = m.m[0][0] * arg1->scale[0] >> 12;
            m.m[0][1] = m.m[0][1] * arg1->scale[0] >> 12;
            m.m[0][2] = m.m[0][2] * arg1->scale[0] >> 12;
            m.m[1][0] = m.m[1][0] * arg1->scale[1] >> 12;
            m.m[1][1] = m.m[1][1] * arg1->scale[1] >> 12;
            m.m[1][2] = m.m[1][2] * arg1->scale[1] >> 12;
            m.m[2][0] = m.m[2][0] * arg1->scale[2] >> 12;
            m.m[2][1] = m.m[2][1] * arg1->scale[2] >> 12;
            m.m[2][2] = m.m[2][2] * arg1->scale[2] >> 12;
        }
    }
    if (arg1->unk004 & (EFFECT_PART_POSE_UNK004_FLAG_8000 | EFFECT_PART_POSE_UNK004_FLAG_200)) {
        // the first eight elements are copied two at a time, as words
        *(s32 *)&screen.m[0][0] = *(s32 *)&m.m[0][0];
        *(s32 *)&screen.m[0][2] = *(s32 *)&m.m[0][2];
        *(s32 *)&screen.m[1][1] = *(s32 *)&m.m[1][1];
        *(s32 *)&screen.m[2][0] = *(s32 *)&m.m[2][0];
        screen.m[2][2] = m.m[2][2];
    } else {
        MulMatrix0(view, &m, &screen);
    }
    ApplyMatrix(&D_800F02C8, &req->unk0, (VECTOR *)screen.t);
    screen.t[0] += offset.vx + view->t[0];
    screen.t[1] += offset.vy + view->t[1];
    screen.t[2] += offset.vz + view->t[2];
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    prim->flags = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    if (req->unkC != 0 && arg1->mesh == 0) {
        D_801B180C = screen;
        texPrim = (func_80190FC0_arg0 *)prim; // func_80190FC0 reads the same memory with its own layout
        texPrim->unk14.x = texPrim->unk14.y = 0;
        texPrim->unk14.w = texPrim->unk14.h = 256;
        texPrim->unk1C.x = texPrim->unk1C.y = 128;
        texPrim->unk1C.w = 256;
        texPrim->unk1C.h = 128;
        texPrim->unk12 = (req->unkE << 4) & 0x7F;
        D_801B17FC = func_80190FC0(texPrim, D_800FA5E8->ot, 2, D_801B17FC);
    } else {
        prim->unk018 = req->unk8;
        D_801B17FC = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801B17FC);
    }
    func_800B36B8(sizeof(EffectPrimBuild));
}

static void func_80193E08(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0; // the pose state is an s32 array, so the pointer is kept as a number
    slot = arg1 + 2;
    parts = (EffectPoseParts *)((u8 *)arg0 + arg0->partsOffset);
    count = parts->count;
    offset = parts->offsets;
    for (i = 0; i < count; i++) {
        part = (EffectPosePart *)((u8 *)parts + *offset++);
        flags = part->flags;
        if (flags & EFFECT_POSE_ACC0) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            slot += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL |
                     EFFECT_POSE_SCALE_ACC)) {
            slot[2] = ONE << 16;
            slot[1] = ONE << 16;
            slot[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            slot += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            slot += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            slot += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            slot += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            slot += 4;
        }
    }
}

static void func_80193F88(s32 arg0, func_80193F88_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_80193F88_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++; // never used after this, but without it the compiler reads vx through arg1 instead of vec
    if (recordId == arg0) {
        // the match needs arg2 walked, indexing it gives other stores
        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_80193FF0(s32 arg0, func_80193FF0_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80193FF0_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++; // never used after this, but without it the compiler reads the words through arg1
    if (recordId == arg0) {
        // the match needs both pointers walked, indexing them gives other code
        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_80194058(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos; // always arg3, but the match needs the copy

    // the match needs the gotos, an else-if chain or separate tests give other branches
    if (D_8019B3C8 != 0) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            pos = arg3;
            goto emit;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            vel = arg3 + 3;
            acc = arg3 + 6;
            vel[0] += acc[0];
            vel[1] += acc[1];
            vel[2] += acc[2];
            goto move;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            vel = arg3 + 3;
move:
            arg3[0] += vel[0];
            arg3[1] += vel[1];
            arg3[2] += vel[2];
            pos = arg3;
            goto emit;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            pos = arg3;
emit:
            arg5[0] = pos[0] >> 16;
            arg5[1] = pos[1] >> 16;
            arg5[2] = pos[2] >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_80193FF0(arg4, (func_80193FF0_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_80193FF0(arg4, (func_80193FF0_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_80193FF0(arg4, (func_80193FF0_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_80194264(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_80194264_table depthTab;
    func_80194264_table animTab;
    u8 *entry;
    func_80194264_slot slot;
    s16 *vel;
    s16 *acc;
    u16 *rgb;
    u16 frame;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 animKey;
    s32 level;
    s32 value;
    s32 limit;
    s32 i;

    // the pose state is an s32 array, so the model's address in its first word is a number
    parts = (EffectPoseParts *)((u8 *)arg0[0] + ((EffectPoseModel *)arg0[0])->partsOffset);
    frames = parts->unk004;
    if (arg0[1] >= frames) {
        return 0;
    }
    offset = parts->offsets;
    slot.word = arg0 + 2;
    count = parts->count;
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)parts + *offset++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot.word = func_80194058(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_80194058(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_80194058(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);
        // the gotos let the arms share one body, as in func_80194058
        if (D_8019B3C8 != 0) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = slot.colour->unk0;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = slot.colour->unk8;
                acc = slot.colour->unk10;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = slot.colour->unk8;
ramp:
                rgb = slot.colour->unk0;
                level = rgb[0] + vel[0];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[0] = level;
                level = rgb[1] + vel[1];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[1] = level;
                level = rgb[2] + vel[2];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[2] = level;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = slot.colour->unk0;
emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_80193F88(arg0[1], (func_80193F88_arg1 *)(entry + *cursor++), slot.shalf);
            // the match needs slot walked here and in the arms below, indexing it gives other code
            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_80193F88(arg0[1], (func_80193F88_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_80193F88(arg0[1], (func_80193F88_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_8019B3C8 == 0) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {
                    // without limit the compiler loads the constant once, before the loop
                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);
            // read through the struct, the first key would be loaded too early for the match
            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_80193F88_END) {
                    // a break would test depthKey against the frame once more, which the original doesn't
                    goto noDepthKey;
                }
                depthTab.depth++;
                depthKey = depthTab.depth->unk0;
            }
            if (depthKey == arg0[1]) {
                depthTab.word = depthTab.depth->unk4;
                value = *depthTab.word++;
                *slot.word++ = value;
                part.depth = value >> 16;
                *slot.word++ = depthTab.word[0];
                *slot.word++ = depthTab.word[1];
            } else {
noDepthKey:
                part.depth = slot.depth->unk0 >> 16;
                slot.depth++;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (D_8019B3C8 == 0) {
                slot.anim->unk8 += slot.anim->unkC;
                slot.anim->unk4 += slot.anim->unk8;
                if (slot.anim->unk4 < 0) {
                    slot.anim->unk4 = 0;
                } else {
                    limit = ONE << 16;
                    if (slot.anim->unk4 > limit) {
                        slot.anim->unk4 = limit;
                    }
                }
            }
            animTab.word = (s32 *)(entry + *cursor++);
            animKey = *animTab.word; // not through the struct, as for depthKey
            while (animKey < arg0[1]) {
                if (animKey == FUNC_80193F88_END) {
                    goto noAnimKey;
                }
                animTab.anim++;
                animKey = animTab.anim->unk0;
            }
            if (animKey == arg0[1]) {
                animTab.half = animTab.anim->unk4;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameA = frame;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameB = frame;
                value = *animTab.word++;
                *slot.word++ = value;
                part.weight = value >> 16;
                *slot.word++ = animTab.word[0];
                *slot.word++ = animTab.word[1];
            } else {
noAnimKey:
                part.frameA = *slot.half++;
                part.frameB = *slot.half++;
                part.weight = *slot.word >> 16;
                slot.word += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (D_8019B3C8 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80194884(BattleEffectSlot *arg0, EffectMesh *arg1, func_80194884_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80194900(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80194930(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80194990(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_80194990_work *work = func_800B3698(sizeof(func_80194990_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    // The colour is copied as one word; storing it through unk1C.word doesn't match.
    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0; // clears unk28 to unk2B in one store
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;
    // the match needs arg2 unsigned and reused for the result, an s32 is returned from another register
    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80194990_work));
    return arg2;
}

static void func_80194A88(func_80194A88_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 groupCount;
    s32 vertexCount;

    // the match needs offset moved in its own statement, indexing mesh->parts gives other loads
    offset += arg0->unkC + 1;
    arg0->unk4 = (s16 *)((u8 *)mesh->parts + *offset);
    groupCount = *arg0->unk4++;
    // the match needs the loop to count down and to end on -1
    while (--groupCount != -1) {
        arg0->unk8 = &joints[*arg0->unk4++].mtx;
        vertexCount = *arg0->unk4++;
        // a vertex is three s16
        if (arg0->unkE < vertexCount) {
            arg0->unk4 += arg0->unkE * 3;
            return;
        }
        arg0->unkE -= vertexCount;
        arg0->unk4 += vertexCount * 3;
    }
}

static void func_80194B64(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3) {
    struct EffectAttachment *attachment;
    func_80194A88_arg0 *work = func_800B3698(sizeof(func_80194A88_arg0));

    attachment = &arg0->unk060;
    work->unkC = arg1;
    work->unkE = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    func_80194A88(work, attachment);
    SetRotMatrix(work->unk8);
    SetTransMatrix(work->unk8);
    gte_func_801A459C(work->unk4);
    gte_rt();
    gte_stsv(arg3);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80194A88_arg0));
}

void func_80194C58(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];
    // the first eight elements are copied two at a time, as words
    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

static void func_80194D10(s32 arg0, s32 arg1, MATRIX *arg2) {
    MATRIX rx;
    MATRIX ry;

    effectMatrixSetRotX(arg0, &rx);
    effectMatrixSetRotY(arg1, &ry);
    MulMatrix0(&ry, &rx, arg2);
}

static void func_80194D74(s32 arg0) {
    s32 i;

    // the match needs the loop to count down and to end on i != -1
    for (i = 3; i != -1; i--) {
        D_800EF738[i].unk001_1 = arg0;
    }
}

static void func_80194DB8(u32 *arg0) {
    POLY_F4 *prim = D_801B17FC;

    D_801B17FC = prim + 1;
    prim->x1 = prim->x3 = 320;
    prim->x2 = prim->x0 = 0;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 216;
    *(u32 *)&prim->r0 = *arg0; // r, g, b and code in one store
    setPolyF4(prim);
    setSemiTrans(prim, 1);
    addPrim(&D_800FA5E8->frontOT[3], prim);
}

static void func_80194E4C(u32 *arg0) {
    DR_TPAGE *tpage;
    POLY_F4 *prim;

    tpage = D_801B17FC;
    D_801B17FC = tpage + 1;
    setDrawTPage(tpage, 0, 1, getTPage(1, 1, 0, 0));
    addPrim(&D_800FA5E8->frontOT[3], tpage);

    prim = D_801B17FC;
    D_801B17FC = prim + 1;
    prim->x1 = prim->x3 = 320;
    prim->x2 = prim->x0 = 0;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 216;
    *(u32 *)&prim->r0 = *arg0; // r, g, b and code in one store
    setPolyF4(prim);
    setSemiTrans(prim, 1);
    addPrim(&D_800FA5E8->frontOT[3], prim);

    tpage = D_801B17FC;
    D_801B17FC = tpage + 1;
    setDrawTPage(tpage, 0, 1, getTPage(1, 2, 0, 0));
    addPrim(&D_800FA5E8->frontOT[3], tpage);
}

static s32 func_80194F7C(func_80194F7C_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    RotMatrix(&arg0->unk20, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->dispatch = D_801AF01C;
    prim->flags = 0;
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801B17FC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B17FC);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_8019B3C8 == 0) {
        arg0->unk20.vx += arg0->unk28;
        arg0->unk20.vy += arg0->unk29;
        arg0->unk20.vz += arg0->unk2A;
        arg0->unk18.vy += 10;
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk10.vz += arg0->unk18.vz;
        if (arg0->unk10.vy > 0) {
            arg0->unk10.vy = 0;
            arg0->unk18.vy = -arg0->unk18.vy;
        }
        return ++arg0->unkC > 29 ? 2 : 0;
    }
    return 0;
}

static s32 func_80195104(func_80195104_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x800, -0x200);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B17FC;
    prim->anim = &D_801B0B64;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_8019B3C8 == 0) {
        return ++arg0->unkC.pad > 7 ? 2 : 0;
    }
    return 0;
}

static void func_801951BC(func_80196344_arg1 *arg0, u32 *arg1, s32 arg2) {
    func_801951BC_tri *tri;
    func_801951BC_quad *quad;
    func_80196344_Unk4 *verts;
    POLY_FT3 *triPoly;
    POLY_FT4 *quadPoly;
    DR_TPAGE *mode;
    u32 *ot;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 depth0;
    s32 depth1;
    s32 depth2;
    s32 depth3;
    s32 min;
    s32 i;

    tri = (func_801951BC_tri *)arg0->unk0;
    triPoly = arg0->unk98;
    verts = arg0->unk4;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        DR_TWIN *twin;
        s32 shade;
        s32 green;

        arg0->unk1C[0] = verts[tri->unk0[0] & FUNC_801951BC_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->unk0[1] & FUNC_801951BC_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->unk0[2] & FUNC_801951BC_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) >= FUNC_801964F4_CLIP_DEPTH ||
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) != 0 ||
            (arg0->unk1C[0].unkA | arg0->unk1C[1].unkA | arg0->unk1C[2].unkA) == 0) {
            continue;
        }
        gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
        gte_nclip();
        gte_stopz(&arg0->unk4C);
        if (arg0->unk4C < 0) {
            continue;
        }
        depth0 = arg0->unk1C[0].unk4;
        depth1 = arg0->unk1C[1].unk4;
        depth2 = arg0->unk1C[2].unk4;
        gte_ldsz3(depth0, depth1, depth2);
        gte_avsz3();
        twin = arg0->unk9C++;
        *twin = arg0->unk74;
        gte_stotz(&arg0->unk54);
        ot = &arg1[arg0->unk54 >> arg2];
        addPrim(ot, twin);
        triPoly->tag = 7 << 24;
        *(s32 *)&triPoly->r0 = *(s32 *)&arg0->unk5C | 0x26000000;
        *(s32 *)&triPoly->x0 = *(s32 *)&arg0->unk1C[0].unk0;
        *(s32 *)&triPoly->x1 = *(s32 *)&arg0->unk1C[1].unk0;
        *(s32 *)&triPoly->x2 = *(s32 *)&arg0->unk1C[2].unk0;
        min = u0 = arg0->unk1C[0].unk7;
        u1 = arg0->unk1C[1].unk7;
        if (u1 < min) {
            min = u1;
        }
        u2 = arg0->unk1C[2].unk7;
        if (u2 < min) {
            min = u2;
        }
        if (((u0 - min) | (u1 - min) | (u2 - min)) > 128) {
            u0 = (u0 - 128) & 0xFF;
            u1 = (u1 - 128) & 0xFF;
            u2 = (u2 - 128) & 0xFF;
        }
        u0 += arg0->unk68;
        u1 += arg0->unk68;
        u2 += arg0->unk68;
        if ((u0 | u1 | u2) > 255) {
            triPoly->u0 = u0 - arg0->unk6C;
            triPoly->u1 = u1 - arg0->unk6C;
            triPoly->u2 = u2 - arg0->unk6C;
        } else {
            triPoly->u0 = u0;
            triPoly->u1 = u1;
            triPoly->u2 = u2;
        }
        v0 = min = arg0->unk1C[0].unk8;
        v1 = arg0->unk1C[1].unk8;
        if (v1 < min) {
            min = v1;
        }
        v2 = arg0->unk1C[2].unk8;
        if (v2 < min) {
            min = v2;
        }
        if (((v0 - min) | (v1 - min) | (v2 - min)) > 128) {
            v0 = (v0 - 128) & 0xFF;
            v1 = (v1 - 128) & 0xFF;
            v2 = (v2 - 128) & 0xFF;
        }
        v0 += arg0->unk64;
        v1 += arg0->unk64;
        v2 += arg0->unk64;
        if ((v0 | v1 | v2) > 255) {
            triPoly->v0 = v0 - arg0->unk70;
            triPoly->v1 = v1 - arg0->unk70;
            triPoly->v2 = v2 - arg0->unk70;
        } else {
            triPoly->v0 = v0;
            triPoly->v1 = v1;
            triPoly->v2 = v2;
        }
        triPoly->clut = arg0->unk60;
        triPoly->tpage = arg0->unk62;
        addPrim(ot, triPoly);
        triPoly++;
        twin = arg0->unk9C++;
        *twin = arg0->unk80;
        addPrim(ot, twin);
        if ((arg0->unk1C[0].unkA & arg0->unk1C[1].unkA & arg0->unk1C[2].unkA) == ONE) {
            POLY_FT3 *flat = (POLY_FT3 *)arg0->unk9C;

            arg0->unk9C = (DR_TWIN *)(flat + 1);
            flat->tag = 7 << 24;
            *(s32 *)&flat->r0 = arg0->unk14 | 0x24000000;
            *(s32 *)&flat->x0 = *(s32 *)&arg0->unk1C[0].unk0;
            *(s32 *)&flat->x1 = *(s32 *)&arg0->unk1C[1].unk0;
            *(s32 *)&flat->x2 = *(s32 *)&arg0->unk1C[2].unk0;
            *(s32 *)&flat->u0 = tri->unk8;
            *(s32 *)&flat->u1 = tri->unkC;
            *(u16 *)&flat->u2 = tri->unk6;
            addPrim(ot, flat);
        } else {
            POLY_GT3 *shaded = (POLY_GT3 *)arg0->unk9C;
            POLY_G3 *fog = (POLY_G3 *)(shaded + 1);

            arg0->unk9C = (DR_TWIN *)(fog + 1);
            shaded->tag = 9 << 24;
            fog->tag = 6 << 24;
            *(s32 *)&shaded->r0 = 0x36000000;
            *(s32 *)&fog->x0 = *(s32 *)&shaded->x0 = *(s32 *)&arg0->unk1C[0].unk0;
            *(s32 *)&fog->x1 = *(s32 *)&shaded->x1 = *(s32 *)&arg0->unk1C[1].unk0;
            *(s32 *)&fog->x2 = *(s32 *)&shaded->x2 = *(s32 *)&arg0->unk1C[2].unk0;
            *(s32 *)&shaded->u0 = tri->unk8;
            *(s32 *)&shaded->u1 = tri->unkC;
            *(u16 *)&shaded->u2 = tri->unk6;
            gte_lddp(arg0->unk1C[0].unkA);
            gte_ldcv(&arg0->unk14);
            gte_gpf1();
            gte_stcv(&shaded->r0);
            // Each corner's colour is scaled from the one before it, not from unk14.
            gte_lddp(arg0->unk1C[1].unkA);
            gte_gpf1();
            gte_stcv(&shaded->r1);
            gte_lddp(arg0->unk1C[2].unkA);
            gte_gpf1();
            gte_stcv(&shaded->r2);
            addPrim(ot, shaded);
            shade = arg0->unk1C[0].unkA >> 5;
            // the match needs the code byte added to green on its own, inside this expression
            *(s32 *)&fog->r0 = (shade << 16) + (green = (shade << 8) + 0x32000000) + shade;
            shade = arg0->unk1C[1].unkA >> 5;
            *(s32 *)&fog->r1 = (shade << 16) + (shade << 8) + shade;
            shade = arg0->unk1C[2].unkA >> 5;
            *(s32 *)&fog->r2 = (shade << 16) + (shade << 8) + shade;
            addPrim(ot, fog);
            mode = (DR_TPAGE *)arg0->unk9C;
            arg0->unk9C = (DR_TWIN *)(mode + 1);
            setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, mode);
        }
    }
    // The quads follow the triangles, in the mesh and among the primitives.
    quad = (func_801951BC_quad *)tri;
    quadPoly = (POLY_FT4 *)triPoly;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        DR_TWIN *twin;
        s32 shade;
        s32 green;

        arg0->unk1C[0] = verts[quad->unk0[0] & FUNC_801951BC_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->unk0[1] & FUNC_801951BC_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->unk0[2] & FUNC_801951BC_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->unk0[3] & FUNC_801951BC_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) >= FUNC_801964F4_CLIP_DEPTH ||
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) != 0 ||
            (arg0->unk1C[0].unkA | arg0->unk1C[1].unkA | arg0->unk1C[2].unkA | arg0->unk1C[3].unkA) == 0) {
            continue;
        }
        gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
        gte_nclip();
        gte_stopz(&arg0->unk4C);
        if (arg0->unk4C < 0) {
            continue;
        }
        depth0 = arg0->unk1C[0].unk4;
        depth1 = arg0->unk1C[1].unk4;
        depth2 = arg0->unk1C[2].unk4;
        depth3 = arg0->unk1C[3].unk4;
        gte_ldsz4(depth0, depth1, depth2, depth3);
        gte_avsz4();
        twin = arg0->unk9C;
        *twin = arg0->unk74;
        gte_stotz(&arg0->unk54);
        ot = &arg1[arg0->unk54 >> arg2];
        addPrim(ot, twin);
        arg0->unk9C++;
        quadPoly->tag = 9 << 24;
        *(s32 *)&quadPoly->r0 = *(s32 *)&arg0->unk5C | 0x2E000000;
        *(s32 *)&quadPoly->x0 = *(s32 *)&arg0->unk1C[0].unk0;
        *(s32 *)&quadPoly->x1 = *(s32 *)&arg0->unk1C[1].unk0;
        *(s32 *)&quadPoly->x2 = *(s32 *)&arg0->unk1C[2].unk0;
        *(s32 *)&quadPoly->x3 = *(s32 *)&arg0->unk1C[3].unk0;
        min = u0 = arg0->unk1C[0].unk7;
        u1 = arg0->unk1C[1].unk7;
        if (u1 < min) {
            min = u1;
        }
        u2 = arg0->unk1C[2].unk7;
        if (u2 < min) {
            min = u2;
        }
        u3 = arg0->unk1C[3].unk7;
        if (u3 < min) {
            min = u3;
        }
        if (((u0 - min) | (u1 - min) | (u2 - min) | (u3 - min)) > 128) {
            u0 = (u0 - 128) & 0xFF;
            u1 = (u1 - 128) & 0xFF;
            u2 = (u2 - 128) & 0xFF;
            u3 = (u3 - 128) & 0xFF;
        }
        u0 += arg0->unk68;
        u1 += arg0->unk68;
        u2 += arg0->unk68;
        u3 += arg0->unk68;
        if ((u0 | u1 | u2 | u3) > 255) {
            quadPoly->u0 = u0 - arg0->unk6C;
            quadPoly->u1 = u1 - arg0->unk6C;
            quadPoly->u2 = u2 - arg0->unk6C;
            quadPoly->u3 = u3 - arg0->unk6C;
        } else {
            quadPoly->u0 = u0;
            quadPoly->u1 = u1;
            quadPoly->u2 = u2;
            quadPoly->u3 = u3;
        }
        v0 = min = arg0->unk1C[0].unk8;
        v1 = arg0->unk1C[1].unk8;
        if (v1 < min) {
            min = v1;
        }
        v2 = arg0->unk1C[2].unk8;
        if (v2 < min) {
            min = v2;
        }
        v3 = arg0->unk1C[3].unk8;
        if (v3 < min) {
            min = v3;
        }
        if (((v0 - min) | (v1 - min) | (v2 - min) | (v3 - min)) > 128) {
            v0 = (v0 - 128) & 0xFF;
            v1 = (v1 - 128) & 0xFF;
            v2 = (v2 - 128) & 0xFF;
            v3 = (v3 - 128) & 0xFF;
        }
        v0 += arg0->unk64;
        v1 += arg0->unk64;
        v2 += arg0->unk64;
        v3 += arg0->unk64;
        if ((v0 | v1 | v2 | v3) > 255) {
            quadPoly->v0 = v0 - arg0->unk70;
            quadPoly->v1 = v1 - arg0->unk70;
            quadPoly->v2 = v2 - arg0->unk70;
            quadPoly->v3 = v3 - arg0->unk70;
        } else {
            quadPoly->v0 = v0;
            quadPoly->v1 = v1;
            quadPoly->v2 = v2;
            quadPoly->v3 = v3;
        }
        quadPoly->clut = arg0->unk60;
        quadPoly->tpage = arg0->unk62;
        addPrim(ot, quadPoly);
        quadPoly++;
        twin = arg0->unk9C;
        *twin = arg0->unk80;
        addPrim(ot, twin);
        arg0->unk9C++;
        if ((arg0->unk1C[0].unkA & arg0->unk1C[1].unkA & arg0->unk1C[2].unkA & arg0->unk1C[3].unkA) == ONE) {
            POLY_FT4 *flat = (POLY_FT4 *)arg0->unk9C;

            arg0->unk9C = (DR_TWIN *)(flat + 1);
            flat->tag = 9 << 24;
            *(s32 *)&flat->r0 = arg0->unk14 | 0x2C000000;
            *(s32 *)&flat->x0 = *(s32 *)&arg0->unk1C[0].unk0;
            *(s32 *)&flat->x1 = *(s32 *)&arg0->unk1C[1].unk0;
            *(s32 *)&flat->x2 = *(s32 *)&arg0->unk1C[2].unk0;
            *(s32 *)&flat->x3 = *(s32 *)&arg0->unk1C[3].unk0;
            *(s32 *)&flat->u0 = quad->unk8;
            *(s32 *)&flat->u1 = quad->unkC;
            *(u16 *)&flat->u2 = quad->unk10;
            *(u16 *)&flat->u3 = quad->unk12;
            addPrim(ot, flat);
        } else {
            POLY_GT4 *shaded = (POLY_GT4 *)arg0->unk9C;
            POLY_G4 *fog = (POLY_G4 *)(shaded + 1);

            arg0->unk9C = (DR_TWIN *)(fog + 1);
            shaded->tag = 12 << 24;
            fog->tag = 8 << 24;
            *(s32 *)&shaded->r0 = 0x3E000000;
            *(s32 *)&fog->x0 = *(s32 *)&shaded->x0 = *(s32 *)&arg0->unk1C[0].unk0;
            *(s32 *)&fog->x1 = *(s32 *)&shaded->x1 = *(s32 *)&arg0->unk1C[1].unk0;
            *(s32 *)&fog->x2 = *(s32 *)&shaded->x2 = *(s32 *)&arg0->unk1C[2].unk0;
            *(s32 *)&fog->x3 = *(s32 *)&shaded->x3 = *(s32 *)&arg0->unk1C[3].unk0;
            *(s32 *)&shaded->u0 = quad->unk8;
            *(s32 *)&shaded->u1 = quad->unkC;
            *(u16 *)&shaded->u2 = quad->unk10;
            *(u16 *)&shaded->u3 = quad->unk12;
            gte_lddp(arg0->unk1C[0].unkA);
            gte_ldcv(&arg0->unk14);
            gte_gpf1();
            gte_stcv(&shaded->r0);
            // Each corner's colour is scaled from the one before it, not from unk14.
            gte_lddp(arg0->unk1C[1].unkA);
            gte_gpf1();
            gte_stcv(&shaded->r1);
            gte_lddp(arg0->unk1C[2].unkA);
            gte_gpf1();
            gte_stcv(&shaded->r2);
            gte_lddp(arg0->unk1C[3].unkA);
            gte_gpf1();
            gte_stcv(&shaded->r3);
            gte_stotz(&arg0->unk54);
            ot = &arg1[arg0->unk54 >> arg2];
            addPrim(ot, shaded);
            shade = arg0->unk1C[0].unkA >> 5;
            // the match needs the code byte added to green on its own, inside this expression
            *(s32 *)&fog->r0 = (shade << 16) + (green = (shade << 8) + 0x3A000000) + shade;
            shade = arg0->unk1C[1].unkA >> 5;
            *(s32 *)&fog->r1 = (shade << 16) + (shade << 8) + shade;
            shade = arg0->unk1C[2].unkA >> 5;
            *(s32 *)&fog->r2 = (shade << 16) + (shade << 8) + shade;
            shade = arg0->unk1C[3].unkA >> 5;
            *(s32 *)&fog->r3 = (shade << 16) + (shade << 8) + shade;
            addPrim(ot, fog);
            mode = (DR_TPAGE *)arg0->unk9C;
            arg0->unk9C = (DR_TWIN *)(mode + 1);
            setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, mode);
        }
    }
    arg0->unk98 = (POLY_FT3 *)quadPoly;
}

static void func_80196344(EffectMesh *arg0, func_80196344_arg1 *arg1, u32 *arg2, s32 arg3) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s32 n;
    s32 i;
    s32 j;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        arg1->unk90 = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk18 & (1 << i)) {
            arg1->unk94 = arg1->unk4;
            n = *arg1->unk90++;
            for (j = 0; j < n; j++) {
                mtx = &joints[*arg1->unk90++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801964F4(arg1);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            arg1->unk90 = (s16 *)(((u32)arg1->unk90 + 3) & ~3);
            arg1->unk8 = *arg1->unk90++;
            arg1->unkA = *arg1->unk90;
            arg1->unk90 += 5;
            arg1->unk0 = arg1->unk90;
            func_801951BC(arg1, arg2, arg3);
        }
    }
}

#ifdef NON_MATCHING
void func_801964F4(func_80196344_arg1 *arg0) {
    SVECTOR rotated;
    func_80196344_Unk4 *out = &arg0->unk1C[0];
    func_80196344_Unk4 *vert;
    s16 *cursor;
    s32 count;
    s32 weight;
    s32 i;

    cursor = arg0->unk90;
    vert = arg0->unk94;
    count = *cursor++;
    for (i = 0; i < count; i++, cursor += 3, vert++) {
        gte_func_801A459C(cursor);
        gte_rt();
        gte_stsv(&vert->unk0);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vert = arg0->unk94;
    for (i = 0; i < count; i++, vert++) {
        gte_ldv0(vert);
        gte_rtps();
        weight = (vert->unk2 - arg0->unk8C) * 8 + ONE / 2;
        if (weight < 0) {
            weight = 0;
        } else if (weight > ONE) {
            weight = ONE;
        }
        gte_stsxy(&out->unk0);
        // The depth is stored as a word, which also clears the flags in unk6 and the byte after them.
        gte_stszotz(&out->unk4);
        if (out->unk4 <= 0) {
            vert->unk6 = FUNC_801964F4_CLIP_DEPTH;
            continue;
        }
        out->unkA = weight;
        if (out->unk0 < arg0->unkC) {
            out->unk6 |= FUNC_801964F4_CLIP_LEFT;
        } else if (out->unk0 >= arg0->unk10) {
            out->unk6 |= FUNC_801964F4_CLIP_RIGHT;
        }
        if (out->unk2 < arg0->unkE) {
            out->unk6 |= FUNC_801964F4_CLIP_TOP;
        } else if (out->unk2 >= arg0->unk12) {
            out->unk6 |= FUNC_801964F4_CLIP_BOTTOM;
        }
        gte_stsv(&rotated);
        out->unk7 = rotated.vx >> 3;
        out->unk8 = rotated.vy >> 3;
        *vert = *out;
    }
    arg0->unk90 = cursor;
    arg0->unk94 = vert;
}
#else
INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116_30F0", func_801964F4);
#endif

static void func_80196744(BattleEffectSlot *arg0, s32 arg1, RECT *arg2, s32 arg3, s32 arg4, s32 arg5, CVECTOR *arg6) {
    RECT window0;
    RECT window1;
    struct EffectAttachment *attachment;
    func_80196744_work *work = func_800B3698(sizeof(func_80196744_work));

    attachment = &arg0->unk060;
    work->unk20.unk8C = arg1;
    func_800BD1B4(attachment, &arg0->mtx);
    // unk8D0 is a shared buffer, other functions fill it with other records
    work->unk20.unk4 = (func_80196344_Unk4 *)D_801B3648->unk8D0;
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    window0.x = window0.y = 0;
    window0.w = window0.h = 256;
    setTexWindow(&work->unk20.unk74, &window0);
    window1.x = 0;
    window1.y = 128;
    window1.w = window1.h = 128;
    setTexWindow(&work->unk20.unk80, &window1);
    work->unk20.unk68 = arg4 & 0x7F;
    work->unk20.unk64 = arg5 & 0x7F;
    work->unk20.unk6C = work->unk20.unk70 = 128;
    work->unk20.unk62 = getTPage(1, 1, arg2->x, arg2->y);
    work->unk20.unk60 = arg3;
    work->unk20.unk5C = *arg6;
    work->unk20.unk98 = (POLY_FT3 *)D_800FA5F0; // D_800FA5F0 holds the address as a word
    work->unk20.unk9C = D_801B17FC;
    func_80196344(attachment->mesh, &work->unk20, D_800FA5E8->ot, 0);
    D_800FA5F0 = (s32)work->unk20.unk98;
    D_801B17FC = work->unk20.unk9C;
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80196744_work));
}

static void func_801969AC(void) {
    D_801B3648_Entry *entry = D_801B3648->unk40200;
    s32 i;

    // the match needs the loop to count down and to end on i != 0
    for (i = D_801B3648_UNK40200_COUNT; i != 0; i--, entry++) {
        entry->unk0 = -1;
    }
    D_801B3648->unk43A00 = NULL;
}

static D_801B3648_Entry *func_801969F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_801B3648_Entry *entry;
    s32 i;

    if (D_801B3648->unk43A00 != NULL) {
        entry = D_801B3648->unk43A00;
        D_801B3648->unk43A00 = NULL;
    } else {
        entry = D_801B3648->unk40200;
        // the match needs i to count down, and the test for -1 inside a while (1)
        i = D_801B3648_UNK40200_COUNT;
        while (1) {
            if (entry->unk0 == -1) {
                break;
            }
            entry++;
            i--;
            if (i == 0) {
                return NULL;
            }
        }
    }
    entry->unk0 = arg0;
    entry->unk2 = arg1;
    entry->unk14 = arg2;
    entry->unk16 = arg3;
    entry->unk18 = NULL;
    return entry;
}

static void func_80196A6C(D_801B3648_Entry *arg0, D_801B3648_Entry *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk8 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk8 < 0) {
            return;
        }
        y = arg1->unk4.vx - arg0->unk4.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801B3670_SIZE - 1) {
            absDx = D_801B3670_SIZE - 1;
        }
        x = arg0->unk4.vy - arg1->unk4.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801B3670_SIZE - 1) {
            absDy = D_801B3670_SIZE - 1;
        }
        length = D_801B3670[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk8 = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk2 * 32 / (arg0->unk8 + 1024);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unkC.vx = arg0->unk4.vx + x;
    arg0->unk4.vx -= x;
    arg0->unkC.vy = arg0->unk4.vy + y;
    arg0->unk4.vy -= y;
}

static void func_80196C80(D_801B3648_Entry *arg0, s32 arg1) {
    DVECTOR dir;
    D_801B3648_Entry *entry;
    D_801B3648_Entry *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg0;
    do {
        gte_ldv0(&D_8019B3D4[entry->unk0]);
        gte_rtps();
        gte_stsxy(&entry->unk4);
        gte_stszotz(&entry->unk8); // stores a whole word, so padA is written too
        entry = entry->unk18;
    } while (entry != NULL);

    entry = arg0;
    func_80196A6C(entry, entry->unk18, NULL, &dir);
    entry = entry->unk18;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg1 - 3; i != -1; i--) {
        func_80196A6C(entry, entry->unk18, &dir, &dir);
        entry = entry->unk18;
    }
    func_80196A6C(entry, NULL, &dir, NULL);

    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk18;
        if (entry->unk8 > 0 && next->unk8 > 0) {
            prim = D_801B17FC;
            D_801B17FC = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk4;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unkC;
            *(u32 *)&prim->u0 = (getClut(320, 250) << 16) | (192 << 8) | 8;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 384, 256) << 16) | (192 << 8) | 56;
            // the match needs these two signed, u16 loads the constants with another instruction
            *(s16 *)&prim->u2 = (192 << 8) | 8;
            *(s16 *)&prim->u3 = (192 << 8) | 56;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk4;
            *(s32 *)&prim->x3 = *(s32 *)&next->unkC;
            color = entry->unk14 >> 4;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = (color << 16) | (color << 8) | color;
            color = next->unk14 >> 4;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = (color << 16) | (color << 8) | color;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unk8 + next->unk8) >> 3];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

s32 func_80196ED4(func_80196ED4_arg0 *arg0) {
    D_801B3648_Entry *entry;
    s32 index;
    s16 value;
    s32 i;

    if (D_8019B3C8 == 0) {
        // the match needs i to count down
        for (i = 4; i != 0; i--) {
            if (arg0->unk14 != NULL) {
                while (1) {
                    // the match needs the s16 local, reading straight into index gives another load
                    value = *arg0->unk14++;
                    index = value;
                    if (index >= 0) {
                        break;
                    }
                    func_8019715C(arg0->unk14, arg0->unkE);
                    arg0->unk14 -= index + 1;
                }
                value = *arg0->unk14;
                if (value < 0) {
                    value = arg0->unk14[-value];
                }
                if (value == FUNC_80196ED4_UNK14_7FFF) {
                    if (arg0->unkC < 4) {
                        goto release; // the match needs one copy of the release code
                    }
                    arg0->unk14 = NULL;
                }
                entry = func_801969F0(index, arg0->unkE + ((func_80197788() * arg0->unkE) >> 15), arg0->unk10, arg0->unk12);
                if (entry == NULL) {
                release:
                    entry = arg0->unk18;
                    D_801B3648->unk43A00 = entry;
                    do {
                        entry->unk0 = -1;
                        entry = entry->unk18;
                    } while (entry != NULL);
                    return 2;
                }
                arg0->unk1C->unk18 = entry;
                arg0->unk1C = entry;
                arg0->unkC++;
            }
        }
        entry = arg0->unk18;
        do {
            if (entry->unk14 > 0) {
                entry->unk14 += entry->unk16;
                if (entry->unk14 <= 0) {
                    entry->unk14 = 0;
                }
            }
            entry = entry->unk18;
        } while (entry != NULL);
    }
    if (arg0->unkC >= 2) {
        func_80196C80(arg0->unk18, arg0->unkC);
    }
    if (D_8019B3C8 == 0) {
    loop: // the match needs a goto, a while or do loop moves the constants out of the loop
        entry = arg0->unk18;
        if (entry->unk14 > 32) {
            return 0;
        }
        if (entry->unk18->unk14 > 32) {
            return 0;
        }
        D_801B3648->unk43A00 = entry;
        entry->unk0 = -1;
        arg0->unk18 = entry->unk18;
        arg0->unkC--;
        if (arg0->unkC >= 2) {
            goto loop;
        }
        return 2;
    }
    return 0;
}

static void func_8019715C(s16 *arg0, s32 arg1) {
    func_80196ED4_arg0 *task;
    D_801B3648_Entry *entry;
    s16 index;
    s16 brightness;
    s16 step;

    brightness = (func_80197788() & 0x3FF) + (func_80197788() & 0x1FF) + 0x100;
    step = -(brightness >> 3);
    index = *arg0++; // the match needs this local, passing *arg0++ directly gives another load
    entry = func_801969F0(index, arg1, brightness, step);
    if (entry != NULL) {
        task = func_800B2A84(&D_801B1798, func_80196ED4);
        if (task != NULL) {
            // the fill clears everything after the node, as whole words
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk18 = task->unk1C = entry;
            task->unk10 = brightness;
            task->unk12 = step;
            task->unk14 = arg0;
            task->unkE = arg1;
            task->unkC = 1;
        }
    }
}

static void func_80197248(s16 *arg0, s32 arg1) {
    func_8019715C(&arg0[arg0[arg1 + 1]], 0x104);
}

static void func_8019727C(void) {
    D_801B3648_Unk3C9FC *entry = D_801B3648->unk3C9FC;
    s32 i;

    // the match needs the loop to count down and to end on i != 0
    for (i = D_801B3648_UNK3C9FC_COUNT; i != 0; i--, entry++) {
        entry->unk0.pad = -1;
    }
    D_801B3648->unk3F1FC = NULL;
}

static void func_801972C4(D_801B3648_Unk3C9FC *arg0, D_801B3648_Unk3C9FC *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk14 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk14 < 0) {
            return;
        }
        y = arg1->unk10.vx - arg0->unk10.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801B3670_SIZE - 1) {
            absDx = D_801B3670_SIZE - 1;
        }
        x = arg0->unk10.vy - arg1->unk10.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801B3670_SIZE - 1) {
            absDy = D_801B3670_SIZE - 1;
        }
        length = D_801B3670[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk14 = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk0.pad * 32 / (arg0->unk14 + 512);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk18.vx = arg0->unk10.vx + x;
    arg0->unk10.vx -= x;
    arg0->unk18.vy = arg0->unk10.vy + y;
    arg0->unk10.vy -= y;
}

static void func_801974D8(D_801B3648_Unk3C9FC *arg0, s32 arg1) {
    DVECTOR dir;
    D_801B3648_Unk3C9FC *entry;
    D_801B3648_Unk3C9FC *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg0;
    func_801972C4(entry, entry->unk24, NULL, &dir);
    entry = entry->unk24;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg1 - 3; i != -1; i--) {
        func_801972C4(entry, entry->unk24, &dir, &dir);
        entry = entry->unk24;
    }
    func_801972C4(entry, NULL, &dir, NULL);

    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            prim = D_801B17FC;
            D_801B17FC = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk18;
            *(u32 *)&prim->u0 = (getClut(320, 250) << 16) | (192 << 8) | 8;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 384, 256) << 16) | (192 << 8) | 56;
            // the match needs these two signed, u16 loads the constants with another instruction
            *(s16 *)&prim->u2 = (192 << 8) | 8;
            *(s16 *)&prim->u3 = (192 << 8) | 56;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk10;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk18;
            color = entry->unk20 >> 4;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = (color << 16) | (color << 8) | color;
            color = next->unk20 >> 4;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = (color << 16) | (color << 8) | color;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unk14 + next->unk14) >> 3];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

static D_801B3648_Unk3C9FC *func_801976D4(SVECTOR *arg0, s32 arg1) {
    D_801B3648_Unk3C9FC *entry;
    s32 i;

    if (D_801B3648->unk3F1FC != NULL) {
        entry = D_801B3648->unk3F1FC;
        D_801B3648->unk3F1FC = NULL;
    } else {
        entry = D_801B3648->unk3C9FC;
        // the match needs i to count down, and the test for -1 inside a while (1)
        i = D_801B3648_UNK3C9FC_COUNT;
        while (1) {
            if (entry->unk0.pad == -1) {
                break;
            }
            entry++;
            i--;
            if (i == 0) {
                return NULL;
            }
        }
    }
    entry->unk0 = *arg0;
    entry->unk0.pad = arg1;
    entry->unk8.pad = 2;
    entry->unk20 = 0x200;
    entry->unk22 = 0x300;
    entry->unk24 = NULL;
    return entry;
}

static s32 func_80197788(void) {
    // written as * 125, the compiler picks other shifts and adds
    D_801B182C = (D_801B182C * 128 - D_801B182C - D_801B182C - D_801B182C + 14) & 0x7FFF;
    return D_801B182C;
}

static s32 func_801977B4(func_801977B4_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR target;
    SVECTOR dir;
    D_801B3648_Unk3C9FC *entry;
    D_801B3648_Unk3C9FC *branch;
    func_80195104_arg0 *task;
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 j;

    if (D_8019B3C8 == 0) {
        // the match needs both counted loops to count down
        for (i = 8; i != 0; i--) {
            if (arg0->unk18.pad >= ONE) {
                continue;
            }
            arg0->unk18.pad += arg0->unk20.pad;
            arg0->unk18.vx += arg0->unk28.vx;
            arg0->unk18.vy += arg0->unk28.vy;
            arg0->unk18.vz += arg0->unk28.vz;
            arg0->unk28.vx += (func_80197788() & 0x7F) - 64;
            arg0->unk28.vy += (func_80197788() & 0x7F) - 64;
            arg0->unk28.vz += (func_80197788() & 0x7F) - 64;
            if (func_80197788() < 0x1000) {
                arg0->unk18.vx += (func_80197788() & 0x1FF) - 256;
                arg0->unk18.vy += (func_80197788() & 0x1FF) - 256;
                arg0->unk18.vz += (func_80197788() & 0x1FF) - 256;
            }
            if (arg0->unk18.pad >= ONE) {
                arg0->unk18.pad = ONE;
                pos = arg0->unk20;
                if (arg0->unk3A != 0 && D_801B3648->unk28E50 != 0) {
                    task = func_800B2A84(&D_801B1788, func_80195104);
                    if (task != NULL) {
                        task->unkC = pos;
                        task->unkC.pad = 0;
                    }
                    if (arg0->unk3A == 1) {
                        j = 3;
                        do {
                            j--;
                            target.vx = pos.vx + (func_80197788() & 0x7FF) - 1024;
                            target.vy = pos.vy - (func_80197788() & 0x3FF) - 2048;
                            target.vz = pos.vz + (func_80197788() & 0x7FF) - 1024;
                            dir.vx = (func_80197788() & 0x7F) - 64;
                            dir.vy = -(func_80197788() & 0x3F) - 64;
                            dir.vz = (func_80197788() & 0x7F) - 64;
                            func_80197FD0(&dir, &pos, &target, NULL, 0, 0, 256, 250, 0, 0);
                        } while (j != 0);
                    }
                }
            } else {
                gte_lddp(ONE - arg0->unk18.pad);
                gte_ldsv(&arg0->unk18);
                gte_gpf1();
                gte_lddp(arg0->unk18.pad);
                gte_ldsv(&arg0->unk20);
                gte_gpl1();
                gte_stsv(&pos);
            }
            entry = func_801976D4(&pos, arg0->unk38);
            if (entry == NULL) {
                arg0->unk18.pad = ONE;
                continue;
            }
            arg0->unk14->unk24 = entry;
            arg0->unk14 = entry;
            gte_lddp(D_801B77F0[(arg0->unk18.pad >> 1) & 0xFFF]);
            gte_ldsv(&arg0->unk30);
            gte_gpf1();
            arg0->unkE++;
            gte_stsv(&entry->unk8);
            if (arg0->unk18.pad < 0xC00 && func_80197788() < arg0->unk28.pad * 0x2000) {
                // the match needs a copy of each part of pos, the brackets around + 512, and dir set in both arms
                if (arg0->unk3A == 0) {
                    x = pos.vx;
                    target.vx = func_80197788() > 0x4000 ? x - ((func_80197788() & 0x1FF) + 512) : x + ((func_80197788() & 0x1FF) + 512);
                    y = pos.vy;
                    target.vy = func_80197788() > 0x4000 ? y - ((func_80197788() & 0x1FF) + 512) : y + ((func_80197788() & 0x1FF) + 512);
                    z = pos.vz;
                    target.vz = func_80197788() > 0x4000 ? z - ((func_80197788() & 0x1FF) + 512) : z + ((func_80197788() & 0x1FF) + 512);
                    dir.vx = arg0->unk28.vx + (func_80197788() & 0x1FF) - 256;
                    dir.vy = arg0->unk28.vy + (func_80197788() & 0x1FF) - 256;
                    dir.vz = arg0->unk28.vz + (func_80197788() & 0x1FF) - 256;
                } else {
                    target.vx = arg0->unk20.vx + (func_80197788() & 0xFFF) - 2048;
                    target.vy = arg0->unk20.vy - (func_80197788() & 0x7FF) - 256;
                    target.vz = arg0->unk20.vz - (func_80197788() & 0x1FF) - 256;
                    dir.vx = arg0->unk28.vx + (func_80197788() & 0x1FF) - 256;
                    dir.vy = arg0->unk28.vy + (func_80197788() & 0x1FF) - 256;
                    dir.vz = arg0->unk28.vz + (func_80197788() & 0x1FF) - 256;
                }
                branch = func_80197FD0(&dir, &pos, &target, &arg0->unk30, -1, arg0->unk18.pad, 512, arg0->unk38 >> 1, arg0->unk3A == 1 ? 2 : 0, 0);
                if (branch != NULL) {
                    branch->unk8 = entry->unk8;
                }
                arg0->unk28.pad--;
            }
        }
        entry = arg0->unk10;
        do {
            if (entry->unk20 > 0) {
                entry->unk20 += entry->unk22;
                if (entry->unk20 <= 0) {
                    entry->unk20 = 0;
                } else if (entry->unk8.pad == 0 || entry->unk22 > 0) {
                    if (entry->unk22 >= -383) {
                        entry->unk22 -= 320;
                    }
                } else {
                    entry->unk8.pad--;
                }
            }
            entry = entry->unk24;
        } while (entry != NULL);
    }
    entry = arg0->unk10;
    do {
        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&entry->unk10);
        gte_stszotz(&entry->unk14); // stores a whole word, so pad16 is written too
        entry = entry->unk24;
    } while (entry != NULL);
    if (arg0->unkE >= 2) {
        func_801974D8(arg0->unk10, arg0->unkE);
    }
    if (D_8019B3C8 == 0) {
        entry = arg0->unk10;
        do {
            entry->unk0.vx += entry->unk8.vx;
            entry->unk0.vy += entry->unk8.vy;
            entry->unk0.vz += entry->unk8.vz;
            entry = entry->unk24;
        } while (entry != NULL);
    loop: // the match needs a goto, a while or do loop moves the constants out of the loop
        entry = arg0->unk10;
        if (entry->unk20 != 0) {
            return 0;
        }
        if (PSX_NULLABLE(entry->unk24)->unk20 != 0) {
            return 0;
        }
        D_801B3648->unk3F1FC = entry;
        entry->unk0.pad = -1;
        arg0->unk10 = entry->unk24;
        arg0->unkE--;
        if (arg0->unkE >= 2) {
            goto loop;
        }
        return 2;
    }
    return 0;
}

static D_801B3648_Unk3C9FC *func_80197FD0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    D_801B3648_Unk3C9FC *entry;
    func_801977B4_arg0 *task;

    entry = func_801976D4(arg1, arg7);
    if (entry != NULL) {
        task = func_800B2A84(&D_801B17A8, func_801977B4);
        if (task != NULL) {
            task->unkC = 0;
            task->unk18 = *arg1;
            task->unk20 = *arg2;
            task->unk28 = *arg0;
            task->unk18.pad = arg5;
            task->unk20.pad = arg6;
            task->unk28.pad = arg9;
            task->unk10 = task->unk14 = entry;
            task->unkE = 1;
            if (arg3 == NULL) {
                entry->unk8.vx = entry->unk8.vy = entry->unk8.vz = 0;
                task->unk30.vx = (func_80197788() & 0xFF) - 128;
                task->unk30.vy = (func_80197788() & 0xFF) - 128;
                task->unk30.vz = (func_80197788() & 0xFF) - 128;
            } else {
                task->unk30 = *arg3;
            }
            task->unk30.pad = arg4;
            task->unk38 = arg7;
            task->unk3A = arg8;
            return entry;
        }
        entry->unk0.pad = -1;
    }
    return NULL;
}

static void func_80198184(func_80198184_arg0 *arg0, func_80198184_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        y = arg1->unk0.vx - arg0->unk0.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801B3670_SIZE - 1) {
            absDx = D_801B3670_SIZE - 1;
        }
        x = arg0->unk0.vy - arg1->unk0.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801B3670_SIZE - 1) {
            absDy = D_801B3670_SIZE - 1;
        }
        length = D_801B3670[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk0.pad * 32 / (arg0->unk0.vz + 1024);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + x;
    arg0->unk0.vx -= x;
    arg0->unk8.vy = arg0->unk0.vy + y;
    arg0->unk0.vy -= y;
}

#ifdef NON_MATCHING
void func_80198398(func_80198184_arg0 *arg0) {
    DVECTOR step;
    func_80198184_arg0 *point = arg0;
    func_80198184_arg0 *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 depth;
    s32 shade;
    s32 i;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    for (i = 0; i < FUNC_80198C34_UNK20_COUNT; i++, point++) {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&depth);
        point->unk0.vz = depth;
    }
    point = &arg0[1];
    func_80198184(arg0, point, NULL, &step);
    for (i = 0; i < FUNC_80198C34_UNK20_COUNT - 2; i++, point++) {
        func_80198184(point, point + 1, &step, &step);
    }
    func_80198184(point, NULL, &step, NULL);
    point = arg0;
    for (i = 0; i < FUNC_80198C34_UNK20_COUNT - 1; i++, point = next) {
        next = point + 1;
        if (point->unk0.vz > 0 && next->unk0.vz > 0) {
            poly = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point->unk0;
            *(s32 *)&poly->x1 = *(s32 *)&point->unk8;
            *(s32 *)&poly->u0 = 0x3E94C008;
            *(s32 *)&poly->u1 = 0xB6C038;
            *(s16 *)&poly->u2 = -0x3FF8;
            *(s16 *)&poly->u3 = -0x3FC8;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk0;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk8;
            shade = point->unkE;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unkE;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(point->unk0.vz + next->unk0.vz) >> 5];
            addPrim(ot, poly);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116_30F0", func_80198398);
#endif

#ifdef NON_MATCHING
void func_801985E0(EffectJoint *arg0, func_80198C34_Unk18 *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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
        mtx = &arg0[arg1->unk0[i].pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg1->unk0[i]);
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
    length = (D_801B75F0[shift] << half) >> 12;
    arg3->vx = (normal.vx << 12) / length;
    arg3->vy = (normal.vy << 12) / length;
    arg3->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116_30F0", func_801985E0);
#endif

#ifdef NON_MATCHING
void func_80198988(EffectJoint *arg0, func_80198C34_Unk18 *arg1, s32 arg2, s32 arg3, SVECTOR *arg4, SVECTOR *arg5) {
    SVECTOR pos0;
    SVECTOR normal0;
    SVECTOR pos1;
    SVECTOR normal1;
    SVECTOR normal;
    VECTOR squares;
    s32 zeros;
    s32 frame;
    s32 weight;
    s32 length;
    s32 shift;
    s32 half;

    frame = (arg2 - 1) * arg3;
    weight = frame & (ONE - 1);
    arg1 += frame >> 12;
    if (weight == 0) {
        func_801985E0(arg0, arg1, arg4, arg5);
        return;
    }
    func_801985E0(arg0, arg1, &pos0, &normal0);
    func_801985E0(arg0, arg1 + 1, &pos1, &normal1);
    gte_lddp(ONE - weight);
    gte_ldsv(&pos0);
    gte_gpf1();
    gte_lddp(weight);
    gte_ldsv(&pos1);
    gte_gpl1();
    gte_stsv(arg4);
    gte_lddp(ONE - weight);
    gte_ldsv(&normal0);
    gte_gpf1();
    gte_lddp(weight);
    gte_ldsv(&normal1);
    gte_gpl1();
    gte_stsv(&normal);
    gte_ldsv(&normal);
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
    length = (D_801B75F0[shift] << half) >> 12;
    arg5->vx = (normal.vx << 12) / length;
    arg5->vy = (normal.vy << 12) / length;
    arg5->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116_30F0", func_80198988);
#endif

s32 func_80198C34(func_80198C34_arg0 *arg0) {
    VECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR startPos;
    SVECTOR endPos;
    SVECTOR startCtrl;
    SVECTOR endCtrl;
    VECTOR delta;
    s32 zeros;
    func_80198184_arg0 *points;
    func_80198184_arg0 *point;
    func_80198C34_Unk20 *entry;
    func_80198C34_Unk14 *ends;
    EffectJoint *joints;
    s32 dist;
    s32 shift;
    s32 half;
    s32 length;
    s32 weight;
    s32 amount;
    s32 i;

    ends = arg0->unk14;
    joints = arg0->unk1C->skeleton->joints;
    func_80198988(joints, &arg0->unk18[ends->unk0], ends->unk2, arg0->unkE, &startPos, &startCtrl);
    func_80198988(joints, &arg0->unk18[ends->unk4], ends->unk6, arg0->unkE, &endPos, &endCtrl);
    delta.vx = endPos.vx - startPos.vx;
    delta.vy = endPos.vy - startPos.vy;
    delta.vz = endPos.vz - startPos.vz;
    gte_ldlvl(&delta);
    gte_SQR(0);
    gte_stlvnl(&delta);
    dist = delta.vx + delta.vy + delta.vz;
    gte_ldlzc(dist);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    shift = zeros - 24;
    half = (31 - zeros) >> 1;
    // the match needs shift reused for the table index
    if (shift <= 0) {
        shift = dist >> (24 - zeros);
    } else {
        shift = dist << shift;
    }
    dist = D_801B75F0[shift] << half;
    length = dist >> 12;
    dist >>= arg0->unk12;
    gte_lddp(dist);
    gte_ldsv(&startCtrl);
    gte_gpf1();
    gte_stsv(&startCtrl);
    gte_ldsv(&endCtrl);
    gte_gpf1();
    gte_stsv(&endCtrl);
    startCtrl.vx += startPos.vx;
    startCtrl.vy += startPos.vy;
    startCtrl.vz += startPos.vz;
    endCtrl.vx += endPos.vx;
    endCtrl.vy += endPos.vy;
    endCtrl.vz += endPos.vz;
    points = func_800B3698(sizeof(*points) * FUNC_80198C34_UNK20_COUNT);
    points[0].unk0 = startPos;
    points[0].unk0.pad = arg0->unk20[0].unk0;
    points[0].unkE = arg0->unk20[0].unk2;
    points[FUNC_80198C34_UNK20_COUNT - 1].unk0 = endPos;
    points[FUNC_80198C34_UNK20_COUNT - 1].unk0.pad = arg0->unk20[FUNC_80198C34_UNK20_COUNT - 1].unk0;
    points[FUNC_80198C34_UNK20_COUNT - 1].unkE = arg0->unk20[FUNC_80198C34_UNK20_COUNT - 1].unk2;
    point = &points[1];
    entry = &arg0->unk20[1];
    for (i = 1; i < FUNC_80198C34_UNK20_COUNT - 1; point++, i++, entry++) {
        SVECTOR fromStart;
        SVECTOR fromEnd;

        weight = i * ONE / (FUNC_80198C34_UNK20_COUNT - 1);
        gte_lddp(ONE - weight);
        gte_ldsv(&startPos);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&startCtrl);
        gte_gpl1();
        gte_stsv(&fromStart);
        gte_lddp(weight);
        gte_ldsv(&endPos);
        gte_gpf1();
        gte_lddp(ONE - weight);
        gte_ldsv(&endCtrl);
        gte_gpl1();
        gte_stsv(&fromEnd);
        gte_lddp(ONE - weight);
        gte_ldsv(&fromStart);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&fromEnd);
        gte_gpl1();
        gte_stsv(&point->unk0);
        point->unk0.pad = entry->unk0;
        point->unkE = entry->unk2;
    }
    point = &points[1];
    for (i = 1; i < FUNC_80198C34_UNK20_COUNT - 1; i++, point++) {
        amount = (D_801B3648->unk3C25C[i] * length) >> 12;
        point->unk0.vx += ((func_80197788() - 0x4000) * amount) >> 18;
        point->unk0.vy += ((func_80197788() - 0x4000) * amount) >> 18;
        point->unk0.vz += ((func_80197788() - 0x4000) * amount) >> 18;
    }
    func_80198398(points);
    func_800B36B8(sizeof(*points) * FUNC_80198C34_UNK20_COUNT);
    if (D_8019B3C8 == 0) {
        arg0->unkE += arg0->unk10;
        if (arg0->unkE > ONE) {
            arg0->unkE = ONE;
            entry = arg0->unk20;
            for (i = 0; i < FUNC_80198C34_UNK20_COUNT; i++, entry++) {
                entry->unk2 -= (5120 - D_801B3648->unk3C25C[i]) >> arg0->unk13;
                if (entry->unk2 < 0) {
                    entry->unk2 = 0;
                }
            }
            arg0->unkC++;
            if (arg0->unkC >= 10) {
                return 2;
            }
        }
    }
    return 0;
}

static void func_80199278(EffectMesh *arg0, func_80198C34_Unk14 *arg1, func_80198C34_Unk18 *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_80198C34_arg0 *task;
    func_80198C34_Unk20 *entry;
    s32 i;

    task = func_800B2A84(&D_801B17B8, func_80198C34);
    if (task != NULL) {
        task->unkC = 0;
        task->unkE = 0;
        task->unk12 = arg3;
        task->unk13 = arg4;
        task->unk10 = arg5;
        task->unk14 = arg1;
        task->unk18 = arg2;
        task->unk1C = arg0;
        entry = task->unk20;
        for (i = 0; i < FUNC_80198C34_UNK20_COUNT; i++, entry++) {
            entry->unk0 = (rsin(i * 2048 / (FUNC_80198C34_UNK20_COUNT - 1)) * 260) >> 12;
            entry->unk2 = 128;
            entry->unk4 = 0;
        }
    }
}

s32 func_80199390(func_80199390_arg0 *arg0) {
    func_801933A8_arg2 mtxReq;
    func_8019389C_arg2 vecReq;
    func_80194F7C_arg0 *task;
    s32 fade;
    s32 weight;
    s32 slide;
    s32 step;
    s32 drift;
    s16 offset;
    s16 depth;
    s32 frame;
    s32 i;
    s32 j;
    u32 time;

    if (arg0->unkC >= 352) {
        fade = (355 - arg0->unkC) * 600;
        if (D_801B1830 < fade) {
            D_801B1830 = fade;
        }
    } else if (D_801B1830 < 2400) {
        D_801B1830 = 2400;
    }
    time = arg0->unkC - 86;
    if (time < 171) {
        RECT rect;
        CVECTOR color;

        if (time == 0) {
            func_800C5490();
            effectMatrixSetRotY(0, &arg0->unk28.mtx);
            arg0->unk28.pos.vy = arg0->unk28.mtx.t[1] = 0;
            arg0->unk28.pos.vx = arg0->unk28.mtx.t[0] = 0;
            arg0->unk28.pos.vz = arg0->unk28.mtx.t[2] = D_801B1808;
            arg0->unk28.unkC = arg0->unk28.unk10 = arg0->unk28.facing = 0;
            // unk3169C is a load buffer, here it holds a file that starts with a func_80194884_arg2
            func_80194884(&arg0->unk28, &arg0->unkC4, (func_80194884_arg2 *)D_801B3648->unk3169C);
            func_80194900(&arg0->unk28, 0);
            arg0->unk14 = 0;
        } else if (time == 32) {
            func_80194900(&arg0->unk28, 1);
        } else if (time == 152) {
            func_80194900(&arg0->unk28, 2);
        }
        if (time < 50) {
            step = time * -3500;
            slide = step / 50;
        } else {
            slide = -4096;
        }
        rect.x = 448;
        rect.y = 384;
        rect.w = rect.h = 128;
        color.r = color.g = color.b = 128;
        color.cd = 0;
        if (D_8019B3C8 == 0) {
            func_80194930(&arg0->unk28);
        }
        func_80196744(&arg0->unk28, slide, &rect, getClut(320, 253), arg0->unk14 >> 6, arg0->unk14 >> 5, &color);
        if (D_8019B3C8 == 0) {
            arg0->unk14 += time;
        }
    }
    time = arg0->unkC - 257;
    if (time < 20) {
        if (D_8019B3C8 == 0) {
            SVECTOR pos;
            MATRIX mtx;

            weight = (time << 12) / 40;
            pos.vx = D_800E3D70.vx;
            pos.vy = D_800E3D70.vy;
            pos.vz = D_800E3D70.vz - D_801B1800;
            effectMatrixSetRotY(rsin(weight) >> 7, &mtx);
            ApplyMatrixSV(&mtx, &pos, &D_800E3D70);
            D_800E3D70.vz += D_801B1800;
            D_800F02A0 += 8;
            func_80194930(&arg0->unk28);
        }
        // unk8D0 is a shared buffer, it is filled with other records here than in the requests below
        D_800FA5F0 = func_80194990(&arg0->unk28, (func_800BB368_out *)D_801B3648->unk8D0, D_800FA5F0, D_800FA4FC);
    }
    time = arg0->unkC - 1;
    if (time < 76) {
        if (time == 0) {
            func_80193E08(&D_8019B3CC, arg0->unkD4, 2004);
            func_80194D74(0);
        }
        vecReq.unk8 = 0;
        vecReq.unkC = 0;
        vecReq.unk10 = (SVECTOR *)D_801B3648->unk8D0;
        vecReq.unk0.vx = vecReq.unk0.vz = 0;
        vecReq.unk0.vy = -5000;
        func_80194264(arg0->unkD4, func_8019389C, (EffectDrawRequest *)&vecReq);
    }
    time = arg0->unkC - 77;
    if (time < 24) {
        if (time == 0) {
            func_80193E08(&D_801ABDC8, arg0->unkD4, sizeof(arg0->unkD4));
            func_80194D74(1);
        }
        mtxReq.unk20 = 0;
        mtxReq.unk24 = 0;
        mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0;
        mtxReq.unk0.t[0] = 500;
        mtxReq.unk0.t[1] = 0;
        mtxReq.unk0.t[2] = D_801B1808;
        effectMatrixSetRotY(-0x800, &mtxReq.unk0);
        CompMatrix(&D_800F02C8, &mtxReq.unk0, &mtxReq.unk0);
        func_80194264(arg0->unkD4, func_801933A8, (EffectDrawRequest *)&mtxReq);
    }
    frame = arg0->unkC;
    time = frame - 86;
    if (time < 76) {
        if (time == 0) {
            for (i = 0; i < D_801B3648_UNK3C25C_COUNT; i++) {
                D_801B3648->unk3C25C[i] = rsin(i * 2048 / (D_801B3648_UNK3C25C_COUNT - 1));
            }
            func_800B2A00(&D_801B17B8, D_801B3648->unk3BA5C, sizeof(func_80198C34_arg0), 16);
            func_800B2A00(&D_801B17A8, D_801B3648->unk3C27C, sizeof(func_801977B4_arg0), 32);
            func_800B2A00(&D_801B1798, D_801B3648->unk3F200, sizeof(func_80196ED4_arg0), 128);
            func_8019727C();
            func_801969AC();
            arg0->unk18 = D_800E3D78;
            arg0->unk20 = D_800E3D70;
        } else if (D_8019B3C8 == 0) {
            MATRIX mtx;
            SVECTOR pos;
            SVECTOR from;
            SVECTOR to;

            weight = (time << 12) / 76;
            arg0->unk18.vy -= 17;
            arg0->unk20.vy -= 5;
            arg0->unk20.vz -= D_801B1808;
            effectMatrixSetRotY(rsin(weight >> 1) / 90, &mtx);
            ApplyMatrixSV(&mtx, &arg0->unk20, &arg0->unk20);
            arg0->unk20.vz += D_801B1808;
            if (time == 31) {
                D_800E3D78.vx = -5127;
                D_800E3D78.vy = -1606;
                D_800E3D78.vz = D_801B1808 + 1542;
                D_800E3D70.vx = 1531;
                D_800E3D70.vy = -2459;
                D_800E3D70.vz = D_801B1808 - 518;
            } else if (frame >= 118 && frame < 127) {
                pos.vx = D_800E3D70.vx;
                pos.vy = D_800E3D70.vy;
                pos.vz = D_800E3D70.vz - D_801B1808;
                effectMatrixSetRotY(0x40, &mtx);
                ApplyMatrixSV(&mtx, &pos, &D_800E3D70);
                D_800E3D70.vz += D_801B1808;
                pos.vx = D_800E3D78.vx;
                pos.vy = D_800E3D78.vy;
                pos.vz = D_800E3D78.vz - D_801B1808;
                ApplyMatrixSV(&mtx, &pos, &D_800E3D78);
                D_800E3D78.vz += D_801B1808;
            } else if (weight < 0x800) {
                D_800E3D78 = arg0->unk18;
                D_800E3D70 = arg0->unk20;
            } else {
                weight = (weight - 0x800) * 2;
                from.vx = -663;
                from.vy = -2748;
                from.vz = D_801B1808 + 1783;
                to.vx = 1351;
                to.vy = -1548;
                to.vz = D_801B1808 - 2580;
                LoadAverageShort12(&arg0->unk18, &from, ONE - weight, weight, &D_800E3D78);
                LoadAverageShort12(&arg0->unk20, &to, ONE - weight, weight, &D_800E3D70);
            }
            func_80199278(arg0->unk28.unk060.mesh, &D_801B1848[time % 10], D_801B1898, 12, 7, 256);
            if (time < 15 && !(time & 1)) {
                SVECTOR dir;

                from.vx = arg0->unk28.pos.vx + (func_80197788() & 0x3FF) - 512;
                from.vy = 0;
                from.vz = arg0->unk28.pos.vz + (func_80197788() & 0x3FF) - 512;
                to.vx = (func_80197788() & 0x7FF) - 1024;
                to.vy = -(func_80197788() & 0x3FF) - 2048;
                to.vz = from.vz + (func_80197788() & 0x7FF) - 1024;
                dir.vx = (func_80197788() & 0x7F) - 64;
                dir.vy = -(func_80197788() & 0x3F) - 64;
                dir.vz = (func_80197788() & 0x7F) - 64;
                func_80197FD0(&dir, &from, &to, NULL, 0, 0, 256, 250, 0, 3);
            }
        }
    }
    time = arg0->unkC - 101;
    if (time < 64) {
        if (time == 0) {
            func_80193E08(&D_8019B3CC, arg0->unkD4, 344);
        }
        vecReq.unk8 = 0;
        vecReq.unkC = 0;
        vecReq.unk10 = (SVECTOR *)D_801B3648->unk8D0;
        vecReq.unk0.vx = vecReq.unk0.vy = 0;
        vecReq.unk0.vz = D_801B1808;
        func_80194264(arg0->unkD4, func_8019389C, (EffectDrawRequest *)&vecReq);
    }
    time = arg0->unkC - 157;
    if (time < 20 && !(time & 1) && D_8019B3C8 == 0) {
        SVECTOR pos;
        SVECTOR target;
        SVECTOR dir;

        // the match needs the unsigned shift that the sizeof count gives
        func_80194B64(&arg0->unk28, 0, D_801B2E98[func_80197788() * (sizeof(D_801B2E98) / sizeof(D_801B2E98[0])) >> 15], &pos);
        target.vx = pos.vx + (func_80197788() & 0x7FF) - 1024;
        target.vy = pos.vy - (func_80197788() & 0x3FF) - 1024;
        target.vz = pos.vz + (func_80197788() & 0x7FF) - 1024;
        dir.vx = (func_80197788() & 0x7F) - 64;
        dir.vy = -(func_80197788() & 0x3F) - 64;
        dir.vz = (func_80197788() & 0x7F) - 64;
        func_80197FD0(&dir, &pos, &target, NULL, 0, 0, 256, 250, 0, 3);
    }
    time = arg0->unkC - 207;
    if (time < 20) {
        if (time == 0) {
            D_800E3D70.vx = 677;
            D_800E3D70.vy = -3571;
            D_800E3D70.vz = D_801B1808 - 200;
        }
        func_80194B64(&D_801B3648->unk0.unk28, 0, 50, &D_800E3D78);
        if (D_8019B3C8 == 0) {
            func_80199278(arg0->unk28.unk060.mesh, &D_801B2858[time % 5], D_801B2880, 12, 7, 256);
        }
    }
    time = arg0->unkC - 212;
    if (time < 15) {
        if (time == 0) {
            func_80193E08(&D_801A38C8, arg0->unkD4, 416);
        }
        mtxReq.unk20 = 0;
        mtxReq.unk24 = 0;
        mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0;
        mtxReq.unk0.t[0] = D_800E3D78.vx;
        mtxReq.unk0.t[1] = D_800E3D78.vy;
        mtxReq.unk0.t[2] = D_800E3D78.vz;
        func_80194D10(-0x80, -arg0->unk28.facing, &mtxReq.unk0);
        CompMatrix(&D_800F02C8, &mtxReq.unk0, &mtxReq.unk0);
        func_80194264(arg0->unkD4, func_801933A8, (EffectDrawRequest *)&mtxReq);
    }
    time = arg0->unkC - 227;
    if (time < 20) {
        SVECTOR pos;

        if (time == 0) {
            func_80193E08(&D_801ABDC8, arg0->unkD4, 472);
        }
        mtxReq.unk20 = 0;
        mtxReq.unk24 = 0;
        mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0;
        func_80194B64(&arg0->unk28, 0, 50, &pos);
        mtxReq.unk0.t[0] = pos.vx;
        mtxReq.unk0.t[1] = pos.vy;
        mtxReq.unk0.t[2] = pos.vz;
        func_80194D10(-0x80, -arg0->unk28.facing, &mtxReq.unk0);
        CompMatrix(&D_800F02C8, &mtxReq.unk0, &mtxReq.unk0);
        func_80194264(arg0->unkD4, func_801933A8, (EffectDrawRequest *)&mtxReq);
    }
    time = arg0->unkC - 237;
    if (time < 20) {
        if (time >= 10) {
            if (time == 10) {
                if (func_801902A4() != 0) {
                    return 0;
                }
                func_80193E08(&D_8019E1F8, arg0->unkD4, 296);
            }
            mtxReq.unk20 = 0;
            mtxReq.unk24 = 0;
            mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0;
            mtxReq.unk0.m[0][0] = mtxReq.unk0.m[1][1] = mtxReq.unk0.m[2][2] = ONE;
            mtxReq.unk0.m[0][1] = mtxReq.unk0.m[0][2] = mtxReq.unk0.m[1][0] = mtxReq.unk0.m[1][2] = mtxReq.unk0.m[2][0] = mtxReq.unk0.m[2][1] = 0;
            mtxReq.unk0.t[0] = 0;
            mtxReq.unk0.t[1] = 2000;
            mtxReq.unk0.t[2] = 4000;
            func_80194264(arg0->unkD4, func_801933A8, (EffectDrawRequest *)&mtxReq);
        }
    }
    time = arg0->unkC - 257;
    if (time < 46) {
        if (time == 0) {
            func_800C5490();
        }
        if (D_8019B3C8 == 0) {
            // the match needs the loop to count down, with i-- before the calls
            i = 4;
            do {
                i--;
                func_80197248(D_801B2EB0, func_80197788() * D_801B2EB0[0] >> 15);
            } while (i != 0);
        }
        if (time == 0) {
            func_80193E08(&D_8019BE7C, arg0->unkD4, 180);
        }
        vecReq.unk8 = -0x80;
        vecReq.unkC = 1;
        vecReq.unkE = time;
        vecReq.unk10 = (SVECTOR *)D_801B3648->unk8D0;
        vecReq.unk0.vx = 0;
        vecReq.unk0.vy = D_801B1804;
        vecReq.unk0.vz = D_801B1800;
        func_80194264(arg0->unkD4, func_8019389C, (EffectDrawRequest *)&vecReq);
        if (time >= 20) {
            if (time == 20) {
                func_80193E08(&D_8019F4E8.unk0, D_8019F4E8.unk2764, sizeof(D_8019F4E8.unk2764));
            }
            if (D_8019B3C8 == 0) {
                if (time >= 38) {
                    D_800E3D70.vy += 384;
                    D_800E3D78.vy += 384;
                } else {
                    D_800E3D70.vy -= 64;
                    D_800E3D78.vy -= 64;
                }
            }
            vecReq.unk8 = 0;
            vecReq.unkC = 0;
            // mtxReq.unk28 is never used here, but the match needs the store
            vecReq.unk10 = mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0;
            vecReq.unk0.vx = 0;
            vecReq.unk0.vy = D_801B1804 - 3000;
            vecReq.unk0.vz = D_801B1800;
            func_80194264(D_8019F4E8.unk2764, func_8019389C, (EffectDrawRequest *)&vecReq);
        }
    }
    time = arg0->unkC - 303;
    if (time < 16) {
        if (time == 0) {
            func_80193E08(&D_801ABDC8, arg0->unkD4, 292);
            func_800B2A00(&D_801B1778, D_801A7B44, sizeof(func_80194F7C_arg0), 32);
        }
        for (j = 2; j != 0; j--) { // the match needs the count to go down
            task = func_800B2A84(&D_801B1778, func_80194F7C);
            if (task != NULL) {
                task->unkC = 0;
                task->unk10.vx = (func_800CEC38() & 0xFFF) - 2048;
                offset = func_800CEC38() & 0xFFF;
                task->unk10.vy = 0;
                // the match needs depth, adding the difference directly gives other code
                depth = D_801B1800 - 2048;
                offset += depth;
                task->unk10.vz = offset;
                task->unk18.vx = (func_800CEC38() & 0x3F) - 32;
                task->unk18.vz = (func_800CEC38() & 0x3F) - 32;
                task->unk18.vy = -(func_800CEC38() & 0x7F) - 128;
                task->unk20.vx = func_800CEC38();
                task->unk20.vy = func_800CEC38();
                task->unk20.vz = func_800CEC38();
                task->unk28 = func_800CEC38();
                task->unk29 = func_800CEC38();
                task->unk2A = func_800CEC38();
            }
        }
        vecReq.unk8 = -0x100;
        vecReq.unkC = 0;
        vecReq.unk10 = (SVECTOR *)D_801B3648->unk8D0;
        vecReq.unk0.vx = vecReq.unk0.vy = 0;
        vecReq.unk0.vz = D_801B1800;
        mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0; // never used, but the match needs the store
        func_80194264(arg0->unkD4, func_8019389C, (EffectDrawRequest *)&vecReq);
    }
    time = arg0->unkC - 319;
    if (time < 36) {
        if (time == 0) {
            func_80193E08((EffectPoseModel *)D_801B3648->unk28E9C, arg0->unkD4, 852);
        }
        vecReq.unk8 = -0x400;
        vecReq.unkC = 0;
        vecReq.unk10 = (SVECTOR *)D_801B3648->unk8D0;
        vecReq.unk0.vx = vecReq.unk0.vy = 0;
        vecReq.unk0.vz = D_801B1800;
        mtxReq.unk28 = (SVECTOR *)D_801B3648->unk8D0; // never used, but the match needs the store
        func_80194264(arg0->unkD4, func_8019389C, (EffectDrawRequest *)&vecReq);
        if (D_8019B3C8 == 0) {
            drift = 128 - time * 128 / 36;
            D_800E3D70.vx += drift;
            D_800E3D70.vy -= drift;
            D_800E3D70.vz -= drift;
        }
    }
    if (arg0->unkC == 73) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 78) {
        func_80194E4C(&D_801B1838);
    } else if (arg0->unkC == 79) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 80) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 81) {
        func_80194DB8(&D_801B183C);
    } else if (arg0->unkC == 227) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 228) {
        func_80194DB8(&D_801B183C);
    } else if (arg0->unkC == 229) {
        func_80194DB8(&D_801B1840);
    } else if (arg0->unkC == 248) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 250) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 253) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 257) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 258) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 259) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 315) {
        func_80194DB8(&D_801B183C);
    } else if (arg0->unkC == 316) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 317) {
        func_80194DB8(&D_801B1834);
    } else if (arg0->unkC == 318) {
        func_80194DB8(&D_801B1838);
    } else if (arg0->unkC == 319) {
        func_80194DB8(&D_801B183C);
    }
    switch (arg0->unkC) {
        case 0:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(505, D_801B3648->unk28E9C, 1);
            func_801901C0(506, D_801B3648->unk28E9C, 1);
            func_801901C0(507, D_801B3648->unk28E9C, 2);
            break;
        case 30:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(508, D_801B3648->unk28E9C, 2);
            func_801901C0(509, D_801B3648->unk28E9C, 1);
            func_801901C0(510, D_801B3648->unk28E9C, 3);
            break;
        case 60:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(511, D_801B3648->unk28E9C, 1);
            func_801901C0(512, D_801B3648->unk3169C, 5);
            break;
        case 76:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(513, (u8 *)&D_8019B3CC, 5);
            break;
        case 85:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(514, D_801B3648->unk28E9C, 0);
            func_801901C0(515, (u8 *)&D_801A38C8, 5);
            break;
        case 161:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(516, D_801B3648->unk28E9C, 0);
            func_801901C0(517, (u8 *)&D_801ABDC8, 5);
            func_801901C0(518, D_801B3648->unk28E9C, 1);
            func_801901C0(519, D_801B3648->unk28E9C, 1);
            func_801901C0(520, D_801B3648->unk28E9C, 3);
            break;
        case 211:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(521, (u8 *)&D_8019B3CC, 5);
            func_801901C0(522, D_801B3648->unk28E9C, 1);
            break;
        case 256:
            if (func_801902A4() != 0) {
                return 0;
            }
            func_801901C0(523, D_801B3648->unk28E9C, 1);
            func_801901C0(524, D_801B3648->unk28E9C, 3);
            break;
        case 276:
            if (func_801902A4() != 0) {
                return 0;
            }
            D_801B1788.unk0 = D_801B1788.unk4 = NULL;
            D_801B3648->unk28E50 = 0;
            func_801901C0(525, (u8 *)&D_801ABDC8, 5);
            func_801901C0(526, D_801B3648->unk28E9C, 2);
            break;
        case 302:
            if (func_801902A4() != 0) {
                return 0;
            }
            D_801B17B8.unk0 = D_801B17B8.unk4 = NULL;
            D_801B17A8.unk0 = D_801B17A8.unk4 = NULL;
            D_801B1798.unk0 = D_801B1798.unk4 = NULL;
            func_801901C0(527, D_801B3648->unk28E9C, 16);
            break;
        case 318:
            if (func_801902A4() != 0) {
                return 0;
            }
            break;
    }
    func_801901F8();
    if (arg0->unkC == 351) {
        stopVibration(arg0->unk10);
    }
    time = arg0->unkC - 232;
    if (time < 35) {
        SVECTOR pos;
        SVECTOR target;
        SVECTOR dir;

        if (time == 0) {
            func_800B2A00(&D_801B1788, D_801A7B44, sizeof(func_80195104_arg0), 64);
        }
        func_80194B64(&arg0->unk28, 0, 50, &pos);
        target.vx = (func_80197788() & 0x7FF) - 1023;
        target.vy = 0;
        target.vz = D_801B1800 + (func_80197788() & 0x3FF) - 512;
        dir.vx = (func_80197788() & 0xFF) - 128;
        dir.vy = -(func_80197788() & 0x7F) - 64;
        dir.vz = -(func_80197788() & 0x3F) - 64;
        func_80197FD0(&dir, &pos, &target, NULL, 0, 0, 256, 250, 1, 2);
    }
    if (arg0->unkC == 0) {
        func_801904B0();
        func_800C4764(D_801B0C54, 1, 128);
        D_800F02A0 = 0;
        D_800FA500 = 288;
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -5150;
        D_800E3D78.vz = -723;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -3827;
        D_800E3D70.vz = -1983;
    } else if (arg0->unkC == 65) {
        func_800C4764(D_801B0DEC, 1, 128);
    } else if (arg0->unkC == 69) {
        func_8019054C();
        func_800C4A00(128, 1, 127);
    } else if (arg0->unkC == 76) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -652;
        D_800E3D78.vz = D_801B1808;
        D_800E3D70.vx = -1809;
        D_800E3D70.vy = -356;
        D_800E3D70.vz = D_801B1808 + 2276;
    } else if (arg0->unkC == 126) {
        func_801904B0();
    } else if (arg0->unkC == 209) {
        func_800C4764(D_801B10BC, 1, 128);
    } else if (arg0->unkC == 212) {
        func_8019054C();
    } else if (arg0->unkC == 246) {
        D_800E3D78.vx = -1134;
        D_800E3D78.vy = -711;
        D_800E3D78.vz = D_801B1800 - 264;
        D_800E3D70.vx = 4313;
        D_800E3D70.vy = -885;
        D_800E3D70.vz = D_801B1800 + 3236;
    } else if (arg0->unkC == 226) {
        D_800E3D78.vx = -83;
        D_800E3D78.vy = -1604;
        D_800E3D78.vz = D_801B1808 - 2098;
        D_800E3D70.vx = 2857;
        D_800E3D70.vy = -553;
        D_800E3D70.vz = D_801B1808 + 2568;
        func_800C4A00(128, 1, 127);
    } else if (arg0->unkC == 256) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = 0;
        D_800E3D78.vz = D_801B1800;
        D_800E3D70.vx = -4000;
        D_800E3D70.vy = -4000;
        D_800E3D70.vz = D_801B1800 + 4000;
    } else if (arg0->unkC == 276) {
        D_801B1804 = -4096;
        D_800F02A0 = D_800F02B8;
        D_800E3D78.vx = -17;
        D_800E3D78.vy = -5387;
        D_800E3D78.vz = D_801B1800 + 304;
        D_800E3D70.vx = -430;
        D_800E3D70.vy = -4188;
        D_800E3D70.vz = D_801B1800 + 1176;
    } else if (arg0->unkC == 277) {
        func_800C4764(D_801B126C, 1, 128);
    } else if (arg0->unkC == 302) {
        D_801B1804 = 0;
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -1291;
        D_800E3D78.vz = D_801B1808 - 2362;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -2378;
        D_800E3D70.vz = D_801B1808 + 3555;
    } else if (arg0->unkC == 318) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = 0;
        D_800E3D78.vz = D_801B1800;
        D_800E3D70.vx = 4096;
        D_800E3D70.vy = -4096;
        D_800E3D70.vz = D_801B1800 - 4096;
        func_800C4A00(128, 1, 127);
    }
    if (arg0->unkC == 345) {
        func_800C00D8(D_801B1770->anims->parts, D_801B1770->anims->unk010);
    }
    if (arg0->unkC >= 355) {
        func_800B2FF8(D_801B3648->unk2E50[0], &D_801B1844);
        func_80194D74(1);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_8019AFE0(func_8019AFE0_arg0 *arg0) {
    func_80199390_arg0 *task;
    s32 liveTasks;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B17FC = D_801B3648->unk2E50[0];
    } else {
        arg0->unk10 = 1;
        D_801B17FC = D_801B3648->unk2E50[1];
    }
    D_801B1830 = 0;
    if (arg0->unkC == 2 && D_8019B3C8 == 0 && arg0->unkF == 0) {
        arg0->unkF = 1;
        func_800B2A00(&D_801B17C8, &D_801B3648->unk0, sizeof(D_801B3648->unk0), 1);
        task = func_800B2A84(&D_801B17C8, func_80199390);
        // the fill clears everything after the node, as whole words
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
        task->unk10 = startVibration(D_801B1490, 1, 128);
        func_80190060(&D_801B3648->unk28E54);
        D_801B3648->unk28E50 = 1;
    }
    if (arg0->unkF != 0) {
        func_801930F0(&D_800F02C8, &D_801B3650);
        liveTasks = func_800B2B68(&D_801B17C8);
        if (D_801B17B8.unk0 != NULL) {
            func_800BD1B4(&D_801B3648->unk0.unk28.unk060, &D_801B3648->unk0.unk28.mtx);
            func_800B2B68(&D_801B17B8);
            func_800BC420(&D_801B3648->unk0.unk28.unk060);
        } else {
            task = NULL; // never read again, but the compiled code only matches the original with it
        }
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        func_800B2B68(&D_801B17A8);
        SetRotMatrix(&D_801B180C);
        SetTransMatrix(&D_801B180C);
        func_800B2B68(&D_801B1798);
        func_800B2B68(&D_801B1788);
        func_800B2B68(&D_801B1778);
    }
    func_800C6DB4(D_801B1830, 0);
    if (D_8019B3C8 != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && liveTasks == 0) {
        return D_801B1844 != 0 ? 2 : 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_8019B25C(EffectAnimSet *arg0) {
    func_8019AFE0_arg0 *task;
    s32 count;
    s32 i;

    D_801B182C = rand();
    func_800BB084(&D_801B87F4);
    D_801B3648 = &D_801B87F4;
    D_801B1770 = arg0;
    D_801B1774 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B17D8, &D_801B17E8, sizeof(D_801B17E8), 1);
    task = func_800B2A84(&D_801B17D8, func_8019AFE0);
    // the fill clears everything after the node, as whole words
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
    count = D_801B1770->anims->unk010;
    D_801B1800 = 0;
    for (i = 0; i < count; i++) {
        D_801B1800 += D_800EF2D0[D_801B1770->anims->parts[i].half[0].unk0].pos.vz;
    }
    D_801B1800 /= count;
    D_801B1808 = D_801B1800 + 3690;
    return &D_801B17D8;
}
