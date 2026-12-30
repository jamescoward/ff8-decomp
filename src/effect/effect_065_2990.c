/**
 * @file effect_065_2990.c
 * @brief Great Attractor
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_065_2990.h"
#include "effect/lib/func_801A0370.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/func_801A2ABC.h"
#include "battle/bc_object10.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object15.h"
#include "battle/bc_object9.h"
#include "effect/gte_func_801A459C.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"

extern u8 D_801B1C7C[128][128];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ CVECTOR unk10;
} func_801A61E0_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801B5C7C_Entry;

extern D_801B5C7C_Entry D_801B5C7C[];

extern s32 D_801B9C7C[];

#define FUNC_801A5404_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801AA928_arg0;

extern func_801AA928_arg0 D_801B1A94;

extern func_800B2A84_List D_801B1A84;

extern EffectAnimSet *D_801B1A5C;

s32 func_801AA928(func_801AA928_arg0 *arg0);

extern BattleEffectSlot *D_801B1A60;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A34BC_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A34BC_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A34BC_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A34BC_colour *colour;
    func_801A34BC_depth *depth;
    func_801A34BC_anim *anim;
} func_801A34BC_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A34BC_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A34BC_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A34BC_depthKey *depth;
    func_801A34BC_animKey *anim;
} func_801A34BC_table;

static s32 *func_801A32B0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A3248_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A3248_arg1;

static void func_801A3248(s32 arg0, func_801A3248_arg1 *arg1, s32 *arg2);

#define FUNC_801A31E0_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A31E0_arg1;

static void func_801A31E0(s32 arg0, func_801A31E0_arg1 *arg1, s16 *arg2);

void func_801A3AFC(void);

static void func_801A3ADC(void);

extern s32 D_801B1B10;

void func_801A3B5C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B1C78_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B1C78_Entry unk8[0];
} D_801B1C78_Struct;

extern D_801B1C78_Struct *D_801B1C78;

void func_801A3C64(void);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4568_vec;

typedef struct {
    /** 0x0 */ func_801A4568_vec unk0;
    /** 0x6 */ func_801A4568_vec unk6;
} func_801A4568_arg0;

void func_801A4E88(s32 arg0, MATRIX *arg1);

void func_801A42C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);


typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ EffectTri *unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR *unk2C;
} func_801A2BB4_arg2; /* 0x30 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s8 unk6;
    /** 0x07 */ s8 unk7;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
} func_801A4B08_ret; /* 0x16 */

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_801A4BD0_arg0; /* 0x18 */

#define FUNC_801A4BD0_GTE_FLAGS 0x60000
#define FUNC_801A4BD0_CLIP_X1 0x2
#define FUNC_801A4BD0_CLIP_X2 0x4
#define FUNC_801A4BD0_CLIP_Y0 0x10
#define FUNC_801A4BD0_CLIP_Y1 0x20
#define FUNC_801A4BD0_CLIP_Y2 0x40

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ s32 *unk40[8];
    /** 0x60 */ func_801A4BD0_arg0 unk60;
} func_801A4EDC_work; /* 0x78 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8[3][3];
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A5B88_ret; /* 0x20 */

#define FUNC_801A5C1C_CLIP_X3 0x8
#define FUNC_801A5C1C_CLIP_Y3 0x80

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ func_801A4BD0_arg0 unk10;
} func_801A5EA8_work; /* 0x28 */

typedef struct func_801A6148_ret {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ union {
        s32 word;
        s16 half[2];
    } unk10;
    /** 0x14 */ struct func_801A6148_ret *unk14;
} func_801A6148_ret; /* 0x18 */

typedef struct {
    /** 0x00 */ func_801A6148_ret *unk0;
    /** 0x04 */ func_801A6148_ret *unk4;
    /** 0x08 */ SVECTOR *unk8;
    /** 0x0C */ SVECTOR *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ union {
        s32 word;
        s16 half[2];
    } unk30;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_801A6F54_arg0; /* 0x38 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u8 pad8[0x4];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
    /** 0x2C */ CVECTOR unk2C[4];
    /** 0x3C */ CVECTOR unk3C[4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ func_801A61E0_arg0 unk50[0x10];
} func_801A63F0_arg0; /* 0x190 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ CVECTOR unkC;
} func_801A7298_star; /* 0x10 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 unk60;
} func_801A7298_work; /* 0x64 */

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B1B14_Entry; /* 0x10 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_801A70EC_work; /* 0x8C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1]; // unk4 of these
} func_801A77D8_arg0;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ func_801A2ABC_arg0 unk30;
} func_801A789C_work; /* 0x9C */

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ MATRIX unk50;
    /** 0x70 */ func_801A2ABC_arg0 unk70;
} func_801A7A64_work; /* 0xDC */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
} func_801A7A64_arg2; /* 0x14 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR *unk10;
    /** 0x14 */ SVECTOR *unk14;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ SVECTOR unk1C;
} func_801A8020_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ func_801A2ABC_arg0 unk28;
} func_801A8020_work; /* 0x94 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s16 unk10;
    /** 0x012 */ s16 unk12;
    /** 0x014 */ s32 unk14;
    /** 0x018 */ s32 unk18[0x1A0 / 4];
} func_801A830C_arg0; /* 0x1B8 */

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A8400_target; /* 0xC */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ func_801A8400_target unk24[3];
    /** 0x048 */ s32 unk48[0x9C4 / 4];
    /** 0xA0C */ s32 unkA0C[0x3AC / 4];
} func_801A8400_arg0; /* 0xDB8 */

typedef struct {
    /** 0x00000 */ func_801A8400_arg0 unk0;
    /** 0x00DB8 */ func_801A7298_star unkDB8[8][128];
    /** 0x04DB8 */ u8 pad4DB8[0x6CB8 - 0x4DB8];
    /** 0x06CB8 */ SVECTOR unk6CB8[0x132];
    /** 0x07648 */ u8 unk7648[2][0x10000];
    /** 0x27648 */ u8 unk27648[0x27690 - 0x27648];
    /** 0x27690 */ union {
        s32 word[4];
        u8 byte[0x36620 - 0x27690];
        func_801A5B88_ret entry[0x40];
    } unk27690;
    /** 0x36620 */ s32 unk36620[0xF38 / 4];
    /** 0x37558 */ s32 unk37558[0xF38 / 4];
    /** 0x38490 */ s32 unk38490[0xF38 / 4];
    /** 0x393C8 */ s32 unk393C8[0xA38 / 4];
    /** 0x39E00 */ s32 unk39E00[8][0x2B8 / 4];
    /** 0x3B3C0 */ s32 unk3B3C0[0x170 / 4];
    /** 0x3B530 */ union {
        func_801A4B08_ret shard[0x80];
        struct {
            /** 0x0000 */ func_801A6148_ret unk0[0x100];
            /** 0x1800 */ func_801A6F54_arg0 unk1800[0x20];
        } trail;
    } unk3B530;
    /** 0x3D430 */ func_801A830C_arg0 unk3D430[8];
    /** 0x3E1F0 */ SVECTOR unk3E1F0[0x80];
} D_801B9C98_Struct;

extern D_801B9C98_Struct D_801B9C98;

extern D_801B9C98_Struct *D_801B1C74;

extern func_801A6148_ret *D_801B1AB8;

extern func_801A6F54_arg0 *D_801B1ABC;

extern func_801A4B08_ret *D_801B1AC0;

extern func_801A5B88_ret *D_801B1AC4;

extern SVECTOR *D_801B1AC8;

extern void *D_801B1AD0;

extern SVECTOR D_801B1AD4;

extern s16 D_801B1B08;

extern s16 D_801B1B0A;

extern s16 D_801B1B0C;

extern s16 D_801B1B0E;

extern D_801B1B14_Entry D_801B1B14[8];

extern BattleSpriteAnim D_801AB0EC;

extern u8 D_801AAF3C[];

extern u8 D_801B1AE4[];

extern s32 D_801DB8B8;

extern func_801A77D8_arg0 D_801AE40C;

extern func_801A77D8_arg0 D_801B02DC;

#define FUNC_801A3F1C_COLOR_FT4 0x2E909090

// The matrix whose translation is at the vector.
#define FUNC_801A5EA8_MATRIX(vector) ((MATRIX *)((s32 *)(vector) - 5))

extern u8 D_801B1ACC;

extern u8 D_801B1ACD;

extern u8 D_801B1ACE;

extern u8 D_801B1ACF;

extern SVECTOR D_801B1ADC;

extern SVECTOR D_801B1AF8;

extern SVECTOR D_801B1B00;

extern VECTOR D_801B1AA8;

extern func_801A7A64_arg2 D_801B1B94[4];

extern func_801A8020_arg0 D_801B1BE4[4];

extern func_800B2A84_List D_801B1A64;

extern func_800B2A84_List D_801B1A74;

extern s32 D_801AB1DC[];

extern s32 D_801ACB04[];

extern u8 D_801B0D4C[];

extern u8 D_801B0F80[];

extern u8 D_801B1258[];

extern u8 D_801B145C[];

extern u8 D_801B1684[];

extern u8 D_801B17CC[];

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801AA928_bounds;

extern u8 D_801AAF50[];

void func_801A2990(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rx;
    MATRIX rz;
    MATRIX ry;
    MATRIX xz;

    effectMatrixSetRotX(arg0->vx, &rx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&rx, &rz, &xz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&xz, &ry, arg1);
}

void func_801A2A20(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A2AB0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A2BB4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A2BB4_arg2 *req = (func_801A2BB4_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 *model;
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
    prim = func_800B3698(sizeof(func_801A2ABC_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801A2AB0((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk2C);
        prim->unk4 = (u32 *)req->unk2C;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_20000) {
        func_801A2990((SVECTOR *)arg1->rot, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A2A20((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_800) {
        ApplyMatrixSV(&m, &pos, &pos);
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        pos.vx += 0;
        pos.vy += 0;
        pos.vz += 0;
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&req->unk0, &m);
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
    if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000)) {
        prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    } else {
        prim->unk1C = EFFECT_EMIT_VERTS_SET;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk1C |= 0xC;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unk28;
    prim->unk20 = prim->unk22 = 0;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    switch (req->unk20[arg1->mesh]) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk2A & 0x7F;
        break;
    case '2':
        prim->unk2C.x = prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk2A & 0x7F;
        break;
    case '3':
        prim->unk2C.x = prim->unk2C.y = 0;
        prim->unk2C.h = 256;
        prim->unk2C.w = 64;
        prim->unk20 = req->unk2A & 0x3F;
        break;
    }
    req->unk24 = func_801A4FD4(prim, D_800FA5E8->ot, 2, req->unk24);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_801A3060(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0;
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

static void func_801A31E0(s32 arg0, func_801A31E0_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A31E0_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801A3248(s32 arg0, func_801A3248_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A3248_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_801A32B0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801AAF4C != 0) {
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
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A34BC(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A34BC_table depthTab;
    func_801A34BC_table animTab;
    u8 *entry;
    func_801A34BC_slot slot;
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
        slot.word = func_801A32B0(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A32B0(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A32B0(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801AAF4C != 0) {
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
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801AAF4C == 0) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {

                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);

            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_801A31E0_END) {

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
            if (D_801AAF4C == 0) {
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
            animKey = *animTab.word;
            while (animKey < arg0[1]) {
                if (animKey == FUNC_801A31E0_END) {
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
    if (D_801AAF4C == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_801A3ADC(void) {
    func_800C5338(0x1);
}

void func_801A3AFC(void) {
    func_800C5338(0);
}

void func_801A3B1C(D_801B1C78_Struct *arg0) {
    D_801B1C78 = arg0;
    D_801B1C78->unk0 = 0;
    D_801B1C78->unk1 = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    D_801AAF4C = 0;
}

void func_801A3B5C(s32 arg0) {
    D_801B1C78_Entry *entry = &D_801B1C78->unk8[D_801B1C78->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B1C78->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B1C78->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B1C78->unk2);
        D_801B1C78->unk1 = entry->unk0 - 3;
    } else {
        D_801B1C78->unk1 = 0;
    }
    D_801B1C78->unk4++;
    D_801B1C78->unk0 = 0;
}

void func_801A3C2C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B1C78_Struct *queue = D_801B1C78;
    D_801B1C78_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3C64(void) {
    D_801B1C78_Entry *entry;

    if (D_801B1C78->unk0 == 0) {
        if (D_801B1C78->unk4 < D_801B1C78->unk3) {
            entry = &D_801B1C78->unk8[D_801B1C78->unk4];
            if (D_801B1C78->unk1 != 0) {
                D_801B1C78->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3B5C);
                D_801B1C78->unk0 = 1;
            }
        } else if (D_801B1C78->unk1 != 0) {
            D_801B1C78->unk1--;
        }
    }
}

s32 func_801A3D10(void) {
    if (D_801B1C78->unk3 != D_801B1C78->unk4 || D_801B1C78->unk0 != 0 || D_801B1C78->unk2 == 0 || D_801B1C78->unk1 != 0) {
        func_801A3C64();
        func_801A3ADC();
        D_801AAF4C = 1;
        return 1;
    }
    func_801A3AFC();
    D_801AAF4C = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    return 0;
}

s32 func_801A3DC8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    if (passed != 0) {
        func_801A3AFC();
    } else {
        func_801A3ADC();
    }
    D_801AAF4C = passed == 0;
    return passed;
}

s32 func_801A3E88(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    return passed;
}

void func_801A3F1C(void) {
    DRAWENV env;
    RECT window;
    DISPENV *disp = &D_800FA5C0[(D_800E3F78 + 1) & 1];
    DR_MODE *mode;
    POLY_FT4 *poly;

    GetDrawEnv(&env);
    window.x = window.y = 0;
    window.w = window.h = 256;
    mode = D_801B1AD0;
    D_801B1AD0 = mode + 1;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(&D_800FA5E8->frontOT[2], mode);
    poly = D_801B1AD0;
    D_801B1AD0 = poly + 1;
    *(s32 *)&poly->r0 = FUNC_801A3F1C_COLOR_FT4;
    setlen(poly, 9);
    poly->tpage = getTPage(2, 0, disp->disp.x, disp->disp.y);
    setXYWH(poly, 0, 0, 192, 240);
    setUVWH(poly, 0, 0, 192, 240);
    addPrim(&D_800FA5E8->frontOT[2], poly);
    poly = D_801B1AD0;
    D_801B1AD0 = poly + 1;
    *(s32 *)&poly->r0 = FUNC_801A3F1C_COLOR_FT4;
    setlen(poly, 9);
    poly->tpage = getTPage(2, 0, disp->disp.x + 192, disp->disp.y);
    setXYWH(poly, 192, 0, 128, 240);
    setUVWH(poly, 0, 0, 128, 240);
    addPrim(&D_800FA5E8->frontOT[2], poly);
    mode = D_801B1AD0;
    D_801B1AD0 = mode + 1;
    SetDrawMode(mode, env.dfe, 1, env.tpage, &window);
    addPrim(&D_800FA5E8->frontOT[2], mode);
}

POLY_F4 *func_801A4204(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

void func_801A42C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 end;
    s32 last;

    if (arg0 < arg4) {
        D_800FA5F0 = (s32)func_801A4204(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, (POLY_F4 *)D_800FA5F0);
    } else {
        end = arg5 + arg4;
        if (arg0 < end) {
            D_800FA5F0 = (s32)func_801A4204(arg1, arg2, arg3, ONE, (POLY_F4 *)D_800FA5F0);
        } else {
            last = end - 1;
            D_800FA5F0 = (s32)func_801A4204(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg6, (POLY_F4 *)D_800FA5F0);
        }
    }
}

void func_801A4390(s32 arg0, s32 arg1, SVECTOR *arg2) {
    arg2->vx = rsin(arg0) * arg1 >> 12;
    arg2->vz = rcos(arg0) * arg1 >> 12;
}

void func_801A43F8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A442C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A445C(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801B9C7C[i] = D_800EF2D0[i].flags;
    }
}

void func_801A4494(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A44D0(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A4510(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801B9C7C[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A4568(func_801A4568_arg0 *arg0, func_801A4568_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 last = arg5 - 1;

    arg5 = (arg4 << 12) / last;
    D_800F02A0 = (arg3 - arg2) * arg4 / last + arg2;
    gte_lddp(ONE - arg5);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg5);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(ONE - arg5);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg5);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

void func_801A46A8(func_801A4568_arg0 *arg0, func_801A4568_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_800F02A0 = (arg3 - arg2) * arg4 / 4096 + arg2;
    gte_lddp(ONE - arg4);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg4);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(ONE - arg4);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg4);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

void func_801A47CC(SVECTOR *arg0, VECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801B1A60->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801B1A60->unk060);
    CompMatrix(&D_801B1A60->mtx, &joints[arg0->pad].mtx, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

void func_801A4880(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801B1A60->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801B1A60->unk060);
    CompMatrix(&D_801B1A60->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static void func_801A4974(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

void func_801A49FC(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s16 sine;
    s16 cosine;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *words++ = 0;
    }
    sine = rsin(arg0);
    sine = (sine * arg1) >> 12;
    cosine = rcos(arg0);
    cosine = (cosine * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

void func_801A4AB4(void) {
    s32 i;

    // The match needs the count to go down.
    for (i = 0x7F; i != -1; i--) {
        (D_801B1C74->unk3B530.shard + i)->unk6 = 0;
    }
    D_801B1AC0 = D_801B1C74->unk3B530.shard;
}

static func_801A4B08_ret *func_801A4B08(void) {
    func_801A4B08_ret *entry = D_801B1AC0;
    s32 i;

    if (entry->unk6 == 0) {
found:
        if (entry >= &D_801B1C74->unk3B530.shard[0x7F]) {
            D_801B1AC0 = D_801B1C74->unk3B530.shard;
        } else {
            D_801B1AC0 = entry + 1;
        }
        entry->unk10 = rand();
        entry->unk12 = rand();
        entry->unk14 = rand();
        entry->unk15 = rand();
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3B530.shard, i = 0x80; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void *func_801A4BD0(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *rec;
    POLY_GT3 *p;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 clip;
    s32 i;

    data = arg0->unk4;
    count = *data;
    arg0->unk4 = data + 1;
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    verts = arg0->unk0;
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[(u16)rec->idx2uv2]);
        gte_rtpt();
        setlen(p, 9);
        *(s32 *)&p->r0 = rec->colour0;
        *(s32 *)&p->u0 = rec->uv0;
        *(s32 *)&p->u1 = rec->uv1;
        *(s32 *)&p->u2 = rec->idx2uv2 >> 16;
        gte_stflg(&arg0->unk14);
        if (arg0->unk14 & FUNC_801A4BD0_GTE_FLAGS) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk8);
        if (arg0->unk8 < 0) {
            continue;
        }
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        // Read unsigned, a point left of the screen or above it is past the other edge too.
        clip = (u16)p->x0 > 320;
        if ((u16)p->x1 > 320) {
            clip |= FUNC_801A4BD0_CLIP_X1;
        }
        if ((u16)p->x2 > 320) {
            clip |= FUNC_801A4BD0_CLIP_X2;
        }
        if ((u16)p->y0 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y0;
        }
        if ((u16)p->y1 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y1;
        }
        if ((u16)p->y2 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y2;
        }
        if ((clip & 7) == 7 || (clip & 0x70) == 0x70) {
            continue;
        }
        gte_stotz(&arg0->unk10);
        *(s32 *)&p->r1 = rec->colour1;
        *(s32 *)&p->r2 = rec->colour2;
        addPrim(&arg1[arg0->unk10 >> arg2], p);
        p++;
    }
    arg0->unk4 = (s32 *)rec;
    return p;
}
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4BD0);
#endif

static void func_801A4E14(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801B5C7C_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B5C7C[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

#ifdef NON_MATCHING
void func_801A4E88(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    y = D_801B5C7C[arg0 & 0xFFF].unk0;
    x = D_801B5C7C[arg0 & 0xFFF].unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4E88);
#endif

void func_801A4EDC(void) {
    func_801A4EDC_work *work = func_800B3698(sizeof(func_801A4EDC_work));
    func_801A4B08_ret *shard;
    s32 *mesh;
    s32 *stream;
    s32 i;

    work->unk40[0] = D_801B1C74->unk39E00[0];
    work->unk40[1] = D_801B1C74->unk39E00[1];
    work->unk40[2] = D_801B1C74->unk39E00[2];
    work->unk40[3] = D_801B1C74->unk39E00[3];
    work->unk40[4] = D_801B1C74->unk39E00[4];
    work->unk40[5] = D_801B1C74->unk39E00[5];
    work->unk40[6] = D_801B1C74->unk39E00[6];
    work->unk40[7] = D_801B1C74->unk39E00[7];
    // The match needs the count to go down.
    for (shard = D_801B1C74->unk3B530.shard, i = 0x7F; i != -1; shard++, i--) {
        if (shard->unk6 != 0) {
            func_801A4E14(shard->unk10, shard->unkE, &work->unk0);
            func_801A4E88(shard->unk12, &work->unk20);
            gte_MulMatrix0(&work->unk0, &work->unk20, &work->unk0);
            work->unk0.t[0] = shard->unk0;
            work->unk0.t[1] = shard->unk2;
            work->unk0.t[2] = shard->unk4;
            gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk0);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            mesh = work->unk40[shard->unk7];
            stream = (s32 *)((u8 *)mesh + mesh[0] + 0x18);
            work->unk60.unk0 = &mesh[2];
            work->unk60.unk4 = stream;
            D_800FA5F0 = (s32)func_801A4BD0(&work->unk60, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_801A4EDC_work));
}

void func_801A52F4(void) {
    func_801A4B08_ret *shard;
    s32 i;

    // The match needs the count to go down.
    for (shard = D_801B1C74->unk3B530.shard, i = 0x7F; i != -1; shard++, i--) {
        if (shard->unk6 != 0) {
            shard->unk6--;
            if (shard->unk6 == 0) {
                D_801B1AC0 = shard;
            } else {
                shard->unk10 += shard->unk14;
                shard->unk12 += shard->unk15;
                shard->unk0 += shard->unk8;
                shard->unk4 += shard->unkC;
                shard->unk2 += shard->unkA;
            }
        }
    }
}

void func_801A53BC(void) {
    SVECTOR *entry;
    s32 i;

    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3E1F0, i = 0x80; i != 0; i--, entry++) {
        entry->pad = 0;
    }
    D_801B1AC8 = D_801B1C74->unk3E1F0;
}

void *func_801A5404(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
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
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        setcode(p, sprite->code);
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
        if (!(arg0->gteFlag & FUNC_801A5404_GTE_FLAGS)) {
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
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

void func_801A587C(void) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    SVECTOR *entry;
    BattleSpriteAnim *sheet;
    BattleSpriteAnim *anim;
    s32 *word;
    s32 count;
    s32 frame;
    s32 i;
    s32 j;

    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801B1C74->unk3E1F0;
    // The match needs both counts to go down.
    for (i = 0x80; i != 0; entry++, i--) {
        if (entry->pad != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(entry);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            word = (s32 *)&work->mtx;
            for (j = 5; j != 0; j--) {
                *word++ = 0;
            }
            work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = 0x800;
            sheet = &D_801AB0EC;
            work->anim = sheet;
            count = (s16)sheet->frameCount;
            frame = (entry->pad - 1) % count;
            frame++;
            count -= frame;
            // The match needs offsets, five halfwords in, read through the start of the sheet.
            anim = (BattleSpriteAnim *)((s16)((u16 *)&D_801AB0EC)[count + 5] + (u8 *)sheet);
            work->sprites = (BattleSprite *)anim;
            work->spriteCount = *(s32 *)anim;
            if (work->spriteCount < 0) {
                work->spriteCount &= ~BATTLE_SPRITE_COUNT_FLAG;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801B1AD0 = func_801A5404(work, D_800FA5E8->ot, 2, D_801B1AD0);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static SVECTOR *func_801A5A64(void) {
    SVECTOR *entry = D_801B1AC8;
    s32 i;

    if (entry->pad == 0) {
found:
        if (entry >= &D_801B1C74->unk3E1F0[0x7F]) {
            D_801B1AC8 = D_801B1C74->unk3E1F0;
        } else {
            D_801B1AC8 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3E1F0, i = 0x80; i != 0; i--, entry++) {
        if (entry->pad == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A5AF8(void) {
    SVECTOR *entry;
    s32 i;

    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3E1F0, i = 0x80; i != 0; i--, entry++) {
        if (entry->pad != 0) {
            entry->pad--;
        }
    }
}

void func_801A5B38(void) {
    s32 i;

    // The match needs the count to go down.
    for (i = 0x3F; i != -1; i--) {
        (D_801B1C74->unk27690.entry + i)->unk6 = 0;
    }
    D_801B1AC4 = D_801B1C74->unk27690.entry;
}

static func_801A5B88_ret *func_801A5B88(void) {
    func_801A5B88_ret *entry = D_801B1AC4;
    s32 i;

    if (entry->unk6 == 0) {
found:
        if (entry >= &D_801B1C74->unk27690.entry[0x3F]) {
            D_801B1AC4 = D_801B1C74->unk27690.entry;
        } else {
            D_801B1AC4 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk27690.entry, i = 0x40; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

void *func_801A5C1C(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *rec;
    POLY_GT4 *p;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 clip;
    s32 i;

    data = arg0->unk4;
    count = *data;
    arg0->unk4 = data + 1;
    rec = (EffectEmitGouraudTexQuad *)(data + 1);
    verts = arg0->unk0;
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 12);
        *(s32 *)&p->r0 = rec->colour0;
        *(s32 *)&p->u0 = rec->uv0;
        *(s32 *)&p->u1 = rec->uv1;
        *(u32 *)&p->u2 = rec->uv23;
        *(u32 *)&p->u3 = *(u32 *)&p->u2 >> 16;
        gte_stflg(&arg0->unk14);
        if (arg0->unk14 & FUNC_801A4BD0_GTE_FLAGS) {
            continue;
        }
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&verts[rec->idx3]);
        gte_rtps();
        // Read unsigned, a point left of the screen or above it is past the other edge too.
        clip = (u16)p->x0 > 320;
        if ((u16)p->x1 > 320) {
            clip |= FUNC_801A4BD0_CLIP_X1;
        }
        if ((u16)p->x2 > 320) {
            clip |= FUNC_801A4BD0_CLIP_X2;
        }
        if ((u16)p->y0 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y0;
        }
        if ((u16)p->y1 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y1;
        }
        if ((u16)p->y2 > 216) {
            clip |= FUNC_801A4BD0_CLIP_Y2;
        }
        gte_stsxy(&p->x3);
        gte_avsz4();
        if ((u16)p->x3 > 320) {
            clip |= FUNC_801A5C1C_CLIP_X3;
        }
        if ((u16)p->y3 > 216) {
            clip |= FUNC_801A5C1C_CLIP_Y3;
        }
        if ((clip & 0xF) == 0xF || (clip & 0xF0) == 0xF0) {
            continue;
        }
        gte_stotz(&arg0->unk10);
        *(s32 *)&p->r1 = rec->colour1;
        *(s32 *)&p->r2 = rec->colour2;
        *(s32 *)&p->r3 = rec->colour3;
        addPrim(&arg1[arg0->unk10 >> arg2], p);
        p++;
    }
    arg0->unk4 = (s32 *)rec;
    return p;
}

void func_801A5EA8(void) {
    s32 *stream;
    s32 *mesh = D_801B1C74->unk3B3C0;
    func_801A5EA8_work *work = func_800B3698(sizeof(func_801A5EA8_work));
    func_801A5B88_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (entry = D_801B1C74->unk27690.entry, i = 0x3F; i != -1; entry++, i--) {
        if (entry->unk6 != 0) {
            gte_SetRotMatrix(entry->unk8);
            work->unk0.vx = entry->unk0;
            work->unk0.vy = entry->unk2;
            work->unk0.vz = entry->unk4;
            gte_SetTransMatrix(FUNC_801A5EA8_MATRIX(&work->unk0));
            stream = (s32 *)((u8 *)mesh + mesh[0] + 0x1C);
            work->unk10.unk0 = &mesh[2];
            work->unk10.unk4 = stream;
            D_801B1AD0 = func_801A5C1C(&work->unk10, D_800FA5E8->ot, 4, D_801B1AD0);
        }
    }
    func_800B36B8(sizeof(func_801A5EA8_work));
}

void func_801A5FF8(void) {
    func_801A5B88_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (entry = D_801B1C74->unk27690.entry, i = 0x3F; i != -1; entry++, i--) {
        if (entry->unk6 != 0) {
            entry->unk6--;
            if (entry->unk6 == 0) {
                D_801B1AC4 = entry;
            } else {
                entry->unk0 += entry->unk1A;
                entry->unk4 += entry->unk1E;
                entry->unk2 += entry->unk1C;
            }
        }
    }
}

void func_801A6090(s16 arg0, s16 arg1, s16 arg2) {
    func_801A6148_ret *point;
    func_801A6F54_arg0 *entry;
    s32 i;

    D_801B1B08 = 15 - arg0;
    D_801B1B0A = (1 << arg0) / 2;
    D_801B1B0C = arg1;
    D_801B1B0E = arg2;
    // The match needs both counts to go down.
    for (point = D_801B1AB8 = D_801B1C74->unk3B530.trail.unk0, i = 0x100; i != 0; i--, point++) {
        point->unk0.pad = -1;
    }
    for (entry = D_801B1ABC = D_801B1C74->unk3B530.trail.unk1800, i = 0x20; i != 0; i--, entry++) {
        entry->unk0 = NULL;
    }
}

static func_801A6148_ret *func_801A6148(void) {
    func_801A6148_ret *entry = D_801B1AB8;
    s32 i;

    if (entry->unk0.pad == -1) {
found:
        if (entry >= &D_801B1C74->unk3B530.trail.unk0[0x100 - 1]) {
            D_801B1AB8 = D_801B1C74->unk3B530.trail.unk0;
        } else {
            D_801B1AB8 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3B530.trail.unk0, i = 0x100; i != 0; i--, entry++) {
        if (entry->unk0.pad == -1) {
            goto found;
        }
    }
    return NULL;
}

static void func_801A61E0(func_801A61E0_arg0 *arg0, func_801A61E0_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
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
        length = D_801B1C7C[absX][absY];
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
        push = arg1->unk0.pad / (arg0->unk0.vz + 0x80);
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

void func_801A63F0(func_801A63F0_arg0 *arg0, func_801A6148_ret *arg1, s32 arg2) {
    func_801A61E0_arg0 *point = arg0->unk50;
    func_801A61E0_arg0 *next;
    s32 angle = 0;
    s32 count = arg2;
    POLY_GT4 *poly;
    s32 index;
    s32 t;
    s32 weight;
    s32 rest;
    s32 depth;
    s32 i;

    arg2 = 0x800 / count;
    do {
        weight = arg1->unk8.pad;
        rest = ONE - weight;
        gte_lddp(weight);
        gte_ldsv(&arg0->unkC);
        gte_gpf1();
        gte_lddp(rest);
        gte_ldsv(&arg1->unk0);
        gte_gpl1();
        gte_stsv(&arg0->unk1C);
        gte_lddp(rest);
        gte_ldsv(&arg0->unk14);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&arg1->unk0);
        gte_gpl1();
        gte_stsv(&arg0->unk24);
        gte_lddp(weight);
        gte_ldsv(&arg0->unk1C);
        gte_gpf1();
        gte_lddp(rest);
        gte_ldsv(&arg0->unk24);
        gte_gpl1();
        gte_stsv(&arg0->unk1C);
        gte_ldv0(&arg0->unk1C);
        gte_rtps();
        gte_stsxy(&point->unk0.vx);
        gte_stszotz((s32 *)&point->unk0.vz);
        point->unk0.pad = (arg1->unk0.pad * D_801B5C7C[angle].unk0) >> 12;
        angle += arg2;
        index = arg1->unk10.half[0] >> 12;
        t = arg1->unk10.half[0] & 0xFFF;
        gte_lddp(0x1000 - t);
        gte_ldcv(&arg0->unk3C[index]);
        gte_gpf1();
        gte_lddp(t);
        gte_ldcv(&arg0->unk3C[index + 1]);
        gte_gpl1();
        gte_stcv(&point->unk10);
        point++;
        arg1 = arg1->unk14;
    } while (arg1 != NULL);
    func_801A61E0(&arg0->unk50[0], &arg0->unk50[1], NULL, &arg0->unk4);
    // The original counts down.
    i = count - 2;
    point = &arg0->unk50[1];
    while (--i != -1) {
        next = point + 1;
        func_801A61E0(point, next, &arg0->unk4, &arg0->unk4);
        point = next;
    }
    func_801A61E0(point, NULL, &arg0->unk4, NULL);
    point = arg0->unk50;
    i = count - 1;
    while (--i != -1) {
        if (point[0].unk0.vz > 0 && point[1].unk0.vz > 0) {
            poly = D_801B1AD0;
            D_801B1AD0 = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&point[0].unk0.vx;
            *(s32 *)&poly->x1 = *(s32 *)&point[0].unk8;
            *(s32 *)&poly->u0 = 0x3F54A048;
            *(s16 *)&poly->u2 = -0x5FB8;
            *(s32 *)&poly->u1 = 0xB6A078;
            *(s16 *)&poly->u3 = -0x5F88;
            *(s32 *)&poly->x2 = *(s32 *)&point[1].unk0.vx;
            *(s32 *)&poly->x3 = *(s32 *)&point[1].unk8;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = *(s32 *)&point[0].unk10;
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = *(s32 *)&point[1].unk10;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            depth = ((point[0].unk0.vz + point[1].unk0.vz) >> 3) + arg0->unk4C;
            if (depth < 0) {
                depth = 0;
            }
            addPrim(&arg0->unk0[depth], poly);
        }
        point++;
    }
}

void func_801A6850(void) {
    func_801A6F54_arg0 *entry = D_801B1C74->unk3B530.trail.unk1800;
    func_801A63F0_arg0 *work = func_800B3698(sizeof(func_801A63F0_arg0));
    s32 i;
    s32 j;
    s32 k;

    *(s32 *)&work->unk2C[2] = 0x40F0;
    *(s32 *)&work->unk2C[3] = 0x80F0F0;
    *(s32 *)&work->unk2C[1] = 0x80F0F0;
    work->unk0 = D_800FA5E8->ot;
    work->unk4C = D_801B1B0E;
    *(s32 *)&work->unk2C[0] = 0;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    // The original counts down.
    for (i = 0x20; i != 0; i--) {
        if (entry->unk0 != NULL && entry->unk34 >= 2) {
            if (entry->unk36 < ONE) {
                gte_lddp(entry->unk36);
                j = 3;
                do {
                    gte_ldcv(&work->unk2C[j]);
                    gte_gpf1();
                    gte_stcv(&work->unk3C[j]);
                } while (--j != -1);
            } else {
                k = 3;
                do {
                    *(s32 *)&work->unk3C[k] = *(s32 *)&work->unk2C[k];
                } while (--k != -1);
            }
            work->unkC = *entry->unk8;
            work->unk14 = *entry->unkC;
            func_801A63F0(work, entry->unk0, entry->unk34);
        }
        entry++;
    }
    func_800B36B8(sizeof(func_801A63F0_arg0));
}

static s32 func_801A6A80(void) {

    D_801B1B10 = (D_801B1B10 * 128 - D_801B1B10 - D_801B1B10 - D_801B1B10 + 14) & 0x7FFF;
    return D_801B1B10;
}

void func_801A6AAC(void) {
    SVECTOR pos;
    SVECTOR unused; // The original leaves room for this on its stack.
    func_801A6F54_arg0 *entry = D_801B1C74->unk3B530.trail.unk1800;
    func_801A6148_ret *point;
    s32 i;

    // The original counts down.
    for (i = 0x20; i != 0; entry++, i--) {
        if (entry->unk0 == NULL) {
            continue;
        }
        entry->unk36 -= 0x100;
        if (entry->unk36 <= 0) {
            D_801B1AB8 = point = entry->unk0;
            do {
                point->unk0.pad = -1;
                point = point->unk14;
            } while (point != NULL);
            goto release;
        }
        if (entry->unk18.pad < ONE) {
            entry->unk18.pad += entry->unk20.pad;
            entry->unk10.vx += entry->unk20.vx;
            entry->unk10.vy += entry->unk20.vy;
            entry->unk10.vz += entry->unk20.vz;
            entry->unk20.vx += (func_801A6A80() >> D_801B1B08) - D_801B1B0A;
            entry->unk20.vy += (func_801A6A80() >> D_801B1B08) - D_801B1B0A;
            entry->unk20.vz += (func_801A6A80() >> D_801B1B08) - D_801B1B0A;
            if (func_801A6A80() < D_801B1B0C) {
                entry->unk10.vx += (func_801A6A80() >> (D_801B1B08 - 2)) - (D_801B1B0A << 2);
                entry->unk10.vy += (func_801A6A80() >> (D_801B1B08 - 2)) - (D_801B1B0A << 2);
                entry->unk10.vz += (func_801A6A80() >> (D_801B1B08 - 2)) - (D_801B1B0A << 2);
            }
            if (entry->unk18.pad >= ONE) {
                entry->unk18.pad = ONE;
                pos = entry->unk18;
            } else {
                gte_lddp(ONE - entry->unk18.pad);
                gte_ldsv(&entry->unk10);
                gte_gpf1();
                gte_lddp(entry->unk18.pad);
                gte_ldsv(&entry->unk18);
                gte_gpl1();
                gte_stsv(&pos);
            }
            point = func_801A6148();
            if (point == NULL) {
                entry->unk18.pad = ONE;
                return;
            }
            point->unk14 = NULL;
            point->unk0 = pos;
            point->unk0.pad = entry->unk10.pad;
            point->unk10.word = entry->unk30.word;
            entry->unk4->unk14 = point;
            entry->unk4 = point;
            gte_lddp((&D_801B5C7C[0].unk0)[(s16)(entry->unk18.pad & ~1)]);
            gte_ldsv(&entry->unk28);
            gte_gpf1();
            entry->unk34++;
            gte_stsv(&point->unk8);
            point->unk8.pad = entry->unk18.pad;
        }
        point = entry->unk0;
        do {
            point->unk10.half[0] += point->unk10.half[1];
            if (point->unk10.half[0] < 0) {
                point->unk10.half[0] = 0;
            }
            point->unk0.vx += point->unk8.vx;
            point->unk0.vy += point->unk8.vy;
            point->unk0.vz += point->unk8.vz;
            point = point->unk14;
        } while (point != NULL);
        while (1) {
            point = entry->unk0;
            if (point->unk10.half[0] > 0x400 || point->unk14->unk10.half[0] > 0x400) {
                break;
            }
            point->unk0.pad = -1;
            entry->unk0 = point->unk14;
            D_801B1AB8 = point;
            entry->unk34--;
            if (entry->unk34 < 2) {
release:
                entry->unk0 = NULL;
                D_801B1ABC = entry;
                break;
            }
        }
    }
}

static func_801A6148_ret *func_801A6F54(func_801A6F54_arg0 *arg0) {
    func_801A6F54_arg0 *entry = D_801B1ABC;
    func_801A6148_ret *point;
    s32 i;

    if (entry->unk0 == NULL) {
found:
        if (entry >= &D_801B1C74->unk3B530.trail.unk1800[0x1F]) {
            D_801B1ABC = D_801B1C74->unk3B530.trail.unk1800;
        } else {
            D_801B1ABC = entry + 1;
        }
        goto alloc;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3B530.trail.unk1800, i = 0x20; i != 0; i--, entry++) {
        if (entry->unk0 == NULL) {
            goto found;
        }
    }
    return NULL;

alloc:
    point = func_801A6148();
    if (point == NULL) {
        return NULL;
    }
    point->unk14 = NULL;
    *(s32 *)&point->unk0.vx = *(s32 *)&arg0->unk10.vx;
    *(s32 *)&point->unk0.vz = *(s32 *)&arg0->unk10.vz;
    *(s32 *)&point->unk8.vx = 0;
    *(s32 *)&point->unk8.vz = 0;
    point->unk10.word = arg0->unk30.word;
    entry->unk34 = 1;
    entry->unk0 = entry->unk4 = point;
    entry->unk8 = arg0->unk8;
    entry->unkC = arg0->unkC;
    entry->unk30.word = arg0->unk30.word;
    *(s32 *)&entry->unk10.vx = *(s32 *)&arg0->unk10.vx;
    *(s32 *)&entry->unk10.vz = *(s32 *)&arg0->unk10.vz;
    *(s32 *)&entry->unk18.vx = *(s32 *)&arg0->unk18.vx;
    *(s32 *)&entry->unk18.vz = *(s32 *)&arg0->unk18.vz;
    *(s32 *)&entry->unk20.vx = *(s32 *)&arg0->unk20.vx;
    *(s32 *)&entry->unk20.vz = *(s32 *)&arg0->unk20.vz;
    *(s32 *)&entry->unk28.vx = *(s32 *)&arg0->unk28.vx;
    *(s32 *)&entry->unk28.vz = *(s32 *)&arg0->unk28.vz;
    entry->unk36 = arg0->unk36;
    return point;
}

void *func_801A70EC(s32 arg0, s32 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, void *arg9) {
    func_801A70EC_work *work = func_800B3698(sizeof(func_801A70EC_work));

    func_801A49FC(arg3, arg4, &work->unk0);
    work->unk0.t[0] = arg0;
    work->unk0.t[1] = arg1;
    work->unk0.t[2] = arg2;
    if (arg6 & 0x8000) {
        ApplyMatrixLV(&D_800F02C8, (VECTOR *)work->unk0.t, (VECTOR *)work->unk0.t);
        work->unk0.t[0] += D_800F02C8.t[0];
        work->unk0.t[1] += D_800F02C8.t[1];
        work->unk0.t[2] += D_800F02C8.t[2];
    } else {
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    }
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    work->unk20.unk0 = arg8;
    work->unk20.unk1C = arg6;
    *(s32 *)&work->unk20.unk20 = 0; // clears unk20 and unk22 as one word
    if (arg5 != 0) {
        work->unk20.unk24.x = work->unk20.unk24.y = 0;
        work->unk20.unk24.w = work->unk20.unk24.h = 256;
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 0;
        work->unk20.unk2C.h = 128;
        work->unk20.unk2C.w = 256;
        work->unk20.unk22 = arg5 & 0x7F;
    }
    work->unk20.unk18 = arg7;
    arg9 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, arg9);
    func_800B36B8(sizeof(func_801A70EC_work));
    return arg9;
}

#ifdef NON_MATCHING
void *func_801A7298(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    TILE_1 *prim = arg5;
    func_801A7298_star *star = D_801B1C74->unkDB8[0];
    func_801A7298_work *work = func_800B3698(sizeof(func_801A7298_work));
    s32 i;
    s32 j;

    *(s32 *)&work->unk0.m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&work->unk0.m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&work->unk0.m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&work->unk0.m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    work->unk0.m[2][2] = D_800F02C8.m[2][2];
    work->unk0.t[0] = arg1;
    work->unk0.t[1] = arg2;
    work->unk0.t[2] = arg3;
    ApplyMatrixLV(&work->unk0, (VECTOR *)work->unk0.t, (VECTOR *)work->unk0.t);
    work->unk0.t[0] += D_800F02C8.t[0];
    work->unk0.t[1] += D_800F02C8.t[1];
    work->unk0.t[2] += D_800F02C8.t[2];
    for (i = 0; i < 8; i++) {
        effectMatrixSetRotX(D_801B1B14[i].unkC, &work->unk40);
        effectMatrixSetRotY(D_801B1B14[i].unkE, &work->unk20);
        MulMatrix0(&work->unk20, &work->unk40, &work->unk40);
        MulMatrix0(&work->unk0, &work->unk40, &work->unk40);
        SetRotMatrix(&work->unk40);
        SetTransMatrix(&work->unk0);
        // The match needs the count to go down.
        for (j = 128; j != 0; star++, j--) {
            if (star->unk0.pad < arg4) {
                gte_ldv0(&star->unk0);
                gte_rtps();
                gte_stsxy(&prim->x0);
                gte_stszotz(&work->unk60);
                if (work->unk60 > 0) {
                    if (star->unk8.cd != 0) {
                        gte_lddp(star->unk8.cd << 4);
                        gte_ldcv(&star->unk8);
                        gte_gpf1();
                        gte_lddp(ONE - (star->unk8.cd << 4));
                        gte_ldcv(&star->unkC);
                        gte_gpl1();
                        gte_stcv(&prim->r0);
                    } else {
                        *(s32 *)&prim->r0 = *(s32 *)&star->unk8;
                    }
                    setTile1(prim);
                    work->unk60 = (work->unk60 >> 2) + arg0;
                    if (work->unk60 < 0) {
                        work->unk60 = 0;
                    }
                    addPrim(&D_800FA5E8->ot[work->unk60], prim);
                    prim++;
                }
            }
        }
    }
    // The original counts back down without doing anything.
    do {
        i--;
    } while (i != 0);
    func_800B36B8(sizeof(func_801A7298_work));
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7298);
#endif

void func_801A75D0(void) {
    func_801A7298_star *star;
    s32 count;
    s32 i;
    u16 weight;

    // The match needs the count to go down.
    for (count = 1024, star = D_801B1C74->unkDB8[0]; count != 0; count--, star++) {
        weight = star->unk8.cd;
        weight += (s8)star->unkC.cd;
        if (weight >= 256) {
            star->unk8.cd = ~weight;
            star->unkC.cd = -star->unkC.cd;
        } else {
            star->unk8.cd = weight;
        }
    }
    for (i = 0; i < 8; i++) {
        D_801B1B14[i].unkC += D_801B1B14[i].unk8;
        D_801B1B14[i].unkE += D_801B1B14[i].unkA;
    }
}

void func_801A766C(func_801A8400_arg0 *arg0, s32 arg1) {
    func_801A2BB4_arg2 req;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = D_801B1AD4.vx;
    req.unk0.t[1] = 0;
    req.unk0.t[2] = D_801B1AD4.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = D_801AAF3C;
    req.unk2A = arg1 << 5;
    req.unk28 = 0;
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk24 = D_801B1AD0;
    func_801A34BC(arg0->unk48, func_801A2BB4, (EffectDrawRequest *)&req);
    D_801B1AD0 = req.unk24;
}

void func_801A772C(func_801A8400_arg0 *arg0, s32 arg1) {
    func_801A2BB4_arg2 req;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = D_801B1AD4.vx;
    req.unk0.t[1] = 0;
    req.unk0.t[2] = D_801B1AD4.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = D_801B1AE4;
    req.unk28 = 0;
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk24 = D_801B1AD0;
    func_801A34BC(arg0->unk48, func_801A2BB4, (EffectDrawRequest *)&req);
    D_801B1AD0 = req.unk24;
}

void func_801A77D8(func_801A77D8_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    SVECTOR *vert = arg0->unk8;
    s32 i;

    // The match needs the count to go down.
    i = arg0->unk4;
    do {
        arg1->vx = vert->vx * 2 + ((&D_801B5C7C[0].unk0)[-(s16)(vert->vz & ~1)] * arg2 >> 12);
        arg1->vy = vert->vy * 2 + ((&D_801B5C7C[0].unk0)[-(s16)(vert->vz & ~1)] * arg3 >> 12);
        arg1->vz = vert->vz * 8;
        vert++;
        arg1++;
    } while (--i != 0);
}

void func_801A789C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    func_801A789C_work *work;

    func_801A77D8(&D_801AE40C, D_801B1C74->unk6CB8, arg2, arg3);
    work = func_800B3698(sizeof(func_801A789C_work));
    work->unk0.vx = arg1->vx - arg0->vx;
    work->unk0.vy = arg1->vy - arg0->vy;
    work->unk0.vz = arg0->vz - arg1->vz;
    func_800B51F8(&work->unk0, &work->unk10);
    work->unk10.t[0] = arg0->vx;
    work->unk10.t[1] = arg0->vy;
    work->unk10.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &work->unk10, &work->unk10);
    SetRotMatrix(&work->unk10);
    SetTransMatrix(&work->unk10);
    work->unk30.unk0 = (s32 *)&D_801AE40C;
    work->unk30.unk4 = (u32 *)D_801B1C74->unk6CB8;
    work->unk30.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    *(s32 *)&work->unk30.unk20 = 0; // clears unk20 and unk22 as one word
    work->unk30.unk18 = -0x800;
    D_801B1AD0 = func_801A4FD4(&work->unk30, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A789C_work));
}

void func_801A79E0(func_801A77D8_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    SVECTOR *vert = arg0->unk8;
    s32 i;

    // The match needs the count to go down.
    i = arg0->unk4;
    do {
        arg1->vx = vert->vx + (D_801B5C7C[(vert->vz * arg3 >> 12) & 0xFFF].unk0 * arg2 >> 12);
        arg1->vy = vert->vy;
        arg1->vz = vert->vz;
        vert++;
        arg1++;
    } while (--i != 0);
}

void func_801A7A64(SVECTOR *arg0, SVECTOR *arg1, func_801A7A64_arg2 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6) {
    func_801A7A64_work *work = func_800B3698(sizeof(func_801A7A64_work));
    s32 turn = -0x800;
    s32 x;
    s32 y;
    s32 z;
    s32 dist;
    s32 extra;

    arg3 = ONE - arg3;
    arg4 = ONE - arg4;
    x = arg2->unk0.vx;
    x = x * arg3 / 4096 + arg1->vx;
    y = arg2->unk0.vy;
    y = y * arg3 / 4096 + arg1->vy;
    z = arg2->unk0.vz;
    z = z * arg3 / 4096 + arg1->vz;
    work->unk0.vx = x - arg0->vx;
    work->unk0.vy = y - arg0->vy;
    work->unk0.vz = arg0->vz - z;
    dist = func_800B51F8(&work->unk0, &work->unk10);
    extra = arg2->unkC - dist;
    if (arg4 < 0x800) {
        turn -= (0x800 - arg4) * 2;
        arg4 = ONE - rcos(arg4 / 2);
        extra = extra * arg4 >> 12;
        dist = dist * arg4 / 4096;
        if (D_801AAF4C == 0) {
            arg2->unk12 += arg2->unk10;
        }
        effectMatrixSetRotY(arg2->unk12, &work->unk50);
        MulMatrix0(&work->unk10, &work->unk50, &work->unk30);
    } else {
        *(s32 *)&work->unk30.m[0][0] = *(s32 *)&work->unk10.m[0][0];
        *(s32 *)&work->unk30.m[0][2] = *(s32 *)&work->unk10.m[0][2];
        *(s32 *)&work->unk30.m[1][1] = *(s32 *)&work->unk10.m[1][1];
        *(s32 *)&work->unk30.m[2][0] = *(s32 *)&work->unk10.m[2][0];
        work->unk30.m[2][2] = work->unk10.m[2][2];
    }
    work->unk30.t[0] = x;
    work->unk30.t[1] = y;
    work->unk30.t[2] = z;
    CompMatrix(&D_800F02C8, &work->unk30, &work->unk30);
    SetRotMatrix(&work->unk30);
    SetTransMatrix(&work->unk30);
    work->unk70.unk0 = arg6;
    work->unk70.unk1C = 0;
    work->unk70.unk18 = -0x800;
    *(s32 *)&work->unk70.unk20 = 0; // clears unk20 and unk22 as one word
    D_801B1AD0 = func_801A4FD4(&work->unk70, D_800FA5E8->ot, 2, D_801B1AD0);
    func_801A79E0(&D_801B02DC, D_801B1C74->unk6CB8, extra * arg5 / 4, turn);
    work->unk10.t[0] = arg0->vx;
    work->unk10.t[1] = arg0->vy;
    work->unk10.t[2] = arg0->vz;
    work->unk0.vx = work->unk0.vy = 0x2000;
    work->unk0.vz = dist;
    ScaleMatrix(&work->unk10, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk10, &work->unk30);
    SetRotMatrix(&work->unk30);
    SetTransMatrix(&work->unk30);
    work->unk70.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    work->unk70.unk18 = -0x400;
    work->unk70.unk0 = (s32 *)&D_801B02DC;
    work->unk70.unk4 = (u32 *)D_801B1C74->unk6CB8;
    D_801B1AD0 = func_801A4FD4(&work->unk70, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A7A64_work));
}

void func_801A7DD0(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, SVECTOR *arg6, SVECTOR *arg7) {
    func_801A6F54_arg0 trail;
    s32 width = arg4 + arg5;

    if (width / 2 < arg3) {
        if (func_801A6A80() * arg3 / 16384 < width) {
            func_801A4390(arg1, arg3 + arg4, &trail.unk10);
            trail.unk10.vx += arg0->vx;
            trail.unk10.vy = arg0->vy;
            trail.unk10.vz += arg0->vz;
            func_801A4390(arg1 + arg2, arg3 + arg5, &trail.unk18);
            trail.unk18.vx += arg0->vx;
            trail.unk18.vy = arg0->vy;
            trail.unk18.vz += arg0->vz;
            trail.unk20.vx = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk20.vy = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk20.vz = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk10.pad = 10000;
            trail.unk20.pad = 0x200;
            trail.unk30.half[0] = 0x3000;
            trail.unk28.vx = trail.unk28.vy = trail.unk28.vz = 0;
            trail.unk18.pad = 0;
            trail.unk28.pad = 0;
            trail.unk30.half[1] = -0x200;
            trail.unk28.vx = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk28.vy = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk28.vz = (func_801A6A80() * 1000 >> 15) - 500;
            trail.unk36 = ONE;
            trail.unk8 = arg6;
            trail.unkC = arg7;
            func_801A6F54(&trail);
        }
    }
}

void func_801A8020(func_801A8020_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 *arg3, s32 arg4) {
    func_801A8020_work *work;
    s32 radius;

    if (D_801AAF4C == 0) {
        if (arg4 != 0) {
            func_801A7DD0(arg1, arg0->unk0, 0x400, arg2, arg0->unk4, arg0->unk6, &arg0->unk1C, arg0->unk10);
            func_801A7DD0(arg1, arg0->unk0, 0x800, arg2 * 5793 / 4096, arg0->unk4, arg0->unk8, &arg0->unk1C, arg0->unk14);
            func_801A7DD0(arg1, arg0->unk0, 0xC00, arg2, arg0->unk4, arg0->unkA, &arg0->unk1C, arg0->unk18);
        }
        arg0->unkC += arg0->unkE;
    }
    work = func_800B3698(sizeof(func_801A8020_work));
    effectMatrixSetRotY(arg0->unk0, &work->unk8);
    work->unk0.vx = work->unk0.vy = 0;
    work->unk0.vz = ONE;
    ApplyMatrix(&work->unk8, &work->unk0, (VECTOR *)work->unk8.t);
    radius = arg2 + arg0->unk4;
    arg0->unk1C.vx = work->unk8.t[0] = work->unk8.t[0] * radius / 4096 + arg1->vx;
    arg0->unk1C.vy = work->unk8.t[1] = work->unk8.t[1] * radius / 4096 + arg1->vy;
    arg0->unk1C.vz = work->unk8.t[2] = work->unk8.t[2] * radius / 4096 + arg1->vz;
    effectMatrixSetRotY(arg0->unkC, &work->unk8);
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    SetRotMatrix(&work->unk8);
    SetTransMatrix(&work->unk8);
    *(s32 *)&work->unk28.unk20 = 0; // clears unk20 and unk22 as one word
    work->unk28.unk0 = arg3;
    work->unk28.unk1C = 0;
    work->unk28.unk18 = arg0->unk2;
    D_801B1AD0 = func_801A4FD4(&work->unk28, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A8020_work));
}

void func_801A82A0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    arg1->scale[0] = arg1->scale[0] * D_801DB8B8 >> 12;
    arg1->scale[1] = arg1->scale[1] * D_801DB8B8 >> 12;
    arg1->scale[2] = arg1->scale[2] * D_801DB8B8 >> 12;
    func_801A2BB4(arg0, arg1, arg2);
}

s32 func_801A830C(func_801A830C_arg0 *arg0) {
    func_801A2BB4_arg2 req;
    s32 done;

    req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk0.t[0] = arg0->unkC;
    req.unk0.t[1] = arg0->unkE;
    req.unk0.t[2] = arg0->unk10;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    D_801DB8B8 = arg0->unk14;
    req.unk28 = -0x80;
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk28 = arg0->unk12;
    req.unk20 = D_801B1AE4;
    req.unk24 = (EffectTri *)D_800FA5F0;
    done = func_801A34BC(arg0->unk18, func_801A82A0, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
    D_800FA5F0 = (s32)req.unk24;
    return done;
}

s32 func_801A8400(func_801A8400_arg0 *arg0) {
    func_801A2BB4_arg2 req;
    SVECTOR jointB;
    SVECTOR jointA;
    SVECTOR posC;
    SVECTOR posA;
    SVECTOR posD;
    SVECTOR posB;
    SVECTOR jointD;
    SVECTOR jointC;
    SVECTOR centre;
    u32 time;
    s32 frame;

    time = arg0->unkC - 1;
    if (time < 31) {
        s32 level = (time << 11) / 31;
        void *prim;

        if (time < 10) {
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
        } else {
            D_801B1A60->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        prim = D_801B1AD0;
        D_801B1AD0 = func_801A70EC(D_801B1AD4.vx, -1000, D_801B1AD4.vz - 1000, 0, level, 0, 0x800C, 0x800, D_801AB1DC, prim);
        D_801B1AD0 = func_801A70EC(D_801B1AD4.vx, -1000, D_801B1AD4.vz - 1000, 0, level, time << 5, 0x8030, -0x200, D_801ACB04, D_801B1AD0);
        D_801B1AD0 = func_801A7298(0, D_801B1AD4.vx, 0, D_801B1AD4.vz, level / 4, D_801B1AD0);
        if (D_801AAF4C == 0) {
            D_801B1A60->pos.vz -= 322;
        }
    }
    time = arg0->unkC - 32;
    if (time < 510) {
        D_800EF738[3].unk001_1 = 0;
        D_800FA5F0 = (s32)func_801A70EC(D_801B1AD4.vx, 0, D_801B1AD4.vz, 0, ONE, 0, 0xC, 0, D_801AB1DC, (void *)D_800FA5F0);
        D_800FA5F0 = (s32)func_801A7298(0, D_801B1AD4.vx, 0, D_801B1AD4.vz, 0x10000, (void *)D_800FA5F0);
    }
    time = arg0->unkC - 42;
    if (time < 13) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[1]], arg0->unk48, 0x3ac);
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[1]], arg0->unkA0C, 0x3ac);
        }
        func_801A49FC(-800, 0x2000, &req.unk0);
        func_801A47CC(&D_801B1B00, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B1AE4;
        req.unk28 = 0;
        req.unk2C = D_801B1C74->unk6CB8;
        req.unk24 = D_801B1AD0;
        func_801A34BC(arg0->unk48, func_801A2BB4, (EffectDrawRequest *)&req);
        D_801B1AD0 = req.unk24;
        func_801A49FC(-800, 0x2000, &req.unk0);
        req.unk0.m[0][0] = -req.unk0.m[0][0];
        req.unk0.m[0][1] = -req.unk0.m[0][1];
        req.unk0.m[0][2] = -req.unk0.m[0][2];
        func_801A47CC(&D_801B1AF8, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = D_801B1AD0;
        func_801A34BC(arg0->unkA0C, func_801A2BB4, (EffectDrawRequest *)&req);
        D_801B1AD0 = req.unk24;
    }
    time = arg0->unkC - 55;
    if (time < 12) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[2]], arg0->unk48, 0x1ac);
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[2]], arg0->unkA0C, 0x1ac);
        }
        effectMatrixSetRotY(800, &req.unk0);
        func_801A47CC(&D_801B1B00, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B1AE4;
        req.unk28 = 0;
        req.unk2C = D_801B1C74->unk6CB8;
        req.unk24 = D_801B1AD0;
        func_801A34BC(arg0->unk48, func_801A2BB4, (EffectDrawRequest *)&req);
        D_801B1AD0 = req.unk24;
        effectMatrixSetRotY(800, &req.unk0);
        req.unk0.m[0][0] = -req.unk0.m[0][0];
        req.unk0.m[0][1] = -req.unk0.m[0][1];
        req.unk0.m[0][2] = -req.unk0.m[0][2];
        func_801A47CC(&D_801B1AF8, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = D_801B1AD0;
        func_801A34BC(arg0->unkA0C, func_801A2BB4, (EffectDrawRequest *)&req);
        D_801B1AD0 = req.unk24;
    }
    time = arg0->unkC - 67;
    if (time < 30) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[3]], arg0->unk48, 0x280);
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
            func_801A43F8();
            func_801A4494();
        }
        func_801A766C(arg0, time);
    }
    time = arg0->unkC - 97;
    if (time < 26) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[4]], arg0->unk48, 0x280);
        }
        func_801A766C(arg0, time);
    }
    time = arg0->unkC - 123;
    if (time < 22) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[5]], arg0->unk48, 0x280);
        }
        func_801A766C(arg0, time);
    }
    time = arg0->unkC - 145;
    if (time < 22) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[6]], arg0->unk48, 0x9c4);
        }
        func_801A766C(arg0, time);
    }
    frame = arg0->unkC;
    time = frame - 167;
    if (time < 71) {
        u32 phase;
        s32 side;
        s32 width;
        s32 level;

        if (time == 0) {
            D_801B1A60->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        if (D_801AAF4C == 0) {
            phase = frame - 180;
            if (phase < 16) {
                if (phase >= 8) {
                    s32 step = rsin(0x400);

                    step /= 6;
                    phase = frame - 188;
                    D_801B1A60->pos.vz += step * (ONE - rsin(rsin(phase << 7) >> 2)) / 4096;
                } else {
                    D_801B1A60->pos.vz += rsin(phase << 7) / 6;
                }
            } else {
                phase = frame - 196;
                if (phase < 16) {
                    D_801B1A60->pos.vz -= rsin((phase << 11) / 20) / 18;
                } else if (phase < 256) {
                    D_801B1A60->pos.vz -= 170;
                }
            }
        }
        if (time < 23) {
            level = (time << 12) / 23;
            width = rsin(level / 4) * 2;
            side = width >> 1;
        } else {
            time -= 23;
            if (time < 2) {
                width = 0x2000 - (time + 1) * 2730;
                side = width >> 1;
            } else {
                level = ((time - 2) << 12) / 48;
                level = ONE - rcos(level / 4);
                level = ONE - rcos(level / 4);
                side = 0;
                width = rsin(level / 4) * 2;
            }
        }
        func_801A4880(&D_801B1AF8, &jointA);
        posA.vx = D_801B1AD4.vx + 10000;
        posA.vy = D_801B1AD4.vy - 10000;
        posA.vz = D_801B1AD4.vz - 2000;
        func_801A789C(&jointA, &posA, side, width);
        posB.vx = D_801B1AD4.vx + 10000;
        posB.vy = D_801B1AD4.vy - 20000;
        posB.vz = D_801B1AD4.vz - 5000;
        func_801A789C(&jointA, &posB, side, width);
        func_801A4880(&D_801B1B00, &jointB);
        posC.vx = D_801B1AD4.vx - 10000;
        posC.vy = D_801B1AD4.vy - 10000;
        posC.vz = D_801B1AD4.vz - 2000;
        func_801A789C(&jointB, &posC, -side, width);
        posD.vx = D_801B1AD4.vx - 10000;
        posD.vy = D_801B1AD4.vy - 20000;
        posD.vz = D_801B1AD4.vz - 5000;
        func_801A789C(&jointB, &posD, -side, width);
    }
    time = arg0->unkC - 238;
    if (time < 26) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[1]], arg0->unk48, 0x120);
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
            func_801A4494();
        }
        func_801A772C(arg0, time);
    }
    time = arg0->unkC - 264;
    if (time < 26) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[2]], arg0->unk48, 0x120);
        }
        func_801A772C(arg0, time);
    }
    time = arg0->unkC - 290;
    if (time < 26) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[3]], arg0->unk48, 0x120);
        }
        func_801A772C(arg0, time);
    }
    time = arg0->unkC - 316;
    if (time < 26) {
        if (time == 0) {
            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[4]], arg0->unk48, 0x85c);
        }
        func_801A772C(arg0, time);
    }
    time = arg0->unkC - 342;
    if (time < 60) {
        SVECTOR unused[3]; // never used, but the stack frame only matches the original with it
        SVECTOR pos;
        s32 spread = time * 50;
        s32 level = (time << 12) / 60;

        if (time == 0) {
            func_801A8400_target *target;
            s32 dx;
            s32 dy;
            s32 dz;
            s32 i;

            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk24[i];
                dx = (target->unk4.vx - arg0->unk1C.vx) / 2;
                dy = (target->unk4.vy - arg0->unk1C.vy) / 2;
                dz = (target->unk4.vz - arg0->unk1C.vz) / 2;
                target->unk0->pos.vx = arg0->unk1C.vx + dx;
                target->unk0->pos.vy = arg0->unk1C.vy + dy;
                target->unk0->pos.vz = arg0->unk1C.vz + dz + 2000;
                target->unk0->unk030 = &D_801B1AA8;
            }
            dx = (arg0->unk14.vx - arg0->unk1C.vx) / 2;
            dy = (arg0->unk14.vy - arg0->unk1C.vy) / 2;
            dz = (arg0->unk14.vz - arg0->unk1C.vz) / 2;
            D_801B1A60->mtx.t[0] = D_801B1A60->pos.vx = arg0->unk1C.vx + dx;
            D_801B1A60->mtx.t[1] = D_801B1A60->pos.vy = arg0->unk1C.vy + dy;
            D_801B1A60->mtx.t[2] = D_801B1A60->pos.vz = arg0->unk1C.vz + dz - 2000;
            D_801B1A60->unk030 = &D_801B1AA8;
            func_801A4510();
            func_801A44D0();
            D_801B1A60->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        if (D_801AAF4C == 0) {
            D_801B1A60->pos.vz -= 170;
        }
        pos.vx = arg0->unk1C.vx;
        pos.vy = arg0->unk1C.vy;
        pos.vz = arg0->unk1C.vz + 2000;
        func_801A4880(&D_801B1AF8, &jointC);
        func_801A7A64(&jointC, &pos, &D_801B1B94[0], spread, level, -1, D_801B1C74->unk36620);
        func_801A7A64(&jointC, &pos, &D_801B1B94[1], spread, level, 1, D_801B1C74->unk393C8);
        func_801A4880(&D_801B1B00, &jointD);
        func_801A7A64(&jointD, &pos, &D_801B1B94[2], spread, level, 1, D_801B1C74->unk37558);
        func_801A7A64(&jointD, &pos, &D_801B1B94[3], spread, level, -1, D_801B1C74->unk38490);
    }
    time = arg0->unkC - 402;
    if (time < 68) {
        s32 level = (time << 12) / 68;
        s32 moving;

        func_801A3F1C();
        if (time == 0) {
            D_801B1ACC = 1;
            D_801B1ACD = 1;
            func_801A6090(7, 0x1000, -0x800);
            func_801A53BC();
            func_800B2A00(&D_801B1A64, D_801B1C74->unk3D430, sizeof(D_801B1C74->unk3D430[0]), 8);
        }
        centre.vx = arg0->unk1C.vx;
        centre.vy = arg0->unk1C.vy;
        centre.vz = arg0->unk1C.vz + 2000;
        if (level < 1500) {
            level = rsin(level >> 2);
        } else {
            s32 start = rsin(375);

            level = (ONE - start) * (level - 1500) / 2596 + start;
        }
        level = (ONE - level) * 5000 / 4096 + 312;
        moving = time >= 6;
        func_801A8020(&D_801B1BE4[0], &centre, level, D_801B1C74->unk36620, moving);
        func_801A8020(&D_801B1BE4[1], &centre, level, D_801B1C74->unk393C8, moving);
        func_801A8020(&D_801B1BE4[2], &centre, level, D_801B1C74->unk38490, moving);
        func_801A8020(&D_801B1BE4[3], &centre, level, D_801B1C74->unk37558, moving);
        if (D_801AAF4C == 0 && level < 1666) {
            if (time == 58) {
                func_801A830C_arg0 *burst = func_800B2A84(&D_801B1A64, func_801A830C);
                if (burst != NULL) {
                    burst->unk12 = -0x800;
                    burst->unkC = centre.vx;
                    burst->unkE = centre.vy;
                    burst->unk10 = centre.vz;
                    burst->unk14 = 0x2000;
                    func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[6]], burst->unk18, 0x1A0);
                }
            }
            if (level < 833) {
                func_801A830C_arg0 *burst = func_800B2A84(&D_801B1A64, func_801A830C);
                if (burst != NULL) {
                    burst->unk12 = -0x800;
                    burst->unkC = centre.vx + rand() * 10000 / 32768 - 5000;
                    burst->unkE = centre.vy + rand() * 10000 / 32768 - 5000;
                    burst->unk10 = centre.vz + rand() * 10000 / 32768 - 5000;
                    if (time & 1) {
                        burst->unk14 = (func_801A6A80() >> 4) + 0xC00;
                        func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[6]], burst->unk18, 0x1A0);
                    } else {
                        burst->unk14 = (func_801A6A80() >> 4) + 0x800;
                        func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[5]], burst->unk18, 0x78);
                    }
                }
            } else {
                s32 i;

                // The match needs the count to go down.
                for (i = 8; i != 0; i--) {
                    SVECTOR *spark = func_801A5A64();

                    if (spark == NULL) {
                        break;
                    }
                    func_801A4390(time << 10, (rand() - 0x4000) * 2000 / 32768 + 2000, spark);
                    spark->vx += centre.vx + (rand() & 0x1FF) - 0x100;
                    spark->vy = centre.vy + (rand() & 0x1FF) - 0x100;
                    spark->vz += centre.vz + (rand() & 0x1FF) - 0x100;
                    spark->pad = 8;
                }
            }
        }
    }
    time = arg0->unkC - 466;
    if (time < 31) {
        func_801A42C0(time, 255, 255, 255, 4, 2, 25);
    }
    time = arg0->unkC - 472;
    if (time < 70) {
        s32 scale;

        func_801A3F1C();
        if (time == 0) {
            SVECTOR pos;
            s32 i;

            func_801A3060((EffectPoseModel *)&D_801B1C74->unk27690.byte[D_801B1C74->unk27690.word[7]], arg0->unk48, 0xC8);
            D_801B1A64.unk0 = D_801B1A64.unk4 = NULL;
            func_801A4494();
            func_801A4AB4();
            func_801A5B38();
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK04;
            D_801B1ACC = 0;
            D_801B1ACD = 0;
            D_801B1ACE = 1;
            D_801B1ACF = 1;
            pos.vx = arg0->unk1C.vx;
            pos.vy = arg0->unk1C.vy;
            pos.vz = arg0->unk1C.vz + 2000;
            // The match needs the count to go down.
            for (i = 0x80; i != 0; i--) {
                func_801A4B08_ret *shard = func_801A4B08();
                s32 angle;
                s32 speed;

                shard->unk0 = pos.vx;
                shard->unk2 = pos.vy;
                shard->unk4 = pos.vz;
                angle = rand() * 1600 / 32768 - 800;
                func_801A4974(angle, (rand() & 0xFFF) - 0x800, (SVECTOR *)&shard->unk8);
                speed = (rand() & 0x3F) + 0x20;
                shard->unk6 = 0x8000 / speed;
                shard->unk0 += shard->unk8 >> 4;
                shard->unk2 += shard->unkA >> 4;
                shard->unk4 += shard->unkC >> 4;
                shard->unk8 = shard->unk8 * speed >> 12;
                shard->unkA = shard->unkA * speed >> 12;
                shard->unkC = shard->unkC * speed >> 12;
                shard->unkE = (rand() & 0x3FFF) + 0x400;
                shard->unk10 = rand();
                shard->unk12 = rand();
                shard->unk14 = (rand() & 0x7F) - 0x40;
                shard->unk15 = (rand() & 0x7F) - 0x40;
                shard->unk7 = rand() & 7;
            }
        }
        if (D_801AAF4C == 0) {
            s32 i;

            // The match needs the count to go down.
            i = 2;
            do {
                func_801A5B88_ret *ray = func_801A5B88();
                MATRIX rx;
                MATRIX rz;
                s16 angle;
                s16 roll;

                if (ray == NULL) {
                    break;
                }
                angle = rand() * 300 / 32768 + 200;
                roll = rand();
                effectMatrixSetRotX(angle, &rx);
                effectMatrixSetRotZ(roll, &rz);
                MulMatrix0(&rz, &rx, (MATRIX *)ray->unk8);
                *(s32 *)&ray->unk0 = 0; // clears unk0 and unk2 as one word
                ray->unk4 = 0x1000;
                ray->unk6 = 0x20;
                ray->unk1A = -ray->unk8[0][2] >> 5;
                ray->unk1C = -ray->unk8[1][2] >> 5;
                ray->unk1E = -ray->unk8[2][2] >> 5;
            } while (--i != 0);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = 0;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = 0x1000;
        req.unk20 = D_801B1AE4;
        req.unk28 = -0x400;
        req.unk2C = D_801B1C74->unk6CB8;
        scale = ONE - rcos((time << 10) / 70);
        scale = ONE - rcos(scale >> 2);
        scale = ONE - rcos(scale >> 2);
        scale = ONE - rcos(scale >> 2);
        D_801DB8B8 = scale + 0x200;
        req.unk24 = (EffectTri *)D_800FA5F0;
        func_801A34BC(arg0->unk48, func_801A82A0, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk24;
    }
    time = arg0->unkC - 532;
    if (time < 20) {
        func_801A42C0(time, 255, 255, 255, 8, 4, 8);
        if (time == 10) {
            s32 i;

            D_800E3D78 = D_800E3D88;
            D_800E3D70 = D_800E3D80;
            D_801B1ACE = 0;
            D_801B1ACF = 0;
            D_800F02A0 = D_800F02B8;
            for (i = 0; i < arg0->unkE; i++) {
                func_801A8400_target *target = &arg0->unk24[i];

                target->unk0->pos = target->unk4;
                target->unk0->unk030 = NULL;
            }
            D_801B1A60->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            D_801B1A60->pos = arg0->unk14;
            D_801B1A60->unk030 = NULL;
            func_801A442C();
            func_801A4510();
            func_800C2AB0(D_801B1A60, 1);
        }
    }
    if (D_801B1ACC != 0) {
        func_801A6850();
    }
    if (D_801B1ACD != 0) {
        func_801A587C();
    } else {
        if (D_801B1ACE != 0) {
            func_801A4EDC();
        }
        if (D_801B1ACF != 0) {
            func_801A5EA8();
        }
    }
    if (arg0->unkC == 0) {
        func_801A3C2C(0x187, D_801B1C74->unk27690.byte, 2);
        func_801A3C2C(0x188, D_801B1C74->unk27690.byte, 2);
        func_801A3C2C(0x189, D_801B1C74->unk27690.byte, 5);
    } else if (arg0->unkC == 31) {
        if (func_801A3D10() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 166) {
        func_801A3C2C(0x18A, D_801B1C74->unk27690.byte, 5);
    } else if (arg0->unkC == 237) {
        if (func_801A3D10() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 543) {
        func_801A3C2C(0x168, D_801B1C74->unk7648[0], 1);
        func_801A3C2C(0x169, D_801B1C74->unk7648[0], 1);
        func_801A3C2C(0x16A, D_801B1C74->unk7648[0], 0);
    }
    func_801A3C64();
    if (D_801B1ACC != 0) {
        func_801A6AAC();
    }
    if (D_801B1ACD != 0) {
        func_801A5AF8();
    } else {
        if (D_801B1ACE != 0) {
            func_801A52F4();
        }
        if (D_801B1ACF != 0) {
            func_801A5FF8();
        }
    }
    func_801A75D0();
    if (arg0->unkC == 548) {
        stopVibration(arg0->unk10);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801B0D4C, 0, 0x80);
    } else if (arg0->unkC == 97) {
        func_800C4764(D_801B0F80, 0, 0x80);
    } else if (arg0->unkC == 167) {
        func_800C4764(D_801B1258, 0, 0x80);
    } else if (arg0->unkC == 238) {
        func_800C4764(D_801B145C, 0, 0x80);
    } else if (arg0->unkC == 342) {
        func_800C4764(D_801B1684, 0, 0x80);
    } else if (arg0->unkC == 457) {
        func_800C4764(D_801B17CC, 0, 0x80);
    }
    if (arg0->unkC == 32) {
        s32 i;

        for (i = 0; i < arg0->unkE; i++) {
            func_801A8400_target *target = &arg0->unk24[i];

            target->unk0->pos = target->unk4;
            target->unk0->pos.vz += 10000;
        }
        D_801B1A60->pos = arg0->unk14;
    }
    {
    func_801A4568_arg0 cameraA;
    func_801A4568_arg0 cameraB;
    func_801A4568_arg0 cameraC;
    func_801A4568_arg0 cameraD;
    func_801A4568_arg0 cameraE;
    func_801A4568_arg0 cameraF;
    func_801A4568_arg0 cameraG;
    func_801A4568_arg0 cameraH;
    func_801A4568_arg0 cameraI;
    func_801A4568_arg0 cameraJ;
    func_801A4568_arg0 cameraK;
    func_801A4568_arg0 cameraL;
    func_801A4568_arg0 cameraM;
    func_801A4568_arg0 cameraN;
    func_801A4568_arg0 cameraO;
    func_801A4568_arg0 cameraP;
    SVECTOR unusedA; // these two are never used either
    SVECTOR unusedB;

    time = arg0->unkC;
    if (time < 31) {
        if (time == 0) {
            func_800BD594();
            D_800F02A0 = 0;
        }
        cameraA.unk0.unk0 = D_801B1AD4.vx - 17;
        cameraA.unk0.unk2 = -4259;
        cameraA.unk0.unk4 = D_801B1AD4.vz - 3499;
        cameraA.unk6.unk0 = D_801B1AD4.vx + 798;
        cameraA.unk6.unk2 = -559;
        cameraA.unk6.unk4 = D_801B1AD4.vz + 7315;
        cameraB.unk0.unk0 = D_801B1AD4.vx + 36;
        cameraB.unk0.unk2 = -1007;
        cameraB.unk0.unk4 = D_801B1AD4.vz + 6783;
        cameraB.unk6.unk0 = D_801B1AD4.vx - 83;
        cameraB.unk6.unk2 = -1416;
        cameraB.unk6.unk4 = D_801B1AD4.vz + 13919;
        func_801A46A8(&cameraA, &cameraB, 0, 0, rsin((time << 12) / 120));
    } else if (time == 31) {
        D_800E3D78.vx = D_801B1AD4.vx - 40;
        D_800E3D78.vy = -3655;
        D_800E3D78.vz = D_801B1AD4.vz + 1310;
        D_800E3D70.vx = D_801B1AD4.vx - 265;
        D_800E3D70.vy = -5128;
        D_800E3D70.vz = D_801B1AD4.vz + 6947;
    }
    if (arg0->unkC == 54) {
        D_800E3D78.vx = D_801B1AD4.vx;
        D_800E3D78.vy = -996;
        D_800E3D78.vz = D_801B1AD4.vz + 6436;
        D_800E3D70.vx = D_801B1AD4.vx;
        D_800E3D70.vy = -5086;
        D_800E3D70.vz = D_801B1AD4.vz - 25274;
    }
    time = arg0->unkC - 66;
    if (time < 30) {
        cameraC.unk0.unk0 = D_801B1AD4.vx + 782;
        cameraC.unk0.unk2 = 618;
        cameraC.unk0.unk4 = D_801B1AD4.vz - 153;
        cameraC.unk6.unk0 = D_801B1AD4.vx + 841;
        cameraC.unk6.unk2 = -685;
        cameraC.unk6.unk4 = D_801B1AD4.vz + 4907;
        cameraD.unk0.unk0 = D_801B1AD4.vx + 44;
        cameraD.unk0.unk2 = 15;
        cameraD.unk0.unk4 = D_801B1AD4.vz - 226;
        cameraD.unk6.unk0 = D_801B1AD4.vx + 253;
        cameraD.unk6.unk2 = -125;
        cameraD.unk6.unk4 = D_801B1AD4.vz + 2211;
        func_801A4568(&cameraC, &cameraD, 0, 0, time, 30);
    }
    time = arg0->unkC - 96;
    if (time < 26) {
        cameraE.unk0.unk0 = D_801B1AD4.vx - 1530;
        cameraE.unk0.unk2 = 157;
        cameraE.unk0.unk4 = D_801B1AD4.vz + 1092;
        cameraE.unk6.unk0 = D_801B1AD4.vx + 1576;
        cameraE.unk6.unk2 = -172;
        cameraE.unk6.unk4 = D_801B1AD4.vz + 2995;
        cameraF.unk0.unk0 = D_801B1AD4.vx - 736;
        cameraF.unk0.unk2 = 31;
        cameraF.unk0.unk4 = D_801B1AD4.vz + 261;
        cameraF.unk6.unk0 = D_801B1AD4.vx + 594;
        cameraF.unk6.unk2 = 30;
        cameraF.unk6.unk4 = D_801B1AD4.vz + 2272;
        func_801A4568(&cameraE, &cameraF, -0x40, 0x120, time, 26);
    }
    time = arg0->unkC - 122;
    if (time < 22) {
        cameraG.unk0.unk0 = D_801B1AD4.vx - 736;
        cameraG.unk0.unk2 = 31;
        cameraG.unk0.unk4 = D_801B1AD4.vz + 261;
        cameraG.unk6.unk0 = D_801B1AD4.vx + 594;
        cameraG.unk6.unk2 = 30;
        cameraG.unk6.unk4 = D_801B1AD4.vz + 2272;
        cameraH.unk0.unk0 = D_801B1AD4.vx - 517;
        cameraH.unk0.unk2 = 230;
        cameraH.unk0.unk4 = D_801B1AD4.vz + 150;
        cameraH.unk6.unk0 = D_801B1AD4.vx + 586;
        cameraH.unk6.unk2 = -425;
        cameraH.unk6.unk4 = D_801B1AD4.vz + 1816;
        func_801A4568(&cameraG, &cameraH, -0x4A0, -0x560, time, 22);
    }
    time = arg0->unkC - 144;
    if (time < 22) {
        cameraI.unk0.unk0 = D_801B1AD4.vx - 152;
        cameraI.unk0.unk2 = -90;
        cameraI.unk0.unk4 = D_801B1AD4.vz + 326;
        cameraI.unk6.unk0 = D_801B1AD4.vx + 220;
        cameraI.unk6.unk2 = 53;
        cameraI.unk6.unk4 = D_801B1AD4.vz + 1184;
        cameraJ.unk0.unk0 = D_801B1AD4.vx + 70;
        cameraJ.unk0.unk2 = -350;
        cameraJ.unk0.unk4 = D_801B1AD4.vz + 327;
        cameraJ.unk6.unk0 = D_801B1AD4.vx + 973;
        cameraJ.unk6.unk2 = 170;
        cameraJ.unk6.unk4 = D_801B1AD4.vz + 2983;
        func_801A4568(&cameraI, &cameraJ, -0x9C0, -0x9C0, time, 22);
    }
    if (arg0->unkC == 166) {
        D_800E3D78.vx = D_801B1AD4.vx + 380;
        D_800E3D78.vy = -2871;
        D_800E3D78.vz = D_801B1AD4.vz + 4055;
        D_800E3D70.vx = D_801B1AD4.vx - 5220;
        D_800E3D70.vy = -10546;
        D_800E3D70.vz = D_801B1AD4.vz + 10747;
        D_800F02A0 = 0;
    }
    time = arg0->unkC - 197;
    if (time < 40) {
        cameraK.unk0.unk0 = D_801B1AD4.vx + 377;
        cameraK.unk0.unk2 = -2235;
        cameraK.unk0.unk4 = D_801B1AD4.vz + 3760;
        cameraK.unk6.unk0 = D_801B1AD4.vx + 462;
        cameraK.unk6.unk2 = -2923;
        cameraK.unk6.unk4 = D_801B1AD4.vz + 13202;
        cameraL.unk0.unk0 = D_801B1AD4.vx + 329;
        cameraL.unk0.unk2 = 266;
        cameraL.unk0.unk4 = D_801B1AD4.vz - 542;
        cameraL.unk6.unk0 = D_801B1AD4.vx + 403;
        cameraL.unk6.unk2 = -7836;
        cameraL.unk6.unk4 = D_801B1AD4.vz + 11602;
        func_801A4568(&cameraK, &cameraL, 0, 0, time, 40);
    }
    if (arg0->unkC == 237) {
        D_800E3D78.vx = D_801B1AD4.vx + 268;
        D_800E3D78.vy = -155;
        D_800E3D78.vz = D_801B1AD4.vz - 50;
        D_800E3D70.vx = D_801B1AD4.vx - 283;
        D_800E3D70.vy = 319;
        D_800E3D70.vz = D_801B1AD4.vz + 1447;
        D_800F02A0 = 0x6C0;
    } else if (arg0->unkC == 263) {
        D_800E3D78.vx = D_801B1AD4.vx - 192;
        D_800E3D78.vy = -103;
        D_800E3D78.vz = D_801B1AD4.vz + 70;
        D_800E3D70.vx = D_801B1AD4.vx + 521;
        D_800E3D70.vy = 131;
        D_800E3D70.vz = D_801B1AD4.vz + 1438;
        D_800F02A0 = 0x4E0;
    } else if (arg0->unkC == 289) {
        D_800E3D78.vx = D_801B1AD4.vx - 192;
        D_800E3D78.vy = -103;
        D_800E3D78.vz = D_801B1AD4.vz + 70;
        D_800E3D70.vx = D_801B1AD4.vx + 516;
        D_800E3D70.vy = 125;
        D_800E3D70.vz = D_801B1AD4.vz + 1433;
        D_800F02A0 = 0x1000;
    } else if (arg0->unkC == 315) {
        D_800E3D78.vx = D_801B1AD4.vx + 321;
        D_800E3D78.vy = 75;
        D_800E3D78.vz = D_801B1AD4.vz - 101;
        D_800E3D70.vx = D_801B1AD4.vx + 38;
        D_800E3D70.vy = 141;
        D_800E3D70.vz = D_801B1AD4.vz + 1696;
        D_800F02A0 = 0xEA0;
    }
    time = arg0->unkC - 341;
    if (time < 60) {
        cameraM.unk0.unk0 = D_801B1ADC.vx - 32;
        cameraM.unk0.unk2 = 2602;
        cameraM.unk0.unk4 = D_801B1ADC.vz - 743;
        cameraM.unk6.unk0 = D_801B1ADC.vx + 416;
        cameraM.unk6.unk2 = -10285;
        cameraM.unk6.unk4 = D_801B1ADC.vz - 17181;
        cameraN.unk0.unk0 = D_801B1ADC.vx - 100;
        cameraN.unk0.unk2 = -1132;
        cameraN.unk0.unk4 = D_801B1ADC.vz + 1646;
        cameraN.unk6.unk0 = D_801B1ADC.vx + 237;
        cameraN.unk6.unk2 = -5798;
        cameraN.unk6.unk4 = D_801B1ADC.vz - 12426;
        func_801A4568(&cameraM, &cameraN, 0, 0, time, 60);
    }
    time = arg0->unkC - 401;
    if (time < 68) {
        s32 level = (time << 10) / 68;

        cameraO.unk0.unk0 = D_801B1ADC.vx - 75;
        cameraO.unk0.unk2 = -212;
        cameraO.unk0.unk4 = D_801B1ADC.vz + 3066;
        cameraO.unk6.unk0 = D_801B1ADC.vx + 42;
        cameraO.unk6.unk2 = -1223;
        cameraO.unk6.unk4 = D_801B1ADC.vz + 874;
        cameraP.unk0.unk0 = D_801B1ADC.vx - 905;
        cameraP.unk0.unk2 = 203;
        cameraP.unk0.unk4 = D_801B1ADC.vz + 2704;
        cameraP.unk6.unk0 = D_801B1ADC.vx + 143;
        cameraP.unk6.unk2 = -8524;
        cameraP.unk6.unk4 = D_801B1ADC.vz - 5113;
        func_801A46A8(&cameraO, &cameraP, 0, 0, ONE - rcos(level));
    }
    if (arg0->unkC == 471) {
        D_800E3D78.vx = D_801B1ADC.vx;
        D_800E3D78.vy = 0;
        D_800E3D78.vz = D_801B1ADC.vz + 2713;
        D_800E3D70.vx = D_801B1ADC.vx;
        D_800E3D70.vy = -6081;
        D_800E3D70.vz = D_801B1ADC.vz + 56;
    }
    }
    if (arg0->unkC == 548) {
        func_800C00D8(D_801B1A5C->anims->parts, D_801B1A5C->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC >= 552) {
        if (func_801A3E88(2) == 0) {
            arg0->unkC = 562;
            return 0;
        }
        return 2;
    }
    return 0;
}

s32 func_801AA928(func_801AA928_arg0 *arg0) {
    func_801AA928_bounds bounds;
    SVECTOR pos;
    func_801A8400_arg0 *task;
    func_801A8400_target *target;
    func_801A7298_star *star;
    D_801B1B14_Entry *ring;
    s32 tasks;
    s32 angleX;
    s32 angleY;
    s32 dist;
    s32 i;
    s32 j;
    s32 k;

    if (arg0->unk10 != 0) {
        D_801B1AD0 = D_801B1C74->unk7648[0];
        arg0->unk10 = 0;
    } else {
        D_801B1AD0 = D_801B1C74->unk7648[1];
        arg0->unk10 = 1;
    }
    if (arg0->unkC == 1 && D_801AAF4C == 0 && arg0->unkF == 0) {
        arg0->unkF = 1;
        func_801A445C();
        func_800B2A00(&D_801B1A74, D_801B1C74, sizeof(D_801B1C74->unk0), 1);
        task = func_800B2A84(&D_801B1A74, func_801A8400);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
        task->unk10 = startVibration(D_801AAF50, 1, 0x80);
        task->unkE = D_801B1A5C->anims->unk010;
        bounds.unk0 = bounds.unk2 = bounds.unk4 = 0x7FFF;
        bounds.unk6 = bounds.unk8 = bounds.unkA = -0x7FFF;
        for (i = 0; i < task->unkE; i++) {
            target = &task->unk24[i];
            target->unk0 = &D_800EF2D0[D_801B1A5C->anims->parts[i].half[0].unk0];
            target->unk4 = target->unk0->pos;
            func_800C6DEC(target->unk0, &pos);
            if (pos.vx < bounds.unk0) {
                bounds.unk0 = pos.vx;
            }
            if (pos.vx > bounds.unk6) {
                bounds.unk6 = pos.vx;
            }
            if (pos.vy < bounds.unk2) {
                bounds.unk2 = pos.vy;
            }
            if (pos.vy > bounds.unk8) {
                bounds.unk8 = pos.vy;
            }
            if (pos.vz < bounds.unk4) {
                bounds.unk4 = pos.vz;
            }
            if (pos.vz > bounds.unkA) {
                bounds.unkA = pos.vz;
            }
        }
        task->unk1C.vx = D_801B1ADC.vx = (bounds.unk0 + bounds.unk6) / 2;
        task->unk1C.vy = D_801B1ADC.vy = (bounds.unk2 + bounds.unk8) / 2;
        task->unk1C.vz = D_801B1ADC.vz = (bounds.unk4 + bounds.unkA) / 2;
        task->unk14 = D_801B1A60->pos;
        D_801B1AD4 = task->unk14;
        func_801A3B1C((D_801B1C78_Struct *)D_801B1C74->unk27648);
        star = D_801B1C74->unkDB8[0];
        for (k = 0; k < 8; k++) {
            ring = &D_801B1B14[k];
            ring->unk8 = ring->unkA = 0;
            // The match needs the count to go down.
            for (j = 128; j != 0; j--, star++) {
                angleX = rand() * 1600 / 32768 - 800;
                angleY = (rand() & 0xFFF) - 0x800;
                func_801A4974(angleX, angleY, &star->unk0);
                star->unk0.pad = SquareRoot0(angleX * angleX + angleY * angleY);
                dist = rand() / 2 + 12000;
                star->unk0.vx = star->unk0.vx * dist >> 12;
                star->unk0.vy = star->unk0.vy * dist >> 12;
                star->unk0.vz = star->unk0.vz * dist >> 12;
                star->unk8 = ring->unk0;
                star->unk8.cd = rand();
                star->unkC = ring->unk4;
                star->unkC.cd += rand() * star->unkC.cd >> 17;
            }
        }
    }
    if (arg0->unkF != 0) {
        tasks = func_800B2B68(&D_801B1A74);
        func_800B2B68(&D_801B1A64);
    }
    if (D_801AAF4C != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && tasks == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801AAE78(EffectAnimSet *arg0) {
    func_801AA928_arg0 *task;

    func_800BB084(&D_801B9C98);
    D_801B1C74 = &D_801B9C98;
    D_801B1A5C = arg0;
    D_801B1A60 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B1A84, &D_801B1A94, sizeof(D_801B1A94), 1);
    task = func_800B2A84(&D_801B1A84, func_801AA928);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801B1A84;
}
