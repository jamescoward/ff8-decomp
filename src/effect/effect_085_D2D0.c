/**
 * @file effect_085_D2D0.c
 * @brief The End
 */
#include "common.h"
#include "effect/effect_085_D2D0.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_085_C130.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object14.h"
#include "effect/effect_085.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/tint.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle.h"
#include "effect/effect_085_1F10.h"
#include "effect/effect_085_7010.h"
#include "snd_init.h"

s32 func_801B30F0(EffectEntity *entity);

void func_801B0CDC(EffectEntity *entity);

static s32 func_801AF3C8(EffectEntity *entity);
static EffectEntity *func_801AE3B0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

void func_801AEFB0(void);

static void func_801AED50(s32 arg0);

void func_801B2524(EffectEntity *arg0);

void func_801B0C44(s16 arg0, s16 arg1);

s32 func_801AE428(func_801A745C_arg0 *arg0);

void func_801B102C(EffectEntity *entity);

void func_801B0FEC(EffectEntity *entity);

void func_801B0FA8(EffectEntity *entity);

static void func_801B0F64(EffectEntity *entity);

void func_801B0F08(EffectEntity *entity);

void func_801B0EAC(EffectEntity *entity);

static void func_801B0E68(EffectEntity *entity);

void func_801B0E0C(EffectEntity *entity);

void func_801B0DAC(EffectEntity *entity);

void func_801B0D74(EffectEntity *entity);

void func_801B0130(void);

struct func_801B0160_arg0 {
    /** 0x00 */ u16 *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
};

static void func_801B27DC(EffectEntity *arg0, s16 arg1);

extern EffectPoseModel D_801E9658;

extern EffectPoseTables D_801E8B1C;

extern func_801B0160_arg0 D_801E2A38;

extern func_801B0160_arg0 D_801E29F0;

extern func_801B0160_arg0 D_801E29A8;

extern func_801B0160_arg0 D_801E2960;

// The 0x40-byte task of func_801A2578 keeps a tint script pointer and an s16 at 0x34 and 0x38, where EffectEntity has vectors.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801B2CE4_task;

extern EffectTintStep D_801E2A80[];

void func_801B0160(func_801B0160_arg0 *arg0, SVECTOR *arg1, s16 arg2);

void func_801B0158(void);

s32 func_801B06B0(D_801E295C_unk0 *arg0, s16 *arg1);

void func_801AF9E4(void);

static s32 func_801B05B8(D_801E295C_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_801B0740_arg0;

void func_801B051C(D_801E295C_unk0 *arg0, s16 *arg1);

#define FUNC_801B05B8_END 0x7FFF

#define FUNC_801B051C_VALUE_7FFE 0x7FFE

void func_801B3840(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

/**
 * The 0x2DC-byte task that func_801AE3B0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to 0x2C4 it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x50 - 0x2A];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ SVECTOR unk68;
    /** 0x70 */ u8 pad70[0x74 - 0x70];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x8A - 0x84];
    /** 0x8A */ s16 unk8A;
    /** 0x8C */ u8 pad8C[0x94 - 0x8C];
    /** 0x94 */ s32 unk94[140];
    /** 0x2C4 */ s16 unk2C4;
    /** 0x2C6 */ s16 unk2C6;
    /** 0x2C8 */ u8 pad2C8[0x2CC - 0x2C8];
    /** 0x2CC */ s16 unk2CC;
    /** 0x2CE */ s16 unk2CE;
    /** 0x2D0 */ s16 unk2D0;
    /** 0x2D2 */ u8 pad2D2[0x2D4 - 0x2D2];
    /** 0x2D4 */ s16 unk2D4;
    /** 0x2D6 */ s16 unk2D6;
    /** 0x2D8 */ s16 unk2D8;
    /** 0x2DA */ s16 unk2DA;
} func_801AE684_arg0;

static s32 func_801ADD90(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AD4F4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

void func_801B09B4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801ADD90_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801ADD90_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801ADD90_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801ADD90_colour *colour;
    func_801ADD90_depth *depth;
    func_801ADD90_anim *anim;
} func_801ADD90_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADD90_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801ADD90_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801ADD90_depthKey *depth;
    func_801ADD90_animKey *anim;
} func_801ADD90_table;

static s32 *func_801ADB84(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801ADB1C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADB1C_arg1;

static void func_801ADB1C(s32 arg0, func_801ADB1C_arg1 *arg1, s32 *arg2);

#define FUNC_801ADAB4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ADAB4_arg1;

static void func_801ADAB4(s32 arg0, func_801ADAB4_arg1 *arg1, s16 *arg2);

s32 func_801AFC14(void);

s32 func_801AEF5C(void);

static s32 func_801B356C(EffectEntity *entity);

void func_801B2484(EffectEntity *entity);

void func_801B234C(EffectEntity *entity);

void func_801AEC9C(EffectEntity *entity);

void func_801AEAE8(EffectEntity *entity);

void func_801AEA28(EffectEntity *entity);

void func_801AE9E0(EffectEntity *entity);

void func_801B1664(EffectEntity *entity);

void func_801B1600(EffectEntity *entity);

void func_801B15BC(EffectEntity *entity);

void func_801B1564(EffectEntity *entity);

void func_801B153C(EffectEntity *entity);

void func_801B1484(EffectEntity *entity);

void func_801B1428(EffectEntity *entity);

void func_801B13D8(EffectEntity *entity);

void func_801B136C(EffectEntity *entity);

void func_801B1344(EffectEntity *entity);

void func_801B128C(EffectEntity *entity);

static void func_801B1230(EffectEntity *entity);

void func_801B11E4(EffectEntity *entity);

void func_801B115C(EffectEntity *entity);

void func_801B1100(EffectEntity *entity);

void func_801B2728(EffectEntity *entity);

void func_801B26D0(EffectEntity *entity);

void func_801B267C(EffectEntity *entity);

static void func_801B2628(EffectEntity *entity);

void func_801B3564(EffectEntity *entity);

void func_801B353C(EffectEntity *entity);

void func_801B34FC(EffectEntity *entity);

void func_801B3420(EffectEntity *entity);

void func_801B33A8(EffectEntity *entity);

void func_801B2A0C(EffectEntity *entity);

void func_801B29B0(EffectEntity *entity);

void func_801B2960(EffectEntity *entity);

void func_801B2910(EffectEntity *entity);

void func_801B28E4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B1D54(EffectEntity *entity);

void func_801B1C38(EffectEntity *entity);

void func_801B1C0C(EffectEntity *entity);

void func_801B090C(EffectEntity *entity);

void func_801B08C4(EffectEntity *entity);

static void func_801B0868(EffectEntity *entity);

void func_801AF6FC(EffectEntity *entity);

void func_801AF658(EffectEntity *entity);

void func_801AF468(EffectEntity *entity);

void func_801AF3C0(EffectEntity *entity);

void func_801AF31C(EffectEntity *entity);

void func_801AF0E4(EffectEntity *entity);

void func_801AE938(EffectEntity *entity);

void func_801AE8D4(EffectEntity *entity);

void func_801AE85C(EffectEntity *entity);

void func_801AE7B4(EffectEntity *entity);

void func_801AE758(EffectEntity *entity);

void func_801AE6E8(EffectEntity *entity);

void func_801AD2D0(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rz;
    MATRIX ry;
    MATRIX rx;
    MATRIX zy;

    effectMatrixSetRotZ(arg0->vz, &rz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&rz, &ry, &zy);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&zy, &rx, arg1);
}

void func_801AD360(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801AD3F0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AD4F4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A569C_arg0 *prim;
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
    prim = func_800B3698(sizeof(func_801A569C_arg0));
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
        func_801AD3F0((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_801AD2D0((SVECTOR *)arg1->rot, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801AD360((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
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
        prim->unk14 = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk14 = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk14 |= EFFECT_EMIT_OPAQUE | EFFECT_EMIT_G_OPAQUE;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (req->unk56 == 0 && arg1->mesh == 2) {
        prim->unk10 = req->unk58 - 0x100;
    } else {
        prim->unk10 = req->unk58;
    }
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    D_800FA5F0 = (s32)func_801A569C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A569C_arg0));
}

static void func_801AD934(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801ADAB4(s32 arg0, func_801ADAB4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADAB4_END) {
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

static void func_801ADB1C(s32 arg0, func_801ADB1C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADB1C_END) {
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

static s32 *func_801ADB84(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E2B34 != 0) {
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
        func_801ADB1C(arg4, (func_801ADB1C_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801ADB1C(arg4, (func_801ADB1C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801ADB1C(arg4, (func_801ADB1C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801ADD90(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801ADD90_table depthTab;
    func_801ADD90_table animTab;
    u8 *entry;
    func_801ADD90_slot slot;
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
        slot.word = func_801ADB84(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801ADB84(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801ADB84(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E2B34 != 0) {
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
            func_801ADAB4(arg0[1], (func_801ADAB4_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801ADAB4(arg0[1], (func_801ADAB4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801ADAB4(arg0[1], (func_801ADAB4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E2B34 == 0) {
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
                if (depthKey == FUNC_801ADAB4_END) {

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
            if (D_801E2B34 == 0) {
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
                if (animKey == FUNC_801ADAB4_END) {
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
    if (D_801E2B34 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static EffectEntity *func_801AE3B0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AE684_arg0 *task;

    task = effectSpawnTask(&D_801E8A00, arg1, sizeof(func_801AE684_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_801AE428(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E3BB0;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801ADD90(arg0->unk94, func_801AD4F4, (EffectDrawRequest *)&req);
}

void func_801AE558(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E3BB0;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801ADD90(arg0->unk94, func_801AD4F4, (EffectDrawRequest *)&req);
}

void func_801AE684(EffectEntity *entity) {
    func_801AE684_arg0 *task = (func_801AE684_arg0 *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801E3BB0;
    func_801ADD90(task->unk94, func_801AD4F4, (EffectDrawRequest *)&req);
}

void func_801AE6E8(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (entity->unk024 >= 5) {
        func_801AD934(task->unk74, task->unk94, task->unk78);
        // The match needs the stores in this order.
        task->unk50.vz = 0x1000;
        task->unk50.vy = 0x1000;
        task->unk50.vx = 0x1000;
        func_801AE428(task);
        task->unk29++;
    }
}

void func_801AE758(EffectEntity *entity) {
    // The drawer reads the same task as a different struct: from 0x30 on, its fields don't fit EffectEntity's.
    if (func_801A0344(3) != 0 || func_801AE428((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE7B4(EffectEntity *entity) {
}

static s32 func_801AE7BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE6E8, func_801AE758, func_801AE7B4 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AE85C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_801AD934(task->unk74, task->unk94, task->unk78);
    task->unk50.vz = ONE;
    task->unk50.vy = ONE;
    task->unk50.vx = ONE;
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0;
    task->unk88 = 0x400;
    func_801AE428(task);
    func_801A71A4();
    task->unk29++;
}

void func_801AE8D4(EffectEntity *entity) {
    if (func_801A0344(6) == 0) {
        func_801A71A4();
        if (func_801AE428((func_801A745C_arg0 *)entity) != 0) {
            return;
        }
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE938(EffectEntity *entity) {
}

static s32 func_801AE940(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE85C, func_801AE8D4, func_801AE938 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AE9E0(EffectEntity *entity) {
    func_801AE684_arg0 *task = (func_801AE684_arg0 *)entity;
    s32 under;

    if (task->unk8A == 0) {
        under = task->unk24 < 8;
    } else {
        under = task->unk24 < 14;
    }
    if (!under) {
        task->unk29++;
    }
}

void func_801AEA28(EffectEntity *entity) {
    func_801AE684_arg0 *task = (func_801AE684_arg0 *)entity;

    func_801AD934(task->unk74, task->unk94, task->unk78);
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    if (task->unk8A == 0) {
        task->unk2CC = -0xB00;
        task->unk2CE = -0xC00;
        task->unk2D8 = 0xE0;
        task->unk2D0 = 0;
        task->unk2D6 = 0;
        task->unk2DA = -0x500;
    } else {
        task->unk2CC = -0xB00;
        task->unk2CE = -0xC00;
        task->unk2D6 = 0x800;
        task->unk2D8 = 0x120;
        task->unk2D0 = 0;
        task->unk2DA = -0x5C0;
    }
    task->unk2C6 = 0xC00;
    task->unk2D4 = 0;
    task->unk2C4 = 0x280;
    task->unk29++;
}

void func_801AEAE8(EffectEntity *entity) {
    func_801AE684_arg0 *task = (func_801AE684_arg0 *)entity;
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR spin;
    SVECTOR turned;

    task->unk2D4++;
    if (task->unk2D4 >= 0x1A) {
        task->unk2C4 -= 0x40;
        if (task->unk2C4 <= 0) {
            task->unk2C4 = 0;
        }
    }
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = task->unk2DA;
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, task->unk2C6);
    effectMatrixRotX(&mtx, task->unk2C4);
    ApplyMatrixSV(&mtx, &offset, &task->unk68);
    task->unk2CC += task->unk68.vx / 16;
    task->unk2CE += task->unk68.vy / 16;
    task->unk2D0 += task->unk68.vz / 16;
    spin.vx = 0;
    spin.vy = -0xC0;
    spin.vz = 0;
    task->unk2D6 = (task->unk2D6 + task->unk2D8) & 0xFFF;
    effectMatrixRotZ(&mtx, task->unk2D6);
    ApplyMatrixSV(&mtx, &spin, &turned);
    task->unk1C.vx = task->unk2CC + turned.vx;
    task->unk1C.vy = task->unk2CE + turned.vy;
    task->unk1C.vz = task->unk2D0 + turned.vz;
    task->unk60.vy = task->unk2C6;
    if (func_801A0344(6) != 0 || func_801AE428((func_801A745C_arg0 *)task) == 0) {
        task->unk26 |= EFFECT_FLAG_STOP;
        task->unk29++;
    }
}

void func_801AEC9C(EffectEntity *entity) {
}

static s32 func_801AECA4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AE9E0, func_801AEA28, func_801AEAE8,
                                  func_801AEC9C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801AED50(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E2B30 == 1) {
            D_801E2B30 = 0;
            D_801E2B34 = 0;
            func_800C5338(0);
        }
    } else if (D_801E2B30 == 0) {
        D_801E2B30 = 1;
        D_801E2B34 = 1;
        func_800C5338(1);
    }
}

void func_801AEDBC(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E2B30 == 1) {
            D_801E2B30 = 0;
            D_801E2B34 = 0;
        }
    } else if (D_801E2B30 == 0) {
        D_801E2B30 = 1;
        D_801E2B34 = 1;
    }
}

void func_801AEE04(s32 arg0) {
    func_800BB084(D_801E2CC0->unkC);
    D_801E2CBC->unk164 = 0;
}

void func_801AEE38(s32 arg0) {
    D_801E2CBC->unk100 += D_801E2CC0->unk8;
    D_801E2CBC->unk164 = 0;
}

void func_801AEE60(s32 arg0) {
    func_800C49A8(D_801E2CC0->unkC, &D_801E2CBC->unk16A);
    D_801E2CBC->unk164 = 0;
}

void func_801AEEA8(s32 arg0) {
    D_801E2CBC->unk100 += D_801E2CC0->unk8;
    D_801E2CBC->unk16A = 1;
    D_801E2CBC->unk164 = 0;
}

void func_801AEEDC(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEEEC(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEEFC(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF0C(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF1C(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF2C(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF3C(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

void func_801AEF4C(s32 arg0) {
    D_801E2CBC->unk164 = 0;
}

s32 func_801AEF5C(void) {
    if (D_801E2CBC->unk166 != 0) {
        return 0;
    }
    if (D_801E2CC0->unk0 != 0) {
        return 0;
    }
    D_801E2CBC->unk166 = 1;
    D_801E2CC0++;
    return 1;
}

void func_801AEFB0(void) {
    D_801E2CC0 = D_801E290C;
    D_801E2CBC = &D_801E2B50;
    effectZeroWords(D_801E2CBC, sizeof(D_801E2CBC_Struct));
    D_801E2CBC->unk100 = D_801E2B40;
    D_801E2B40 += 0xA000;
    D_801E2CBC->unk114[0] = PSX_RAM(u8, 0x801F0000);
    D_801E2CBC->unk114[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk114[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk114[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk104[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk104[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk104[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk104[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[2] = PSX_RAM(u8, 0x801D7548);
    D_801E2CBC->unk124[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[4] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[5] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[6] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk124[7] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[4] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[5] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[6] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk144[7] = PSX_RAM(u8, 0x801D4000);
    D_801E2CBC->unk164 = 0;
    D_801E2CBC->unk166 = 0;
}

static void func_801AF090(void) {
    D_801E2CBC->unk0[D_801E2CBC->unk168] = D_801E2CC0->unkC;
    D_801E2CBC->unk80[D_801E2CBC->unk168] = D_801E2CC0->unkC + D_801E2CC0->unk8;
    D_801E2CBC->unk168++;
}

void func_801AF0E4(EffectEntity *entity) {
    switch (D_801E2CC0->unk0) {
    case 0:
        D_801E2CBC->unk166 = 0;
        break;
    case 1:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk100;
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEE04);
        entity->pc++;
        break;
    case 2:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk104[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEEDC);
        func_801AF090();
        entity->pc++;
        break;
    case 3:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk124[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEEFC);
        func_801AF090();
        entity->pc++;
        break;
    case 4:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk144[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEF1C);
        func_801AF090();
        entity->pc++;
        break;
    case 5:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk114[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEF3C);
        func_801AF090();
        entity->pc++;
        break;
    case 6:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk100;
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEE60);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2CBC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AF31C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2CC0->unk0 == 6) {
        if (D_801E2CBC->unk164 == 0 && D_801E2CBC->unk16A != 0) {
            D_801E2CBC->unk16A = 0;
            D_801E2CC0++;
            entity->pc--;
        }
    } else if (D_801E2CBC->unk164 == 0) {
        D_801E2CC0++;
        entity->pc--;
    }
}

void func_801AF3C0(EffectEntity *entity) {
}

static s32 func_801AF3C8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF0E4, func_801AF31C, func_801AF3C0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AF468(EffectEntity *entity) {
    switch (D_801E2CC0->unk0) {
    case 0:
        D_801E2CBC->unk166 = 1;
        D_801E2CC0++;
        break;
    case 1:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk100;
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEE38);
        entity->pc++;
        break;
    case 2:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk104[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEEEC);
        entity->pc++;
        break;
    case 3:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk124[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEF0C);
        entity->pc++;
        break;
    case 4:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk144[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEF2C);
        entity->pc++;
        break;
    case 5:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk114[D_801E2CC0->unk4];
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEF4C);
        entity->pc++;
        break;
    case 6:
        D_801E2CBC->unk164 = 1;
        D_801E2CC0->unkC = D_801E2CBC->unk100;
        func_8009B5C4(D_801E2CC0->unk2, D_801E2CC0->unkC, 0, func_801AEEA8);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2CBC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AF658(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2CC0->unk0 == 6) {
        if (D_801E2CBC->unk164 == 0 && D_801E2CBC->unk16A != 0) {
            D_801E2CBC->unk16A = 0;
            D_801E2CC0++;
            entity->pc--;
        }
    } else if (D_801E2CBC->unk164 == 0) {
        D_801E2CC0++;
        entity->pc--;
    }
}

void func_801AF6FC(EffectEntity *entity) {
}

static s32 func_801AF704(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF468, func_801AF658, func_801AF6FC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AF7A4(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801E2CBC->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801E2CBC->unk0[i]);
        effectTextHex((u32)D_801E2CBC->unk80[i]);
        effectTextNewline();
    }
}

static void func_801AF854(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

void func_801AF9E4(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E295C->unkDA);
    effectMatrixRotX(&mtx, D_801E295C->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801E295C->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801E295C->unkCE) {
    case 0:
        pos.vx = D_801E295C->unk5C.vx + moved.vx;
        pos.vy = D_801E295C->unk5C.vy + moved.vy;
        pos.vz = D_801E295C->unk5C.vz + moved.vz;
        D_801E295C->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801E295C->unk54.vx + moved.vx;
        pos.vy = D_801E295C->unk54.vy + moved.vy;
        pos.vz = D_801E295C->unk54.vz + moved.vz;
        D_801E295C->unk5C.vx = pos.vx + moved.vx;
        D_801E295C->unk5C.vy = pos.vy + moved.vy;
        D_801E295C->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801E295C->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801E295C->unkE0;
    D_800F02A0 = D_801E295C->unkDC;
}

s32 func_801AFC14(void) {
    s32 result = 0;

    D_801E295C->unkE2 = D_801E295C->unkE2 + 1;
    if (D_801E295C->unk50 == NULL) {
        D_801E295C->unkD2 = D_801E295C->unkD2 + D_801E295C->unkD4;
        if (D_801E295C->unkD4 > 0) {
            if (D_801E295C->unkD6 < D_801E295C->unkD2) {
                D_801E295C->unkD2 = D_801E295C->unkD6;
            }
        } else if (D_801E295C->unkD4 < 0) {
            if (D_801E295C->unkD2 < D_801E295C->unkD6) {
                D_801E295C->unkD2 = D_801E295C->unkD6;
            }
        }
        D_801E295C->unkD0 = D_801E295C->unkD0 + D_801E295C->unkD2;
    } else {
        D_801E295C->unkD0 = *D_801E295C->unk50;
        if (D_801E295C->unkD0 != 0x1000) {
            D_801E295C->unk50++;
        }
    }
    if (D_801E295C->unkD0 >= 0x1000) {
        D_801E295C->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801E295C->unkB4 == 0) {
        s16 a = D_801E295C->unkC2;
        s16 b = D_801E295C->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801E295C->unkD8 = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801E295C->unkC2;
        s16 b = D_801E295C->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801E295C->unkD8 = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801E295C->unkB6) {
    case 0:
        {
            s16 a = D_801E295C->unkC6;
            s16 b = D_801E295C->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801E295C->unkDA = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801E295C->unkC6;
            s16 b = D_801E295C->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801E295C->unkDA = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801E295C->unkB8 == 0) {
        s16 a = D_801E295C->unkCA;
        s16 b = D_801E295C->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801E295C->unkDC = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801E295C->unkCA;
        s16 b = D_801E295C->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801E295C->unkDC = (a + (b - a) * D_801E295C->unkD0 / 4096) & 0xFFF;
    }
    D_801E295C->unkE0 = D_801E295C->unkBA + (D_801E295C->unkBC - D_801E295C->unkBA) * D_801E295C->unkD0 / 4096;
    D_801E295C->unkDE = D_801E295C->unkBE + (D_801E295C->unkC0 - D_801E295C->unkBE) * D_801E295C->unkD0 / 4096;
    switch (D_801E295C->unkCE) {
    case 0:
        D_801E295C->unk5C.vx = D_801E295C->unk64.vx + (D_801E295C->unk6C.vx - D_801E295C->unk64.vx) * D_801E295C->unkD0 / 4096;
        D_801E295C->unk5C.vy = D_801E295C->unk64.vy + (D_801E295C->unk6C.vy - D_801E295C->unk64.vy) * D_801E295C->unkD0 / 4096;
        D_801E295C->unk5C.vz = D_801E295C->unk64.vz + (D_801E295C->unk6C.vz - D_801E295C->unk64.vz) * D_801E295C->unkD0 / 4096;
        break;
    case 1:
        D_801E295C->unk54.vx = D_801E295C->unk74.vx + (D_801E295C->unk7C.vx - D_801E295C->unk74.vx) * D_801E295C->unkD0 / 4096;
        D_801E295C->unk54.vy = D_801E295C->unk74.vy + (D_801E295C->unk7C.vy - D_801E295C->unk74.vy) * D_801E295C->unkD0 / 4096;
        D_801E295C->unk54.vz = D_801E295C->unk74.vz + (D_801E295C->unk7C.vz - D_801E295C->unk74.vz) * D_801E295C->unkD0 / 4096;
        break;
    }
    func_801AF9E4();
    return result;
}

void func_801B0130(void) {
    effectZeroWords(D_801E295C, sizeof(D_801E295C_Struct));
}

void func_801B0158(void) {
}

void func_801B0160(func_801B0160_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E295C->unkE8);
    D_801E295C->unkAC = arg0;
    D_801E295C->unkE2 = 0;
    D_801E295C->unkD0 = 0;
    D_801E295C->unk50 = arg0->unk0;
    D_801E295C->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801E295C->unkC2 = arg0->unk2A;
        D_801E295C->unkC6 = arg0->unk2E;
        D_801E295C->unkCA = arg0->unk32;
        D_801E295C->unkBA = arg0->unk36;
        D_801E295C->unkBE = arg0->unk26;
        break;
    case 1:
        D_801E295C->unkC2 = D_801E295C->unkD8;
        D_801E295C->unkC6 = D_801E295C->unkDA;
        D_801E295C->unkCA = D_801E295C->unkDC;
        D_801E295C->unkBA = D_801E295C->unkE0;
        D_801E295C->unkBE = D_801E295C->unkDE;
        break;
    }
    D_801E295C->unkD2 = arg0->unk3A;
    D_801E295C->unkD4 = arg0->unk3C;
    D_801E295C->unkD6 = arg0->unk3E;
    D_801E295C->unkCE = arg0->unk24;
    D_801E295C->unkC4 = arg0->unk2C;
    D_801E295C->unkC8 = arg0->unk30;
    D_801E295C->unkCC = arg0->unk34;
    D_801E295C->unkB4 = arg0->unk40;
    D_801E295C->unkB6 = arg0->unk42;
    D_801E295C->unkB8 = arg0->unk44;
    D_801E295C->unkBC = arg0->unk38;
    D_801E295C->unkC0 = arg0->unk28;
    D_801E295C->unkC6 = (D_801E295C->unkC6 + D_801E295C->unkE8) & 0xFFF;
    D_801E295C->unkC8 = (D_801E295C->unkC8 + D_801E295C->unkE8) & 0xFFF;
    switch (D_801E295C->unkCE) {
    case 0:
        D_801E295C->unk64 = D_801E295C->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801E295C->unk64.vx += out.vx;
        D_801E295C->unk64.vy += out.vy;
        D_801E295C->unk64.vz += out.vz;
        D_801E295C->unk6C = D_801E295C->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801E295C->unk6C.vx += out.vx;
        D_801E295C->unk6C.vy += out.vy;
        D_801E295C->unk6C.vz += out.vz;
        break;
    case 1:
        D_801E295C->unk74 = D_801E295C->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801E295C->unk74.vx += out.vx;
        D_801E295C->unk74.vy += out.vy;
        D_801E295C->unk74.vz += out.vz;
        D_801E295C->unk7C = D_801E295C->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801E295C->unk7C.vx += out.vx;
        D_801E295C->unk7C.vy += out.vy;
        D_801E295C->unk7C.vz += out.vz;
        break;
    }
    func_801AFC14();
}

void func_801B051C(D_801E295C_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_801B051C_VALUE_7FFE) {
            arg0->unkA = *arg1;
        } else {
            arg0->unkA = *data;
        }
        data++;
        arg0->unkC = *data++;
        break;
    case 2:
        arg0->unk10 = *data++;
        break;
    }
    arg0->unk4 = data;
}

static s32 func_801B05B8(D_801E295C_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_801B05B8_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_801B05B8_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801E295C->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_801B06B0(D_801E295C_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_801B05B8(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_801B051C(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_801B0740(func_801B0740_arg0 *arg0) {
    D_801E295C->unkE6 = 0;
    D_801E295C->unk0[0].unk0 = arg0->unk0;
    D_801E295C->unk0[1].unk0 = arg0->unk4;
    D_801E295C->unk0[2].unk0 = arg0->unk8;
    D_801E295C->unk0[3].unk0 = arg0->unkC;
    func_801B051C(&D_801E295C->unk0[0], &D_801E295C->unk5C.vy);
    func_801B051C(&D_801E295C->unk0[1], &D_801E295C->unkDE);
    func_801B051C(&D_801E295C->unk0[2], &D_801E295C->unkD8);
    func_801B051C(&D_801E295C->unk0[3], &D_801E295C->unkDA);
}

void func_801B07E0(void) {
    func_801B06B0(&D_801E295C->unk0[0], &D_801E295C->unk5C.vy);
    func_801B06B0(&D_801E295C->unk0[1], &D_801E295C->unkDE);
    func_801B06B0(&D_801E295C->unk0[2], &D_801E295C->unkD8);
    func_801B06B0(&D_801E295C->unk0[3], &D_801E295C->unkDA);
    D_801E295C->unkE6++;
    func_801AF9E4();
}

static void func_801B0868(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B08C4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B090C(EffectEntity *entity) {
}

static s32 func_801B0914(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0868, func_801B08C4, func_801B090C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B09B4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801B0B28(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B09B4(slot, arg0, arg1);
        }
    }
}

void func_801B0BAC(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B09B4(slot, arg0, arg1);
        }
    }
}

void func_801B0C44(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B09B4(slot, arg0, arg1);
        }
    }
}

void func_801B0CDC(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B3CCC, sizeof(D_801B3CCC_Struct));
    D_801B3CCC->unk8.vx = 0;
    D_801B3CCC->unk0.vx = 0;
    D_801B3CCC->unk8.vy = 0;
    D_801B3CCC->unk8.vz = 0;
    D_801B3CCC->unk0.vy = 0;
    D_801B3CCC->unk0.vz = 0x1000;
    delta.vx = D_801B3CCC->unk8.vx - D_801B3CCC->unk0.vx;
    delta.vz = D_801B3CCC->unk8.vz - D_801B3CCC->unk0.vz;
    D_801B3CCC->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801B0D74(EffectEntity *arg0) {
    func_801B0130();
    arg0->pc++;
}

void func_801B0DAC(EffectEntity *entity) {
    func_801AFC14();
    if (func_801A0364(1) != 0) {
        func_801B0160(&D_801E2960, &D_801B3CCC->unk8, 0);
        entity->pc++;
    }
}

void func_801B0E0C(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        func_801B0160(&D_801E29A8, &D_801B3CCC->unk8, 0);
        entity->pc++;
    }
}

static void func_801B0E68(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        entity->pc++;
    }
}

void func_801B0EAC(EffectEntity *entity) {
    if (func_801A0364(3) != 0) {
        func_801B0160(&D_801E29F0, &D_801B3CCC->unk8, 0);
        entity->pc++;
    }
}

void func_801B0F08(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        func_801B0160(&D_801E2A38, &D_801B3CCC->unk8, 0);
        entity->pc++;
    }
}

static void func_801B0F64(EffectEntity *entity) {
    if (func_801AFC14() == 1) {
        entity->pc++;
    }
}

void func_801B0FA8(EffectEntity *entity) {
    if (func_801A0364(6) != 0) {
        entity->pc++;
    }
}

void func_801B0FEC(EffectEntity *entity) {
    func_801B0158();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B102C(EffectEntity *entity) {
}

s32 func_801B1034(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_801B0D74, func_801B0DAC, func_801B0E0C, func_801B0E68, func_801B0EAC,
        func_801B0F08, func_801B0F64, func_801B0FA8, func_801B0FEC, func_801B102C
    };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B1100(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (entity->unk024 >= 0) {
        entity->pos.vx = 0;
        tint = D_800EF738;
        for (i = 0; i < 4; i++) {
            tint->level = entity->pos.vx;
            tint->b = 0;
            tint->g = 0;
            tint->r = 0;
            tint++;
        }
        entity->pc++;
    }
}

void func_801B115C(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        func_801A0384();
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B11E4(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        func_801A03B8();
        entity->pc++;
    }
}

static void func_801B1230(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B128C(EffectEntity *entity) {
}

static s32 func_801B1294(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1100, func_801B115C, func_801B11E4,
                                  func_801B1230, func_801B128C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B1344(EffectEntity *entity) {
    if (entity->unk024 >= 0) {
        entity->pos.vx = 0;
        entity->pc++;
    }
}

void func_801B136C(EffectEntity *entity) {
    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        func_801A0580();
        entity->pc++;
    }
    func_801B0C44(entity->pos.vx, 1);
}

void func_801B13D8(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        func_801A05E0();
        entity->pos.vx = 0x1000;
        entity->pc++;
    }
}

void func_801B1428(EffectEntity *entity) {
    entity->pos.vx -= 0x100;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801B0C44(entity->pos.vx, 1);
}

void func_801B1484(EffectEntity *entity) {
}

static s32 func_801B148C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1344, func_801B136C, func_801B13D8,
                                  func_801B1428, func_801B1484 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B153C(EffectEntity *entity) {
    if (entity->unk024 >= 0) {
        entity->pos.vx = 0x7F;
        entity->pc++;
    }
}

void func_801B1564(EffectEntity *entity) {
    entity->pos.vx -= 8;
    if (entity->pos.vx < 0x31) {
        entity->pos.vx = 0x30;
        entity->pc++;
    }
    sndCmdC0(0, entity->pos.vx);
}

void func_801B15BC(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->pc++;
    }
}

void func_801B1600(EffectEntity *entity) {
    entity->pos.vx += 8;
    if (entity->pos.vx >= 0x7F) {
        entity->pos.vx = 0x7F;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    sndCmdC0(0, entity->pos.vx);
}

void func_801B1664(EffectEntity *entity) {
}

static s32 func_801B166C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B153C, func_801B1564, func_801B15BC,
                                  func_801B1600, func_801B1664 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B171C(func_801B20F8_task *arg0) {
    arg0->unk4C = &D_801B4074;
    arg0->unk38 = 0x1000;
    arg0->unk34 = 0x1000;
    arg0->unk30 = 0x1000;
    arg0->unk50 = 0x1000;
    switch (arg0->unkDE) {
    case 0:
        arg0->unkD4[0] = 0x400;
        arg0->unk94[0].vy = 0x400;
        arg0->unk54[0].vx = -0x700;
        arg0->unk54[0].vy = -0x600;
        arg0->unkB4[0].vx = 0;
        arg0->unk54[0].vz = 0x200;
        break;
    case 1:
        arg0->unkD4[0] = 0x400;
        arg0->unk94[0].vy = 0xC00;
        arg0->unk54[0].vx = 0x500;
        arg0->unkB4[0].vx = 0;
        arg0->unk54[0].vy = -0x600;
        arg0->unk54[0].vz = 0;
        break;
    case 2:
        arg0->unkD4[0] = 0x400;
        arg0->unkB4[0].vx = 0x400;
        arg0->unk94[0].vy = 0x400;
        arg0->unk54[0].vx = -0x380;
        arg0->unk54[0].vy = -0x600;
        arg0->unk54[0].vz = 0;
        break;
    default:
        arg0->unkD4[0] = 0x400;
        arg0->unkB4[0].vx = rand() & 0xFFF;
        arg0->unk94[0].vy = rand() & 0xFFF;
        arg0->unk54[0].vx = (rand() & 0x1FFF) - 0x1000;
        arg0->unk54[0].vy = -(rand() & 0xFFF) - 0x400;
        arg0->unk54[0].vz = (rand() & 0x1FFF) - 0x1400;
        break;
    }
    arg0->unk29++;
}

void func_801B1864(EffectEntity *entity) {
    EffectDrawScript *script;

    if (func_801A0344(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    if (entity->pos.vy >= 0) {
        entity->pos.vy = 0;
        if (entity->unk0DE < 3) {
            func_801AE3B0(entity, func_801AE7BC, &D_801E9658, 0x230, 0, 0);
            script = effectStartChildScript(entity, func_801B0914, &D_801E8B1C, 0, 0xF, 3);
            *(SVECTOR *)&script->unk288 = entity->pos;
        }
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
        return;
    }
    if (entity->unk024 < 0x21) {
        entity->unk050 -= 0x200;
        if (entity->unk050 < 0) {
            entity->unk050 = 0;
        }
        return;
    }
    entity->unk050 += 0x200;
    if (entity->unk050 < 0x1000) {
        return;
    }
    entity->unk050 = 0x1000;
    entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801B19BC(EffectEntity *entity) {
}

s32 func_801B19C4(func_801B20F8_task *arg0) {
    EffectHandler handlers[3] = { (EffectHandler)func_801B171C, func_801B1864, func_801B19BC };
    SVECTOR offset;
    MATRIX mtx;
    s32 i;

    handlers[arg0->unk29]((EffectEntity *)arg0);
    for (i = 0; i < 1; i++) {
        arg0->unkB4[i].vx = (arg0->unkB4[i].vx + 0x20) & 0xFFF;
        arg0->unk94[i].vx = rsin(arg0->unkB4[i].vx) * 0x300 / 4096;
        offset.vx = 0;
        offset.vy = arg0->unkD4[i];
        offset.vz = 0;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, arg0->unk94[i].vy);
        effectMatrixRotX(&mtx, arg0->unk94[i].vx);
        ApplyMatrixSV(&mtx, &offset, &arg0->unk74[i]);
        arg0->unk54[i].vx += arg0->unk74[i].vx / 16;
        arg0->unk54[i].vy += arg0->unk74[i].vy / 16;
        arg0->unk54[i].vz += arg0->unk74[i].vz / 16;
    }
    for (i = 0; i < 1; i++) {
        arg0->unk1C = arg0->unk54[i];
        if (arg0->unk1C.vz >= 0) {
            arg0->unk38 = arg0->unk1C.vz * 2 + 0x1000;
            if (arg0->unk38 > 0x4000) {
                arg0->unk38 = 0x4000;
            }
            arg0->unk30 = arg0->unk34 = arg0->unk38;
        } else {
            arg0->unk38 = arg0->unk1C.vz + 0x1000;
            if (arg0->unk38 < 0x800) {
                arg0->unk38 = 0x800;
            }
            arg0->unk30 = arg0->unk34 = arg0->unk38;
        }
        func_801A5AC0((EffectEntity *)arg0);
    }
    arg0->unk24++;
    if (arg0->unk26 & EFFECT_FLAG_STOP) {
        if (arg0->unk28 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801B1C0C(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pc++;
    }
}

void func_801B1C38(EffectEntity *entity) {
    EffectEntity *task;

    switch (entity->unk0DC) {
    case 0:
        task = effectSpawnTask(&D_801E78C0, func_801B19C4, 0xE4, entity);
        task->unk0DE = 0;
        break;
    case 8:
        task = effectSpawnTask(&D_801E78C0, func_801B19C4, 0xE4, entity);
        task->unk0DE = 1;
        break;
    case 14:
        task = effectSpawnTask(&D_801E78C0, func_801B19C4, 0xE4, entity);
        task->unk0DE = 2;
        break;
    default:
        if (func_801A0344(3) != 0) {
            entity->flags |= EFFECT_FLAG_STOP;
            entity->pc++;
        } else {
            task = effectSpawnTask(&D_801E78C0, func_801B19C4, 0xE4, entity);
            task->unk0DE = 0x7F;
        }
        break;
    }
    entity->unk0DC++;
}

void func_801B1D54(EffectEntity *entity) {
}

static s32 func_801B1D5C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1C0C, func_801B1C38, func_801B1D54 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B1DFC(func_801B20F8_task *arg0) {
    arg0->unk4C = &D_801B4134;
    arg0->unk38 = 0x1000;
    arg0->unk34 = 0x1000;
    arg0->unk30 = 0x1000;
    arg0->unkE0 = 0x80;
    arg0->unk29++;
}

void func_801B1E30(func_801B20F8_task *arg0) {
    arg0->unkE0--;
    if (arg0->unkE0 < 0x6C) {
        arg0->unkE0 = 0x6C;
    }
    if (func_801A0344(3) != 0) {
        arg0->unk26 |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->unk29++;
    }
}

void func_801B1EA4(func_801B20F8_task *arg0) {
}

static s32 func_801B1EAC(func_801B20F8_task *arg0) {
    void (*handlers[3])(func_801B20F8_task *) = {
        func_801B1DFC, func_801B1E30, func_801B1EA4
    };

    handlers[arg0->unk29](arg0);
    func_801A5C04((func_801A5968_arg0 *)arg0, arg0->unkE0);
    arg0->unk24++;
    if (arg0->unk26 & EFFECT_FLAG_STOP) {
        if (arg0->unk28 == 0) {
            effectReleaseWait((EffectEntity *)arg0);
            return 2;
        }
        return 0;
    }
    return 0;
}

void func_801B1F58(func_801B20F8_task *arg0) {
    arg0->unk4C = &D_801B40D4;
    arg0->unk38 = 0x1000;
    arg0->unk34 = 0x1000;
    arg0->unk30 = 0x1000;
    arg0->unk50 = 0x1000;
    arg0->unk29++;
}

void func_801B1F88(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        return;
    }
    entity->unk050 -= 0x200;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->pc++;
    }
}

void func_801B1FFC(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    } else if (entity->unk024 >= 24) {
        entity->pc++;
    }
}

void func_801B2068(func_801B20F8_task *arg0) {
    if (func_801A0344(6) != 0) {
        arg0->unk26 |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    } else {
        arg0->unk50 += 0x200;
        if (arg0->unk50 >= 0x1000) {
            arg0->unk50 = 0x1000;
            arg0->unk26 |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
            arg0->unk29++;
        }
    }
}

void func_801B20F0(EffectEntity *entity) {
}

s32 func_801B20F8(func_801B20F8_task *arg0) {
    EffectHandler handlers[5] = {
        (EffectHandler)func_801B1F58, func_801B1F88, func_801B1FFC, (EffectHandler)func_801B2068, func_801B20F0
    };
    MATRIX mtx;
    SVECTOR offset;
    s32 i;

    handlers[arg0->unk29]((EffectEntity *)arg0);
    for (i = 0; i < 4; i++) {
        arg0->unkB4[i].vz = (arg0->unkB4[i].vz + 0x40) & 0xFFF;
        arg0->unk94[i].vz = rsin(arg0->unkB4[i].vz) / 16 - 0xC0;
        offset.vx = arg0->unkD4[i];
        offset.vy = 0;
        offset.vz = 0;
        effectMatrixIdentity(&mtx);
        effectMatrixRotZ(&mtx, arg0->unk94[i].vz);
        ApplyMatrixSV(&mtx, &offset, &arg0->unk74[i]);
        arg0->unk54[i].vx += arg0->unk74[i].vx / 16;
        arg0->unk54[i].vy += arg0->unk74[i].vy / 16;
        arg0->unk54[i].vz += arg0->unk74[i].vz / 16;
        if (arg0->unk54[i].vy >= 0) {
            arg0->unk54[i].vy = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        arg0->unk1C = arg0->unk54[i];
        if (arg0->unk1C.vz >= 0) {
            arg0->unk38 = arg0->unk1C.vz + 0x1000;
            if (arg0->unk38 > 0x2000) {
                arg0->unk38 = 0x2000;
            }
            arg0->unk30 = arg0->unk34 = arg0->unk38;
        } else {
            arg0->unk38 = arg0->unk1C.vz + 0x1000;
            if (arg0->unk38 < 0x400) {
                arg0->unk38 = 0x400;
            }
            arg0->unk30 = arg0->unk34 = arg0->unk38;
        }
        func_801A5AC0((EffectEntity *)arg0);
    }
    arg0->unk24++;
    if (arg0->unk26 & EFFECT_FLAG_STOP) {
        if (arg0->unk28 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801B234C(EffectEntity *entity) {
    func_801B20F8_task *task;
    s32 count;
    s32 i;
    s32 j;

    // The match needs the loop bound in a local instead of the literal 1.
    for (i = 0, count = 1; i < count; i++) {
        task = effectSpawnTask(&D_801E78C0, func_801B20F8, sizeof(func_801B20F8_task), entity);
        for (j = 0; j < 4; j++) {
            task->unk54[j].vx = (rand() & 0x7FFF) - 0x4000;
            task->unk54[j].vy = -(rand() & 0x1FFF) + 0x400;
            if (task->unk54[j].vy > 0) {
                task->unk54[j].vy = 0;
            }
            task->unk54[j].vz = (rand() & 0x7FFF) - 0x2000;
            task->unkD4[j] = (rand() & 0xFFF) + 0x400;
            task->unkB4[j].vz = rand() & 0xFFF;
        }
        entity->unk0DE++;
    }
    if (func_801A0344(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B2484(EffectEntity *entity) {
}

static s32 func_801B248C(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B234C, func_801B2484 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B2524(EffectEntity *arg0) {
    // The match needs the graphics pointer loaded before the stores.
    BattleGfx *gfx = D_800FA5E8;
    POLY_GT4 *poly = (POLY_GT4 *)D_800FA5F0;
    u8 colour;
    u8 low; // The match needs this load before the constant stores.

    setPolyGT4(poly);
    setSemiTrans(poly, 1);
    poly->tpage = 0xB6;
    poly->clut = 0x3D54;
    poly->u0 = poly->u2 = 0;
    low = arg0->unk058;
    poly->v0 = poly->v1 = 0xE0;
    poly->v2 = poly->v3 = 0xFF;
    poly->x0 = poly->x2 = 0xBA;
    poly->u1 = poly->u3 = low;
    // The match needs the x1/x3 stores after the y and colour stores.
    poly->x1 = poly->x3 = arg0->unk058 + 0xBA;
    poly->y0 = poly->y1 = 0xA0;
    poly->y2 = poly->y3 = 0xC0;
    poly->r2 = poly->g2 = poly->b2 = 0x80;
    poly->r0 = poly->g0 = poly->b0 = 0x80;
    colour = arg0->unk05A;
    poly->r3 = poly->g3 = poly->b3 = colour;
    poly->r1 = poly->g1 = poly->b1 = colour;
    AddPrim(gfx->frontOT, poly);
    poly++;
    D_800FA5F0 = (s32)poly;
}

static void func_801B2628(EffectEntity *entity) {
    entity->unk058 += 8;
    if (entity->unk058 >= 0x80) {
        entity->unk058 = 0x80;
        entity->pc++;
    }
    func_801B2524(entity);
}

void func_801B267C(EffectEntity *entity) {
    entity->unk05A += 0x10;
    if (entity->unk05A >= 0x80) {
        entity->unk05A = 0x80;
        entity->pc++;
    }
    func_801B2524(entity);
}

void func_801B26D0(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {

        func_801B2524(entity);
    }
}

void func_801B2728(EffectEntity *entity) {
}

static s32 func_801B2730(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B2628, func_801B267C, func_801B26D0,
                                  func_801B2728 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801B27DC(EffectEntity *arg0, s16 arg1) {
    u32 *ot = D_800FA5E8->frontOT;
    POLY_F4 *quad = (POLY_F4 *)D_800FA5F0;

    setPolyF4(quad);
    setShadeTex(quad, 1);
    quad->x0 = quad->x2 = 0;
    quad->x1 = quad->x3 = 320;
    quad->y0 = quad->y1 = 0;
    quad->y2 = quad->y3 = arg1;
    quad->r0 = quad->g0 = quad->b0 = 0;
    AddPrim(ot, quad);
    quad++;
    setPolyF4(quad);
    setShadeTex(quad, 1);
    quad->x0 = quad->x2 = 0;
    quad->x1 = quad->x3 = 320;
    quad->y0 = quad->y1 = 216 - arg1;
    quad->y2 = quad->y3 = 216;
    quad->r0 = quad->g0 = quad->b0 = 0;
    AddPrim(ot, quad);
    quad++;
    D_800FA5F0 = (s32)quad;
}

void func_801B28E4(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pos.vy = 24;
        entity->pc++;
    }
}

void func_801B2910(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->unk05C = 4;
        entity->pc++;
    }
    func_801B27DC(entity, entity->pos.vy);
}

void func_801B2960(EffectEntity *entity) {
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
    func_801B27DC(entity, entity->pos.vy);
}

void func_801B29B0(EffectEntity *entity) {
    entity->pos.vy -= 4;
    if (entity->pos.vy <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    func_801B27DC(entity, entity->pos.vy);
}

void func_801B2A0C(EffectEntity *entity) {
}

static s32 func_801B2A14(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B28E4, func_801B2910, func_801B2960,
                                  func_801B29B0, func_801B2A0C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801B2AC4(EffectEntity *entity) {
    func_800D056C(0);
    if (func_801A027C(1) != 0) {
        entity->pc++;
    }
}

void func_801B2B10(EffectEntity *entity) {
    if (func_801A0344(1) != 0) {
        func_800C4764(D_801B3CD0, 0, 128);
        entity->pc++;
    }
}

static void func_801B2B64(EffectEntity *entity) {
    if (func_801AEF5C() == 1) {
        entity->pc++;
    }
}

static void func_801B2BA8(EffectEntity *entity) {
    if (D_801E2CBC->unk166 == 0) {
        func_801AED50(0);
        entity->pc++;
    } else if (D_801B3CCC->unk46 >= 74) {
        func_801AED50(1);
    }
}

static void func_801B2C24(EffectEntity *entity) {
    if (D_801B3CCC->unk46 >= 75) {
        entity->pc++;
    }
}

void func_801B2C5C(EffectEntity *entity) {
    if (func_801A027C(2) != 0) {
        entity->pc++;
    }
}

void func_801B2CA0(EffectEntity *entity) {
    if (func_801A0344(2) != 0) {
        entity->pc++;
    }
}

static void func_801B2CE4(EffectEntity *entity) {
    func_801B2CE4_task *task;

    if (D_801B3CCC->unk46 >= 14) {
        entity->unk040.vz = 6;
        task = effectSpawnTask(&D_801E3110, func_801A2578, 0x40, entity);
        task->unk34 = D_801E2A80;
        task->unk38 = 0;
        entity->pc++;
    }
}

void func_801B2D64(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801B2D98(EffectEntity *entity) {
    if (func_801A027C(3) != 0) {
        entity->pc++;
    }
}

void func_801B2DDC(EffectEntity *entity) {
    if (func_801A0344(3) != 0) {
        func_800C4764(D_801B3E60, 0, 128);
        entity->pc++;
    }
}

static void func_801B2E30(EffectEntity *entity) {
    if (D_801B3CCC->unk46 >= 60) {
        entity->pc++;
    }
}

void func_801B2E68(EffectEntity *entity) {
    if (func_801A027C(4) != 0) {
        entity->pc++;
    }
}

void func_801B2EAC(EffectEntity *entity) {
    if (func_801A0344(4) != 0) {
        entity->pc++;
    }
}

static void func_801B2EF0(EffectEntity *entity) {
    if (D_801B3CCC->unk46 >= 45) {
        entity->pc++;
    }
}

void func_801B2F28(EffectEntity *entity) {
    if (func_801A027C(5) != 0) {
        entity->pc++;
    }
}

void func_801B2F6C(EffectEntity *entity) {
    if (func_801A0344(5) != 0) {
        entity->pc++;
    }
}

static void func_801B2FB0(EffectEntity *entity) {
    if (D_801B3CCC->unk46 >= 45) {
        entity->pc++;
    }
}

void func_801B2FE8(EffectEntity *entity) {
    if (func_801A027C(6) != 0) {
        entity->pc++;
    }
}

void func_801B302C(EffectEntity *entity) {
    if (func_801A0344(6) != 0) {
        entity->pc++;
    }
}

static void func_801B3070(EffectEntity *entity) {
    if (D_801B3CCC->unk46 >= 10) {
        D_801B3CCC->unk48 = 1;
        func_800D056C(1);
        entity->pc++;
    }
}

static void func_801B30CC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B30E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B30F0);

void func_801B31CC(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_085/nonmatchings/effect_085_D2D0", func_801B31D4);

void func_801B33A8(EffectEntity *entity) {
    func_801B0CDC(entity);
    func_801AEFB0();
    effectSpawnTask(&D_801E2D30, func_801AF3C8, 48, entity);
    effectSpawnTask(&D_801E2E80, func_801B30F0, 72, entity);
    entity->pc++;
}

void func_801B3420(EffectEntity *entity) {
    s32 i;

    if (D_801B3CCC->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801B34FC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B3CCC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B353C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3564(EffectEntity *entity) {
}

static s32 func_801B356C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B33A8, func_801B3420, func_801B34FC,
                                  func_801B353C, func_801B3564 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801B362C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3640(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3654(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E2B40;
        D_801E2B40 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E2B40;
        D_801E2B40 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B36C4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E3BA0, func_801B356C, 0x58, entity);
    entity->pc++;
}

static void func_801B371C(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801B377C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3790(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B37B8(EffectEntity *entity) {
    func_800B2FF8(D_801B96E4, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B37FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3824(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3840(EffectEntity *entity) {
}

s32 func_801B3848(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B362C, func_801B3640, func_801B3654, func_801B36C4, func_801B371C,
        func_801B377C, func_801B3790, func_801B37B8, func_801B37FC, func_801B3824,
        func_801B3840
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E3948;
        D_801E3944 = (s32)D_801E3950;
    } else {
        g_effectPrimCursor = D_801E394C;
        D_801E3944 = (s32)D_801E3954;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E3BA0);
    entity->unk05E += func_800B2B68(&D_801E2E80);
    entity->unk05E += func_800B2B68(&D_801E2D30);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E4340);
    entity->unk05E += func_800B2B68(&D_801E78C0);
    entity->unk05E += func_800B2B68(&D_801E8A00);
    entity->unk05E += func_800B2B68(&D_801E3110);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
