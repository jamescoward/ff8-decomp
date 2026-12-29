/**
 * @file effect_251_4158.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_251_4158.h"
#include "effect/lib/func_801A0370.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object15.h"
#include "effect/effect_251.h"
#include "effect/effect_251_3BEC.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/func_801A2ABC.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A5B28_vec;

typedef struct {
    /** 0x0 */ func_801A5B28_vec unk0;
    /** 0x6 */ func_801A5B28_vec unk6;
} func_801A5B28_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A4D80_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A4D80_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A4D80_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A4D80_colour *colour;
    func_801A4D80_depth *depth;
    func_801A4D80_anim *anim;
} func_801A4D80_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A4D80_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A4D80_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A4D80_depthKey *depth;
    func_801A4D80_animKey *anim;
} func_801A4D80_table;

static s32 *func_801A4B74(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A4B0C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A4B0C_arg1;

static void func_801A4B0C(s32 arg0, func_801A4B0C_arg1 *arg1, s32 *arg2);

#define FUNC_801A4AA4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A4AA4_arg1;

static void func_801A4AA4(s32 arg0, func_801A4AA4_arg1 *arg1, s16 *arg2);

void func_801A53C0(void);

static void func_801A53A0(void);

void func_801A5420(s32 arg0);

extern D_801B6D20_Struct *D_801B6D20;

void func_801A5528(void);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[(0x158 - 0x14) / 4];
} func_801A595C_arg0; /* 0x158 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC; // its pad counts the frames
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ u8 pad17[0x1];
} func_801A5A18_arg0; /* 0x18 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ SVECTOR unk28;
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ SVECTOR unk38;
    /** 0x040 */ SVECTOR unk40;
    /** 0x048 */ SVECTOR unk48;
    /** 0x050 */ s32 unk50[(0x218 - 0x50) / 4];
    /** 0x218 */ s32 unk218[(0x5EC - 0x218) / 4];
} func_801A603C_arg0; /* 0x5EC */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A6D88_arg0; /* 0x10 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ char *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x34 */ SVECTOR *unk34;
} func_801A4410_arg2; /* 0x38 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A5C20_work; /* 0x5C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A5E0C_work; /* 0x18 */

extern char D_801A7268[];
extern char D_801A7270[];
extern u8 D_801A7278[];
extern u8 D_801A7404[];
extern u8 D_801A74C4[];
extern u8 D_801A7550[];
extern BattleSpriteAnim D_801A76F0;
extern EffectPoseModel D_801A7850;
extern EffectPoseModel D_801A9AEC;
extern EffectPoseModel D_801AB3C4;
extern EffectPoseModel D_801ABF34;
extern EffectPoseModel D_801AC3F4;
extern EffectPoseModel D_801AD2C4;
typedef struct {
    /** 0x0 */ s32 unk0[2];
} D_801AE3E4_Struct;

extern s32 D_801AE3DC[];
extern D_801AE3E4_Struct D_801AE3E4;
extern EffectAnimSet *D_801B2728;
extern BattleEffectSlot *D_801B272C;
extern BattleEffectSlot *D_801B2730;
extern func_800B2A84_List D_801B2734;
extern func_800B2A84_List D_801B2744;
extern func_800B2A84_List D_801B2764;
extern func_800B2A84_List D_801B2774;
extern func_800B2A84_List D_801B2784;
extern func_801A6D88_arg0 D_801B2794;
extern s32 D_801B27D0;
extern char D_801B27D4[];
extern func_800B2A84_List D_801B2CEC;
extern MATRIX D_801B6D00;
extern D_801B6CFC_Struct D_801B6D24;

static void func_801A4410(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
static s32 func_801A595C(func_801A595C_arg0 *arg0);
void func_801A53E0(D_801B6D20_Struct *arg0);
void func_801A54F0(s16 arg0, u8 *arg1, s16 arg2);
s32 func_801A55D4(void);

void func_801A5C20(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2);
void func_801A5E0C(BattleEffectSlot *arg0, s16 *arg1);

void func_801A4158(MATRIX *arg0, MATRIX *arg1) {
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

void func_801A427C(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A430C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_801A4410(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A4410_arg2 *req = (func_801A4410_arg2 *)arg2;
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
        func_801A430C((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk34);
        prim->unk4 = (u32 *)req->unk34;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A427C((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_801B6D00);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] = scale.vx;
        m.t[1] = scale.vy;
        m.t[2] = scale.vz;
        if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_8000)) {
            MulMatrix2(&D_801B6D00, &m);
        }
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
    prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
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
        prim->unk2C.h = 0x100;
        prim->unk2C.w = 0x40;
        prim->unk20 = req->unk26 & 0x3F;
        break;
    case 'A':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 0x80;
        prim->unk2C.w = 0x100;
        prim->unk22 = req->unk26 & 0x7F;
    case 'B':
        func_801A3DFC(prim, req->unk2A, req->unk2C, req->unk2E, req->unk30);
        break;
    }
    if (req->unk28 != 0) {
        prim->unkC = req->unk28;
        *(u32 *)&prim->unk8 = 0;
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801B2724 = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801B2724);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_801A4924(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801A4AA4(s32 arg0, func_801A4AA4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A4AA4_END) {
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

static void func_801A4B0C(s32 arg0, func_801A4B0C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A4B0C_END) {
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

static s32 *func_801A4B74(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801A7274 != 0) {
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
        func_801A4B0C(arg4, (func_801A4B0C_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A4B0C(arg4, (func_801A4B0C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A4B0C(arg4, (func_801A4B0C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A4D80(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A4D80_table depthTab;
    func_801A4D80_table animTab;
    u8 *entry;
    func_801A4D80_slot slot;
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
        slot.word = func_801A4B74(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A4B74(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A4B74(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801A7274 != 0) {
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
            func_801A4AA4(arg0[1], (func_801A4AA4_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A4AA4(arg0[1], (func_801A4AA4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A4AA4(arg0[1], (func_801A4AA4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801A7274 == 0) {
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
                if (depthKey == FUNC_801A4AA4_END) {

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
            if (D_801A7274 == 0) {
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
                if (animKey == FUNC_801A4AA4_END) {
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
    if (D_801A7274 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_801A53A0(void) {
    func_800C5338(0x1);
}

void func_801A53C0(void) {
    func_800C5338(0);
}

void func_801A53E0(D_801B6D20_Struct *arg0) {
    D_801B6D20 = arg0;
    D_801B6D20->unk0 = 0;
    D_801B6D20->unk1 = 0;
    D_801B6D20->unk3 = D_801B6D20->unk4 = 0;
    D_801B6D20->unk2 = 1;
    D_801A7274 = 0;
}

void func_801A5420(s32 arg0) {
    D_801B6D20_Entry *entry = &D_801B6D20->unk8[D_801B6D20->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B6D20->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B6D20->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B6D20->unk2);
        D_801B6D20->unk1 = entry->unk0 - 3;
    } else {
        D_801B6D20->unk1 = 0;
    }
    D_801B6D20->unk4++;
    D_801B6D20->unk0 = 0;
}

void func_801A54F0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B6D20_Struct *queue = D_801B6D20;
    D_801B6D20_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5528(void) {
    D_801B6D20_Entry *entry;

    if (D_801B6D20->unk0 == 0) {
        if (D_801B6D20->unk4 < D_801B6D20->unk3) {
            entry = &D_801B6D20->unk8[D_801B6D20->unk4];
            if (D_801B6D20->unk1 != 0) {
                D_801B6D20->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5420);
                D_801B6D20->unk0 = 1;
            }
        } else if (D_801B6D20->unk1 != 0) {
            D_801B6D20->unk1--;
        }
    }
}

s32 func_801A55D4(void) {
    if (D_801B6D20->unk3 != D_801B6D20->unk4 || D_801B6D20->unk0 != 0 || D_801B6D20->unk2 == 0 || D_801B6D20->unk1 != 0) {
        func_801A5528();
        func_801A53A0();
        D_801A7274 = 1;
        return 1;
    }
    func_801A53C0();
    D_801A7274 = 0;
    D_801B6D20->unk3 = D_801B6D20->unk4 = 0;
    D_801B6D20->unk2 = 1;
    return 0;
}

s32 func_801A568C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B6D20->unk4 && D_801B6D20->unk2 != 0 && D_801B6D20->unk1 == 0) || arg0 + 1 < D_801B6D20->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5528();
    }
    if (passed != 0) {
        func_801A53C0();
    } else {
        func_801A53A0();
    }
    D_801A7274 = passed == 0;
    return passed;
}

s32 func_801A574C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B6D20->unk4 && D_801B6D20->unk2 != 0 && D_801B6D20->unk1 == 0) || arg0 + 1 < D_801B6D20->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5528();
    }
    return passed;
}

void func_801A57E0(s32 arg0, s32 arg1, SVECTOR *arg2) {
    arg2->vx = (rsin(arg0) * arg1) >> 12;
    arg2->vz = (-rcos(arg0) * arg1) >> 12;
}

void func_801A584C(s16 arg0, s16 arg1, MATRIX *arg2) {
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

void func_801A58F8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A592C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

static s32 func_801A595C(func_801A595C_arg0 *arg0) {
    func_801A4410_arg2 req;

    req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = -0x80;
    req.unk20 = D_801B27D4;
    req.unk34 = D_801B6CFC->unkA880;
    return (func_801A4D80(arg0->unk14, func_801A4410, (EffectDrawRequest *)&req) == 0) * 2;
}

static s32 func_801A5A18(func_801A5A18_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4(&arg0->unkC, ONE, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A76F0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    head = D_801B2724;
    D_801B2724 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A7274 != 0) {
        return 0;
    }
    if (++arg0->unkC.pad >= 13) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk15;
    arg0->unkC.vz += arg0->unk16;
    return 0;
}

void func_801A5B28(func_801A5B28_arg0 *arg0, func_801A5B28_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

#ifdef NON_MATCHING
void func_801A5C20(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_801A5C20_work *work = func_800B3698(sizeof(func_801A5C20_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->ot - 64, 4, D_800FA5F0);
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
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk30.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_801A5C20_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5C20);
#endif

#ifdef NON_MATCHING
void func_801A5E0C(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A5E0C_work *work;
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

    arg0->mtx.t[1] = 0;
    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    arg0->mtx.t[1] = arg0->pos.vy;
    work = func_800B3698(sizeof(func_801A5E0C_work));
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
    func_800B36B8(sizeof(func_801A5E0C_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5E0C);
#endif

static s32 func_801A603C(func_801A603C_arg0 *arg0) {
    func_801A4410_arg2 req;
    SVECTOR pos;
    s16 range[2];
    SVECTOR rot;
    SVECTOR center;
    u32 phase;
    s32 angle;
    s32 i;

    if (arg0->unkC < 0x71) {
        func_800B3960(D_801B272C, 0, 0, &pos);
        arg0->unk48 = pos;
    } else {
        func_800B3960(D_801B272C, 0, 0, &pos);
        pos.vx = arg0->unk48.vx;
        pos.vz = arg0->unk48.vz;
    }
    if (arg0->unkC < 12) {
        D_801B27D0 = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 0xD0) {
        D_801B27D0 = (0xDC - arg0->unkC) * 2300 / 12;
    } else {
        D_801B27D0 = 2300;
    }
    phase = arg0->unkC - 0x37;
    if (phase < 7) {
        if (phase == 0) {
            func_800B2A00(&D_801B2744, D_801B6CFC->unk0.unk0_1.unk1700, 0x34C, 1);
            func_800B2A00(&D_801B2734, D_801B6CFC->unk0.unk0_1.unk0, sizeof(func_801A595C_arg0), 16);
            func_800B2A00(&D_801B2764, D_801B6CFC->unk0.unk0_1.unk1580, sizeof(func_801A5A18_arg0), 16);
            if (D_801A7274 == 0) {
                func_801A1460();
            }
        }
    }
    phase = arg0->unkC - 0x49;
    if (phase < 20) {
        if (phase == 0) {
            func_801A4924(&D_801A9AEC, arg0->unk50, 0x1C8);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B27D4;
        req.unk24 = 0;
        req.unk34 = D_801B6CFC->unkA880;
        if (phase >= 11) {
            req.unk28 = (phase - 10) * ONE / 10;
        } else {
            req.unk28 = 0;
        }
        func_801A4D80(arg0->unk50, func_801A4410, (EffectDrawRequest *)&req);
    }
    phase = arg0->unkC - 0x53;
    if (phase < 95) {
        if (phase == 0) {
            func_801A4924((EffectPoseModel *)D_801AE3DC, arg0->unk218, 0x24C);
        }
        if (phase < 0x53 && phase % 6 == 0 && D_801A7274 == 0) {
            func_801A595C_arg0 *blast;

            blast = func_800B2A84(&D_801B2734, func_801A595C);
            if (blast != NULL) {
                func_801A4924(&D_801ABF34, blast->unk14, 0xC0);
                blast->unkC.vx = pos.vx;
                blast->unkC.vy = pos.vy - 0x100;
                blast->unkC.vz = pos.vz;
            }
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801A7268;
        req.unk2E = req.unk30 = ONE;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk34 = D_801B6CFC->unkA880;
        if (phase >= 0x50) {
            req.unk2E = rsin((phase - 0x50) * (ONE / 4) / 15) * 2 + ONE;
        }
        req.unk26 = phase * 32;
        req.unk2A = phase * 64;
        req.unk2C = 0x100;
        if (arg0->unkC >= 0x8D) {
            s32 level;

            level = arg0->unkC - 0x8D;
            level = level * ONE / 27;
            if (level > ONE) {
                level = ONE;
            }
            req.unk30 = level + ONE;
            if (arg0->unkC < 0xA8) {
                level = ONE - rcos(level >> 2);
                level = ONE - rcos(level >> 2);
                D_801B272C->pos.vy = arg0->unk10.vy - level;
                D_801B2730->pos.vy = arg0->unk18.vy - level;
            }
        }
        func_801A4D80(arg0->unk218, func_801A4410, (EffectDrawRequest *)&req);
    }
    phase = arg0->unkC - 0x53;
    if (phase < 31) {
        s32 weight;

        weight = phase * ONE / 31 + 0x42;
        weight = rsin(weight / 4);
        LoadAverageShort12(&arg0->unk10, &arg0->unk30, ONE - weight, weight, &D_801B272C->pos);
    }
    phase = arg0->unkC - 0x72;
    if (phase < 25) {
        if (phase == 0) {
            func_801A4924(&D_801AD2C4, arg0->unk50, 0x1A0);
            arg0->unk38 = pos;
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk38.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk38.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801A7270;
        req.unk26 = phase * 32;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk34 = D_801B6CFC->unkA880;
        func_801A4D80(arg0->unk50, func_801A4410, (EffectDrawRequest *)&req);
    }
    phase = arg0->unkC - 0xA3;
    if (phase < 14) {
        if (phase == 0) {
            func_801A4924(&D_801AC3F4, arg0->unk50, 0x144);
            func_800C6DEC(D_801B2730, &arg0->unk30);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk30.vx;
        req.unk0.t[1] = -ONE;
        req.unk0.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B27D4;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk34 = D_801B6CFC->unkA880;
        func_801A4D80(arg0->unk50, func_801A4410, (EffectDrawRequest *)&req);
        if (D_801A7274 == 0) {
            D_801B2730->pos.vx += arg0->unk40.vx;
            D_801B2730->pos.vz += arg0->unk40.vz;
            if (phase == 13) {
                D_801B2730->flags |= 4;
            }
        }
    }
    phase = arg0->unkC - 0xC8;
    if (phase < 20) {
        if (phase == 0) {
            func_801A4924(&D_801A7850, arg0->unk218, 0x208);
            if (D_801A7274 == 0) {
                func_800C2AB0(D_801B2730, 5);
            }
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk18.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk18.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801B27D4;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk34 = D_801B6CFC->unkA880;
        func_801A4D80(arg0->unk218, func_801A4410, (EffectDrawRequest *)&req);
    }
    phase = arg0->unkC - 0x72;
    if (phase < 4) {
        func_801A3CA8(phase, 0xFF, 0xFF, 0xFF, 0, 1, 3);
    }
    phase = arg0->unkC - 0xA3;
    if (phase < 4) {
        func_801A3CA8(phase, 0xFF, 0xFF, 0xFF, 0, 1, 3);
    }
    phase = arg0->unkC - 0xC0;
    if (phase < 8) {
        if (phase == 0) {
            D_801B2730->pos.vx = arg0->unk18.vx;
            D_801B2730->pos.vz = arg0->unk18.vz;
        }
        if (D_801A7274 == 0) {
            s32 level;

            level = ONE - rcos((phase << 7) | 0x40);
            level = ONE - rcos(level >> 2);
            D_801B2730->pos.vy = level - ONE;
            if (phase == 7) {
                D_801B2730->pos = arg0->unk18;
            }
        }
    }
    if (phase < 0x1B) {
        func_801A5E0C(D_801B2730, range);
        center.vx = center.vz = 0;
        rot.vx = 0x800;
        rot.vy = rot.vz = 0;
        center.vy = (range[0] + range[1]) >> 1;
        func_801A5C20(D_801B2730, &rot, &center);
        D_801B2730->flags |= 4;
    } else if (phase == 0x1B) {
        if (D_801A7274 == 0) {
            func_800BFE1C(D_801B2728->anims->parts);
        }
        D_801B2730->flags &= ~4;
    }
    if (arg0->unkC == 0x21) {
        D_801B2CEC.unk4 = 0;
        D_801B2CEC.unk0 = 0;
    } else if (arg0->unkC == 0x23) {
        func_801A54F0(0x2C9, D_801B6CFC->unkB300[0], 0);
    } else if (arg0->unkC == 0x36) {
        if (func_801A55D4() != 0) {
            return 0;
        }
    }
    func_801A5528();
    if (arg0->unkC == 0) {
        func_800C4764(D_801A7404, 0, 0x80);
    } else if (arg0->unkC == 0x44) {
        func_800C4764(D_801A7550, 0, 0x80);
    } else if (arg0->unkC == 0xC7) {
        func_800C4764(D_801A74C4, 0, 0x80);
    }
    phase = arg0->unkC - 0x72;
    if (phase < 54) {
        s32 level;

        level = phase % 5;
        if (level == 0) {
            func_801A595C_arg0 *blast;

            blast = func_800B2A84(&D_801B2734, func_801A595C);
            if (blast != NULL) {
                func_801A4924(&D_801AB3C4, blast->unk14, 0x144);
                func_800C6DEC(D_801B2730, &blast->unkC);
                func_800C2AB0(D_801B2730, 5);
            }
        }
        if (arg0->unkC < 0x8D) {
            level = level * ONE / 9;
            level = rsin(level / 2);
            LoadAverageShort12(&arg0->unk30, &arg0->unk28, ONE - level, level, &D_801B272C->pos);
        }
    }
    phase = arg0->unkC - 0xA8;
    if (phase < 14) {
        s32 weight;

        weight = (u32)((arg0->unkC - 0xA7) * ONE) / 14;
        if (phase == 0) {
            arg0->unk38 = D_801B272C->pos;
        }
        LoadAverageShort12(&arg0->unk38, &arg0->unk10, ONE - weight, weight, &D_801B272C->pos);
        if (phase == 13) {
            // The match needs the loop to count down. The original never sets the angle it starts from.
            for (i = 16; i != 0; i--) {
                func_801A5A18_arg0 *spark;
                s32 speed;
                s32 x;
                s32 z;

                spark = func_800B2A84(&D_801B2764, func_801A5A18);
                if (spark == NULL) {
                    break;
                }
                speed = rand() + 0x4000;
                x = rsin(angle) * speed >> 15;
                z = rcos(angle) * speed >> 15;
                spark->unkC.vx = arg0->unk10.vx + x / 8;
                spark->unk14 = x >> 4;
                spark->unkC.vz = arg0->unk10.vz + z / 8;
                spark->unk16 = z >> 4;
                spark->unkC.vy = 0;
                spark->unk15 = -(rand() & 7) - 8;
                spark->unkC.pad = 0;
                angle += 0x100;
            }
        }
    }
    if (arg0->unkC >= 0xDC) {
        D_801B272C->pos = arg0->unk10;
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A6D88(func_801A6D88_arg0 *arg0) {
    func_801A603C_arg0 *task;
    D_801AE3E4_Struct *offsets;
    s32 *model;
    s32 running;
    s32 deltaX;
    s32 deltaZ;
    s32 distance;
    s32 range;
    s32 reach;

    if (arg0->unkF != 0) {
        D_801B2724 = D_801B6CFC->unkB300[0];
        arg0->unkF = 0;
    } else {
        D_801B2724 = D_801B6CFC->unkB300[1];
        arg0->unkF = 1;
    }
    D_801B27D0 = 0;
    if (arg0->unkC == 1 && D_801A7274 == 0) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_801A53E0(&D_801B6CFC->unkA24C);
            func_800B2A00(&D_801B2774, D_801B6CFC->unkA294, sizeof(func_801A603C_arg0), 1);
            func_800B2A00(&D_801B2CEC, D_801B6CFC, 0x24, 150);
            task = func_800B2A84(&D_801B2774, func_801A603C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A603C_arg0) - sizeof(func_800B2A84_Node)) / 4);
            func_801A0020(D_801B2730);
            task->unk10 = D_801B272C->pos;
            task->unk18 = D_801B2730->pos;
            D_801B2730->pos.vy = 0;
            func_800C6DEC(D_801B2730, &task->unk20);
            deltaX = D_801B272C->pos.vx - task->unk20.vx;
            deltaZ = D_801B272C->pos.vz - task->unk20.vz;
            distance = SquareRoot0(deltaX * deltaX + deltaZ * deltaZ);
            range = D_801B2730->unk026;
            range += D_801B272C->unk026;
            range += range / 2;
            task->unk28.vx = task->unk20.vx + deltaX * range / distance;
            task->unk28.vy = 0;
            task->unk28.vz = task->unk20.vz + deltaZ * range / distance;
            reach = D_801B2730->unk026;
            reach += D_801B272C->unk026;
            task->unk30.vx = task->unk20.vx + deltaX * reach / distance;
            task->unk30.vy = 0;
            task->unk30.vz = task->unk20.vz + deltaZ * reach / distance;
            task->unk40.vx = -(deltaX << 9) / distance;
            task->unk40.vz = -(deltaZ << 9) / distance;
            offsets = &D_801AE3E4;
            model = (s32 *)offsets - 2;
            func_801A3D78((EffectVertexAnim *)((u8 *)model + offsets->unk0[0]));
            func_801A3D78((EffectVertexAnim *)((u8 *)model + model[3]));
        }
    }
    if (arg0->unkE != 0) {
        func_801A4158(&D_800F02C8, &D_801B6D00);
        running = func_800B2B68(&D_801B2774);
        func_800B2B68(&D_801B2CEC);
        func_800B2B68(&D_801B2764);
        func_800B2B68(&D_801B2744);
        func_800B2B68(&D_801B2734);
    }
    func_800C6DB4(D_801B27D0, 0);
    if (D_801A7274 != 0) {
        return 0;
    }
    if (arg0->unkE != 0 && running == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A716C(EffectAnimSet *arg0) {
    func_801A6D88_arg0 *task;

    func_800BB084(&D_801B6D24);
    D_801B6CFC = &D_801B6D24;
    D_801B2728 = arg0;
    D_801B272C = &D_800EF2D0[arg0->slot];
    D_801B2730 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801B2784, &D_801B2794, sizeof(D_801B2794), 1);
    task = func_800B2A84(&D_801B2784, func_801A6D88);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    func_800C3BE0(D_801A7278);
    return &D_801B2784;
}
