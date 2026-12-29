/**
 * @file effect_140_2990.c
 * @brief Phoenix Pinion (Rebirth Flame)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_140_2990.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/func_801A2ABC.h"


typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ RECT unk14;
    /** 0x1C */ RECT unk1C;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ SVECTOR unk3C[4];
    /** 0x5C */ union {
        u32 word;
        CVECTOR cv;
    } unk5C[4];
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ u32 unk70;
    /** 0x74 */ u16 unk74;
    /** 0x76 */ u16 unk76;
} func_80195830_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ SVECTOR *unk24;
} func_80192C48_arg2;

void *func_801953D4(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_80193548_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_80193548_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80193548_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_80193548_colour *colour;
    func_80193548_depth *depth;
    func_80193548_anim *anim;
} func_80193548_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193548_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_80193548_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_80193548_depthKey *depth;
    func_80193548_animKey *anim;
} func_80193548_table;

static s32 *func_8019333C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80193C74_work;

#define FUNC_801932D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801932D4_arg1;

static void func_801932D4(s32 arg0, func_801932D4_arg1 *arg1, s32 *arg2);

#define FUNC_8019326C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019326C_arg1;

static void func_8019326C(s32 arg0, func_8019326C_arg1 *arg1, s16 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80193B68_arg2;

void func_801947AC(void);

static void func_8019478C(void);

void func_8019480C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B28C0_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B28C0_Entry unk8[8];
} D_801B28C0_Struct;

extern D_801B28C0_Struct *D_801B28C0;

void func_80194968(void);

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_80193D6C_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_80193D6C_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_80193D6C_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s16 *unk50;
    /** 0x54 */ u32 *unk54;
    /** 0x58 */ s32 unk58;
    /** 0x5C */ func_80193D6C_vertex *unk5C;
} func_80193D6C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} func_80194CD8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_80194DFC_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801953D4_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_80195064_packet;

#define FUNC_80195064_GTE_FLAG_20000 0x20000
#define FUNC_80195064_GTE_FLAG_40000 0x40000
#define FUNC_80195064_SCREEN_WIDTH 320
#define FUNC_80195064_SCREEN_HEIGHT 216
#define FUNC_80195064_FLAG_1 0x1
#define FUNC_80195064_FLAG_2 0x2
#define FUNC_80195064_FLAG_4 0x4
#define FUNC_80195064_FLAG_8 0x8
#define FUNC_80195064_FLAG_10 0x10
#define FUNC_80195064_FLAG_20 0x20
#define FUNC_80195064_FLAG_40 0x40
#define FUNC_80195064_FLAG_80 0x80

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ BattleEffectSlot *unk14[10];
    /** 0x03C */ CVECTOR unk3C[10];
    /** 0x064 */ BattleEffectSlot unk64;
    /** 0x100 */ EffectMesh unk100;
    /** 0x110 */ s32 unk110[162];
    /** 0x398 */ s32 unk398[312];
} func_80195BB0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_80196D5C_arg0;

typedef struct {
    /** 0x00000 */ func_80195BB0_arg0 unk0;
    /** 0x00878 */ SVECTOR unk878[1500];
    /** 0x03758 */ u8 unk3758[2][0xE000];
    /** 0x1F758 */ D_801B28C0_Struct unk1F758;
    /** 0x1F7A0 */ u8 unk1F7A0[0x2220];
    /** 0x219C0 */ u8 unk219C0[0x2220];
    /** 0x23BE0 */ u8 unk23BE0[0x2220];
} D_801B75E4_Struct;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u32 unkC[6];
} func_80197050_face;

typedef struct {
    /** 0x00 */ u8 unk0[0x1C];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ func_80197050_face unk20[1];
} func_80197050_faces;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[88];
} func_80197050_arg0;

typedef struct {
    /** 0x00 */ func_80195830_arg0 unk0;
    /** 0x78 */ MATRIX unk78;
} func_80195BB0_work;

s32 func_80196D5C(func_80196D5C_arg0 *arg0);
s32 func_80195BB0(func_80195BB0_arg0 *arg0);
void func_80192C48(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
void func_80197050(func_80197050_arg0 *arg0);

extern EffectPoseModel D_801A8E60;
extern EffectPoseModel D_801AB1E8;
extern EffectPoseModel D_801AEDAC;
extern EffectPoseModel D_801B116C;
extern u8 D_801B2248[];
extern u8 D_801B239C[];
extern u8 D_801B25C4[];
extern CVECTOR D_801B2894;
extern func_80194CD8_arg0 D_801B2FC4[4];

extern func_80193B68_arg2 D_80197588;
extern u8 D_801B2708[];
extern func_80197050_arg0 D_801B2C14;
extern func_80197050_arg0 D_801B4CF4;
extern func_80197050_arg0 D_801B5ED8;
extern BattleSpriteAnim D_801B28C4;
extern BattleSpriteAnim D_801B70BC;
extern s32 D_801B727C[];
extern D_801B75E4_Struct D_801B75E4;
extern EffectAnimSet *D_801B2820;
extern BattleEffectSlot *D_801B2824;
extern func_800B2A84_List D_801B2828;
extern func_800B2A84_List D_801B2838;
extern func_800B2A84_List D_801B2848;
extern func_800B2A84_List D_801B2858;
extern func_80196D5C_arg0 D_801B2868;
extern void *D_801B287C;
extern s32 D_801B2880;
extern s32 D_801B2888;
extern s32 D_801B288C;
extern s32 D_801B2890;
extern u8 D_801B2898;
extern D_801B75E4_Struct *D_801B289C;
extern MATRIX D_801B28A0;

#define EFFECT_PART_POSE_UNK004_FLAG_1000000 0x1000000
#define EFFECT_PART_POSE_UNK004_FLAG_2000000 0x2000000
static void *func_80193D6C(func_80193D6C_arg0 *arg0, void *arg1);
static s32 func_801942F8(EffectMesh *arg0, func_80193D6C_arg0 *arg1, s32 arg2);
void func_801944A8(func_80193D6C_arg0 *arg0);
void func_801946B4(BattleEffectSlot *arg0, s32 arg1, void *arg2);
static s32 func_80194CD8(func_80194CD8_arg0 *arg0);
static s32 func_80194DFC(func_80194DFC_arg0 *arg0);
static void func_80194F6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
static void *func_80195064(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_80195868(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, POLY_F4 *arg5);
static void func_80195970(s32 arg0, s32 arg1, s32 arg2);
static void func_80195B5C(BattleSpritePrim *arg0, s32 arg1);
void func_80197050(func_80197050_arg0 *arg0);
s32 func_80195BB0(func_80195BB0_arg0 *arg0);

void func_80192990(MATRIX *arg0, MATRIX *arg1) {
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

void func_80192AB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192B44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_80192C48(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_80192C48_arg2 *req = (func_80192C48_arg2 *)arg2;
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
        func_80192B44((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk24);
        prim->unk4 = (u32 *)req->unk24;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_80192AB4((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_801B28A0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] = scale.vx;
        m.t[1] = scale.vy;
        m.t[2] = scale.vz;
        MulMatrix2(&D_801B28A0, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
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
    prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (arg1->unk004 & (EFFECT_PART_POSE_UNK004_FLAG_1000000 | EFFECT_PART_POSE_UNK004_FLAG_2000000)) {
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000000) {
            prim->unk20 = 0;
            prim->unk22 = req->unk22 & 0x7F;
            prim->unk2C.x = 0;
            prim->unk2C.y = 128;
            prim->unk2C.w = 256;
            prim->unk2C.h = 128;
        } else {
            prim->unk20 = -req->unk22 & 0x7F;
            prim->unk22 = 0;
            prim->unk2C.x = 0;
            prim->unk2C.y = 0;
            prim->unk2C.w = 128;
            prim->unk2C.h = 256;
        }
    } else {
        prim->unk20 = prim->unk22 = 0;
    }
    prim->unk18 = req->unk20;
    D_801B287C = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801B287C);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_801930EC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019326C(s32 arg0, func_8019326C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019326C_END) {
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

static void func_801932D4(s32 arg0, func_801932D4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801932D4_END) {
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

static s32 *func_8019333C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_80197584 != 0) {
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
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_80193548(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_80193548_table depthTab;
    func_80193548_table animTab;
    u8 *entry;
    func_80193548_slot slot;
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
        slot.word = func_8019333C(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019333C(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019333C(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_80197584 != 0) {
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
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_80197584 == 0) {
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
                if (depthKey == FUNC_8019326C_END) {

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
            if (D_80197584 == 0) {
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
                if (animKey == FUNC_8019326C_END) {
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
    if (D_80197584 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80193B68(BattleEffectSlot *arg0, EffectMesh *arg1, func_80193B68_arg2 *arg2) {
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

static void func_80193BE4(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80193C14(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80193C74(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_80193C74_work *work = func_800B3698(sizeof(func_80193C74_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80193C74_work));
    return arg2;
}

static void *func_80193D6C(func_80193D6C_arg0 *arg0, void *arg1) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg1;
    POLY_FT4 *ft4;
    func_80193D6C_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0]) &&
            (arg0->unk1C[0].unk6[1] | arg0->unk1C[1].unk6[1] | arg0->unk1C[2].unk6[1]) == 1) {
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
                addPrim(&arg0->unk54[arg0->unk44 >> arg0->unk58], ft3);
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
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0] | arg0->unk1C[3].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0] & arg0->unk1C[3].unk6[0]) &&
            (arg0->unk1C[0].unk6[1] | arg0->unk1C[1].unk6[1] | arg0->unk1C[2].unk6[1] | arg0->unk1C[3].unk6[1]) == 1) {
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
                addPrim(&arg0->unk54[arg0->unk44 >> arg0->unk58], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

static s32 func_801942F8(EffectMesh *arg0, func_80193D6C_arg0 *arg1, s32 arg2) {
    EffectJoint *joints = arg0->skeleton->joints;
    u32 *parts = arg0->parts;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        arg1->unk50 = (s16 *)((u8 *)arg0->parts + *parts++);
        mask = 1 << i;
        if (arg1->unk18 & mask) {
            arg1->unk5C = arg1->unk4;
            groups = *arg1->unk50++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*arg1->unk50++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801944A8(arg1);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            arg1->unk50 = (s16 *)(((s32)arg1->unk50 + 3) & ~3);
            arg1->unk8 = *arg1->unk50++;
            arg1->unkA = *arg1->unk50;
            arg1->unk50 += 5;
            arg1->unk0 = arg1->unk50;
            arg2 = (s32)func_80193D6C(arg1, (void *)arg2);
        }
    }
    return arg2;
}

#ifdef NON_MATCHING
void func_801944A8(func_80193D6C_arg0 *arg0) {
    s16 *source = arg0->unk50;
    func_80193D6C_vertex *vertex = arg0->unk5C;
    s32 count = *source++;
    s32 i;
    s32 kind;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        gte_stsv((SVECTOR *)vertex++);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk5C;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(vertex);
        gte_rtps();
        kind = 2;
        if (arg0->unk4C >= vertex->unk0.vy) {
            kind = 1;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz(&arg0->unk1C[0].unk4);
        if (arg0->unk1C[0].unk4 == 0) {
            vertex->unk6[0] = 16;
        } else {
            arg0->unk1C[0].unk6[1] = kind;
            if (arg0->unk1C[0].unk0.vx < arg0->unkC) {
                arg0->unk1C[0].unk6[0] |= 1;
            } else if (arg0->unk1C[0].unk0.vx >= arg0->unk10) {
                arg0->unk1C[0].unk6[0] |= 2;
            }
            if (arg0->unk1C[0].unk0.vy < arg0->unkE) {
                arg0->unk1C[0].unk6[0] |= 4;
            } else if (arg0->unk1C[0].unk0.vy >= arg0->unk12) {
                arg0->unk1C[0].unk6[0] |= 8;
            }
            *vertex = arg0->unk1C[0];
        }
        vertex++;
    }
    arg0->unk50 = source;
    arg0->unk5C = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801944A8);
#endif

#ifdef NON_MATCHING
void func_801946B4(BattleEffectSlot *arg0, s32 arg1, void *arg2) {
    func_80193D6C_arg0 *work = func_800B3698(sizeof(func_80193D6C_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;

    work->unk4C = arg1;
    work->unk4 = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk10 = 320;
    work->unkC = 0;
    work->unkE = 0;
    work->unk12 = 216;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    work->unk54 = D_800FA5E8->ot;
    work->unk58 = 0;
    D_800FA5F0 = func_801942F8(attachment->mesh, work, D_800FA5F0);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80193D6C_arg0));
}
#else
INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801946B4);
#endif

static void func_8019478C(void) {
    func_800C5338(0x1);
}

void func_801947AC(void) {
    func_800C5338(0);
}

void func_801947CC(D_801B28C0_Struct *arg0) {
    D_801B28C0 = arg0;
    D_801B28C0->unk0 = 0;
    D_801B28C0->unk1 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    D_80197584 = 0;
}

void func_8019480C(s32 arg0) {
    D_801B28C0_Entry *entry = &D_801B28C0->unk8[D_801B28C0->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B28C0->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B28C0->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B28C0->unk2);
        D_801B28C0->unk1 = entry->unk0 - 3;
    } else if (entry->unk0 == 16) {
        func_800BB084(D_801B289C->unk1F7A0);
        func_800BB084(D_801B289C->unk219C0);
        func_800BB084(D_801B289C->unk23BE0);
        D_801B28C0->unk1 = 2;
    } else {
        D_801B28C0->unk1 = 0;
    }
    D_801B28C0->unk4++;
    D_801B28C0->unk0 = 0;
}

void func_80194930(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B28C0_Struct *queue = D_801B28C0;
    D_801B28C0_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80194968(void) {
    D_801B28C0_Entry *entry;

    if (D_801B28C0->unk0 == 0) {
        if (D_801B28C0->unk4 < D_801B28C0->unk3) {
            entry = &D_801B28C0->unk8[D_801B28C0->unk4];
            if (D_801B28C0->unk1 != 0) {
                D_801B28C0->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_8019480C);
                D_801B28C0->unk0 = 1;
            }
        } else if (D_801B28C0->unk1 != 0) {
            D_801B28C0->unk1--;
        }
    }
}

s32 func_80194A14(void) {
    if (D_801B28C0->unk3 != D_801B28C0->unk4 || D_801B28C0->unk0 != 0 || D_801B28C0->unk2 == 0 || D_801B28C0->unk1 != 0) {
        func_80194968();
        func_8019478C();
        D_80197584 = 1;
        return 1;
    }
    func_801947AC();
    D_80197584 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    return 0;
}

s32 func_80194ACC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    if (passed != 0) {
        func_801947AC();
    } else {
        func_8019478C();
    }
    D_80197584 = passed == 0;
    return passed;
}

s32 func_80194B8C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    return passed;
}

void func_80194C20(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

static s32 func_80194CD8(func_80194CD8_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));
    void **head;

    effectMatrixSetRotY(arg0->unk14, &m);
    m.t[0] = arg0->unkC.vx;
    m.t[1] = arg0->unkC.vy;
    m.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801B727C;
    head = &D_801B287C;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->depth = arg0->unkC.pad << 8;
    prim->flags = 0xF0;
    *head = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)*head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_80197584 == 0) {
        arg0->unk14 += arg0->unk16;
        arg0->unkC.vy -= 25;
        return ++arg0->unkC.pad > 15 ? 2 : 0;
    }
    return 0;
}

static s32 func_80194DFC(func_80194DFC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x400, -0x100);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B287C;
    prim->anim = &D_801B70BC;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_80197584 == 0) {
        arg0->unkC.vy -= 75;
        arg0->unk14 += arg0->unk18;
        arg0->unk16 += arg0->unk1A;
        arg0->unkC.vx += arg0->unk14 >> 4;
        arg0->unkC.vz += arg0->unk16 >> 4;
        if (arg0->unk14 > 0) {
            arg0->unk18 -= 0x100;
        } else if (arg0->unk14 < 0) {
            arg0->unk18 += 0x100;
        }
        if (arg0->unk16 > 0) {
            arg0->unk1A -= 0x100;
        } else if (arg0->unk16 < 0) {
            arg0->unk1A += 0x100;
        }
        arg0->unkC.pad++;
        return arg0->unkC.pad > 15 ? 2 : 0;
    }
    return 0;
}

static void func_80194F6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80194DFC_arg0 *task;

    if (D_80197584 == 0) {
        task = func_800B2A84(&D_801B2838, func_80194DFC);
        if (task != NULL) {
            task->unkC.vx = (rand() & (arg1 - 1)) - (arg1 >> 1);
            task->unkC.vz = (rand() & (arg2 - 1)) - (arg2 >> 1) + arg0;
            task->unkC.vy = arg3 - (rand() & (arg4 - 1));
            task->unkC.pad = 0;
            task->unk14 = (rand() & 0x1FFF) - 0x1000;
            task->unk16 = (rand() & 0x1FFF) - 0x1000;
            task->unk18 = task->unk1A = 0;
        }
    }
}

static void *func_80195064(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_80195064_packet *p = arg3;
    func_80195064_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 clip;

    gte_ldv3(&arg0->unk3C[0], &arg0->unk3C[1], &arg0->unk3C[2]);
    gte_rtpt();
    setlen(p, 12);
    p->unkC = arg0->unk6C;
    p->unk18 = arg0->unk70;
    p->unk24 = *(u32 *)&arg0->unk74;
    p->unk30 = p->unk24 >> 16;
    gte_stflg(&arg0->unk34);
    if (arg0->unk34 & (FUNC_80195064_GTE_FLAG_20000 | FUNC_80195064_GTE_FLAG_40000)) {
        return p;
    }
    clip = 0;
    gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
    gte_ldv0(&arg0->unk3C[3]);
    gte_rtps();
    if (p->unk8 > FUNC_80195064_SCREEN_WIDTH) {
        clip = FUNC_80195064_FLAG_1;
    }
    if (p->unk14 > FUNC_80195064_SCREEN_WIDTH) {
        clip |= FUNC_80195064_FLAG_2;
    }
    if (p->unk20 > FUNC_80195064_SCREEN_WIDTH) {
        clip |= FUNC_80195064_FLAG_4;
    }
    if (p->unkA > FUNC_80195064_SCREEN_HEIGHT) {
        clip |= FUNC_80195064_FLAG_10;
    }
    if (p->unk16 > FUNC_80195064_SCREEN_HEIGHT) {
        clip |= FUNC_80195064_FLAG_20;
    }
    if (p->unk22 > FUNC_80195064_SCREEN_HEIGHT) {
        clip |= FUNC_80195064_FLAG_40;
    }
    gte_stsxy(&p->unk2C);
    gte_avsz4();
    if (p->unk2C > FUNC_80195064_SCREEN_WIDTH) {
        clip |= FUNC_80195064_FLAG_8;
    }
    if (p->unk2E > FUNC_80195064_SCREEN_HEIGHT) {
        clip |= FUNC_80195064_FLAG_80;
    }
    if ((clip & (FUNC_80195064_FLAG_1 | FUNC_80195064_FLAG_2 | FUNC_80195064_FLAG_4 | FUNC_80195064_FLAG_8)) == (FUNC_80195064_FLAG_1 | FUNC_80195064_FLAG_2 | FUNC_80195064_FLAG_4 | FUNC_80195064_FLAG_8) ||
        (clip & (FUNC_80195064_FLAG_10 | FUNC_80195064_FLAG_20 | FUNC_80195064_FLAG_40 | FUNC_80195064_FLAG_80)) == (FUNC_80195064_FLAG_10 | FUNC_80195064_FLAG_20 | FUNC_80195064_FLAG_40 | FUNC_80195064_FLAG_80)) {
        return p;
    }
    gte_stotz(&arg0->unk30);
    p->unk4 = arg0->unk5C[0].word;
    p->unk10 = arg0->unk5C[1].word;
    p->unk1C = arg0->unk5C[2].word;
    p->unk28 = arg0->unk5C[3].word;
    poly = p;
    p++;
    window = (DR_TWIN *)p;
    p = (func_80195064_packet *)(window + 1);
    ot = &arg1[arg0->unk30 >> arg2];
    setTexWindow(window, &arg0->unk14);
    addPrim(ot, window);
    addPrim(ot, poly);
    window = (DR_TWIN *)p;
    p = (func_80195064_packet *)(window + 1);
    setTexWindow(window, &arg0->unk1C);
    addPrim(ot, window);
    return p;
}

void *func_801953D4(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801953D4_rec *rec;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    s32 weight;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    data = arg0->unk24;
    verts = arg0->unk4;
    count = *data;
    arg0->unk24 = data + 1;
    rec = (func_801953D4_rec *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        arg0->unk3C[0] = *(SVECTOR *)&verts[rec->unk4[0]];
        weight = arg0->unk3C[0].pad + arg0->unk38;
        if (weight <= 0) {
            arg0->unk5C[0].word = 0x3E000000;
        } else {
            arg0->unk5C[0].word = rec->unk0;
            if (weight * 16 < ONE) {
                gte_lddp(weight * 16);
                gte_ldcv(&arg0->unk5C[0].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[0].cv);
            }
        }
        arg0->unk3C[1] = *(SVECTOR *)&verts[rec->unk4[1]];
        weight = arg0->unk3C[1].pad + arg0->unk38;
        if (weight <= 0) {
            arg0->unk5C[1].word = 0;
        } else {
            arg0->unk5C[1].word = rec->unk18;
            if (weight * 16 < ONE) {
                gte_lddp(weight * 16);
                gte_ldcv(&arg0->unk5C[1].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[1].cv);
            }
        }
        arg0->unk3C[2] = *(SVECTOR *)&verts[rec->unk4[2]];
        weight = arg0->unk3C[2].pad + arg0->unk38;
        if (weight <= 0) {
            arg0->unk5C[2].word = 0;
        } else {
            arg0->unk5C[2].word = rec->unk1C;
            if (weight * 16 < ONE) {
                gte_lddp(weight * 16);
                gte_ldcv(&arg0->unk5C[2].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[2].cv);
            }
        }
        arg0->unk3C[3] = *(SVECTOR *)&verts[rec->unk4[3]];
        weight = arg0->unk3C[3].pad + arg0->unk38;
        if (weight <= 0) {
            arg0->unk5C[3].word = 0;
        } else {
            arg0->unk5C[3].word = rec->unk20;
            if (weight * 16 < ONE) {
                gte_lddp(weight * 16);
                gte_ldcv(&arg0->unk5C[3].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[3].cv);
            }
        }
        arg0->unk6C = rec->unkC;
        u0 = *(u8 *)&arg0->unk6C + arg0->unk10;
        arg0->unk70 = rec->unk10;
        u1 = *(u8 *)&arg0->unk70 + arg0->unk10;
        arg0->unk74 = rec->unk14;
        u2 = *(u8 *)&arg0->unk74 + arg0->unk10;
        arg0->unk76 = rec->unk16;
        u3 = *(u8 *)&arg0->unk76 + arg0->unk10;
        if ((u0 | u1 | u2 | u3) >= 256) {
            *(u8 *)&arg0->unk6C = u0 - arg0->unk1C.w;
            *(u8 *)&arg0->unk70 = u1 - arg0->unk1C.w;
            *(u8 *)&arg0->unk74 = u2 - arg0->unk1C.w;
            *(u8 *)&arg0->unk76 = u3 - arg0->unk1C.w;
        } else {
            *(u8 *)&arg0->unk6C = u0;
            *(u8 *)&arg0->unk70 = u1;
            *(u8 *)&arg0->unk74 = u2;
            *(u8 *)&arg0->unk76 = u3;
        }
        arg3 = func_80195064(arg0, arg1, arg2, arg3);
        arg0->unk3C[0].vx = -arg0->unk3C[0].vx;
        arg0->unk3C[1].vx = -arg0->unk3C[1].vx;
        arg0->unk3C[2].vx = -arg0->unk3C[2].vx;
        arg0->unk3C[3].vx = -arg0->unk3C[3].vx;
        arg3 = func_80195064(arg0, arg1, arg2, arg3);
    }
    arg0->unk24 = (s32 *)rec;
    return arg3;
}

void *func_80195830(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 7;
    return func_801953D4(arg0, arg1, arg2, arg3);
}

#ifdef NON_MATCHING
void *func_80195868(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, POLY_F4 *arg5) {
    s32 left = arg4 - arg3;
    POLY_F4 *result;

    if (left > 0) {
        arg5->y0 = arg5->y1 = arg5->x2 = arg5->x0 = 0;
        arg5->x1 = arg5->x3 = 320;
        arg5->y2 = arg5->y3 = 216;
        setPolyF4(arg5);
        setSemiTrans(arg5, 1);
        setRGB0(arg5, arg0 * left / arg4, arg1 * left / arg4, arg2 * left / arg4);
        addPrim(&D_800FA5E8->frontOT[3], arg5);
        result = arg5 + 1;
    } else {
        result = arg5;
    }
    return result;
}
#else
INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195868);
#endif

static void func_80195970(s32 arg0, s32 arg1, s32 arg2) {
    RECT line;
    RECT fill;
    DR_MOVE *move;
    u32 *ot;
    s32 left;
    s32 shift;
    s32 phase;

    left = 0;
    if (D_800E3F78 == 0) {
        left = 320;
    }
    phase = 0;
    line.w = 320;
    line.h = 1;
    fill.h = 1;
    line.x = left;
    line.y = 8;
    ot = &D_800FA5E8->unk0000[arg2];
    do {
        shift = rsin(arg1) * phase >> 20;
        arg1 += 0x80;
        move = D_801B287C;
        D_801B287C = move + 1;
        if (shift < 0) {
            fill.x = left - shift;
            fill.w = shift + 320;
            fill.y = line.y;
            SetDrawMove(move, &fill, left, line.y);
            addPrim(ot, move);
        } else if (shift > 0) {
            fill.y = 251;
            fill.x = 320;
            fill.w = 320 - shift;
            SetDrawMove(move, &fill, left + shift, line.y);
            addPrim(ot, move);
            move = D_801B287C;
            D_801B287C = move + 1;
            SetDrawMove(move, &line, 320, 251);
            addPrim(ot, move);
        }
        line.y++;
        phase += arg0;
    } while (line.y < 220);
}

static void func_80195B5C(BattleSpritePrim *arg0, s32 arg1) {
    void **head = &D_801B287C;

    arg0->anim = &D_801B28C4;
    arg0->frame = arg1;
    arg0->flags = 0;
    *head = func_800C9E10(arg0, D_800FA5E8->ot, 2, *head);
}

#ifdef NON_MATCHING
s32 func_80195BB0(func_80195BB0_arg0 *arg0) {
    func_80192C48_arg2 req;
    SVECTOR pos;
    SVECTOR from;
    SVECTOR to;
    MATRIX turn;
    func_80195BB0_work *work;
    BattleSpritePrim *prim;
    func_80194CD8_arg0 *task;
    BattleEffectSlot *slot;
    SVECTOR *point;
    u32 time;
    u32 frame;
    s32 step;
    s32 part;
    u32 late;
    s32 weight;
    s32 done;
    s32 angle;
    s32 speed;
    s32 distance;
    s32 j;
    s32 k;
    s32 length;
    s32 blend;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    if (arg0->unkC < 8) {
        D_801B2890 = arg0->unkC * 325;
    } else if (arg0->unkC >= 248) {
        D_801B2890 = (255 - arg0->unkC) * 325;
    } else {
        D_801B2890 = 2600;
    }
    time = arg0->unkC - 1;
    if (time < 100) {
        work = func_800B3698(sizeof(func_80195BB0_work));
        effectMatrixSetRotY(0x800, &work->unk78);
        step = time * 86;
        work->unk78.t[0] = 0;
        work->unk78.t[1] = 0;
        work->unk78.t[2] = D_801B2888;
        for (i = 0; i < 26; i++) {
            if ((u32)step < 87 * 96) {
                point = &D_801B2C14.unk8[step / 96];
                part = (step % 96 << 12) / 96;
                LoadAverageShort12(point, point + 1, ONE - part, part, &pos);
                prim = func_800B3698(sizeof(BattleSpritePrim));
                pos.vz = D_801B2888 - pos.vz;
                func_800C96E4(&pos, 0x640, -0x100);
                func_80195B5C(prim, i >> 1);
                if (i == 0 && time == 20) {
                    D_800E3D78 = pos;
                    D_800E3D70.vz = D_801B2888 + 2000;
                }
                pos.vx = -pos.vx;
                func_800C96E4(&pos, 0x640, -0x100);
                func_80195B5C(prim, i >> 1);
                if (i == 0 && time == 40) {
                    D_800E3D78 = pos;
                    D_800E3D70.vz = D_801B2888 + 2000;
                }
                func_800B36B8(sizeof(BattleSpritePrim));
            }
            step -= 43;
        }
        CompMatrix(&D_800F02C8, &work->unk78, &work->unk78);
        SetRotMatrix(&work->unk78);
        SetTransMatrix(&work->unk78);
        work->unk0.unk1C.w = 128;
        work->unk0.unk10 = time & 0x7F;
        work->unk0.unk38 = (time << 12) / 95 - ONE;
        work->unk0.unk1C.h = work->unk0.unk14.w = work->unk0.unk14.h = 256;
        work->unk0.unk0 = (s32 *)&D_801B2C14;
        work->unk0.unk1C.x = work->unk0.unk1C.y = work->unk0.unk14.x = work->unk0.unk14.y = 0;
        work->unk0.unk4 = (s32 *)D_801B2C14.unk8;
        D_801B287C = func_80195830(&work->unk0, D_800FA5E8->ot, 2, D_801B287C);
        work->unk0.unk10 = time * 2 & 0x7F;
        work->unk0.unk0 = (s32 *)&D_801B4CF4;
        work->unk0.unk4 = (s32 *)D_801B4CF4.unk8;
        D_801B287C = func_80195830(&work->unk0, D_800FA5E8->ot, 2, D_801B287C);
        work->unk0.unk10 = -time & 0x7F;
        work->unk0.unk0 = (s32 *)&D_801B5ED8;
        work->unk0.unk4 = (s32 *)D_801B5ED8.unk8;
        D_801B287C = func_80195830(&work->unk0, D_800FA5E8->ot, 2, D_801B287C);
        func_800B36B8(sizeof(func_80195BB0_work));
        if (D_80197584 == 0) {
            if (time < 60) {
                if (time >= 20) {
                    D_800E3D70.vz += 200;
                    D_800E3D78.vz += 100;
                }
                arg0->unkC++;
            } else {
                late = time - 80;
                if (time == 60) {
                    arg0->unkC = 81;
                    D_800E3D78.vx = 0;
                    D_800E3D78.vy = 0;
                    D_800E3D78.vz = D_801B2888;
                    D_800E3D70.vx = 0;
                    D_800E3D70.vy = -2000;
                    D_800E3D70.vz = D_801B2888 + 2000;
                } else if (late < 20) {
                    from.vx = 0;
                    from.vy = 0;
                    to.vx = 0;
                    to.vy = 293;
                    from.vz = D_801B2888;
                    to.vz = D_801B2888 + 209;
                    weight = (late << 12) / 20;
                    LoadAverageShort12(&from, &to, ONE - weight, weight, &D_800E3D78);
                    from.vx = 0;
                    from.vy = -2000;
                    to.vx = 0;
                    to.vy = -3000;
                    from.vz = D_801B2888 + 2000;
                    to.vz = D_801B2888 + 4500;
                    LoadAverageShort12(&from, &to, ONE - weight, weight, &D_800E3D70);
                }
            }
        }
    }
    time = arg0->unkC - 93;
    if (time < 24) {
        if (time < 8) {
            D_801B287C = func_80195868(255, 200, 140, 8 - time, 8, D_801B287C);
        } else {
            D_801B287C = func_80195868(255, 200, 140, arg0->unkC - 101, 16, D_801B287C);
        }
    }
    time = arg0->unkC - 101;
    if (time < 136) {
        if (D_80197584 == 0) {
            func_80193C14(&arg0->unk64);
        }
        if (time < 20) {
            arg0->unk64.mtx.t[1] = (20 - time) << 5;
            func_801946B4(&arg0->unk64, 0, D_801B289C->unk878);
        } else {
            arg0->unk64.mtx.t[1] = 0;
            D_800FA5F0 = func_80193C74(&arg0->unk64, (func_800BB368_out *)D_801B289C->unk878, D_800FA5F0, D_800FA4FC);
        }
    }
    time = arg0->unkC - 101;
    if (time < 50) {
        if (time == 0) {
            func_801930EC(&D_801A8E60, arg0->unk110, 94 * sizeof(s32));
            // The sprite's data isn't needed any more, and the tasks take its place.
            func_800B2A00(&D_801B2838, &D_801B28C4, sizeof(func_80194DFC_arg0), 64);
        }
        if (!(time & 3)) {
            func_80194F6C(D_801B2888, 0x400, 0x800, 0, 0x400);
        }
        req.unk20 = -128;
        req.unk24 = D_801B289C->unk878;
        effectMatrixSetRotY(-0x400, &req.unk0);
        req.unk0.t[0] = 0;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801B2888;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk22 = time * 16;
        func_80193548(arg0->unk110, func_80192C48, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 151;
    if (time < 44) {
        if (time == 0) {
            func_801930EC(&D_801AB1E8, arg0->unk110, sizeof(arg0->unk110));
            func_801930EC(&D_801AEDAC, arg0->unk398, sizeof(arg0->unk398));
            func_800B2A00(&D_801B2828, D_801B2FC4, sizeof(D_801B2FC4[0]), 4);
        }
        if (D_80197584 == 0 && !(time & 3)) {
            task = func_800B2A84(&D_801B2828, func_80194CD8);
            if (task != NULL) {
                task->unkC.vx = (rand() & 0x1FF) - 0x100;
                task->unkC.vz = D_801B2888 + (rand() & 0x1FF) - 0x1C8;
                task->unkC.vy = -(rand() & 0x1FF) - 0x200;
                task->unkC.pad = 0;
                task->unk14 = rand();
                task->unk16 = (rand() & 0x3FF) - 0x200;
            }
            func_80194F6C(D_801B2888 - 200, 0x200, 0x400, 0, 0x200);
        }
        req.unk20 = -0x400;
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        req.unk0.t[1] = req.unk0.t[0] = 0;
        req.unk0.t[2] = ONE;
        req.unk22 = time * 8;
        req.unk24 = D_801B289C->unk878;
        if (time >= 31 && D_80197584 == 0) {
            D_800E3D70.vx += 48;
            D_800E3D70.vy += 48;
            D_800E3D70.vz -= 96;
        }
        func_80193548(arg0->unk110, func_80192C48, (EffectDrawRequest *)&req);
        req.unk20 = 32;
        req.unk0.t[0] = 0x100;
        req.unk0.t[1] = 0x200;
        func_80193548(arg0->unk398, func_80192C48, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 195;
    if (time < 60) {
        for (k = 4; k != 0; k--) {
            func_80194F6C(D_801B2880 - 1000, 0x800, 0x200, 0, 0x800);
        }
        if (time == 0) {
            func_801930EC(&D_801B116C, arg0->unk110, 62 * sizeof(s32));
        }
        if (D_80197584 == 0) {
            arg0->unk64.mtx.t[1] -= time * 16;
        }
        D_801B287C = func_80195868(180, 180, 120, time, 16, D_801B287C);
        if (time >= 13) {
            if (time >= 17) {
                D_801B287C = func_80195868(150, 120, 75, time - 12, 44, D_801B287C);
            } else {
                D_801B287C = func_80195868(150, 120, 75, 4 - (rsin((time - 12) << 8) >> 10), 4, D_801B287C);
            }
        }
        req.unk20 = -0x400;
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        req.unk0.t[1] = req.unk0.t[0] = 0;
        req.unk0.t[2] = ONE;
        req.unk24 = D_801B289C->unk878;
        req.unk22 = time * 2 - time * 16;
        func_80193548(arg0->unk110, func_80192C48, (EffectDrawRequest *)&req);
        if (time >= 40) {
            blend = rsin(((time - 40) << 11) / 20);
            func_80195970(blend / 440, time << 7, 17);
            for (i = 0; i < arg0->unkE; i++) {
                slot = arg0->unk14[i];
                slot->flags |= BATTLE_SLOT_FLAG_UNK800;
                LoadAverageCol(&D_801B2894.r, &arg0->unk3C[i].r, blend, ONE - blend, &arg0->unk14[i]->unk028.cv.r);
            }
        }
    }
    if (arg0->unkC == 0) {
        func_80194930(0x210, D_801B289C->unk1F7A0, 1);
        func_80194930(0x211, D_801B289C->unk1F7A0, 1);
        func_80194930(0x212, D_801B289C->unk1F7A0, 16);
        func_80194930(0x213, D_801B289C->unk1F7A0, 1);
        func_80194930(0x214, D_801B289C->unk1F7A0, 3);
    } else if (arg0->unkC == 126) {
        func_80194930(0x215, D_801B289C->unk1F7A0, 4);
        func_80194930(0x216, D_801B289C->unk1F7A0, 2);
    } else if (arg0->unkC == 150) {
        if (func_80194A14() != 0) {
            return 0;
        }
        func_80194930(0x217, D_801B289C->unk1F7A0, 1);
        func_80194930(0x218, D_801B289C->unk1F7A0, 0);
    } else if (arg0->unkC == 194) {
        if (func_80194A14() != 0) {
            return 0;
        }
    }
    func_80194968();
    if (arg0->unkC == 101) {
        if (func_80194A14() != 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
    } else if (arg0->unkC == 161) {
        func_800C4A00(0x80, 1, 0x7F);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801B2248, 1, 0x80);
    } else if (arg0->unkC == 101) {
        func_800C4764(D_801B239C, 1, 0x80);
    } else if (arg0->unkC == 195) {
        func_800C4764(D_801B25C4, 1, 0x80);
    }
    frame = (u16)arg0->unkC;
    if (arg0->unkC == 0) {
        D_800F02A0 = 0;
        D_800FA500 = 0x120;
        D_800E3D78.vx = 0;
        D_800E3D78.vy = 0;
        D_800E3D78.vz = D_801B2888;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -1000;
        D_800E3D70.vz = D_801B2888 + 2000;
    } else if (arg0->unkC == 100) {
        D_800E3D78.vx = -425;
        D_800E3D78.vy = -803;
        D_800E3D70.vx = 2705;
        D_800E3D70.vy = -974;
        D_800E3D78.vz = D_801B2888 - 119;
        D_800E3D70.vz = D_801B2888 + 43;
    } else if (frame - 101 < 49) {
        effectMatrixSetRotY(8, &turn);
        D_800E3D70.vx -= D_800E3D78.vx;
        D_800E3D70.vy -= D_800E3D78.vy;
        D_800E3D70.vz -= D_800E3D78.vz;
        if (arg0->unkC >= 121) {
            length = SquareRoot0(D_800E3D70.vx * D_800E3D70.vx + D_800E3D70.vy * D_800E3D70.vy +
                                 D_800E3D70.vz * D_800E3D70.vz);
            speed = (arg0->unkC - 121) * 2;
            x = D_800E3D70.vx * speed / length;
            y = D_800E3D70.vy * speed / length;
            z = D_800E3D70.vz * speed / length;
            D_800E3D78.vz += 10;
            D_800E3D70.vx -= x;
            D_800E3D70.vy -= y;
            D_800E3D70.vz -= z;
        }
        ApplyMatrixSV(&turn, &D_800E3D70, &D_800E3D70);
        D_800E3D70.vx += D_800E3D78.vx;
        D_800E3D70.vy += D_800E3D78.vy;
        D_800E3D70.vz += D_800E3D78.vz;
    } else if (arg0->unkC == 150) {
        D_800E3D78.vx = 46;
        D_800E3D78.vy = -1003;
        D_800E3D70.vx = 274;
        D_800E3D70.vy = -843;
        D_800E3D78.vz = D_801B2888 - 183;
        D_800E3D70.vz = D_801B2888 - 765;
    } else if (arg0->unkC >= 194) {
        done = arg0->unkC - 194;
        angle = (done << 11) / 60;
        if (done == 0) {
            D_800E3D70.vy = -348;
        }
        arg0->unk64.mtx.m[0][0] = arg0->unk64.mtx.m[1][1] = arg0->unk64.mtx.m[2][2] = ONE * 3;
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -1100 - (rsin(angle + 0x80) >> 2);
        D_800E3D78.vz = D_801B2888 - 5017;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = D_800E3D70.vy - rcos(angle >> 1) / 190;
        D_800E3D70.vz = D_801B2880 - (s16)(done * 4 + 5016);
        if (arg0->unkC == 235) {
            func_800B2FF8(D_801B289C->unk1F7A0, &D_801B2898);
        }
    }
    if (arg0->unkC == 245) {
        func_800C00D8(D_801B2820->anims->parts, D_801B2820->anims->unk010);
    } else if (arg0->unkC == 251) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC >= 255) {
        for (j = 0; j < arg0->unkE; j++) {
            arg0->unk14[j]->flags &= ~BATTLE_SLOT_FLAG_UNK800;
            arg0->unk14[j]->unk028.cv = arg0->unk3C[j];
        }
        D_801B2890 = 0;
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195BB0);
#endif

s32 func_80196D5C(func_80196D5C_arg0 *arg0) {
    func_80195BB0_arg0 *task;
    s32 running;
    s32 feathers;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B287C = D_801B289C->unk3758[0];
    } else {
        arg0->unk10 = 1;
        D_801B287C = D_801B289C->unk3758[1];
    }
    D_801B2890 = 0;
    if (arg0->unkC == 2 && D_80197584 == 0) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B2848, &D_801B289C->unk0, sizeof(D_801B289C->unk0), 1);
            task = func_800B2A84(&D_801B2848, func_80195BB0);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_80195BB0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = startVibration(D_801B2708, 1, 0x80);
            task->unk64.mtx.m[0][0] = task->unk64.mtx.m[1][1] = task->unk64.mtx.m[2][2] = ONE * 2;
            task->unk64.mtx.m[0][1] = task->unk64.mtx.m[0][2] = task->unk64.mtx.m[1][0] = task->unk64.mtx.m[1][2] =
                task->unk64.mtx.m[2][0] = task->unk64.mtx.m[2][1] = 0;
            task->unk64.mtx.t[0] = task->unk64.mtx.t[1] = 0;
            task->unk64.mtx.t[2] = D_801B2888;
            func_80193B68(&task->unk64, &task->unk100, &D_80197588);
            func_80193BE4(&task->unk64, 0);
            task->unkE = D_801B2820->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk14[i] = &D_800EF2D0[D_801B2820->anims->parts[i].half[0].unk0];
                task->unk3C[i] = task->unk14[i]->unk028.cv;
            }
            func_801947CC(&D_801B289C->unk1F758);
        }
    }
    if (arg0->unkF != 0) {
        func_80192990(&D_800F02C8, &D_801B28A0);
        running = func_800B2B68(&D_801B2848);
        feathers = func_800B2B68(&D_801B2838);
        func_800B2B68(&D_801B2828);
    }
    func_800C6DB4(D_801B2890, 0);
    if (D_80197584 != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && running == 0 && feathers == 0) {
        return D_801B2898 != 0 ? 2 : 0;
    }
    arg0->unkC++;
    return 0;
}

#ifdef NON_MATCHING
void func_80197050(func_80197050_arg0 *arg0) {
    VECTOR delta;
    VECTOR square;
    func_80197050_faces *faces;
    func_80197050_face *list;
    func_80197050_face *face;
    SVECTOR *work;
    SVECTOR *point;
    SVECTOR *corner;
    SVECTOR *nearest;
    s32 count;
    s32 last;
    s32 best;
    s32 distance;
    s32 i;
    s32 j;
    s32 k;

    work = func_800B3698(88 * sizeof(SVECTOR));
    faces = (func_80197050_faces *)((u8 *)arg0 + arg0->unk0);
    count = faces->unk1C;
    list = faces->unk20;
    for (i = 0; i < 87; i++) {
        arg0->unk8[i].pad = ONE - i * 47;
        work[i] = arg0->unk8[i];
    }
    last = arg0->unk4;
    point = &work[87];
    for (i = 87; i < last; i++) {
        best = 0x7FFFFFFF;
        *point = arg0->unk8[i];
        face = list;
        // Counting down keeps nearest in the same register as the original, which can read it before it is set.
        for (j = count; j > 0; j--, face++) {
            if (face->unk4[0] == i || face->unk4[1] == i || face->unk4[2] == i || face->unk4[3] == i) {
                for (k = 0; k < 4; k++) {
                    if (face->unk4[k] < 87) {
                        corner = &work[face->unk4[k]];
                        delta.vx = corner->vx - point->vx;
                        delta.vy = corner->vy - point->vy;
                        delta.vz = corner->vz - point->vz;
                        gte_ldlvl(&delta);
                        gte_SQR(0);
                        // The original adds the three up without storing them, for which the SDK has no macro.
                        gte_stlvnl(&square);
                        distance = square.vx + square.vy + square.vz;
                        if (distance < best) {
                            best = distance;
                            nearest = corner;
                        }
                    }
                }
            }
        }
        arg0->unk8[i].pad = nearest->pad;
    }
    func_800B36B8(88 * sizeof(SVECTOR));
}
#else
INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80197050);
#endif

func_800B2A84_List *func_801973F4(EffectAnimSet *arg0) {
    func_80196D5C_arg0 *task;
    s32 count;
    s32 i;

    D_801B288C = rand();
    func_800BB084(&D_801B75E4);
    D_801B289C = &D_801B75E4;
    D_801B2820 = arg0;
    D_801B2824 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B2858, &D_801B2868, sizeof(D_801B2868), 1);
    task = func_800B2A84(&D_801B2858, func_80196D5C);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_80197050(&D_801B2C14);
    func_80197050(&D_801B4CF4);
    func_80197050(&D_801B5ED8);
    count = D_801B2820->anims->unk010;
    D_801B2880 = 0;
    for (i = 0; i < count; i++) {
        D_801B2880 += D_800EF2D0[D_801B2820->anims->parts[i].half[0].unk0].pos.vz;
    }
    D_801B2880 /= count;
    D_801B2888 = D_801B2880 + 3690;
    return &D_801B2858;
}
