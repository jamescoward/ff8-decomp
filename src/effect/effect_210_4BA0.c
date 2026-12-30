/**
 * @file effect_210_4BA0.c
 * @brief Bloodfest
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "effect/gte_func_801A459C.h"
#include "effect.h"
#include "battle/bc_object15.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A72F0_work;

void func_801A72F0(BattleEffectSlot *arg0, s16 *arg1);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A5D84_arg1;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1; // int keeps the test the same as the original's, as in effect_146
    /** 0x02 */ u8 pad2[0x2];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_801A6EA8_entry;

extern void *D_801BCAEC;

#include "effect/lib/func_801A0370.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A2ABC.h"
#include "battle/bc_object12.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_210_4BA0.h"
#include "effect/effect_210.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "effect/lib/rot.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A6DB0_arg1;

POLY_F4 *func_801A79D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x8];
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
        /** 0x0 */ u32 word;
        /** 0x0 */ CVECTOR cv;
    } unk5C[4];
    /** 0x6C */ EffectPrimUV unk6C[2];
    /** 0x74 */ union {
        /** 0x0 */ u32 word;
        /** 0x0 */ u16 half[2];
        /** 0x0 */ u8 byte[4];
    } unk74;
    /** 0x78 */ u8 pad78[0x20];
} func_801A6A20_arg0; /* 0x98 */

// EffectEmitGouraudTexQuad with the last two texture coordinates apart.
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14[2];
    /** 0x18 */ u32 unk18[3];
} func_801A62D4_entry; /* 0x24 */

void *func_801A62D4(func_801A6A20_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A56F8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A56F8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A56F8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A56F8_colour *colour;
    func_801A56F8_depth *depth;
    func_801A56F8_anim *anim;
} func_801A56F8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A56F8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A56F8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A56F8_depthKey *depth;
    func_801A56F8_animKey *anim;
} func_801A56F8_table;

static s32 *func_801A54EC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A5484_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A5484_arg1;

static void func_801A5484(s32 arg0, func_801A5484_arg1 *arg1, s32 *arg2);

#define FUNC_801A541C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A541C_arg1;

static void func_801A541C(s32 arg0, func_801A541C_arg1 *arg1, s16 *arg2);

void func_801A5D38(void);

static void func_801A5D18(void);

void func_801A5D98(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801BD0F4_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801BD0F4_Entry unk8[0];
} D_801BD0F4_Struct;

extern D_801BD0F4_Struct *D_801BD0F4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A893C_arg0; /* 0x10 */

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14[2];
} func_801A7B44_target; /* 0x18 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ func_801A7B44_target unk10[3];
    /** 0x058 */ SVECTOR unk58;
    /** 0x060 */ func_801A0900_arg1 unk60;
    /** 0x168 */ s32 unk168[150];
} func_801A7B44_arg0; /* 0x3C0 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[448];
} func_801A76DC_arg0; /* 0x714 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s16 unk1A;
} func_801A7798_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
} func_801A790C_arg0; /* 0x18 */

typedef struct {
    /** 0x00000 */ func_801A76DC_arg0 unk0[3];
    /** 0x0153C */ func_801A790C_arg0 unk153C[32];
    /** 0x0183C */ func_801A7798_arg0 unk183C[32];
    /** 0x01BBC */ u8 unk1BBC[0x34C];
    /** 0x01F08 */ u8 unk1F08[0x8800];
    /** 0x0A708 */ u8 unkA708[0x48];
    /** 0x0A750 */ func_801A7B44_arg0 unkA750;
    /** 0x0AB10 */ SVECTOR unkAB10[213];
    /** 0x0B1B8 */ u8 unkB1B8[3][0x10000];
} D_801BD0D0_Struct;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ SVECTOR unk78;
} func_801A7B44_work; /* 0x80 */

extern u8 D_801A9108[];
extern u8 D_801A91C8[];
extern u8 D_801A94B0[];
extern u8 D_801A969C[];
extern EffectPoseModel D_801AE24C;
extern s32 D_801AE264[];
extern EffectPoseModel D_801B68A4;
extern EffectPoseModel D_801B9AE0;
extern EffectPoseModel D_801BAF68;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2];
    /** 0x2C */ SVECTOR *unk2C;
} func_801A4DC8_arg2; /* 0x30 */

typedef struct {
    /** 0x00 */ func_801A2ABC_arg0 unk0;
    /** 0x6C */ MATRIX unk6C;
    /** 0x8C */ MATRIX unk8C;
    /** 0xAC */ SVECTOR unkAC;
} func_801A6A58_work; /* 0xB4 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A7514_work; /* 0x5C */

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ MATRIX unk78;
} func_801A7798_work; /* 0x98 */

extern u8 D_801A8EDC[];
extern u8 D_801A8EE8[];
extern BattleSpriteAnim D_801A9728;
extern s32 D_801A98E8[];
extern s32 D_801AA400[];
extern s32 D_801AC630[];
extern s32 D_801ADFD4[];
extern EffectAnimSet *D_801BCAF0;
extern BattleEffectSlot *D_801BCAF4;
extern func_800B2A84_List D_801BCAF8;
extern func_800B2A84_List D_801BCB08;
extern func_800B2A84_List D_801BCB18;
extern func_800B2A84_List D_801BCB28;
extern func_800B2A84_List D_801BCB38;
extern func_800B2A84_List D_801BCB48;
extern func_801A893C_arg0 D_801BCB58;
extern SVECTOR D_801BCB88;
extern SVECTOR D_801BCB94;
extern SVECTOR D_801BCB9C;
extern s32 D_801BCBA4;
extern u8 D_801BCBA8[];
extern func_800B2A84_List D_801BD0C0;
extern D_801BD0D0_Struct *D_801BD0D0;
extern MATRIX D_801BD0D4;
extern D_801BD0D0_Struct D_801BD0F8;

static void func_801A4DC8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
s32 func_801A7B44(func_801A7B44_arg0 *arg0);
s32 func_801A893C(func_801A893C_arg0 *arg0);

void func_801A5EA0(void);

void func_801A4BA0(MATRIX *arg0, MATRIX *arg1) {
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

void func_801A4CC4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_801A4DC8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A4DC8_arg2 *req = (func_801A4DC8_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 kind;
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
        func_801A4CC4((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk2C);
        prim->unk4 = (u32 *)req->unk2C;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_801BD0D4);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] = scale.vx;
        m.t[1] = scale.vy;
        m.t[2] = scale.vz;
        MulMatrix2(&D_801BD0D4, &m);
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
    prim->unk18 = req->unk24;
    prim->unk20 = prim->unk22 = 0;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 0x100;
    kind = req->unk20[arg1->mesh];
    switch (kind) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 0x80;
        prim->unk2C.w = 0x100;
        prim->unk22 = req->unk26 & 0x7F;
        break;
    case '2':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0x80;
        prim->unk2C.h = 0x80;
        prim->unk2C.w = 0x100;
        prim->unk22 = req->unk26 & 0x7F;
        break;
    case '3':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 0x100;
        prim->unk2C.w = 0x80;
        prim->unk20 = req->unk28 & 0x7F;
        break;
    case '9':
        prim->unk18 = 0x80;
        break;
    }
    D_801BCAE8 = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801BCAE8);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_801A529C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801A541C(s32 arg0, func_801A541C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A541C_END) {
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

static void func_801A5484(s32 arg0, func_801A5484_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A5484_END) {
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

static s32 *func_801A54EC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801A8EE4 != 0) {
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
        func_801A5484(arg4, (func_801A5484_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A5484(arg4, (func_801A5484_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A5484(arg4, (func_801A5484_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A56F8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A56F8_table depthTab;
    func_801A56F8_table animTab;
    u8 *entry;
    func_801A56F8_slot slot;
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
        slot.word = func_801A54EC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A54EC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A54EC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801A8EE4 != 0) {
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
            func_801A541C(arg0[1], (func_801A541C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A541C(arg0[1], (func_801A541C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A541C(arg0[1], (func_801A541C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801A8EE4 == 0) {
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
                if (depthKey == FUNC_801A541C_END) {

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
            if (D_801A8EE4 == 0) {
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
                if (animKey == FUNC_801A541C_END) {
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
    if (D_801A8EE4 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_801A5D18(void) {
    func_800C5338(0x1);
}

void func_801A5D38(void) {
    func_800C5338(0);
}

void func_801A5D58(D_801BD0F4_Struct *arg0) {
    D_801BD0F4 = arg0;
    D_801BD0F4->unk0 = 0;
    D_801BD0F4->unk1 = 0;
    D_801BD0F4->unk3 = D_801BD0F4->unk4 = 0;
    D_801BD0F4->unk2 = 1;
    D_801A8EE4 = 0;
}

void func_801A5D98(s32 arg0) {
    D_801BD0F4_Entry *entry = &D_801BD0F4->unk8[D_801BD0F4->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801BD0F4->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801BD0F4->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801BD0F4->unk2);
        D_801BD0F4->unk1 = entry->unk0 - 3;
    } else {
        D_801BD0F4->unk1 = 0;
    }
    D_801BD0F4->unk4++;
    D_801BD0F4->unk0 = 0;
}

void func_801A5E68(s16 arg0, u8 *arg1, s16 arg2) {
    D_801BD0F4_Struct *queue = D_801BD0F4;
    D_801BD0F4_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5EA0(void) {
    D_801BD0F4_Entry *entry;

    if (D_801BD0F4->unk0 == 0) {
        if (D_801BD0F4->unk4 < D_801BD0F4->unk3) {
            entry = &D_801BD0F4->unk8[D_801BD0F4->unk4];
            if (D_801BD0F4->unk1 != 0) {
                D_801BD0F4->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5D98);
                D_801BD0F4->unk0 = 1;
            }
        } else if (D_801BD0F4->unk1 != 0) {
            D_801BD0F4->unk1--;
        }
    }
}

s32 func_801A5F4C(void) {
    if (D_801BD0F4->unk3 != D_801BD0F4->unk4 || D_801BD0F4->unk0 != 0 || D_801BD0F4->unk2 == 0 || D_801BD0F4->unk1 != 0) {
        func_801A5EA0();
        func_801A5D18();
        D_801A8EE4 = 1;
        return 1;
    }
    func_801A5D38();
    D_801A8EE4 = 0;
    D_801BD0F4->unk3 = D_801BD0F4->unk4 = 0;
    D_801BD0F4->unk2 = 1;
    return 0;
}

s32 func_801A6004(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801BD0F4->unk4 && D_801BD0F4->unk2 != 0 && D_801BD0F4->unk1 == 0) || arg0 + 1 < D_801BD0F4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5EA0();
    }
    if (passed != 0) {
        func_801A5D38();
    } else {
        func_801A5D18();
    }
    D_801A8EE4 = passed == 0;
    return passed;
}

s32 func_801A60C4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801BD0F4->unk4 && D_801BD0F4->unk2 != 0 && D_801BD0F4->unk1 == 0) || arg0 + 1 < D_801BD0F4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5EA0();
    }
    return passed;
}

void func_801A6158(s32 arg0, s32 arg1, SVECTOR *arg2) {
    arg2->vx = (rsin(arg0) * arg1) >> 12;
    arg2->vz = (-rcos(arg0) * arg1) >> 12;
}

void func_801A61C4(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 angle;
    s32 i = 5;

    do {
        *words = 0;
        i--;
        words++;
    } while (i != 0);
    angle = -arg0;
    sine = (rsin(angle) * arg1) >> 12;
    cosine = (rcos(angle) * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

void func_801A6270(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A62A4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

#ifdef NON_MATCHING
void *func_801A62D4(func_801A6A20_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A62D4_entry *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 level;
    s32 i;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    u16 scroll;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    entry = (func_801A62D4_entry *)next;
    for (i = 0, quad = arg3; i < count; i++, entry++) {
        arg0->unk3C[0] = *(SVECTOR *)&verts[entry->unk4[0]];
        level = arg0->unk3C[0].vz + arg0->unk38;
        if (level <= 0) {
            arg0->unk5C[0].word = 0x3E000000;
        } else {
            arg0->unk5C[0].word = entry->unk0;
            level <<= 4;
            if (level < ONE) {
                gte_lddp(level);
                gte_ldcv(&arg0->unk5C[0].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[0].cv);
            }
        }
        arg0->unk3C[1] = *(SVECTOR *)&verts[entry->unk4[1]];
        level = arg0->unk3C[1].vz + arg0->unk38;
        if (level <= 0) {
            arg0->unk5C[1].word = 0;
        } else {
            arg0->unk5C[1].word = entry->unk18[0];
            level <<= 4;
            if (level < ONE) {
                gte_lddp(level);
                gte_ldcv(&arg0->unk5C[1].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[1].cv);
            }
        }
        arg0->unk3C[2] = *(SVECTOR *)&verts[entry->unk4[2]];
        level = arg0->unk3C[2].vz + arg0->unk38;
        if (level <= 0) {
            arg0->unk5C[2].word = 0;
        } else {
            arg0->unk5C[2].word = entry->unk18[1];
            level <<= 4;
            if (level < ONE) {
                gte_lddp(level);
                gte_ldcv(&arg0->unk5C[2].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[2].cv);
            }
        }
        arg0->unk3C[3] = *(SVECTOR *)&verts[entry->unk4[3]];
        level = arg0->unk3C[3].vz + arg0->unk38;
        if (level <= 0) {
            arg0->unk5C[3].word = 0;
        } else {
            arg0->unk5C[3].word = entry->unk18[2];
            level <<= 4;
            if (level < ONE) {
                gte_lddp(level);
                gte_ldcv(&arg0->unk5C[3].cv);
                gte_gpf1();
                gte_stcv(&arg0->unk5C[3].cv);
            }
        }
        arg0->unk6C[0].word = entry->unkC;
        arg0->unk6C[1].word = entry->unk10;
        arg0->unk74.half[0] = entry->unk14[0];
        arg0->unk74.half[1] = entry->unk14[1];
        scroll = arg0->unk12;
        v0 = arg0->unk6C[0].byte[1] + scroll;
        v1 = arg0->unk6C[1].byte[1] + arg0->unk12;
        v2 = arg0->unk74.byte[1] + scroll;
        v3 = arg0->unk74.byte[3] + arg0->unk12;
        if ((v0 | v1 | v2 | v3) > 0xFF) {
            arg0->unk6C[0].byte[1] = v0 - arg0->unk1C.w;
            arg0->unk6C[1].byte[1] = v1 - arg0->unk1C.w;
            arg0->unk74.byte[1] = v2 - arg0->unk1C.w;
            arg0->unk74.byte[3] = v3 - arg0->unk1C.w;
        } else {
            arg0->unk6C[0].byte[1] = v0;
            arg0->unk6C[1].byte[1] = v1;
            arg0->unk74.byte[1] = v2;
            arg0->unk74.byte[3] = v3;
        }
        gte_ldv3(&arg0->unk3C[0], &arg0->unk3C[1], &arg0->unk3C[2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->uv0.word = arg0->unk6C[0].word;
        quad->uv1.word = arg0->unk6C[1].word;
        quad->uv2.word = arg0->unk74.word;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & 0x60000)) {
            reject = 0;
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&arg0->unk3C[3]);
            gte_rtps();
            if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&quad->x3);
            gte_avsz4();
            if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk30);
                quad->rgb0 = arg0->unk5C[0].word;
                quad->rgb1 = arg0->unk5C[1].word;
                quad->rgb2 = arg0->unk5C[2].word;
                quad->rgb3 = arg0->unk5C[3].word;
                ot = &arg1[arg0->unk30 >> arg2];
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk14);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk1C);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return quad;
}
#else
INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A62D4);
#endif

void *func_801A6A20(func_801A6A20_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 7;
    return func_801A62D4(arg0, arg1, arg2, arg3);
}

static void func_801A6A58(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg5 > 0) {
        MATRIX m;
        func_801A2ABC_arg0 *prim;

        prim = func_800B3698(sizeof(func_801A2ABC_arg0));
        func_801A61C4(arg1, 0x2000, &m);
        m.t[0] = arg0->vx;
        m.t[1] = 0;
        m.t[2] = arg0->vz;
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.w = 256;
        prim->unk2C.h = 128;
        prim->unk20 = 0;
        prim->unk22 = arg4 & 0x7F;
        prim->unk0 = D_801AA400;
        *(u32 *)&prim->unk8 = 0;
        prim->unkC = arg5;
        prim->unk18 = 0;
        prim->unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        D_801BCAE8 = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801BCAE8);
        func_800B36B8(sizeof(func_801A2ABC_arg0));
    } else {
        MATRIX m;
        func_801A6A20_arg0 *shade;

        if (arg3 < ONE) {
            func_801A6A58_work *work = func_800B3698(sizeof(func_801A6A58_work));

            work->unk0.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            *(u32 *)&work->unk0.unk8 = 0;
            effectMatrixSetRotY(arg1, &work->unk6C);
            work->unkAC.vx = work->unkAC.vy = 0;
            work->unkAC.vz = (0x800 - arg3) * 2;
            ApplyMatrix(&work->unk6C, &work->unkAC, (VECTOR *)work->unk6C.t);
            work->unk6C.t[0] += arg0->vx;
            work->unk6C.t[2] += arg0->vz;
            if (arg2 != 0) {
                effectMatrixSetRotZ(arg2, &work->unk8C);
                MulMatrix(&work->unk6C, &work->unk8C);
            }
            CompMatrix(&D_800F02C8, &work->unk6C, &work->unk6C);
            SetRotMatrix(&work->unk6C);
            SetTransMatrix(&work->unk6C);
            work->unk0.unk18 = 0;
            work->unk0.unk24.x = work->unk0.unk24.y = 0;
            work->unk0.unk24.w = work->unk0.unk24.h = 256;
            work->unk0.unk2C.x = 0;
            work->unk0.unk2C.y = 0;
            work->unk0.unk2C.h = 256;
            work->unk0.unk2C.w = 64;
            work->unk0.unk20 = arg4 & 0x3F;
            work->unk0.unk22 = 0;
            work->unk0.unk0 = D_801AC630;
            work->unk0.unkC = arg3;
            D_801BCAE8 = func_801A4FD4(&work->unk0, D_800FA5E8->ot, 2, D_801BCAE8);
            func_800B36B8(sizeof(func_801A6A58_work));
        }
        shade = func_800B3698(sizeof(func_801A6A20_arg0));
        func_801A61C4(arg1, 0x2000, &m);
        m.t[0] = arg0->vx;
        m.t[1] = 0;
        m.t[2] = arg0->vz;
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        shade->unk38 = arg3 - 0x800;
        shade->unk14.x = shade->unk14.y = 0;
        shade->unk14.w = shade->unk14.h = 256;
        shade->unk1C.x = 0;
        shade->unk1C.y = 128;
        shade->unk1C.w = 256;
        shade->unk1C.h = 128;
        shade->unk12 = arg4 & 0x7F;
        shade->unk0 = D_801AA400;
        shade->unk4 = &D_801AA400[2];
        D_801BCAE8 = func_801A6A20(shade, D_800FA5E8->ot, 2, D_801BCAE8);
        func_800B36B8(sizeof(func_801A6A20_arg0));
    }
}

void func_801A6DB0(s32 *arg0, func_801A6DB0_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0;
    vertex = (SVECTOR *)(arg0 + 2);
    count = total - 1;
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

#ifdef NON_MATCHING
void func_801A6EA8(SVECTOR *arg0, func_801A5D84_arg1 *arg1) {
    u16 offset[2];
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    void *prim;
    POLY_F4 *poly;
    func_800BB1B4_arg1 *work;
    func_801A6EA8_entry *entry;
    s32 left = -arg1->unk0;
    s32 right = arg1->unk6;
    s32 top = -arg1->unk4;
    s32 bottom = arg1->unkA;
    s32 width;
    s32 height;
    s32 columns;
    s32 rows;
    s32 x;
    s32 z;

    func_800C6DB4(2300, 0);
    width = left + right;
    height = top + bottom;
    rect.x = 0x2C0;
    rect.y = 0x100;
    rect.w = 0xC0;
    rect.h = 0x100;
    columns = width / rect.w;
    rows = height / rect.h;
    if (columns % rect.w != 0) {
        columns++;
    }
    if (rows % rect.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / columns;
    z = (top - bottom) / 2 / rows;
    turn.t[0] = -(arg0->vx / columns);
    turn.t[1] = 0;
    turn.t[2] = arg0->vz / rows;
    effectMatrixSetRotY(0, &turn);
    ApplyMatrixLV(&turn, (VECTOR *)turn.t, (VECTOR *)turn.t);
    effectMatrixSetRotX(-0x400, &mtx);
    MulMatrix(&mtx, &turn);
    mtx.t[0] = turn.t[0] + x;
    mtx.t[1] = turn.t[2] - z;
    mtx.t[2] = D_800FA500;
    scale.vx = 0x1000000 / ((width << 12) / rect.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((height << 12) / rect.h);
    ScaleMatrix(&mtx, &scale);
    prim = D_801BCAE8;
    D_801BCAE8 = (DR_ENV *)prim + 1;
    SetDrawEnv(prim, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, prim);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    entry = (func_801A6EA8_entry *)D_800EF738;
    if (entry[1].unk1_0) {
        work = func_800B3698(sizeof(func_800BB1B4_arg1));
        work->unk18 = 320;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk1A = 216;
        work->unk24 = D_800EF738[1].level;
        // The colour is copied as one word; storing it through unk1C.word moves the instructions further from the original.
        *(s32 *)&work->unk1C = *(s32 *)&D_800EF738[1].r;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        *(s32 *)&work->unk28 = 0; // the original clears all four bytes at once
        work->unk10 = (s32)D_801BCAEC;
        func_800BC420(&entry[1].unk14);
        func_800BD1B4(&entry[1].unk14, &mtx);
        D_801BCAE8 = (void *)func_800BB1B4(&entry[1].unk4, work, D_800FA5E8->ot, 16, (s32)D_801BCAE8);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    poly = D_801BCAE8;
    D_801BCAE8 = poly + 1;
    setRGB0(poly, 0, 0, 0);
    setPolyF4(poly);
    setXY4(poly, 0, 0, 0xC0, 0, 0, 0x100, 0xC0, 0x100);
    AddPrim(D_800FA5E8->ot, poly);
    SetGeomOffset(offsetX, offsetY);
    prim = D_801BCAE8;
    D_801BCAE8 = (DR_AREA *)prim + 1;
    SetDrawArea(prim, &rect);
    AddPrim(D_800FA5E8->ot, prim);
    prim = D_801BCAE8;
    offset[1] = rect.y;
    offset[0] = rect.x;
    D_801BCAE8 = (DR_OFFSET *)prim + 1;
    SetDrawOffset(prim, offset);
    AddPrim(D_800FA5E8->ot, prim);
}
#else
INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6EA8);
#endif

#ifdef NON_MATCHING
void func_801A72F0(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A72F0_work *work;
    EffectJoint *joints;
    EffectMesh *mesh;
    u32 *part;
    s16 *stream;
    SVECTOR out;
    s32 parts;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_801A72F0_work));
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk14 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8 = 0;
    work->unkC = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk14 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                MATRIX *mtx = &joints[*stream++].mtx;

                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    gte_func_801A459C(stream);
                    gte_rtps();
                    stream += 3;
                    // The original stores only the second half, for which the SDK has no macro.
                    gte_stsv(&out);
                    work->unk10 = out.vy;
                    if (work->unk10 < work->unk0) {
                        work->unk0 = work->unk10;
                    }
                    if (work->unk10 > work->unk4) {
                        work->unk4 = work->unk10;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_801A72F0_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A72F0);
#endif

void func_801A7514(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A7514_work *work;

    work = func_800B3698(sizeof(func_801A7514_work));
    attach = &arg0->unk060;
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk18 = 320;
    work->unk30.unk1A = 216;
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    *(s32 *)&work->unk30.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0; // the original clears all four bytes at once
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = func_800BB1B4(second->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A7514_work));
}

static s32 func_801A76DC(func_801A76DC_arg0 *arg0) {
    func_801A4DC8_arg2 req;

    req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = -0x80;
    req.unk20 = D_801BCBA8;
    req.unk2C = D_801BD0D0->unkAB10;
    return (func_801A56F8(arg0->unk14, func_801A4DC8, (EffectDrawRequest *)&req) == 0) * 2;
}

static s32 func_801A7798(func_801A7798_arg0 *arg0) {
    func_801A7798_work *work;

    work = func_800B3698(sizeof(func_801A7798_work));
    func_801A61C4(arg0->unk17 << 4, arg0->unk1A, &work->unk78);
    effectMatrixSetRotX(arg0->unk16 << 4, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC.vx;
    work->unk58.t[1] = arg0->unkC.vy;
    work->unk58.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    work->unk0.dispatch = D_801ADFD4;
    work->unk0.flags = 0;
    D_801BCAE8 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801BCAE8);
    func_800B36B8(sizeof(func_801A7798_work));
    if (D_801A8EE4 != 0) {
        return 0;
    }
    if (--arg0->unk14 == 0) {
        return 2;
    }
    arg0->unk16 += arg0->unk18;
    arg0->unk17 += arg0->unk19;
    arg0->unkC.vy += arg0->unkC.pad;
    arg0->unkC.pad += 0x14;
    return 0;
}

static s32 func_801A790C(func_801A790C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, ONE, -1024);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801BCAE8;
    prim->anim = &D_801A9728;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A8EE4 != 0) {
        return 0;
    }
    arg0->unkC.vy += arg0->unk14;
    return (++arg0->unkC.pad > 15) * 2;
}

POLY_F4 *func_801A79D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A7A90(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A79D4(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A79D4(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A79D4(arg1, arg2, arg3, ONE, arg7);
}

s32 func_801A7B44(func_801A7B44_arg0 *arg0) {
    func_801A4DC8_arg2 req;
    u32 frame;
    s32 time;

    if (arg0->unkC < 12) {
        D_801BCBA4 = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 231) {
        D_801BCBA4 = (243 - arg0->unkC) * 2300 / 12;
    } else {
        D_801BCBA4 = 2300;
    }
    frame = arg0->unkC - 55;
    if (frame < 7) {
        if (frame == 0) {
            func_801A0C44(&arg0->unk60, 1, 1);
            func_800B2A00(&D_801BCB08, D_801BD0D0->unk1BBC, sizeof(D_801BD0D0->unk1BBC), 1);
            if (D_801A8EE4 == 0) {
                func_801A21E8();
            }
        }
        func_801A0900(&D_801BCAF4[1], &arg0->unk60);
        if (frame < 5 && D_801A8EE4 == 0) {
            func_801A0CD0(&D_801BCAF4[1], &arg0->unk60);
        }
    }
    frame = arg0->unkC - 64;
    if (frame < 15) {
        SVECTOR pos;

        if (frame == 0) {
            func_801A529C(&D_801B9AE0, arg0->unk168, 0xE0);
        }
        effectMatrixSetRotY(0, &req.unk0);
        func_800C6DEC(D_801BCAF4, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801BCBA8;
        req.unk24 = 0;
        req.unk2C = D_801BD0D0->unkAB10;
        func_801A56F8(arg0->unk168, func_801A4DC8, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 65;
    if (frame < 8) {
        func_801A7B44_work *work = func_800B3698(sizeof(func_801A7B44_work));

        func_800B3960(D_801BCAF4, 0x25, 0, &work->unk78);
        effectMatrixSetRotY(frame << 8, &work->unk58);
        work->unk58.m[1][1] = -work->unk78.vy;
        work->unk58.t[0] = work->unk78.vx;
        work->unk58.t[1] = 0;
        work->unk58.t[2] = work->unk78.vz;
        CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
        SetRotMatrix(&work->unk58);
        SetTransMatrix(&work->unk58);
        work->unk0.dispatch = D_801A98E8;
        work->unk0.flags = 0xF0;
        *(s32 *)&work->unk0.unk08 = 0;
        work->unk0.depth = frame << 9;
        D_801BCAE8 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801BCAE8);
        func_800B36B8(sizeof(func_801A7B44_work));
    }
    frame = arg0->unkC - 72;
    if (frame < 28) {
        if (frame == 0) {
            func_801A0C44(&arg0->unk60, 1, 1);
        }
        func_801A0900(&D_801BCAF4[1], &arg0->unk60);
        if (frame < 26 && D_801A8EE4 == 0) {
            func_801A0CD0(&D_801BCAF4[1], &arg0->unk60);
        }
    }
    time = arg0->unkC;
    frame = time - 85;
    if (frame < 30) {
        s32 depth = 0;

        if (frame == 0) {
            func_801A6DB0_arg1 box;
            s32 *file = (s32 *)((u8 *)&D_801AE264[-6] + D_801AE264[0]);

            func_801A6DB0(file, &box);
            func_801A6DB0(file, &box);
            func_801A6EA8(&arg0->unk58, (func_801A5D84_arg1 *)&box);
        }
        if (frame >= 22) {
            depth = (time - 107) << 9;
        }
        func_801A6A58(&arg0->unk58, 0x800, 0, frame << 9, frame << 5, depth);
        if (frame >= 11) {
            func_801A6A58(&arg0->unk58, -0x400, 0x200, (time - 96) << 9, frame << 5, depth);
        }
    }
    frame = arg0->unkC - 115;
    if (frame < 80) {
        SVECTOR pivot;
        func_801A7B44_target *target;
        BattleEffectSlot *slot;
        s32 angle = (frame << 12) / 80 + 25;
        s32 level;
        s32 i;

        if (frame == 0) {
            for (i = 0; i < arg0->unkE; i++) {
                func_801A7B44_target *part = &arg0->unk10[i];

                func_801A72F0(part->unk0, part->unk14);
                part->unk0->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
            }
            func_801A529C(&D_801AE24C, arg0->unk168, 0x244);
            func_800B2A00(&D_801BCB28, D_801BD0D0->unk153C, sizeof(func_801A790C_arg0), 32);
            func_800B2A00(&D_801BCB18, D_801BD0D0->unk183C, sizeof(func_801A7798_arg0), 32);
            func_800B2A00(&D_801BCAF8, D_801BD0D0->unk0, sizeof(func_801A76DC_arg0), 3);
        }
        if (frame < 4) {
            func_801A790C_arg0 *spray;
            func_801A7798_arg0 *shard;
            s32 turn;

            for (i = 8; i != 0; i--) {
                spray = func_800B2A84(&D_801BCB28, func_801A790C);
                if (spray == NULL) {
                    break;
                }
                spray->unkC.pad = 0;
                turn = rand();
                func_801A6158(turn, (rand() & 0x7FF) | 0x800, &spray->unkC);
                spray->unkC.vx += arg0->unk58.vx;
                spray->unkC.vz += arg0->unk58.vz;
                spray->unkC.vy = arg0->unk58.vy;
                spray->unk14 = -(rand() & 0x7F) - 0x80;
            }
            for (i = 8; i != 0; i--) {
                shard = func_800B2A84(&D_801BCB18, func_801A7798);
                if (shard == NULL) {
                    break;
                }
                shard->unk14 = 0;
                turn = rand();
                func_801A6158(turn, (rand() & 0x7FF) | 0x800, &shard->unkC);
                shard->unkC.vx += arg0->unk58.vx;
                shard->unkC.vz += arg0->unk58.vz;
                shard->unkC.vy = arg0->unk58.vy;
                shard->unkC.pad = -(rand() & 0x7F) - 0x80;
                shard->unk1A = ((rand() << 11) >> 15) + 0x800;
                shard->unk16 = rand();
                shard->unk17 = rand();
                shard->unk18 = rand();
                shard->unk19 = rand();
            }
        }
        pivot.vx = pivot.vz = 0;
        for (i = 0; i < arg0->unkE; i++) {
            target = &arg0->unk10[i];
            slot = target->unk0;
            if (D_801A8EE4 == 0) {
                if (angle < 0x800) {
                    slot->pos.vy = target->unk4.vy - rsin(angle >> 1) * 2;
                } else {
                    u16 height;

                    level = ONE - rsin(angle >> 1);
                    level = level * level >> 12;
                    level = level * level >> 12;
                    height = target->unk4.vy - ONE;
                    slot->pos.vy = height + level * 2;
                }
            }
            slot->mtx.t[1] = slot->pos.vy;
            if (i & 1) {
                target->unkC.vx += 0x100;
            } else {
                target->unkC.vx -= 0x100;
            }
            pivot.vy = (target->unk14[0] + target->unk14[1]) >> 1;
            func_801A7514(slot, &target->unkC, &pivot);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk58.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk58.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801A8EDC;
        req.unk26 = frame << 4;
        req.unk2C = D_801BD0D0->unkAB10;
        frame -= 26;
        if (frame < 100) {
            req.unk28 = frame * frame >> 4;
        } else {
            req.unk28 = 0;
        }
        func_801A56F8(arg0->unk168, func_801A4DC8, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 195;
    if (frame < 40) {
        SVECTOR pivot;
        func_801A7B44_target *target;
        BattleEffectSlot *slot;
        s32 angle = (frame << 12) / 40 + 51;
        s32 drop;
        s32 i;

        if (frame == 0) {
            func_800B2A00(&D_801BCB18, D_801BD0D0->unk183C, sizeof(func_801A7798_arg0), 32);
            func_801A6270();
            func_801A529C(&D_801B68A4, arg0->unk168, 0x258);
            D_801BCAF4[0].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_801BCAF4[1].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        pivot.vx = pivot.vz = 0;
        for (i = 0; i < arg0->unkE; i++) {
            target = &arg0->unk10[i];
            slot = target->unk0;
            drop = angle * 4 - 0x2000;
            slot->pos.vy = target->unk4.vy + drop;
            slot->mtx.t[1] = slot->pos.vy;
            if (i & 1) {
                target->unkC.vx += 0x100;
            } else {
                target->unkC.vx -= 0x100;
            }
            pivot.vy = (target->unk14[0] + target->unk14[1]) >> 1;
            func_801A7514(slot, &target->unkC, &pivot);
        }
        if (D_801A8EE4 == 0) {
            func_801A7798_arg0 *shard;
            s32 turn;
            s32 i;

            for (i = 2; i != 0; i--) {
                shard = func_800B2A84(&D_801BCB18, func_801A7798);
                if (shard == NULL) {
                    break;
                }
                shard->unk14 = 10;
                turn = rand();
                func_801A6158(turn, (rand() & 0x7FF) | 0x800, &shard->unkC);
                shard->unkC.vx += arg0->unk58.vx;
                shard->unkC.vz += arg0->unk58.vz;
                shard->unkC.vy = arg0->unk58.vy - 0x800;
                shard->unkC.pad = (rand() & 0x7F) + 0x100;
                shard->unk1A = ((rand() << 11) >> 15) + 0x800;
                shard->unk16 = rand();
                shard->unk17 = rand();
                shard->unk18 = rand();
                shard->unk19 = rand();
            }
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk58.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk58.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = 0x100;
        req.unk20 = D_801BCBA8;
        req.unk2C = D_801BD0D0->unkAB10;
        func_801A56F8(arg0->unk168, func_801A4DC8, (EffectDrawRequest *)&req);
    } else if (frame == 40) {
        func_801A7B44_target *target;
        s32 i;

        for (i = 0; i < arg0->unkE; i++) {
            target = &arg0->unk10[i];
            target->unk0->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
            target->unk0->pos = target->unk4;
            target->unk0->pos.vy -= 0x1000;
        }
        D_801BCAF4[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_801BCAF4[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        func_801A62A4();
        D_801BCB18.unk0 = D_801BCB18.unk4 = NULL;
    } else if (frame < 49) {
        if (D_801A8EE4 == 0) {
            func_801A7B44_target *target;
            func_801A76DC_arg0 *splash;
            s32 i;

            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk10[i];
                target->unk0->pos.vy += 0x200;
                if (frame == 48) {
                    splash = func_800B2A84(&D_801BCAF8, func_801A76DC);
                    func_800C6DEC(target->unk0, &splash->unkC);
                    splash->unkC.vy = 0;
                    func_801A529C(&D_801BAF68, splash->unk14, 0x1C0);
                }
            }
            if (frame == 46) {
                func_800C4764(D_801A969C, 0, 0x80);
            }
            if (frame == 48) {
                func_800C00D8(D_801BCAF0->anims->parts, D_801BCAF0->anims->unk010);
            }
        }
    }
    frame = arg0->unkC - 227;
    if (frame < 16) {
        D_801BCAE8 = func_801A7A90(frame, 0xF0, 0xF0, 0xF0, 6, 4, 6, D_801BCAE8);
    }
    if (arg0->unkC == 33) {
        D_801BD0C0.unk0 = D_801BD0C0.unk4 = NULL;
    } else if (arg0->unkC == 35) {
        func_801A5E68(0x2C0, D_801BD0D0->unkB1B8[0], 0);
    } else if (arg0->unkC == 54) {
        if (func_801A5F4C() != 0) {
            return 0;
        }
    }
    if (arg0->unkC == 235) {
        func_801A5E68(0x168, D_801BD0D0->unk1F08, 1);
        func_801A5E68(0x169, D_801BD0D0->unk1F08, 1);
        func_801A5E68(0x16A, D_801BD0D0->unk1F08, 0);
    }
    func_801A5EA0();
    if (arg0->unkC == 0) {
        func_800C4764(D_801A9108, 0, 0x80);
    } else if (arg0->unkC == 55) {
        func_800C4764(D_801A91C8, 0, 0x80);
    } else if (arg0->unkC == 115) {
        func_800C4764(D_801A94B0, 0, 0x80);
    }
    if (arg0->unkC < 243) {
        arg0->unkC++;
    } else {
        if (func_801A60C4(2) != 0) {
            return 2;
        }
        arg0->unkC = 0x133;
    }
    return 0;
}

s32 func_801A893C(func_801A893C_arg0 *arg0) {
    s16 bounds[2][3];
    SVECTOR pos;
    func_801A7B44_arg0 *node;
    func_801A7B44_target *target;
    s32 live;
    s32 trails;
    s32 i;

    if (arg0->unkF != 0) {
        D_801BCAE8 = D_801BD0D0->unkB1B8[0];
        D_801BCAEC = D_801BD0D0->unkB1B8[1];
        arg0->unkF = 0;
    } else {
        D_801BCAE8 = D_801BD0D0->unkB1B8[1];
        D_801BCAEC = D_801BD0D0->unkB1B8[2];
        arg0->unkF = 1;
    }
    D_801BCBA4 = 0;
    if (arg0->unkC == 1 && D_801A8EE4 == 0 && arg0->unkE == 0) {
        arg0->unkE = 1;
        func_801A5D58((D_801BD0F4_Struct *)D_801BD0D0->unkA708);
        func_800B2A00(&D_801BCB38, &D_801BD0D0->unkA750, sizeof(func_801A7B44_arg0), 1);
        func_800B2A00(&D_801BD0C0, D_801BD0D0, 0x24, 150);
        node = func_800B2A84(&D_801BCB38, func_801A7B44);
        effectFillWords((s32 *)&node->unkC, 0, 0xED);
        bounds[0][0] = bounds[0][1] = bounds[0][2] = 0x7FFF;
        bounds[1][0] = bounds[1][1] = bounds[1][2] = -0x7FFF;
        node->unkE = D_801BCAF0->anims->unk010;
        for (i = 0; i < node->unkE; i++) {
            target = &node->unk10[i];
            target->unk0 = &D_800EF2D0[D_801BCAF0->anims->parts[i].half[0].unk0];
            target->unk4 = target->unk0->pos;
            target->unkC = D_801BCB88;
            func_800C6DEC(target->unk0, &pos);
            if (pos.vx < bounds[0][0]) {
                bounds[0][0] = pos.vx;
            }
            if (pos.vx > bounds[1][0]) {
                bounds[1][0] = pos.vx;
            }
            if (pos.vy < bounds[0][1]) {
                bounds[0][1] = pos.vy;
            }
            if (pos.vy > bounds[1][1]) {
                bounds[1][1] = pos.vy;
            }
            if (pos.vz < bounds[0][2]) {
                bounds[0][2] = pos.vz;
            }
            if (pos.vz > bounds[1][2]) {
                bounds[1][2] = pos.vz;
            }
            func_801A0DA8(target->unk0);
        }
        node->unk58.vx = D_801BCB9C.vx = (bounds[0][0] + bounds[1][0]) / 2;
        node->unk58.vy = D_801BCB9C.vy = (bounds[0][1] + bounds[1][1]) / 2;
        node->unk58.vz = D_801BCB9C.vz = (bounds[0][2] + bounds[1][2]) / 2;
        D_801BCB94 = D_801BCAF4->pos;
    }
    if (arg0->unkE != 0) {
        func_801A4BA0(&D_800F02C8, &D_801BD0D4);
        live = func_800B2B68(&D_801BCB38);
        func_800B2B68(&D_801BD0C0);
        func_800B2B68(&D_801BCB28);
        func_800B2B68(&D_801BCB18);
        func_800B2B68(&D_801BCB08);
        trails = func_800B2B68(&D_801BCAF8);
    }
    func_800C6DB4(D_801BCBA4, 0);
    if (D_801A8EE4 != 0) {
        return 0;
    }
    if (arg0->unkE != 0 && live == 0 && trails == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A8DE4(EffectAnimSet *arg0) {
    func_801A893C_arg0 *task;

    func_800BB084(&D_801BD0F8);
    D_801BD0D0 = &D_801BD0F8;
    D_801BCAF0 = arg0;
    D_801BCAF4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801BCB48, &D_801BCB58, sizeof(D_801BCB58), 1);
    task = func_800B2A84(&D_801BCB48, func_801A893C);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    func_800C3BE0(D_801A8EE8);
    return &D_801BCB48;
}
