/**
 * @file effect_065_2990.c
 * @brief Great Attractor
 */
#include "common.h"
#include "battle.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "peripherals/vibration.h"
#include "effect/lib/rot.h"
#include "effect/effect_065_2990.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_ldv3_block.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4568_vec;

typedef struct {
    /** 0x0 */ func_801A4568_vec unk0;
    /** 0x6 */ func_801A4568_vec unk6;
} func_801A4568_arg0;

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
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[232];
} func_801A3038_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B1C78_Entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ CVECTOR unkC;
} func_801A7298_star;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B1C78_Entry unk8[0];
} D_801B1C78_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8[3][3];
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801B1AC4_Entry; /* 0x20 */

// The two meshes that an entry of D_801B1AC0 or D_801B1AC4 is drawn from.
typedef struct {
    /** 0x000 */ s32 unk0;
    /** 0x004 */ s32 unk4;
    /** 0x008 */ SVECTOR unk8[0x55];
    /** 0x2B0 */ s32 unk2B0[2];
} func_801A4EDC_model; /* 0x2B8 */

typedef struct {
    /** 0x000 */ s32 unk0;
    /** 0x004 */ s32 unk4;
    /** 0x008 */ SVECTOR unk8[0x2D];
} func_801A5EA8_model; /* 0x170 */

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
} D_801B1AC0_Entry; /* 0x16 */

typedef struct D_801B1AB8_Entry {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ union {
        s32 word;
        s16 half[2];
    } unk10;
    /** 0x14 */ struct D_801B1AB8_Entry *unk14;
} D_801B1AB8_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ D_801B1AB8_Entry *unk0;
    /** 0x04 */ D_801B1AB8_Entry *unk4;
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
} D_801B1ABC_Entry; /* 0x38 */

typedef struct {
    /** 0x0 */ BattleEffectSlot *unk0;
    /** 0x4 */ SVECTOR unk4;
} func_801A8400_target; /* 0xC */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18[0x1A0 / 4];
} func_801A830C_arg0; /* 0x1B8 */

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
    /** 0x04DB8 */ u8 unk4DB8[0x6CB8 - 0x4DB8];
    /** 0x06CB8 */ SVECTOR unk6CB8[0x132];
    /** 0x07648 */ u8 unk7648[2][0x10000];
    /** 0x27648 */ D_801B1C78_Struct unk27648;
    /** 0x27650 */ D_801B1C78_Entry unk27650[8];
    // The files of the attack are read to here. They start with the offsets of what is in them.
    /** 0x27690 */ union {
        D_801B1AC4_Entry part[64];
        s32 offsets[8];
        u8 bytes[0x36620 - 0x27690];
    } unk27690;
    /** 0x36620 */ s32 unk36620[0xF38 / 4];
    /** 0x37558 */ s32 unk37558[0xF38 / 4];
    /** 0x38490 */ s32 unk38490[0xF38 / 4];
    /** 0x393C8 */ s32 unk393C8[0xA38 / 4];
    /** 0x39E00 */ func_801A4EDC_model unk39E00[8];
    /** 0x3B3C0 */ func_801A5EA8_model unk3B3C0;
    /** 0x3B530 */ union {
        D_801B1AC0_Entry part[128];
        D_801B1AB8_Entry trail[256];
    } unk3B530;
    /** 0x3CD30 */ D_801B1ABC_Entry unk3CD30[32];
    /** 0x3D430 */ func_801A830C_arg0 unk3D430[8];
    /** 0x3E1F0 */ SVECTOR unk3E1F0[128];
} D_801B9C98_Struct;

extern D_801B9C98_Struct D_801B9C98;

extern D_801B9C98_Struct *D_801B1C74;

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

extern D_801B1C78_Struct *D_801B1C78;

void func_801A3C64(void);

#define FUNC_801A3F1C_COLOR_FT4 0x2E909090

extern void *D_801B1AD0;

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B1B14_Entry;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 unk60;
} func_801A7298_work;

extern D_801B1B14_Entry D_801B1B14[8];

// An EffectDrawRequest that holds its matrix instead of pointing to it, and more after that.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ EffectTri *unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR *unk2C;
} func_801A2BB4_arg2; /* 0x30 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
} func_801A4BD0_rec; /* 0x1C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_801A5C1C_rec; /* 0x24 */

typedef struct {
    /** 0x00 */ SVECTOR *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_801A4BD0_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ func_801A4EDC_model *unk40[8];
    /** 0x60 */ func_801A4BD0_arg0 unk60;
} func_801A4EDC_work; /* 0x78 */

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ func_801A4BD0_arg0 unk10;
} func_801A5EA8_work; /* 0x28 */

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
    /** 0x50 */ func_801A61E0_arg0 unk50[16];
} func_801A63F0_arg0; /* 0x190 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_801A70EC_work; /* 0x8C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A77D8_arg0;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ func_801A2ABC_arg0 unk30;
} func_801A789C_work; /* 0x9C */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
} func_801A7A64_arg2;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ MATRIX unk50;
    /** 0x70 */ func_801A2ABC_arg0 unk70;
} func_801A7A64_work; /* 0xDC */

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
} func_801A8020_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ func_801A2ABC_arg0 unk28;
} func_801A8020_work; /* 0x94 */

// Which of the particle kinds are drawn.
typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
} D_801B1ACC_Struct;

#define D_801B1AC0_COUNT 128
#define D_801B1AC4_COUNT 64
#define D_801B1AC8_COUNT 128
#define D_801B1AB8_COUNT 256
#define D_801B1ABC_COUNT 32

extern u8 D_801AAF3C[];
extern BattleSpriteAnim D_801AB0EC;
extern func_801A77D8_arg0 D_801AE40C;
extern func_801A77D8_arg0 D_801B02DC;
extern D_801B1AB8_Entry *D_801B1AB8;
extern D_801B1ABC_Entry *D_801B1ABC;
extern D_801B1AC0_Entry *D_801B1AC0;
extern D_801B1AC4_Entry *D_801B1AC4;
extern SVECTOR *D_801B1AC8;
extern SVECTOR D_801B1AD4;
extern u8 D_801B1AE4[];
extern s16 D_801B1B08;
extern u16 D_801B1B0A;
extern s16 D_801B1B0C;
extern s16 D_801B1B0E;
extern u8 D_801AAF50[];
extern s32 D_801AB1DC[];
extern s32 D_801ACB04[];
extern u8 D_801B0D4C[];
extern u8 D_801B0F80[];
extern u8 D_801B1258[];
extern u8 D_801B145C[];
extern u8 D_801B1684[];
extern u8 D_801B17CC[];
extern func_800B2A84_List D_801B1A64;
extern func_800B2A84_List D_801B1A74;
extern VECTOR D_801B1AA8;
extern D_801B1ACC_Struct D_801B1ACC;
extern SVECTOR D_801B1ADC;
extern SVECTOR D_801B1AF8;
extern SVECTOR D_801B1B00;
extern func_801A7A64_arg2 D_801B1B94[4];
extern func_801A8020_arg0 D_801B1BE4[4];
extern s32 D_801DB8B8;

static s32 func_801A6A80(void);
void *func_801A4BD0(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3);
void *func_801A5C1C(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT4 *arg3);
void func_801A63F0(func_801A63F0_arg0 *arg0, D_801B1AB8_Entry *arg1, s32 arg2);
void func_801A4E88(s32 arg0, MATRIX *arg1);
void *func_801A7298(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
s32 func_801A8400(func_801A8400_arg0 *arg0);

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
    MATRIX scaling;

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
        // The match needs pos stored a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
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
            scaling.m[0][0] = arg1->scale[0];
            scaling.m[1][1] = arg1->scale[1];
            scaling.m[2][2] = arg1->scale[2];
            scaling.m[1][0] = scaling.m[2][0] = scaling.m[0][1] = scaling.m[2][1] = scaling.m[0][2] = scaling.m[1][2] = 0;
            MulMatrix(&m, &scaling);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk1C = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk1C |= EFFECT_EMIT_OPAQUE | EFFECT_EMIT_G_OPAQUE;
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
    // The table is a string with a digit for each mesh.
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
    arg2->vx = (rsin(arg0) * arg1) >> 12;
    arg2->vz = (rcos(arg0) * arg1) >> 12;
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
    s32 *word = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    sine = (s16)rsin(arg0) * arg1 >> 12;
    cosine = (s16)rcos(arg0) * arg1 >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

void func_801A4AB4(void) {
    s32 i;

    // The match needs the count to go down.
    for (i = D_801B1AC0_COUNT - 1; i != -1; i--) {
        (D_801B1C74->unk3B530.part + i)->unk6 = 0;
    }
    D_801B1AC0 = D_801B1C74->unk3B530.part;
}

D_801B1AC0_Entry *func_801A4B08(void) {
    D_801B1AC0_Entry *entry = D_801B1AC0;
    s32 i;

    if (entry->unk6 == 0) {
found:
        if (entry >= &D_801B1C74->unk3B530.part[D_801B1AC0_COUNT - 1]) {
            D_801B1AC0 = D_801B1C74->unk3B530.part;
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
    for (entry = D_801B1C74->unk3B530.part, i = D_801B1AC0_COUNT; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void *func_801A4BD0(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    func_801A4BD0_rec *rec;
    SVECTOR *verts = arg0->unk0;
    s32 *data = arg0->unk4;
    s32 count = *data;
    s32 clip;
    s32 i;

    arg0->unk4 = data + 1;
    rec = (func_801A4BD0_rec *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&((s32 *)verts)[rec->unk4], &((s32 *)verts)[rec->unk6], &((s32 *)verts)[rec->unk8]);
        gte_rtpt();
        setlen(arg3, 9);
        *(s32 *)&arg3->r0 = rec->unk0;
        *(s32 *)&arg3->u0 = rec->unkC;
        *(s32 *)&arg3->u1 = rec->unk10;
        *(s32 *)&arg3->u2 = rec->unkA;
        gte_stflg(&arg0->unk14);
        if (arg0->unk14 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk8);
        if (arg0->unk8 < 0) {
            continue;
        }
        gte_stsxy3(&arg3->x0, &arg3->x1, &arg3->x2);
        gte_avsz3();
        clip = (u16)arg3->x0 > 320;
        if ((u16)arg3->x1 > 320) {
            clip |= 2;
        }
        if ((u16)arg3->x2 > 320) {
            clip |= 4;
        }
        if ((u16)arg3->y0 > 216) {
            clip |= 0x10;
        }
        if ((u16)arg3->y1 > 216) {
            clip |= 0x20;
        }
        if ((u16)arg3->y2 > 216) {
            clip |= 0x40;
        }
        if ((clip & 7) == 7 || (clip & 0x70) == 0x70) {
            continue;
        }
        gte_stotz(&arg0->unk10);
        *(s32 *)&arg3->r1 = rec->unk14;
        *(s32 *)&arg3->r2 = rec->unk18;
        addPrim(&arg1[arg0->unk10 >> arg2], arg3);
        arg3++;
    }
    arg0->unk4 = (s32 *)rec;
    return arg3;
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
    D_801B1AC0_Entry *part;
    func_801A4EDC_model *model;
    s32 offset;
    s32 i;

    work->unk40[0] = &D_801B1C74->unk39E00[0];
    work->unk40[1] = &D_801B1C74->unk39E00[1];
    work->unk40[2] = &D_801B1C74->unk39E00[2];
    work->unk40[3] = &D_801B1C74->unk39E00[3];
    work->unk40[4] = &D_801B1C74->unk39E00[4];
    work->unk40[5] = &D_801B1C74->unk39E00[5];
    work->unk40[6] = &D_801B1C74->unk39E00[6];
    work->unk40[7] = &D_801B1C74->unk39E00[7];
    // The match needs the count to go down.
    for (part = D_801B1C74->unk3B530.part, i = D_801B1AC0_COUNT - 1; i != -1; part++, i--) {
        if (part->unk6 != 0) {
            func_801A4E14(part->unk10, part->unkE, &work->unk0);
            func_801A4E88(part->unk12, &work->unk20);
            gte_MulMatrix0(&work->unk0, &work->unk20, &work->unk0);
            work->unk0.t[0] = part->unk0;
            work->unk0.t[1] = part->unk2;
            work->unk0.t[2] = part->unk4;
            gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk0);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            model = work->unk40[part->unk7];
            offset = model->unk0;
            work->unk60.unk0 = model->unk8;
            work->unk60.unk4 = (s32 *)((u8 *)model + offset + 0x18);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_801A4BD0(&work->unk60, D_800FA5E8->ot, 2, (POLY_GT3 *)D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_801A4EDC_work));
}

void func_801A52F4(void) {
    D_801B1AC0_Entry *part = D_801B1C74->unk3B530.part;
    s32 i;

    // The match needs the count to go down.
    for (i = D_801B1AC0_COUNT - 1; i != -1; i--) {
        if (part->unk6 != 0) {
            part->unk6--;
            if (part->unk6 == 0) {
                D_801B1AC0 = part;
            } else {
                part->unk10 += part->unk14;
                part->unk12 += part->unk15;
                part->unk0 += part->unk8;
                part->unk4 += part->unkC;
                part->unk2 += part->unkA;
            }
        }
        part++;
    }
}

void func_801A53BC(void) {
    SVECTOR *entry;
    s32 i;

    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3E1F0, i = D_801B1AC8_COUNT; i != 0; i--, entry++) {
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
    BattleSpritePrim *work;
    SVECTOR *entry;
    BattleSpriteAnim *anim;
    s32 *data;
    u16 *offsets;
    s32 *word;
    s32 count;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801B1C74->unk3E1F0;
    // The match needs both counts to go down.
    for (i = D_801B1AC8_COUNT; i != 0; entry++, i--) {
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
            anim = &D_801AB0EC;
            work->anim = anim;
            count = (s16)anim->frameCount;
            frame = (entry->pad - 1) % count;
            frame++;
            count -= frame;
            offsets = anim->offsets;
            data = (s32 *)((u8 *)anim + (s16)offsets[count]);
            work->sprites = (BattleSprite *)data;
            work->spriteCount = *data;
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

SVECTOR *func_801A5A64(void) {
    SVECTOR *entry = D_801B1AC8;
    s32 i;

    if (entry->pad == 0) {
found:
        if (entry >= &D_801B1C74->unk3E1F0[D_801B1AC8_COUNT - 1]) {
            D_801B1AC8 = D_801B1C74->unk3E1F0;
        } else {
            D_801B1AC8 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3E1F0, i = D_801B1AC8_COUNT; i != 0; i--, entry++) {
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
    for (entry = D_801B1C74->unk3E1F0, i = D_801B1AC8_COUNT; i != 0; i--, entry++) {
        if (entry->pad != 0) {
            entry->pad--;
        }
    }
}

void func_801A5B38(void) {
    s32 i;

    // The match needs the count to go down.
    for (i = D_801B1AC4_COUNT - 1; i != -1; i--) {
        (D_801B1C74->unk27690.part + i)->unk0.pad = 0;
    }
    D_801B1AC4 = D_801B1C74->unk27690.part;
}

D_801B1AC4_Entry *func_801A5B88(void) {
    D_801B1AC4_Entry *entry = D_801B1AC4;
    s32 i;

    if (entry->unk0.pad == 0) {
found:
        if (entry >= &D_801B1C74->unk27690.part[D_801B1AC4_COUNT - 1]) {
            D_801B1AC4 = D_801B1C74->unk27690.part;
        } else {
            D_801B1AC4 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk27690.part, i = D_801B1AC4_COUNT; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void *func_801A5C1C(func_801A4BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT4 *arg3) {
    func_801A5C1C_rec *rec;
    SVECTOR *verts = arg0->unk0;
    s32 *data = arg0->unk4;
    s32 count = *data;
    s32 clip;
    u32 uv23;
    s32 i;

    arg0->unk4 = data + 1;
    rec = (func_801A5C1C_rec *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&((s32 *)verts)[rec->unk4], &((s32 *)verts)[rec->unk6], &((s32 *)verts)[rec->unk8]);
        gte_rtpt();
        setlen(arg3, 12);
        *(s32 *)&arg3->r0 = rec->unk0;
        *(s32 *)&arg3->u0 = rec->unkC;
        *(s32 *)&arg3->u1 = rec->unk10;
        uv23 = rec->unk14;
        *(s32 *)&arg3->u2 = uv23;
        *(s32 *)&arg3->u3 = uv23 >> 16;
        gte_stflg(&arg0->unk14);
        if (arg0->unk14 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_stsxy3(&arg3->x0, &arg3->x1, &arg3->x2);
        gte_ldv0(&((s32 *)verts)[rec->unkA]);
        gte_rtps();
        clip = (u16)arg3->x0 > 320;
        if ((u16)arg3->x1 > 320) {
            clip |= 2;
        }
        if ((u16)arg3->x2 > 320) {
            clip |= 4;
        }
        if ((u16)arg3->y0 > 216) {
            clip |= 0x10;
        }
        if ((u16)arg3->y1 > 216) {
            clip |= 0x20;
        }
        if ((u16)arg3->y2 > 216) {
            clip |= 0x40;
        }
        gte_stsxy(&arg3->x3);
        gte_avsz4();
        if ((u16)arg3->x3 > 320) {
            clip |= 8;
        }
        if ((u16)arg3->y3 > 216) {
            clip |= 0x80;
        }
        if ((clip & 0xF) == 0xF || (clip & 0xF0) == 0xF0) {
            continue;
        }
        gte_stotz(&arg0->unk10);
        *(s32 *)&arg3->r1 = rec->unk18;
        *(s32 *)&arg3->r2 = rec->unk1C;
        *(s32 *)&arg3->r3 = rec->unk20;
        addPrim(&arg1[arg0->unk10 >> arg2], arg3);
        arg3++;
    }
    arg0->unk4 = (s32 *)rec;
    return arg3;
}
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5C1C);
#endif

void func_801A5EA8(void) {
    func_801A5EA8_model *model = &D_801B1C74->unk3B3C0;
    func_801A5EA8_work *work = func_800B3698(sizeof(func_801A5EA8_work));
    D_801B1AC4_Entry *entry = D_801B1C74->unk27690.part;
    s32 offset;
    s32 i;

    // The match needs the count to go down.
    for (i = D_801B1AC4_COUNT - 1; i != -1; entry++, i--) {
        if (entry->unk0.pad != 0) {
            gte_SetRotMatrix(entry->unk8);
            work->unk0.vx = entry->unk0.vx;
            work->unk0.vy = entry->unk0.vy;
            work->unk0.vz = entry->unk0.vz;
            // The macro wants a matrix, and the translation would be its last three words.
            gte_SetTransMatrix((s32 *)&work->unk0 - 5);
            offset = model->unk0;
            work->unk10.unk0 = model->unk8;
            work->unk10.unk4 = (s32 *)((u8 *)model + offset + 0x1C);
            D_801B1AD0 = func_801A5C1C(&work->unk10, D_800FA5E8->ot, 4, D_801B1AD0);
        }
    }
    func_800B36B8(sizeof(func_801A5EA8_work));
}

void func_801A5FF8(void) {
    D_801B1AC4_Entry *entry = D_801B1C74->unk27690.part;
    s32 i;

    // The match needs the count to go down.
    for (i = D_801B1AC4_COUNT - 1; i != -1; i--) {
        if (entry->unk0.pad != 0) {
            entry->unk0.pad--;
            if (entry->unk0.pad == 0) {
                D_801B1AC4 = entry;
            } else {
                entry->unk0.vx += entry->unk1A;
                entry->unk0.vz += entry->unk1E;
                entry->unk0.vy += entry->unk1C;
            }
        }
        entry++;
    }
}

void func_801A6090(s16 arg0, s16 arg1, s16 arg2) {
    D_801B1AB8_Entry *point;
    D_801B1ABC_Entry *entry;
    s32 i;

    D_801B1B08 = 15 - arg0;
    D_801B1B0A = (1 << arg0) / 2;
    D_801B1B0C = arg1;
    D_801B1B0E = arg2;
    // The match needs both counts to go down.
    for (point = D_801B1AB8 = D_801B1C74->unk3B530.trail, i = D_801B1AB8_COUNT; i != 0; i--, point++) {
        point->unk0.pad = -1;
    }
    for (entry = D_801B1ABC = D_801B1C74->unk3CD30, i = D_801B1ABC_COUNT; i != 0; i--, entry++) {
        entry->unk0 = NULL;
    }
}

static D_801B1AB8_Entry *func_801A6148(void) {
    D_801B1AB8_Entry *entry = D_801B1AB8;
    s32 i;

    if (entry->unk0.pad == -1) {
found:
        if (entry >= &D_801B1C74->unk3B530.trail[D_801B1AB8_COUNT - 1]) {
            D_801B1AB8 = D_801B1C74->unk3B530.trail;
        } else {
            D_801B1AB8 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3B530.trail, i = D_801B1AB8_COUNT; i != 0; i--, entry++) {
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

#ifdef NON_MATCHING
void func_801A63F0(func_801A63F0_arg0 *arg0, D_801B1AB8_Entry *arg1, s32 arg2) {
    func_801A61E0_arg0 *point = arg0->unk50;
    func_801A61E0_arg0 *next;
    D_801B5C7C_Entry *sine = D_801B5C7C;
    s32 step = 0x800 / arg2;
    POLY_GT4 *poly;
    s32 index;
    s32 t;
    s32 depth;
    s32 i;

    do {
        index = arg1->unk8.pad;
        t = ONE - index;
        gte_lddp(index);
        gte_ldsv(&arg0->unkC);
        gte_gpf1();
        gte_lddp(t);
        gte_ldsv(&arg1->unk0);
        gte_gpl1();
        gte_stsv(&arg0->unk1C);
        gte_lddp(t);
        gte_ldsv(&arg0->unk14);
        gte_gpf1();
        gte_lddp(index);
        gte_ldsv(&arg1->unk0);
        gte_gpl1();
        gte_stsv(&arg0->unk24);
        gte_lddp(index);
        gte_ldsv(&arg0->unk1C);
        gte_gpf1();
        gte_lddp(t);
        gte_ldsv(&arg0->unk24);
        gte_gpl1();
        gte_stsv(&arg0->unk1C);
        gte_ldv0(&arg0->unk1C);
        gte_rtps();
        gte_stsxy(&point->unk0.vx);
        gte_stszotz((s32 *)&point->unk0.vz);
        point->unk0.pad = (arg1->unk0.pad * sine->unk0) >> 12;
        sine += step;
        t = (u16)arg1->unk10.half[0];
        index = (s16)t >> 12;
        t &= 0xFFF;
        depth = ONE - t;
        gte_lddp(depth);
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
    i = arg2 - 2;
    point = &arg0->unk50[1];
    while (--i != -1) {
        next = point + 1;
        func_801A61E0(point, next, &arg0->unk4, &arg0->unk4);
        point = next;
    }
    func_801A61E0(point, NULL, &arg0->unk4, NULL);
    point = arg0->unk50;
    i = arg2 - 1;
    while (--i != -1) {
        if (point[0].unk0.vz > 0 && point[1].unk0.vz > 0) {
            poly = D_801B1AD0;
            D_801B1AD0 = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&point[0].unk0.vx;
            *(s32 *)&poly->u0 = 0x3F54A048;
            *(s32 *)&poly->u1 = 0xB6A078;
            *(s16 *)&poly->u2 = -0x5FB8;
            *(s16 *)&poly->u3 = -0x5F88;
            *(s32 *)&poly->x1 = *(s32 *)&point[0].unk8;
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
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A63F0);
#endif

void func_801A6850(void) {
    D_801B1ABC_Entry *entry = D_801B1C74->unk3CD30;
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
    for (i = D_801B1ABC_COUNT; i != 0; i--) {
        if (entry->unk0 != NULL && entry->unk34 >= 2) {
            if (entry->unk36 < ONE) {
                gte_lddp(entry->unk36);
                k = 3;
                do {
                    gte_ldcv(&work->unk2C[k]);
                    gte_gpf1();
                    gte_stcv(&work->unk3C[k]);
                } while (--k != -1);
            } else {
                j = 3;
                do {
                    *(s32 *)&work->unk3C[j] = *(s32 *)&work->unk2C[j];
                } while (--j != -1);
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
    D_801B1ABC_Entry *entry = D_801B1C74->unk3CD30;
    D_801B1AB8_Entry *point;
    s32 i;

    // The original counts down.
    for (i = D_801B1ABC_COUNT; i != 0; entry++, i--) {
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
            gte_lddp(((s16 *)D_801B5C7C)[(s16)(entry->unk18.pad & ~1)]);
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

D_801B1AB8_Entry *func_801A6F54(D_801B1ABC_Entry *arg0) {
    D_801B1ABC_Entry *entry = D_801B1ABC;
    D_801B1AB8_Entry *point;
    s32 i;

    if (entry->unk0 == NULL) {
found:
        if (entry >= &D_801B1C74->unk3CD30[D_801B1ABC_COUNT - 1]) {
            D_801B1ABC = D_801B1C74->unk3CD30;
        } else {
            D_801B1ABC = entry + 1;
        }
        goto alloc;
    }
    // The match needs the count to go down.
    for (entry = D_801B1C74->unk3CD30, i = D_801B1ABC_COUNT; i != 0; i--, entry++) {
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

EffectTri *func_801A70EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8, EffectTri *arg9) {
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
    *(s32 *)&work->unk20.unk20 = 0; // clears unk22 too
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
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk28 = 0;
    req.unk2A = arg1 << 5;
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
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk28 = 0;
    req.unk24 = D_801B1AD0;
    func_801A34BC(arg0->unk48, func_801A2BB4, (EffectDrawRequest *)&req);
    D_801B1AD0 = req.unk24;
}

static void func_801A77D8(func_801A77D8_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    SVECTOR *vert = arg0->unk8;
    s32 count = arg0->unk4;

    do {
        arg1->vx = vert->vx * 2 + (((s16 *)D_801B5C7C)[-(s16)(vert->vz & ~1)] * arg2 >> 12);
        arg1->vy = vert->vy * 2 + (((s16 *)D_801B5C7C)[-(s16)(vert->vz & ~1)] * arg3 >> 12);
        arg1->vz = vert->vz * 8;
        vert++;
        arg1++;
    } while (--count != 0);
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
    *(s32 *)&work->unk30.unk20 = 0; // clears unk22 too
    work->unk30.unk18 = -0x800;
    D_801B1AD0 = func_801A4FD4(&work->unk30, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A789C_work));
}

static void func_801A79E0(func_801A77D8_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    SVECTOR *vert = arg0->unk8;
    s32 count = arg0->unk4;

    do {
        arg1->vx = vert->vx + (D_801B5C7C[(vert->vz * arg3 >> 12) & 0xFFF].unk0 * arg2 >> 12);
        arg1->vy = vert->vy;
        arg1->vz = vert->vz;
        vert++;
        arg1++;
    } while (--count != 0);
}

void func_801A7A64(SVECTOR *arg0, SVECTOR *arg1, func_801A7A64_arg2 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6) {
    func_801A7A64_work *work = func_800B3698(sizeof(func_801A7A64_work));
    s32 depth = -0x800;
    s32 length;
    s32 rest;
    s32 x;
    s32 y;
    s32 z;

    arg3 = ONE - arg3;
    arg4 = ONE - arg4;
    x = arg2->unk0;
    x = x * arg3 / ONE + arg1->vx;
    y = arg2->unk2;
    y = y * arg3 / ONE + arg1->vy;
    z = arg2->unk4;
    z = z * arg3 / ONE + arg1->vz;
    work->unk0.vx = x - arg0->vx;
    work->unk0.vy = y - arg0->vy;
    work->unk0.vz = arg0->vz - z;
    length = func_800B51F8(&work->unk0, &work->unk10);
    rest = arg2->unkC - length;
    if (arg4 < 0x800) {
        depth -= (0x800 - arg4) * 2;
        arg4 = ONE - rcos(arg4 / 2);
        rest = rest * arg4 >> 12;
        length = length * arg4 / ONE;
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
    *(s32 *)&work->unk70.unk20 = 0; // clears unk22 too
    work->unk70.unk18 = -0x800;
    D_801B1AD0 = func_801A4FD4(&work->unk70, D_800FA5E8->ot, 2, D_801B1AD0);
    func_801A79E0(&D_801B02DC, D_801B1C74->unk6CB8, rest * arg5 / 4, depth);
    work->unk10.t[0] = arg0->vx;
    work->unk10.t[1] = arg0->vy;
    work->unk10.t[2] = arg0->vz;
    work->unk0.vx = work->unk0.vy = 0x2000;
    work->unk0.vz = length;
    ScaleMatrix(&work->unk10, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk10, &work->unk30);
    SetRotMatrix(&work->unk30);
    SetTransMatrix(&work->unk30);
    work->unk70.unk0 = (s32 *)&D_801B02DC;
    work->unk70.unk4 = (u32 *)D_801B1C74->unk6CB8;
    work->unk70.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    work->unk70.unk18 = -0x400;
    D_801B1AD0 = func_801A4FD4(&work->unk70, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A7A64_work));
}

void func_801A7DD0(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, SVECTOR *arg6, SVECTOR *arg7) {
    D_801B1ABC_Entry entry;
    s32 sum = arg4 + arg5;

    if (sum / 2 < arg3 && func_801A6A80() * arg3 / 0x4000 < sum) {
        func_801A4390(arg1, arg3 + arg4, &entry.unk10);
        entry.unk10.vx += arg0->vx;
        entry.unk10.vy = arg0->vy;
        entry.unk10.vz += arg0->vz;
        func_801A4390(arg1 + arg2, arg3 + arg5, &entry.unk18);
        entry.unk18.vx += arg0->vx;
        entry.unk18.vy = arg0->vy;
        entry.unk18.vz += arg0->vz;
        entry.unk20.vx = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk20.vy = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk20.vz = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk10.pad = 10000;
        entry.unk20.pad = 0x200;
        entry.unk28.vx = entry.unk28.vy = entry.unk28.vz = 0;
        entry.unk18.pad = 0;
        entry.unk28.pad = 0;
        entry.unk30.half[0] = 0x3000;
        entry.unk30.half[1] = -0x200;
        entry.unk28.vx = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk28.vy = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk28.vz = (func_801A6A80() * 1000 >> 15) - 500;
        entry.unk36 = ONE;
        entry.unk8 = arg6;
        entry.unkC = arg7;
        func_801A6F54(&entry);
    }
}

void func_801A8020(func_801A8020_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 *arg3, s32 arg4) {
    func_801A8020_work *work;
    s32 radius;

    if (D_801AAF4C == 0) {
        if (arg4 != 0) {
            func_801A7DD0(arg1, arg0->unk0, 0x400, arg2, arg0->unk4, arg0->unk6, &arg0->unk1C, arg0->unk10);
            func_801A7DD0(arg1, arg0->unk0, 0x800, arg2 * 5793 / ONE, arg0->unk4, arg0->unk8, &arg0->unk1C, arg0->unk14);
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
    arg0->unk1C.vx = work->unk8.t[0] = work->unk8.t[0] * radius / ONE + arg1->vx;
    arg0->unk1C.vy = work->unk8.t[1] = work->unk8.t[1] * radius / ONE + arg1->vy;
    arg0->unk1C.vz = work->unk8.t[2] = work->unk8.t[2] * radius / ONE + arg1->vz;
    effectMatrixSetRotY(arg0->unkC, &work->unk8);
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    SetRotMatrix(&work->unk8);
    SetTransMatrix(&work->unk8);
    *(s32 *)&work->unk28.unk20 = 0; // clears unk22 too
    work->unk28.unk0 = arg3;
    work->unk28.unk1C = 0;
    work->unk28.unk18 = arg0->unk2;
    D_801B1AD0 = func_801A4FD4(&work->unk28, D_800FA5E8->ot, 2, D_801B1AD0);
    func_800B36B8(sizeof(func_801A8020_work));
}

static void func_801A82A0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    arg1->scale[0] = arg1->scale[0] * D_801DB8B8 >> 12;
    arg1->scale[1] = arg1->scale[1] * D_801DB8B8 >> 12;
    arg1->scale[2] = arg1->scale[2] * D_801DB8B8 >> 12;
    func_801A2BB4(arg0, arg1, arg2);
}

s32 func_801A830C(func_801A830C_arg0 *arg0) {
    func_801A2BB4_arg2 req;
    s32 running;

    req.unk2C = D_801B1C74->unk6CB8;
    req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    D_801DB8B8 = arg0->unk14;
    req.unk28 = -0x80;
    req.unk2C = D_801B1C74->unk6CB8;
    req.unk28 = arg0->unkC.pad;
    req.unk20 = D_801B1AE4;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    req.unk24 = (EffectTri *)D_800FA5F0;
    running = func_801A34BC(arg0->unk18, func_801A82A0, (EffectDrawRequest *)&req);
    D_800FA5F0 = (s32)req.unk24;
    return (running == 0) * 2;
}

#ifdef NON_MATCHING
s32 func_801A8400(func_801A8400_arg0 *arg0) {
    func_801A2BB4_arg2 req;
    D_801B1AC0_Entry *part;
    D_801B1AC4_Entry *entry;
    func_801A830C_arg0 *task;
    SVECTOR *star;
    u32 frame;
    s32 scale;
    s32 half;
    s32 size;
    s32 step;
    s32 weight;
    s32 speed;
    s32 turn;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 i;
    s32 time;
    func_801A8400_target *target;

    frame = arg0->unkC - 1;
    if (frame < 31) {
        scale = (frame << 11) / 31;
        if (frame < 10) {
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
        } else {
            D_801B1A60->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        D_801B1AD0 = func_801A70EC(D_801B1AD4.vx, -1000, D_801B1AD4.vz - 1000, 0, scale, 0, 0x800C, 0x800, D_801AB1DC, D_801B1AD0);
        D_801B1AD0 = func_801A70EC(D_801B1AD4.vx, -1000, D_801B1AD4.vz - 1000, 0, scale, frame << 5, 0x8030, -0x200, D_801ACB04, D_801B1AD0);
        D_801B1AD0 = func_801A7298(0, D_801B1AD4.vx, 0, D_801B1AD4.vz, scale / 4, D_801B1AD0);
        if (D_801AAF4C == 0) {
            D_801B1A60->pos.vz -= 322;
        }
    }
    frame = arg0->unkC - 32;
    if (frame < 510) {
        D_800EF738[3].unk001_1 = 0;
        // The packet pointer is kept as the integer func_800CBC68 takes and returns.
        D_800FA5F0 = (s32)func_801A70EC(D_801B1AD4.vx, 0, D_801B1AD4.vz, 0, ONE, 0, 0xC, 0, D_801AB1DC, (EffectTri *)D_800FA5F0);
        D_800FA5F0 = (s32)func_801A7298(0, D_801B1AD4.vx, 0, D_801B1AD4.vz, 0x10000, (void *)D_800FA5F0);
    }
    frame = arg0->unkC - 42;
    if (frame < 13) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[1]), arg0->unk48, 0x3AC);
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[1]), arg0->unkA0C, 0x3AC);
        }
        func_801A49FC(-800, 0x2000, &req.unk0);
        func_801A47CC(&D_801B1B00, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B1AE4;
        req.unk2C = D_801B1C74->unk6CB8;
        req.unk28 = 0;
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
    frame = arg0->unkC - 55;
    if (frame < 12) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[2]), arg0->unk48, 0x1AC);
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[2]), arg0->unkA0C, 0x1AC);
        }
        effectMatrixSetRotY(800, &req.unk0);
        func_801A47CC(&D_801B1B00, (VECTOR *)req.unk0.t);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B1AE4;
        req.unk2C = D_801B1C74->unk6CB8;
        req.unk28 = 0;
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
    frame = arg0->unkC - 67;
    if (frame < 30) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[3]), arg0->unk48, 0x280);
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
            func_801A43F8();
            func_801A4494();
        }
        func_801A766C(arg0, frame);
    }
    frame = arg0->unkC - 97;
    if (frame < 26) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[4]), arg0->unk48, 0x280);
        }
        func_801A766C(arg0, frame);
    }
    frame = arg0->unkC - 123;
    if (frame < 22) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[5]), arg0->unk48, 0x280);
        }
        func_801A766C(arg0, frame);
    }
    frame = arg0->unkC - 145;
    if (frame < 22) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[6]), arg0->unk48, 0x9C4);
        }
        func_801A766C(arg0, frame);
    }
    time = arg0->unkC;
    frame = time - 167;
    if (frame < 71) {
        SVECTOR eyes[2];
        SVECTOR near[2];
        SVECTOR far[2];

        if (frame == 0) {
            D_801B1A60->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        if (D_801AAF4C == 0) {
            if ((u32)(time - 180) < 16) {
                if ((u32)(time - 180) >= 8) {
                    step = rsin(0x400) / 6;
                    weight = ONE - rsin(rsin((time - 188) << 7) >> 2);
                    D_801B1A60->pos.vz += step * weight / ONE;
                } else {
                    D_801B1A60->pos.vz += rsin((time - 180) << 7) / 6;
                }
            } else if ((u32)(time - 196) < 16) {
                D_801B1A60->pos.vz -= rsin((u32)(time - 196) * 2048 / 20) / 18;
            } else if ((u32)(time - 196) < 256) {
                D_801B1A60->pos.vz -= 170;
            }
        }
        if (frame < 23) {
            step = (frame << 12) / 23;
            size = rsin(step / 4) * 2;
            half = size >> 1;
        } else {
            frame -= 23;
            if (frame < 2) {
                size = 0x2000 - (frame + 1) * 2730;
                half = size >> 1;
            } else {
                step = ((frame - 2) << 12) / 48;
                size = ONE - rcos(step / 4);
                size = ONE - rcos(size / 4);
                half = 0;
                size = rsin(size / 4) * 2;
            }
        }
        func_801A4880(&D_801B1AF8, &eyes[1]);
        near[1].vx = D_801B1AD4.vx + 10000;
        near[1].vy = D_801B1AD4.vy - 10000;
        near[1].vz = D_801B1AD4.vz - 2000;
        func_801A789C(&eyes[1], &near[1], half, size);
        far[1].vx = D_801B1AD4.vx + 10000;
        far[1].vy = D_801B1AD4.vy - 20000;
        far[1].vz = D_801B1AD4.vz - 5000;
        func_801A789C(&eyes[1], &far[1], half, size);
        func_801A4880(&D_801B1B00, &eyes[0]);
        half = -half;
        near[0].vx = D_801B1AD4.vx - 10000;
        near[0].vy = D_801B1AD4.vy - 10000;
        near[0].vz = D_801B1AD4.vz - 2000;
        func_801A789C(&eyes[0], &near[0], half, size);
        far[0].vx = D_801B1AD4.vx - 10000;
        far[0].vy = D_801B1AD4.vy - 20000;
        far[0].vz = D_801B1AD4.vz - 5000;
        func_801A789C(&eyes[0], &far[0], half, size);
    }
    frame = arg0->unkC - 238;
    if (frame < 26) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[1]), arg0->unk48, 0x120);
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK08;
            func_801A4494();
        }
        func_801A772C(arg0, frame);
    }
    frame = arg0->unkC - 264;
    if (frame < 26) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[2]), arg0->unk48, 0x120);
        }
        func_801A772C(arg0, frame);
    }
    frame = arg0->unkC - 290;
    if (frame < 26) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[3]), arg0->unk48, 0x120);
        }
        func_801A772C(arg0, frame);
    }
    frame = arg0->unkC - 316;
    if (frame < 26) {
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[4]), arg0->unk48, 0x85C);
        }
        func_801A772C(arg0, frame);
    }
    frame = arg0->unkC - 342;
    if (frame < 60) {
        SVECTOR eyes[2];
        SVECTOR centre;

        turn = (frame << 12) / 60;
        speed = frame * 50;
        if (frame == 0) {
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
        centre.vx = arg0->unk1C.vx;
        centre.vy = arg0->unk1C.vy;
        centre.vz = arg0->unk1C.vz + 2000;
        func_801A4880(&D_801B1AF8, &eyes[1]);
        func_801A7A64(&eyes[1], &centre, &D_801B1B94[0], speed, turn, -1, D_801B1C74->unk36620);
        func_801A7A64(&eyes[1], &centre, &D_801B1B94[1], speed, turn, 1, D_801B1C74->unk393C8);
        func_801A4880(&D_801B1B00, &eyes[0]);
        func_801A7A64(&eyes[0], &centre, &D_801B1B94[2], speed, turn, 1, D_801B1C74->unk37558);
        func_801A7A64(&eyes[0], &centre, &D_801B1B94[3], speed, turn, -1, D_801B1C74->unk38490);
    }
    frame = arg0->unkC - 402;
    if (frame < 68) {
        SVECTOR centre;

        size = (frame << 12) / 68;
        func_801A3F1C();
        if (frame == 0) {
            D_801B1ACC.unk0 = 1;
            D_801B1ACC.unk1 = 1;
            func_801A6090(7, ONE, -0x800);
            func_801A53BC();
            func_800B2A00(&D_801B1A64, D_801B1C74->unk3D430, sizeof(func_801A830C_arg0), 8);
        }
        centre.vx = arg0->unk1C.vx;
        centre.vy = arg0->unk1C.vy;
        centre.vz = arg0->unk1C.vz + 2000;
        if (size < 1500) {
            size = rsin(size >> 2);
        } else {
            step = rsin(375);
            size = (ONE - step) * (size - 1500) / 2596 + step;
        }
        size = (ONE - size) * 5000 / ONE + 312;
        func_801A8020(&D_801B1BE4[0], &centre, size, D_801B1C74->unk36620, frame >= 6);
        func_801A8020(&D_801B1BE4[1], &centre, size, D_801B1C74->unk393C8, frame >= 6);
        func_801A8020(&D_801B1BE4[2], &centre, size, D_801B1C74->unk38490, frame >= 6);
        func_801A8020(&D_801B1BE4[3], &centre, size, D_801B1C74->unk37558, frame >= 6);
        if (D_801AAF4C == 0 && size < 0x682) {
            if (frame == 58) {
                task = func_800B2A84(&D_801B1A64, func_801A830C);
                if (task != NULL) {
                    task->unkC.pad = -0x800;
                    task->unkC.vx = centre.vx;
                    task->unkC.vy = centre.vy;
                    task->unkC.vz = centre.vz;
                    task->unk14 = 0x2000;
                    func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[6]), task->unk18, 0x1A0);
                }
            }
            if (size < 0x341) {
                task = func_800B2A84(&D_801B1A64, func_801A830C);
                if (task != NULL) {
                    task->unkC.pad = -0x800;
                    task->unkC.vx = centre.vx + rand() * 10000 / 0x8000 - 5000;
                    task->unkC.vy = centre.vy + rand() * 10000 / 0x8000 - 5000;
                    task->unkC.vz = centre.vz + rand() * 10000 / 0x8000 - 5000;
                    if (frame & 1) {
                        task->unk14 = (func_801A6A80() >> 4) + 0xC00;
                        func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[6]), task->unk18, 0x1A0);
                    } else {
                        task->unk14 = (func_801A6A80() >> 4) + 0x800;
                        func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[5]), task->unk18, 0x78);
                    }
                }
            } else {
                // The match needs the count to go down.
                for (i = 8; i != 0; i--) {
                    star = func_801A5A64();
                    if (star == NULL) {
                        break;
                    }
                    func_801A4390(frame << 10, (rand() - 0x4000) * 2000 / 0x8000 + 2000, star);
                    star->vx += centre.vx + (rand() & 0x1FF) - 0x100;
                    star->vy = centre.vy + (rand() & 0x1FF) - 0x100;
                    star->vz += centre.vz + (rand() & 0x1FF) - 0x100;
                    star->pad = 8;
                }
            }
        }
    }
    frame = arg0->unkC - 466;
    if (frame < 31) {
        func_801A42C0(frame, 255, 255, 255, 4, 2, 25);
    }
    frame = arg0->unkC - 472;
    if (frame < 70) {
        SVECTOR centre;

        func_801A3F1C();
        if (frame == 0) {
            func_801A3060((EffectPoseModel *)(D_801B1C74->unk27690.bytes + D_801B1C74->unk27690.offsets[7]), arg0->unk48, 0xC8);
            D_801B1A64.unk0 = D_801B1A64.unk4 = NULL;
            func_801A4494();
            func_801A4AB4();
            func_801A5B38();
            D_801B1A60->flags |= BATTLE_SLOT_FLAG_UNK04;
            D_801B1ACC.unk0 = 0;
            D_801B1ACC.unk1 = 0;
            D_801B1ACC.unk2 = 1;
            D_801B1ACC.unk3 = 1;
            centre.vx = arg0->unk1C.vx;
            centre.vy = arg0->unk1C.vy;
            centre.vz = arg0->unk1C.vz + 2000;
            // The match needs the count to go down.
            for (i = D_801B1AC0_COUNT; i != 0; i--) {
                part = func_801A4B08();
                part->unk0 = centre.vx;
                part->unk2 = centre.vy;
                part->unk4 = centre.vz;
                step = rand() * 1600 / 0x8000 - 800;
                func_801A4974(step, (rand() & 0xFFF) - 0x800, (SVECTOR *)&part->unk8);
                weight = (rand() & 0x3F) + 32;
                scale = 0x8000 / weight;
                part->unk0 += part->unk8 >> 4;
                part->unk2 += part->unkA >> 4;
                part->unk4 += part->unkC >> 4;
                part->unk8 = part->unk8 * weight >> 12;
                part->unkA = part->unkA * weight >> 12;
                part->unkC = part->unkC * weight >> 12;
                part->unk6 = scale;
                part->unkE = (rand() & 0x3FFF) + 0x400;
                part->unk10 = rand();
                part->unk12 = rand();
                part->unk14 = (rand() & 0x7F) - 0x40;
                part->unk15 = (rand() & 0x7F) - 0x40;
                part->unk7 = rand() & 7;
            }
        }
        if (D_801AAF4C == 0) {
            // The match needs the count to go down.
            for (i = 2; i != 0; i--) {
                MATRIX rotX;
                MATRIX rotZ;

                entry = func_801A5B88();
                if (entry == NULL) {
                    break;
                }
                step = rand() * 300 / 0x8000 + 200;
                weight = rand();
                effectMatrixSetRotX((s16)step, &rotX);
                effectMatrixSetRotZ((s16)weight, &rotZ);
                MulMatrix0(&rotZ, &rotX, (MATRIX *)entry->unk8);
                *(s32 *)&entry->unk0.vx = 0; // clears vy too
                entry->unk0.vz = ONE;
                entry->unk0.pad = 32;
                entry->unk1A = -entry->unk8[0][2] >> 5;
                entry->unk1C = -entry->unk8[1][2] >> 5;
                entry->unk1E = -entry->unk8[2][2] >> 5;
            }
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = 0;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = ONE;
        req.unk20 = D_801B1AE4;
        req.unk28 = -0x400;
        req.unk2C = D_801B1C74->unk6CB8;
        weight = ONE - rcos((frame << 10) / 70);
        weight = ONE - rcos(weight >> 2);
        weight = ONE - rcos(weight >> 2);
        weight = ONE - rcos(weight >> 2);
        req.unk24 = (EffectTri *)D_800FA5F0;
        D_801DB8B8 = weight + 0x200;
        func_801A34BC(arg0->unk48, func_801A82A0, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk24;
    }
    frame = arg0->unkC - 532;
    if (frame < 20) {
        func_801A42C0(frame, 255, 255, 255, 8, 4, 8);
        if (frame == 10) {
            D_800E3D78 = D_800E3D88;
            D_800E3D70 = D_800E3D80;
            D_801B1ACC.unk2 = 0;
            D_801B1ACC.unk3 = 0;
            D_800F02A0 = D_800F02B8;
            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk24[i];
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
    if (D_801B1ACC.unk0 != 0) {
        func_801A6850();
    }
    if (D_801B1ACC.unk1 != 0) {
        func_801A587C();
    } else {
        if (D_801B1ACC.unk2 != 0) {
            func_801A4EDC();
        }
        if (D_801B1ACC.unk3 != 0) {
            func_801A5EA8();
        }
    }
    if (arg0->unkC == 0) {
        func_801A3C2C(0x187, D_801B1C74->unk27690.bytes, 2);
        func_801A3C2C(0x188, D_801B1C74->unk27690.bytes, 2);
        func_801A3C2C(0x189, D_801B1C74->unk27690.bytes, 5);
    } else if (arg0->unkC == 31) {
        if (func_801A3D10() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 166) {
        func_801A3C2C(0x18A, D_801B1C74->unk27690.bytes, 5);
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
    if (D_801B1ACC.unk0 != 0) {
        func_801A6AAC();
    }
    if (D_801B1ACC.unk1 != 0) {
        func_801A5AF8();
    } else {
        if (D_801B1ACC.unk2 != 0) {
            func_801A52F4();
        }
        if (D_801B1ACC.unk3 != 0) {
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
        for (i = 0; i < arg0->unkE; i++) {
            target = &arg0->unk24[i];
            target->unk0->pos = target->unk4;
            target->unk0->pos.vz += 10000;
        }
        D_801B1A60->pos = arg0->unk14;
    }
    frame = arg0->unkC;
    if (frame < 31) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        if (frame == 0) {
            func_800BD594();
            D_800F02A0 = 0;
        }
        from.unk0.unk0 = D_801B1AD4.vx - 17;
        from.unk0.unk2 = -4259;
        from.unk0.unk4 = D_801B1AD4.vz - 3499;
        from.unk6.unk0 = D_801B1AD4.vx + 798;
        from.unk6.unk2 = -559;
        from.unk6.unk4 = D_801B1AD4.vz + 7315;
        to.unk0.unk0 = D_801B1AD4.vx + 36;
        to.unk0.unk2 = -1007;
        to.unk0.unk4 = D_801B1AD4.vz + 6783;
        to.unk6.unk0 = D_801B1AD4.vx - 83;
        to.unk6.unk2 = -1416;
        to.unk6.unk4 = D_801B1AD4.vz + 13919;
        func_801A46A8(&from, &to, 0, 0, rsin((frame << 12) / 120));
    } else if (frame == 31) {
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
    frame = arg0->unkC - 66;
    if (frame < 30) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1AD4.vx + 782;
        from.unk0.unk2 = 618;
        from.unk0.unk4 = D_801B1AD4.vz - 153;
        from.unk6.unk0 = D_801B1AD4.vx + 841;
        from.unk6.unk2 = -685;
        from.unk6.unk4 = D_801B1AD4.vz + 4907;
        to.unk0.unk0 = D_801B1AD4.vx + 44;
        to.unk0.unk2 = 15;
        to.unk0.unk4 = D_801B1AD4.vz - 226;
        to.unk6.unk0 = D_801B1AD4.vx + 253;
        to.unk6.unk2 = -125;
        to.unk6.unk4 = D_801B1AD4.vz + 2211;
        func_801A4568(&from, &to, 0, 0, frame, 30);
    }
    frame = arg0->unkC - 96;
    if (frame < 26) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1AD4.vx - 1530;
        from.unk0.unk2 = 157;
        from.unk0.unk4 = D_801B1AD4.vz + 1092;
        from.unk6.unk0 = D_801B1AD4.vx + 1576;
        from.unk6.unk2 = -172;
        from.unk6.unk4 = D_801B1AD4.vz + 2995;
        to.unk0.unk0 = D_801B1AD4.vx - 736;
        to.unk0.unk2 = 31;
        to.unk0.unk4 = D_801B1AD4.vz + 261;
        to.unk6.unk0 = D_801B1AD4.vx + 594;
        to.unk6.unk2 = 30;
        to.unk6.unk4 = D_801B1AD4.vz + 2272;
        func_801A4568(&from, &to, -64, 288, frame, 26);
    }
    frame = arg0->unkC - 122;
    if (frame < 22) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1AD4.vx - 736;
        from.unk0.unk2 = 31;
        from.unk0.unk4 = D_801B1AD4.vz + 261;
        from.unk6.unk0 = D_801B1AD4.vx + 594;
        from.unk6.unk2 = 30;
        from.unk6.unk4 = D_801B1AD4.vz + 2272;
        to.unk0.unk0 = D_801B1AD4.vx - 517;
        to.unk0.unk2 = 230;
        to.unk0.unk4 = D_801B1AD4.vz + 150;
        to.unk6.unk0 = D_801B1AD4.vx + 586;
        to.unk6.unk2 = -425;
        to.unk6.unk4 = D_801B1AD4.vz + 1816;
        func_801A4568(&from, &to, -1184, -1376, frame, 22);
    }
    frame = arg0->unkC - 144;
    if (frame < 22) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1AD4.vx - 152;
        from.unk0.unk2 = -90;
        from.unk0.unk4 = D_801B1AD4.vz + 326;
        from.unk6.unk0 = D_801B1AD4.vx + 220;
        from.unk6.unk2 = 53;
        from.unk6.unk4 = D_801B1AD4.vz + 1184;
        to.unk0.unk0 = D_801B1AD4.vx + 70;
        to.unk0.unk2 = -350;
        to.unk0.unk4 = D_801B1AD4.vz + 327;
        to.unk6.unk0 = D_801B1AD4.vx + 973;
        to.unk6.unk2 = 170;
        to.unk6.unk4 = D_801B1AD4.vz + 2983;
        func_801A4568(&from, &to, -2496, -2496, frame, 22);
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
    frame = arg0->unkC - 197;
    if (frame < 40) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1AD4.vx + 377;
        from.unk0.unk2 = -2235;
        from.unk0.unk4 = D_801B1AD4.vz + 3760;
        from.unk6.unk0 = D_801B1AD4.vx + 462;
        from.unk6.unk2 = -2923;
        from.unk6.unk4 = D_801B1AD4.vz + 13202;
        to.unk0.unk0 = D_801B1AD4.vx + 329;
        to.unk0.unk2 = 266;
        to.unk0.unk4 = D_801B1AD4.vz - 542;
        to.unk6.unk0 = D_801B1AD4.vx + 403;
        to.unk6.unk2 = -7836;
        to.unk6.unk4 = D_801B1AD4.vz + 11602;
        func_801A4568(&from, &to, 0, 0, frame, 40);
    }
    if (arg0->unkC == 237) {
        D_800E3D78.vx = D_801B1AD4.vx + 268;
        D_800E3D78.vy = -155;
        D_800E3D78.vz = D_801B1AD4.vz - 50;
        D_800E3D70.vx = D_801B1AD4.vx - 283;
        D_800E3D70.vy = 319;
        D_800E3D70.vz = D_801B1AD4.vz + 1447;
        D_800F02A0 = 1728;
    } else if (arg0->unkC == 263) {
        D_800E3D78.vx = D_801B1AD4.vx - 192;
        D_800E3D78.vy = -103;
        D_800E3D78.vz = D_801B1AD4.vz + 70;
        D_800E3D70.vx = D_801B1AD4.vx + 521;
        D_800E3D70.vy = 131;
        D_800E3D70.vz = D_801B1AD4.vz + 1438;
        D_800F02A0 = 1248;
    } else if (arg0->unkC == 289) {
        D_800E3D78.vx = D_801B1AD4.vx - 192;
        D_800E3D78.vy = -103;
        D_800E3D78.vz = D_801B1AD4.vz + 70;
        D_800E3D70.vx = D_801B1AD4.vx + 516;
        D_800E3D70.vy = 125;
        D_800E3D70.vz = D_801B1AD4.vz + 1433;
        D_800F02A0 = 4096;
    } else if (arg0->unkC == 315) {
        D_800E3D78.vx = D_801B1AD4.vx + 321;
        D_800E3D78.vy = 75;
        D_800E3D78.vz = D_801B1AD4.vz - 101;
        D_800E3D70.vx = D_801B1AD4.vx + 38;
        D_800E3D70.vy = 141;
        D_800E3D70.vz = D_801B1AD4.vz + 1696;
        D_800F02A0 = 3744;
    }
    frame = arg0->unkC - 341;
    if (frame < 60) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1ADC.vx - 32;
        from.unk0.unk2 = 2602;
        from.unk0.unk4 = D_801B1ADC.vz - 743;
        from.unk6.unk0 = D_801B1ADC.vx + 416;
        from.unk6.unk2 = -10285;
        from.unk6.unk4 = D_801B1ADC.vz - 17181;
        to.unk0.unk0 = D_801B1ADC.vx - 100;
        to.unk0.unk2 = -1132;
        to.unk0.unk4 = D_801B1ADC.vz + 1646;
        to.unk6.unk0 = D_801B1ADC.vx + 237;
        to.unk6.unk2 = -5798;
        to.unk6.unk4 = D_801B1ADC.vz - 12426;
        func_801A4568(&from, &to, 0, 0, frame, 60);
    }
    frame = arg0->unkC - 401;
    if (frame < 68) {
        func_801A4568_arg0 from;
        func_801A4568_arg0 to;

        from.unk0.unk0 = D_801B1ADC.vx - 75;
        from.unk0.unk2 = -212;
        from.unk0.unk4 = D_801B1ADC.vz + 3066;
        from.unk6.unk0 = D_801B1ADC.vx + 42;
        from.unk6.unk2 = -1223;
        from.unk6.unk4 = D_801B1ADC.vz + 874;
        to.unk0.unk0 = D_801B1ADC.vx - 905;
        to.unk0.unk2 = 203;
        to.unk0.unk4 = D_801B1ADC.vz + 2704;
        to.unk6.unk0 = D_801B1ADC.vx + 143;
        to.unk6.unk2 = -8524;
        to.unk6.unk4 = D_801B1ADC.vz - 5113;
        func_801A46A8(&from, &to, 0, 0, ONE - rcos((frame << 10) / 68));
    }
    if (arg0->unkC == 471) {
        D_800E3D78.vx = D_801B1ADC.vx;
        D_800E3D78.vy = 0;
        D_800E3D78.vz = D_801B1ADC.vz + 2713;
        D_800E3D70.vx = D_801B1ADC.vx;
        D_800E3D70.vy = -6081;
        D_800E3D70.vz = D_801B1ADC.vz + 56;
    }
    if (arg0->unkC == 548) {
        func_800C00D8(D_801B1A5C->anims->parts, D_801B1A5C->anims->unk010);
    }
    if (++arg0->unkC < 552) {
        return 0;
    }
    if (func_801A3E88(2) == 0) {
        arg0->unkC = 562;
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A8400);
#endif

s32 func_801AA928(func_801AA928_arg0 *arg0) {
    func_801A4568_arg0 bounds; // the lowest and the highest corner
    SVECTOR pos;
    func_801A8400_arg0 *task;
    func_801A8400_target *target;
    func_801A7298_star *star;
    s32 running;
    s32 x;
    s32 y;
    s32 length;
    s32 i;
    s32 j;
    s32 k;
    D_801B1B14_Entry *spin;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B1AD0 = D_801B1C74->unk7648[0];
    } else {
        arg0->unk10 = 1;
        D_801B1AD0 = D_801B1C74->unk7648[1];
    }
    if (arg0->unkC == 1 && D_801AAF4C == 0 && arg0->unkF == 0) {
        arg0->unkF = 1;
        func_801A445C();
        func_800B2A00(&D_801B1A74, &D_801B1C74->unk0, sizeof(func_801A8400_arg0), 1);
        task = func_800B2A84(&D_801B1A74, func_801A8400);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A8400_arg0) - sizeof(func_800B2A84_Node)) / 4);
        task->unk10 = startVibration(D_801AAF50, 1, 0x80);
        task->unkE = D_801B1A5C->anims->unk010;
        bounds.unk0.unk0 = bounds.unk0.unk2 = bounds.unk0.unk4 = 0x7FFF;
        bounds.unk6.unk0 = bounds.unk6.unk2 = bounds.unk6.unk4 = -0x7FFF;
        for (i = 0; i < task->unkE; i++) {
            target = &task->unk24[i];
            target->unk0 = &D_800EF2D0[D_801B1A5C->anims->parts[i].half[0].unk0];
            target->unk4 = target->unk0->pos;
            func_800C6DEC(target->unk0, &pos);
            if (pos.vx < bounds.unk0.unk0) {
                bounds.unk0.unk0 = pos.vx;
            }
            if (pos.vx > bounds.unk6.unk0) {
                bounds.unk6.unk0 = pos.vx;
            }
            if (pos.vy < bounds.unk0.unk2) {
                bounds.unk0.unk2 = pos.vy;
            }
            if (pos.vy > bounds.unk6.unk2) {
                bounds.unk6.unk2 = pos.vy;
            }
            if (pos.vz < bounds.unk0.unk4) {
                bounds.unk0.unk4 = pos.vz;
            }
            if (pos.vz > bounds.unk6.unk4) {
                bounds.unk6.unk4 = pos.vz;
            }
        }
        task->unk1C.vx = D_801B1ADC.vx = (bounds.unk0.unk0 + bounds.unk6.unk0) / 2;
        task->unk1C.vy = D_801B1ADC.vy = (bounds.unk0.unk2 + bounds.unk6.unk2) / 2;
        task->unk1C.vz = D_801B1ADC.vz = (bounds.unk0.unk4 + bounds.unk6.unk4) / 2;
        task->unk14 = D_801B1A60->pos;
        D_801B1AD4 = task->unk14;
        func_801A3B1C(&D_801B1C74->unk27648);
        star = D_801B1C74->unkDB8[0];
        for (k = 0; k < 8; k++) {
            spin = &D_801B1B14[k];
            spin->unk8 = spin->unkA = 0;
            // The match needs the count to go down.
            for (j = 128; j != 0; star++, j--) {
                x = rand() * 1600 / 0x8000 - 800;
                y = (rand() & 0xFFF) - 0x800;
                func_801A4974(x, y, &star->unk0);
                star->unk0.pad = SquareRoot0(x * x + y * y);
                length = rand() / 2 + 12000;
                star->unk0.vx = star->unk0.vx * length >> 12;
                star->unk0.vy = star->unk0.vy * length >> 12;
                star->unk0.vz = star->unk0.vz * length >> 12;
                star->unk8 = spin->unk0;
                star->unk8.cd = rand();
                star->unkC = spin->unk4;
                star->unkC.cd += rand() * star->unkC.cd >> 17;
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801B1A74);
        func_800B2B68(&D_801B1A64);
    }
    if (D_801AAF4C != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && running == 0) {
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
