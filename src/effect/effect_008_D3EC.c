/**
 * @file effect_008_D3EC.c
 * @brief Doom
 */
#include "common.h"
#include "effect/effect_008_D3EC.h"
#include "effect.h"
#include "effect/effect_008.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_008_B7C8.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/step.h"
#include "effect/effect_008_C73C.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "psxsdk/libetc.h"
#include "effect/lib/func_801A520C.h"
#include "battle.h"
#include "psxsdk/libc.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"
#include "effect/effect_008_1F2C.h"
#include "effect/lib/aim.h"
#include "effect/lib/particle.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/func_801A29E8.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ u8 unk5C[0x278 - 0x5C];
} D_801E59BC_Struct; /* 0x278 */

void func_801B0BD0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E59BC_Struct *arg3);

s32 func_801AFF64(EffectEntity *entity);

void func_801AFE94(EffectEntity *entity, s16 arg1);

void func_801B3340(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B0280_record;

static void func_801B0658(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x458-byte task that func_801AE3C4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x2D - 0x2A];
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ u8 pad2E[0x50 - 0x2E];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ u8 pad60[0x74 - 0x60];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[238];
    /** 0x44C */ SVECTOR unk44C;
    /** 0x454 */ s16 unk454;
    /** 0x456 */ s16 unk456;
} func_801AE698_arg0;

static s32 func_801ADDA4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AD580(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801AE43C(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AFD4C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AFD1C_arg0;

void func_801AF9F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AFDD4_arg1;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ u8 pad124[0x134 - 0x124];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13A - 0x136];
        /** 0x13A */ s16 unk13A;
        /** 0x13C */ s16 unk13C;
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801AFDD4_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AFFC4_scratch;

s32 func_801AFFC4(func_801AFDD4_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E2FD0;

static void func_801AFDD4(func_801AFDD4_arg0 *arg0, func_801AFDD4_arg1 *arg1, u16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801ADDA4_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801ADDA4_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801ADDA4_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801ADDA4_colour *colour;
    func_801ADDA4_depth *depth;
    func_801ADDA4_anim *anim;
} func_801ADDA4_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADDA4_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801ADDA4_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801ADDA4_depthKey *depth;
    func_801ADDA4_animKey *anim;
} func_801ADDA4_table;

static s32 *func_801ADB98(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801ADB30_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ADB30_arg1;

static void func_801ADB30(s32 arg0, func_801ADB30_arg1 *arg1, s32 *arg2);

#define FUNC_801ADAC8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ADAC8_arg1;

static void func_801ADAC8(s32 arg0, func_801ADAC8_arg1 *arg1, s16 *arg2);

s32 func_801AEFA8(void);

static void func_801B04C8(SVECTOR *arg0);

static s32 func_801B3070(EffectEntity *entity);

void func_801AEA6C(EffectEntity *entity);

void func_801AEA24(EffectEntity *entity);

void func_801AE9DC(EffectEntity *entity);

void func_801AE8D0(EffectEntity *entity);

void func_801AE850(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B3068(EffectEntity *entity);

void func_801B3040(EffectEntity *entity);

void func_801B3000(EffectEntity *entity);

void func_801B2F80(EffectEntity *entity);

void func_801B2F08(EffectEntity *entity);

void func_801B2874(EffectEntity *entity);

void func_801B27CC(EffectEntity *entity);

void func_801B278C(EffectEntity *entity);

void func_801B245C(EffectEntity *entity);

void func_801B22B0(EffectEntity *entity);

void func_801B2270(EffectEntity *entity);

void func_801B0A88(EffectEntity *entity);

void func_801B0A2C(EffectEntity *entity);

void func_801B0A00(EffectEntity *entity);

void func_801B0958(EffectEntity *entity);

void func_801B08F0(EffectEntity *entity);

static void func_801B08A4(EffectEntity *entity);

void func_801AF94C(EffectEntity *entity);

void func_801AF904(EffectEntity *entity);

static void func_801AF8A8(EffectEntity *entity);

void func_801AF750(EffectEntity *entity);

void func_801AF6AC(EffectEntity *entity);

void func_801AF4BC(EffectEntity *entity);

void func_801AF414(EffectEntity *entity);

void func_801AF370(EffectEntity *entity);

void func_801AF138(EffectEntity *entity);

void func_801AECF4(EffectEntity *entity);

void func_801AEC48(EffectEntity *entity);

void func_801AEB24(EffectEntity *entity);

void func_801AE7A8(EffectEntity *entity);

void func_801AE760(EffectEntity *entity);

void func_801AE6FC(EffectEntity *entity);

s32 func_801AEFA8(void);

void func_801AF138(EffectEntity *entity);

void func_801AF4BC(EffectEntity *entity);

void func_801AE6FC(EffectEntity *entity);

s32 func_801AE43C(func_801A745C_arg0 *arg0);

extern D_801E59BC_Struct D_801E9A9C;

extern SVECTOR D_801E7B5C[];

extern EffectRenderPart D_801E7B2C;

extern func_800BB368_out D_801E358C[];

extern s32 D_801B3AFC[];

extern u8 D_801EE1F0[];

extern u8 D_801F6610[];

extern u8 D_801E9DBC[];

extern func_801AFDD4_arg1 D_801DE720;

// The task that func_801A2594 steps keeps a pointer and a halfword at 0x34 and 0x38, where EffectEntity has vectors.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ void *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801B2D94_task;

extern u8 D_801E26EC[];

// The 0xB0-byte task of func_801B20D8 has four points and how far each moves, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
    /** 0xAC */ u8 padAC[0xB0 - 0xAC];
} func_801B20D8_task;

s32 func_801B2CB0(EffectEntity *entity);

s32 func_801B1F74(func_801AFDD4_arg0 *arg0);

s32 func_801B20D8(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 pad0[0x28];
    /** 0x028 */ SVECTOR unk28;
    /** 0x030 */ u8 pad30[0x38 - 0x30];
    /** 0x038 */ s32 unk38;
    /** 0x03C */ s32 unk3C;
    /** 0x040 */ s32 unk40;
    /** 0x044 */ s32 unk44;
    /** 0x048 */ s32 unk48;
    /** 0x04C */ s32 unk4C;
    /** 0x050 */ u32 unk50;
    /** 0x054 */ SVECTOR unk54[4];
    /** 0x074 */ s16 unk74[20];
    /** 0x09C */ s16 unk9C[20];
    /** 0x0C4 */ s16 unkC4[20];
    /** 0x0EC */ s32 unkEC;
    /** 0x0F0 */ u32 unkF0;
    /** 0x0F4 */ s16 unkF4;
    /** 0x0F6 */ s16 unkF6;
    /** 0x0F8 */ s16 unkF8;
    /** 0x0FA */ s16 unkFA;
    /** 0x0FC */ s16 unkFC;
    /** 0x0FE */ s16 unkFE;
} func_801B0BD0_work; /* 0x100 */

#define FUNC_801B0BD0_MASK_FFF 0xFFF

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ s32 unk8;
    /** 0xC */ s32 unkC;
} func_801B0BD0_triangle; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801B0BD0_quad; /* 0x14 */

extern s32 D_801E9D1C[20];

extern s32 D_801E9D6C[20];

void func_801AD3EC(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801AD47C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AD580(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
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
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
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
        func_801AD47C((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_801AD3EC((SVECTOR *)arg1->rot, &m);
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
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk10 = req->unk58;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    g_effectPrimCursor = func_801A5260(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801AD948(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801ADAC8(s32 arg0, func_801ADAC8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADAC8_END) {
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

static void func_801ADB30(s32 arg0, func_801ADB30_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ADB30_END) {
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

static s32 *func_801ADB98(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E2700 != 0) {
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
        func_801ADB30(arg4, (func_801ADB30_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801ADB30(arg4, (func_801ADB30_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801ADB30(arg4, (func_801ADB30_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801ADDA4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801ADDA4_table depthTab;
    func_801ADDA4_table animTab;
    u8 *entry;
    func_801ADDA4_slot slot;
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
        slot.word = func_801ADB98(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801ADB98(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801ADB98(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E2700 != 0) {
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
            func_801ADAC8(arg0[1], (func_801ADAC8_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801ADAC8(arg0[1], (func_801ADAC8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801ADAC8(arg0[1], (func_801ADAC8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E2700 == 0) {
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
                if (depthKey == FUNC_801ADAC8_END) {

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
            if (D_801E2700 == 0) {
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
                if (animKey == FUNC_801ADAC8_END) {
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
    if (D_801E2700 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static EffectEntity *func_801AE3C4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AE698_arg0 *task;

    task = effectSpawnTask(&D_801E732C, arg1, sizeof(func_801AE698_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_801AE43C(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801E323C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801ADDA4(arg0->unk94, func_801AD580, (EffectDrawRequest *)&req);
}

void func_801AE56C(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E323C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801ADDA4(arg0->unk94, func_801AD580, (EffectDrawRequest *)&req);
}

void func_801AE698(EffectEntity *entity) {
    func_801AE698_arg0 *task = (func_801AE698_arg0 *)entity;
    func_801AD580_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801E323C;
    func_801ADDA4(task->unk94, func_801AD580, (EffectDrawRequest *)&req);
}

void func_801AE6FC(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_801AD948(task->unk74, task->unk94, task->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -512;
    func_801AE43C(task);
    entity->pc++;
}

void func_801AE760(EffectEntity *entity) {
    if (func_801AE43C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AE7A8(EffectEntity *entity) {
}

static s32 func_801AE7B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE6FC, func_801AE760, func_801AE7A8 };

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

void func_801AE850(EffectEntity *entity) {
    func_801AE698_arg0 *task = (func_801AE698_arg0 *)entity;

    func_801AD948(task->unk74, task->unk94, task->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_801AC73C(&task->unk1C, task->unk2D);
    func_801ACADC(&task->unk1C, task->unk454);
    func_801AE43C((func_801A745C_arg0 *)task);
    task->pc++;
}

void func_801AE8D0(EffectEntity *entity) {
    func_801AE698_arg0 *task = (func_801AE698_arg0 *)entity;
    EffectEntity *child;

    task->unk456++;
    task->unk454 = D_801DE668[task->unk456];
    if (task->unk454 >= D_801DE674_END) {
        task->unk454 = FUNC_801AC73C_ROWS;
        task->unk1C = task->unk44C;
        child = func_801AE3C4((EffectEntity *)task, func_801AE7B0, (EffectPoseModel *)D_801E2888->unk124[2], 944, 2, 0);
        child->pos = D_801DE638->unk38;
        task->pc++;
    }
    func_801ACADC(&task->unk1C, task->unk454);
    func_801AE43C((func_801A745C_arg0 *)entity);
    func_801AD124();
}

void func_801AE9DC(EffectEntity *entity) {
    if (func_801AE43C((func_801A745C_arg0 *)entity) == 0) {
        entity->pc++;
    }
    func_801AD124();
}

void func_801AEA24(EffectEntity *entity) {
    if (func_801AD124() == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEA6C(EffectEntity *entity) {
}

static s32 func_801AEA74(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AE850, func_801AE8D0, func_801AE9DC,
                                  func_801AEA24, func_801AEA6C };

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

void func_801AEB24(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    MATRIX mtx;
    SVECTOR in;
    SVECTOR out;

    if (entity->unk024 == 11) {
        func_801AD948(task->unk74, task->unk94, task->unk78);
        task->unk60.vy = D_801B376C->unk4A;
        task->unk1C = D_801B376C->unk0;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, task->unk60.vy);
        in.vx = -17;
        in.vy = -1076;
        in.vz = -409;
        ApplyMatrixSV(&mtx, &in, &out);
        task->unk1C.vx += out.vx;
        task->unk1C.vy += out.vy;
        task->unk1C.vz += out.vz;
            task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
        task->unk60.vx = 3840;
        task->unk88 = -16;
        func_801AE43C(task);
        entity->pc++;
    }
}

void func_801AEC48(EffectEntity *entity) {
    EffectEntity *child;
    s16 left = func_801AE43C((func_801A745C_arg0 *)entity);

    if (left == 19) {
        child = func_801AE3C4(entity, func_801AEA74, (EffectPoseModel *)D_801E2888->unk124[1], 140, 1, 0);
        child->pos = entity->pos;
    } else if (left == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AECF4(EffectEntity *entity) {
}

static s32 func_801AECFC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AEB24, func_801AEC48, func_801AECF4 };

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

static void func_801AED9C(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E26FC == 1) {
            D_801E26FC = 0;
            D_801E2700 = 0;
            func_800C5338(0);
        }
    } else {
        if (D_801E26FC == 0) {
            D_801E26FC = 1;
            D_801E2700 = 1;
            func_800C5338(1);
        }
    }
}

void func_801AEE08(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E26FC == 1) {
            D_801E26FC = 0;
            D_801E2700 = 0;
        }
    } else {
        if (D_801E26FC == 0) {
            D_801E26FC = 1;
            D_801E2700 = 1;
        }
    }
}

void func_801AEE50(s32 arg0) {
    func_800BB084(D_801E288C->unkC);
    D_801E2888->unk164 = 0;
}

void func_801AEE84(s32 arg0) {
    D_801E2888->unk100 += D_801E288C->unk8;
    D_801E2888->unk164 = 0;
}

void func_801AEEAC(s32 arg0) {
    func_800C49A8(D_801E288C->unkC, &D_801E2888->unk16A);
    D_801E2888->unk164 = 0;
}

void func_801AEEF4(s32 arg0) {
    D_801E2888->unk100 += D_801E288C->unk8;
    D_801E2888->unk16A = 1;
    D_801E2888->unk164 = 0;
}

void func_801AEF28(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF38(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF48(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF58(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF68(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF78(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF88(s32 arg0) {
    D_801E2888->unk164 = 0;
}

void func_801AEF98(s32 arg0) {
    D_801E2888->unk164 = 0;
}

s32 func_801AEFA8(void) {
    if (D_801E2888->unk166 == 0 && D_801E288C->unk0 == 0) {
        D_801E2888->unk166 = 1;
        D_801E288C++;
        return 1;
    }
    return 0;
}

static void func_801AEFFC(void) {
    D_801E288C = D_801DE6AC;
    D_801E2888 = &D_801E271C;
    effectZeroWords(D_801E2888, sizeof(D_801E2888_Struct));
    D_801E2888->unk100 = D_801E270C;
    D_801E270C += 0xA000;
    D_801E2888->unk114[0] = PSX_RAM(u8, 0x801F0000);
    D_801E2888->unk114[1] = PSX_RAM(u8, 0x801F0000);
    D_801E2888->unk114[2] = PSX_RAM(u8, 0x801F0000);
    D_801E2888->unk114[3] = PSX_RAM(u8, 0x801F0000);
    D_801E2888->unk104[0] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk104[1] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk104[2] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk104[3] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk124[0] = PSX_RAM(u8, 0x801F0000);
    D_801E2888->unk124[1] = PSX_RAM(u8, 0x801F1BA0);
    D_801E2888->unk124[2] = PSX_RAM(u8, 0x801F2824);
    D_801E2888->unk124[3] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk124[4] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk124[5] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk124[6] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk124[7] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[0] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[1] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[2] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[3] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[4] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[5] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[6] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk144[7] = PSX_RAM(u8, 0x801F530C);
    D_801E2888->unk164 = 0;
    D_801E2888->unk166 = 0;
}

static void func_801AF0E4(void) {
    D_801E2888->unk0[D_801E2888->unk168] = D_801E288C->unkC;
    D_801E2888->unk80[D_801E2888->unk168] = D_801E288C->unkC + D_801E288C->unk8;
    D_801E2888->unk168++;
}

void func_801AF138(EffectEntity *entity) {
    switch (D_801E288C->unk0) {
    case 0:
        D_801E2888->unk166 = 0;
        break;
    case 1:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk100;
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEE50);
        entity->pc++;
        break;
    case 2:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk104[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF28);
        func_801AF0E4();
        entity->pc++;
        break;
    case 3:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk124[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF48);
        func_801AF0E4();
        entity->pc++;
        break;
    case 4:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk144[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF68);
        func_801AF0E4();
        entity->pc++;
        break;
    case 5:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk114[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF88);
        func_801AF0E4();
        entity->pc++;
        break;
    case 6:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk100;
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEEAC);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2888->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AF370(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E288C->unk0 == 6) {
        if (D_801E2888->unk164 == 0 && D_801E2888->unk16A != 0) {
            D_801E2888->unk16A = 0;
            D_801E288C++;
            entity->pc--;
        }
    } else if (D_801E2888->unk164 == 0) {
        D_801E288C++;
        entity->pc--;
    }
}

void func_801AF414(EffectEntity *entity) {
}

static s32 func_801AF41C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF138, func_801AF370, func_801AF414 };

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

void func_801AF4BC(EffectEntity *entity) {
    switch (D_801E288C->unk0) {
    case 0:
        D_801E2888->unk166 = 1;
        D_801E288C++;
        break;
    case 1:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk100;
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEE84);
        entity->pc++;
        break;
    case 2:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk104[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF38);
        entity->pc++;
        break;
    case 3:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk124[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF58);
        entity->pc++;
        break;
    case 4:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk144[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF78);
        entity->pc++;
        break;
    case 5:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk114[D_801E288C->unk4];
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEF98);
        entity->pc++;
        break;
    case 6:
        D_801E2888->unk164 = 1;
        D_801E288C->unkC = D_801E2888->unk100;
        func_8009B5C4(D_801E288C->unk2, D_801E288C->unkC, 0, func_801AEEF4);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2888->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AF6AC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E288C->unk0 == 6) {
        if (D_801E2888->unk164 == 0 && D_801E2888->unk16A != 0) {
            D_801E2888->unk16A = 0;
            D_801E288C++;
            entity->pc--;
        }
    } else if (D_801E2888->unk164 == 0) {
        D_801E288C++;
        entity->pc--;
    }
}

void func_801AF750(EffectEntity *entity) {
}

static s32 func_801AF758(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF4BC, func_801AF6AC, func_801AF750 };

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

void func_801AF7F8(void) {
    s32 i;
    s32 count;

    effectTextInit();
    count = D_801E2888->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        effectTextHex((u32)D_801E2888->unk0[i]);
        effectTextHex((u32)D_801E2888->unk80[i]);
        effectTextNewline();
    }
}

static void func_801AF8A8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AF904(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AF94C(EffectEntity *entity) {
}

static s32 func_801AF954(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF8A8, func_801AF904, func_801AF94C };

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

void func_801AF9F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801AFB68(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AF9F4(slot, arg0, arg1);
        }
    }
}

void func_801AFBEC(s16 arg0, s16 arg1) {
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
            func_801AF9F4(slot, arg0, arg1);
        }
    }
}

void func_801AFC84(s16 arg0, s16 arg1) {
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
            func_801AF9F4(slot, arg0, arg1);
        }
    }
}

void func_801AFD1C(func_801AFD1C_arg0 *arg0, s16 arg1) {
    func_801AF9F4(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AFD4C(func_801AFD4C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AFDD4(func_801AFDD4_arg0 *arg0, func_801AFDD4_arg1 *arg1, u16 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectMesh *mesh = &arg0->parts.unkCC;
    D_800F05F0_Entry *entry = &arg0->parts.unkDC;

    slot->unk07C = -1;
    slot->unk078 = NULL;
    slot->unk060.unk001 = 0;
    slot->unk060.unk000 = 0;
    slot->flags |= BATTLE_SLOT_FLAG_UNK02;
    slot->unk060.mesh = slot->unk060.unk008 = mesh;
    slot->unk028.word = 0x808080;
    slot->unk02C.cv = D_800E3E80;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg1 + arg1->unk04);
    mesh->parts = (u32 *)((u8 *)arg1 + arg1->unk08);
    mesh->unk008 = (u8 *)arg1 + arg1->unk0C;
    mesh->unk00C.u = (u16 *)((u8 *)arg1 + arg1->unk10);
    arg0->parts.unk13E = 0x1000;
    slot->unk084 = (u8 *)entry; // unk084 is a byte pointer in the shared slot struct
    entry->unk2 = arg2;
    entry->unk30 = (u8 *)arg1 + arg1->unk10;
}

void func_801AFE94(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AFEC8(EffectEntity *entity) {
    func_801AFDD4_arg0 *task = (func_801AFDD4_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        entity->unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801AFF64(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AFFC4(func_801AFDD4_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AFFC4_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AFFC4_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, &slot->mtx, &scratch->unk0);
    func_800BD1B4(attachment, &scratch->unk0);
    scratch->unk20.unk04 = arg1;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_801E2FD0;
    arg2 = func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * arg0->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * arg0->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = func_800BC060(slot, D_800FA5E8->unk4064, 16, arg2);
    }
    func_800B36B8(sizeof(func_801AFFC4_scratch));
    return arg2;
}


static void func_801B0268(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B0280(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B0280_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B0280_record *)(entry->unk30 + entry->unk30[arg1]);
    uv = record->unk5[arg2];
    n = record->unk0;
    for (i = 0; i < 12; i++) {
        if ((entry->unk2 >> i) & 1) {
            if (--n == -1) {
                n = i;
                break;
            }
        }
    }
    x = 832 - (n / 2) * 64;
    y = (n & 1) * 128;
    rect.x = uv[0] + x;
    rect.y = uv[1] + y + 256;
    rect.w = record->unk3;
    rect.h = record->unk4;
    func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
}

#ifdef NON_MATCHING
void func_801B0390(EffectEntity *entity) {
    EffectEntityUnk110 *table = entity->unk110;

    if (table == NULL) {
        return;
    }
    if (entity->unk132 != 0) {
        if (--entity->unk132 > 0) {
            return;
        }
        entity->unk12C++;
    }
    entity->unk130 = table[entity->unk12C].unk0;
    entity->unk132 = table[entity->unk12C].unk2;
    if (entity->unk130 == 0xFF) {
        entity->unk110 = NULL;
        return;
    }
    if (entity->unk130 == 0xFE) {
        entity->unk12C = 0;
        entity->unk130 = table[0].unk0;
        entity->unk132 = table[entity->unk12C].unk2;
    }
    func_801B0280(&((func_801AFDD4_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_D3EC", func_801B0390);
#endif

static void func_801B0470(EffectEntity *arg0, void *arg1, func_801AFDD4_arg1 *arg2, u16 arg3) {
    func_801AFDD4(effectSpawnTask(&D_801E660C, arg1, sizeof(func_801AFDD4_arg0), arg0), arg2, arg3);
}

static void func_801B04C8(SVECTOR *arg0) {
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

static void func_801B0658(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B04C8(&pos);
}

void func_801B0690(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DE71C >= 63) {
            D_801DE71C = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DE71C < 0) {
            D_801DE71C = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DE71E += 0x100;
        if (D_801DE71E > ONE) {
            D_801DE71E = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DE71E -= 0x100;
        if (D_801DE71E < 0) {
            D_801DE71E = 0;
        }
    }
    func_801B0658(arg0, D_801DE71C, D_801DE71E);
}

static void func_801B07A4(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B376C, sizeof(D_801B376C_Struct));
    D_801B376C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801B376C->unk0.vx = 0;
    D_801B376C->unk0.vy = 0;
    D_801B376C->unk0.vz = 0;
    delta.vx = D_801B376C->unk8.vx - D_801B376C->unk0.vx;
    delta.vz = D_801B376C->unk8.vz - D_801B376C->unk0.vz;
    D_801B376C->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
    effectMatrixIdentity(&D_800F1A30);
    effectMatrixRotY(&D_800F1A30, D_801B376C->unk4A);
}

static void func_801B08A4(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_801B08F0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 160;
    if (entity->pos.vx >= 1536) {
        entity->pos.vx = 1536;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B0958(EffectEntity *entity) {
}

static s32 func_801B0960(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B08A4, func_801B08F0, func_801B0958 };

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

void func_801B0A00(EffectEntity *entity) {
    if (entity->unk024 >= 46) {
        entity->pos.vx = 1536;
        entity->pc++;
    }
}

void func_801B0A2C(EffectEntity *entity) {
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

void func_801B0A88(EffectEntity *entity) {
}

static s32 func_801B0A90(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0A00, func_801B0A2C, func_801B0A88 };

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

static void func_801B0B30(D_801E59BC_Struct *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(D_801E59BC_Struct));
    arg0->unk4C = &g_effectPrimCursor;
    arg0->unk50 = &g_effectPrimCursor;
    arg0->unk40 = arg1;
    arg0->unk44 = arg2;
    arg0->unk48 = arg3;
    arg2->unk018 = 320;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk004 = arg1;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk01A = 0;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

void func_801B0BD0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E59BC_Struct *arg3) {
    SVECTOR *verts;
    EffectJoint *joints;
    u32 *part;
    s32 parts;
    BattleEffectSlot *slot;
    SVECTOR *vertex;
    func_801B0BD0_work *work;
    func_801B0BD0_triangle *triangle;
    func_801B0BD0_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    s32 head;
    MATRIX *mtx;
    s16 *stream;
    u8 *age;
    u8 shade;
    s16 angle;
    s16 size;
    s32 groups;
    s32 count;
    s32 triangles;
    s32 quads;
    s32 left;
    s32 i;
    s32 j;
    s32 k;

    head = (s32)*arg3->unk4C;
    part = arg0->parts;
    joints = arg0->skeleton->joints;
    verts = arg3->unk44->unk004;
    parts = *part;
    slot = arg3->unk48;
    work = func_800B3698(sizeof(func_801B0BD0_work));
    part++;
    age = arg3->unk5C;
    work->unk50 = slot->unk07C;
    work->unk48 = slot->unk028.word & 0xFFFFFF;
    work->unk4C = work->unk48 | 0x2C000000;
    work->unk48 |= 0x24000000;
    work->unkF4 = arg3->unk54;
    work->unkFE = 0;
    for (i = 0, shade = 0; i < 20; i++) {
        D_801E9D6C[i] = D_801E9D1C[i] = (shade << 16) + (shade << 8) + shade;
        if (i == 19) {
            D_801E9D1C[19] |= 0x24000000;
            D_801E9D6C[19] |= 0x2C000000;
        } else {
            D_801E9D1C[i] |= 0x26000000;
            D_801E9D6C[i] |= 0x2E000000;
        }
        shade += 8;
        if (shade > 128) {
            shade = 128;
        }
    }
    angle = arg3->unk58;
    for (i = 0; i < 20; i++) {
        if (i < 16) {
            left = 15 - i;
            size = left * 48;
            work->unk74[i] = rsin(angle) * size / 4096;
            work->unk9C[i] = left * 64;
            if (work->unk9C[i] > 0) {
                work->unk9C[i] = 0;
            }
            work->unkC4[i] = rcos(angle) * size / 4096;
            angle = (angle + arg3->unk5A) & 0xFFF;
        } else {
            work->unk74[i] = 0;
            work->unk9C[i] = 0;
            work->unkC4[i] = 0;
        }
    }
    gte_SetRotMatrix(&arg3->unk20);
    gte_SetTransMatrix(&arg3->unk20);
    for (i = 0; i < parts; i++) {
        vertex = verts;
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if ((work->unk50 >> i) & 1) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetLightMatrix(mtx);
                gte_ldbkdir(mtx->t[0], mtx->t[1], mtx->t[2]);
                count = *stream++;
                for (k = 0; k < count; k++) {
                    work->unk28.vx = *stream++;
                    work->unk28.vy = *stream++;
                    work->unk28.vz = *stream++;
                    gte_ldv0(&work->unk28);
                    gte_mvmva(1, 1, 0, 1, 0);
                    gte_stsv(&work->unk28);
                    *vertex++ = work->unk28;
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            triangles = *stream++;
            quads = *stream++;
            stream += 4;
            triangle = (func_801B0BD0_triangle *)stream;
            poly3 = (POLY_FT3 *)head;
            vertex = verts;
            for (j = 0; j < triangles; triangle++, j++) {
                work->unkFE++;
                work->unk38 = triangle->unk0[0] & FUNC_801B0BD0_MASK_FFF;
                work->unk3C = triangle->unk0[1] & FUNC_801B0BD0_MASK_FFF;
                work->unk40 = triangle->unk0[2] & FUNC_801B0BD0_MASK_FFF;
                work->unk54[0] = vertex[work->unk38];
                work->unk54[1] = vertex[work->unk3C];
                work->unk54[2] = vertex[work->unk40];
                work->unkF6 = (work->unk54[0].vy + work->unk54[1].vy + work->unk54[2].vy) / 3;
                age++;
                if (work->unkF6 >= work->unkF4 && *age < 19) {
                    (*age)++;
                }
                if (*age == 0) {
                    continue;
                }
                if (*age != 19) {
                    work->unkF8 = work->unk74[*age];
                    work->unkFA = work->unk9C[*age];
                    work->unkFC = work->unkC4[*age];
                    if (work->unkFE & 1) {
                        work->unkF8 *= -1;
                        work->unkFC *= -1;
                    }
                    work->unk54[0].vx += work->unkF8;
                    work->unk54[0].vy += work->unkFA;
                    work->unk54[0].vz += work->unkFC;
                    work->unk54[1].vx += work->unkF8;
                    work->unk54[1].vy += work->unkFA;
                    work->unk54[1].vz += work->unkFC;
                    work->unk54[2].vx += work->unkF8;
                    work->unk54[2].vy += work->unkFA;
                    work->unk54[2].vz += work->unkFC;
                }
                gte_ldv3c(&work->unk54[0]);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unkEC);
                if (work->unkEC <= 0) {
                    continue;
                }
                gte_avsz3();
                gte_stotz((s32 *)&work->unkF0);
                work->unkF0 >>= 2;
                gte_stsxy3_ft3(poly3);
                poly3->tag = 7 << 24;
                *(s32 *)&poly3->u0 = triangle->unk8;
                *(s32 *)&poly3->u1 = triangle->unkC;
                *(u16 *)&poly3->u2 = triangle->unk6;
                *(s32 *)&poly3->r0 = D_801E9D1C[*age];
                addPrim(&arg1[work->unkF0], poly3);
                poly3++;
            }
            quad = (func_801B0BD0_quad *)triangle;
            poly4 = (POLY_FT4 *)poly3;
            for (j = 0; j < quads; quad++, j++) {
                work->unkFE++;
                work->unk38 = quad->unk0[0] & FUNC_801B0BD0_MASK_FFF;
                work->unk3C = quad->unk0[1] & FUNC_801B0BD0_MASK_FFF;
                work->unk40 = quad->unk0[2] & FUNC_801B0BD0_MASK_FFF;
                work->unk44 = quad->unk0[3] & FUNC_801B0BD0_MASK_FFF;
                work->unk54[0] = vertex[work->unk38];
                work->unk54[1] = vertex[work->unk3C];
                work->unk54[2] = vertex[work->unk40];
                work->unk54[3] = vertex[work->unk44];
                age++;
                work->unkF6 = (work->unk54[0].vy + work->unk54[1].vy + work->unk54[2].vy + work->unk54[3].vy) / 4;
                if (work->unkF6 >= work->unkF4 && *age < 19) {
                    (*age)++;
                }
                if (*age == 0) {
                    continue;
                }
                if (*age != 19) {
                    work->unkF8 = work->unk74[*age];
                    work->unkFA = work->unk9C[*age];
                    work->unkFC = work->unkC4[*age];
                    if (work->unkFE & 1) {
                        work->unkF8 *= -1;
                        work->unkFC *= -1;
                    }
                    work->unk54[0].vx += work->unkF8;
                    work->unk54[0].vy += work->unkFA;
                    work->unk54[0].vz += work->unkFC;
                    work->unk54[1].vx += work->unkF8;
                    work->unk54[1].vy += work->unkFA;
                    work->unk54[1].vz += work->unkFC;
                    work->unk54[2].vx += work->unkF8;
                    work->unk54[2].vy += work->unkFA;
                    work->unk54[2].vz += work->unkFC;
                    work->unk54[3].vx += work->unkF8;
                    work->unk54[3].vy += work->unkFA;
                    work->unk54[3].vz += work->unkFC;
                }
                gte_ldv3c(&work->unk54[0]);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unkEC);
                if (work->unkEC <= 0) {
                    continue;
                }
                gte_stsxy3_ft3(poly4);
                gte_ldv0(&work->unk54[3]);
                gte_rtps();
                gte_stsxy(&poly4->x3);
                gte_avsz4();
                gte_stotz((s32 *)&work->unkF0);
                work->unkF0 >>= 2;
                poly4->tag = 9 << 24;
                *(s32 *)&poly4->u0 = quad->unk8;
                *(s32 *)&poly4->u1 = quad->unkC;
                *(u16 *)&poly4->u2 = quad->unk10;
                *(u16 *)&poly4->u3 = quad->unk12;
                *(s32 *)&poly4->r0 = D_801E9D6C[*age];
                addPrim(&arg1[work->unkF0], poly4);
                poly4++;
            }
            head = (s32)poly4;
        }
    }
    *arg3->unk4C = (void *)head;
    func_800B36B8(sizeof(func_801B0BD0_work));
}

void func_801B1814(D_801E59BC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unk48;
    struct EffectAttachment *attachment = &slot->unk060;
    struct EffectAttachment *other;

    arg0->unk0 = slot->mtx;
    func_800BC420(attachment);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk0, &arg0->unk20);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk0.t);
    gte_rt();
    gte_stlvnl(arg0->unk20.t);
    *arg0->unk4C = (void *)func_800BC060(slot, &D_800FA5E8->ot[4095], 16, (s32)*arg0->unk4C);
    func_801B0BD0(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801B0BD0(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

static void func_801B1A60(func_801AFDD4_arg0 *arg0) {
    func_801B0B30(&D_801E9A9C, D_801E7B5C, &D_801E7B2C, &arg0->parts.unk30);
    arg0->entity.flags |= EFFECT_FLAG_UNK08;
    D_801E9A9C.unk54 = 0;
    D_801E9A9C.unk5A = 256;
}

static void func_801B1ACC(func_801AFDD4_arg0 *arg0) {
    BattleEffectSlot *slot;
    D_801E59BC_Struct *state;
    func_800BB368_out *table;

    if (arg0->entity.flags & EFFECT_FLAG_DONE) {
        return;
    }
    if (arg0->entity.flags & EFFECT_FLAG_UNK08) {
        slot = &arg0->parts.unk30;
        state = &D_801E9A9C; // the match needs this address loaded before the calls
        RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
        slot->mtx.t[0] = slot->pos.vx;
        slot->mtx.t[1] = slot->pos.vy;
        slot->mtx.t[2] = slot->pos.vz;
        ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
        func_801B1814(state);
    } else {
        table = D_801E358C; // the match needs the table address loaded before the cursor
        g_effectPrimCursor = (void *)func_801AFFC4(arg0, table, (s32)g_effectPrimCursor);
    }
}

void func_801B1B8C(func_801AFDD4_arg0 *arg0) {
    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk30.pos = D_801B376C->unk0;
    arg0->parts.unk30.facing = D_801B376C->unk4A;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801AFE94(&arg0->entity, 0);
    func_801B1A60(arg0);
    arg0->entity.pc++;
}

void func_801B1C20(func_801AFDD4_arg0 *arg0) {
    D_801E9A9C.unk54 -= 72;
    D_801E9A9C.unk58 = (D_801E9A9C.unk58 + D_801E9A9C.unk5A) & 0xFFF;
    if (D_801E9A9C.unk54 < -1279) {
        arg0->parts.unk134 = 16;
        arg0->entity.pc++;
    }
}

void func_801B1C78(func_801AFDD4_arg0 *arg0) {
    D_801E9A9C.unk58 = (D_801E9A9C.unk58 + D_801E9A9C.unk5A) & 0xFFF;
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.flags &= ~EFFECT_FLAG_UNK08;
        arg0->entity.pc++;
    }
}

void func_801B1CD8(func_801AFDD4_arg0 *arg0) {
    if (func_801A0298(4) != 0) {
        func_801AED9C(0);
        arg0->entity.pc++;
    } else {
        func_801AED9C(1);
    }
}

void func_801B1D30(func_801AFDD4_arg0 *arg0) {
    if (func_801A0360(4) != 0) {
        func_801AFE94(&arg0->entity, 1);
        arg0->entity.pc++;
    }
}

void func_801B1D7C(func_801AFDD4_arg0 *arg0) {
    if (func_801AFF64(&arg0->entity) == 1) {
        func_801AFE94(&arg0->entity, 2);
        arg0->entity.pc++;
    }
}

void func_801B1DC8(func_801AFDD4_arg0 *arg0) {
    SVECTOR pos;

    func_800B3960(&arg0->parts.unk30, 27, 0, &pos);
    pos.vx -= arg0->parts.unk30.pos.vx;
    pos.vy -= arg0->parts.unk30.pos.vy;
    pos.vz -= arg0->parts.unk30.pos.vz;
    func_801AFEC8(&arg0->entity);
    if (arg0->entity.unk138 > 0) {
        func_801AFE94(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

void func_801B1E68(func_801AFDD4_arg0 *arg0) {
    if (func_801AFF64(&arg0->entity) == 1) {
        func_801AFE94(&arg0->entity, 4);
        arg0->parts.unk134 = 7;
        arg0->entity.pc++;
    }
}

void func_801B1EB8(func_801AFDD4_arg0 *arg0) {
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.pc++;
    }
}

void func_801B1EEC(func_801AFDD4_arg0 *arg0) {
    arg0->parts.unk13A += 256;
    if (arg0->parts.unk13A >= ONE) {
        arg0->parts.unk13A = ONE;
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
    arg0->parts.unk13C = arg0->parts.unk13A;
    func_801AFD1C((func_801AFD1C_arg0 *)arg0, 3);
    func_801AFD4C((func_801AFD4C_arg0 *)arg0);
}

void func_801B1F6C(func_801AFDD4_arg0 *arg0) {
}

s32 func_801B1F74(func_801AFDD4_arg0 *arg0) {
    void (*handlers[11])(func_801AFDD4_arg0 *) = {
        func_801B1B8C, func_801B1C20, func_801B1C78, func_801B1CD8, func_801B1D30, func_801B1D7C,
        func_801B1DC8, func_801B1E68, func_801B1EB8, func_801B1EEC, func_801B1F6C
    };

    handlers[arg0->entity.pc](arg0);
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        func_801B1ACC(arg0);
    }
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

static void func_801B2064(EffectEntity *entity) {
    entity->unk04C = &D_801B3934;
    entity->unk052 = 16;
    entity->pc++;
}

static void func_801B2088(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B20D0(EffectEntity *entity) {
}

s32 func_801B20D8(EffectEntity *entity) {
    func_801B20D8_task *task = (func_801B20D8_task *)entity;
    EffectHandler handlers[3] = { func_801B2064, func_801B2088, func_801B20D0 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        task->unk8C[i].vx -= task->unk8C[i].vx / 16;
        task->unk8C[i].vy -= task->unk8C[i].vy / 16;
        task->unk8C[i].vz -= task->unk8C[i].vz / 16;
        task->unk6C[i].vx += task->unk8C[i].vx / 16;
        task->unk6C[i].vy += task->unk8C[i].vy / 16;
        task->unk6C[i].vz += task->unk8C[i].vz / 16;
        entity->pos = task->unk6C[i];
        func_801A5AD8(entity);
    }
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

void func_801B2270(EffectEntity *entity) {
    entity->pos = D_801B376C->unk0;
    entity->pos.vy = 0;
    entity->pc++;
}

void func_801B22B0(EffectEntity *entity) {
    func_801B20D8_task *task;
    s16 dist;
    s32 angle;
    s32 i;

    entity->pos.vy = D_801E9A9C.unk54 + 256;
    if (entity->pos.vy >= 0) {
        entity->pos.vy = 0;
    }
    if (!(entity->unk024 & 1)) {
        task = effectSpawnTask(&D_801E61EC, func_801B20D8, sizeof(func_801B20D8_task), entity);
        for (i = 0; i < 4; i++) {
            dist = rand() & 0xFF;
            dist += 256;
            angle = rand() & 0xFFF;
            task->unk6C[i] = entity->pos;
            task->unk6C[i].vx += rsin(angle) * dist / 4096;
            task->unk6C[i].vy += (rand() & 0xFF) - 128;
            task->unk6C[i].vz += rcos(angle) * dist / 4096;
            task->unk8C[i].vx = (rand() & 0x3FF) - 512;
            task->unk8C[i].vy = (rand() & 0x3FF) - 512;
            task->unk8C[i].vz = (rand() & 0x3FF) - 512;
        }
    }
    if (entity->unk024 >= 40) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B245C(EffectEntity *entity) {
}

static s32 func_801B2464(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B2270, func_801B22B0, func_801B245C };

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

void func_801B2504(func_801A548C_arg0 *arg0) {
    s32 scale;

    arg0->unk4C = D_801B3AFC;
    scale = rand() % 1023 + 3072;
    arg0->unk50 = ONE;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = scale;
    arg0->unk44.vy = rand() & 0xFFF;
    arg0->unk44.vx = rand() % 768 - 384;
    arg0->unk44.vz = rand() % 768 - 384;
    arg0->pc++;
}

void func_801B2608(func_801A548C_arg0 *arg0) {
    arg0->unk50 -= 1024;
    if (arg0->unk50 <= 0) {
        arg0->unk50 = 0;
        arg0->unk54 = 1;
        arg0->pc++;
    }
}

void func_801B2640(func_801A548C_arg0 *arg0) {
    if (--arg0->unk54 <= 0) {
        arg0->pc++;
    }
}

void func_801B2674(func_801A548C_arg0 *arg0) {
    arg0->unk50 += 1024;
    if (arg0->unk50 >= ONE) {
        arg0->unk50 = ONE;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801B26BC(func_801A548C_arg0 *arg0) {
}

s32 func_801B26C4(EffectEntity *entity) {
    func_801A548C_arg0 *task = (func_801A548C_arg0 *)entity;
    void (*handlers[5])(func_801A548C_arg0 *) = {
        func_801B2504, func_801B2608, func_801B2640, func_801B2674, func_801B26BC
    };

    handlers[entity->pc](task);
    task->unk44.vy = (task->unk44.vy + 128) & 0xFFF;
    func_801A548C(task);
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

void func_801B278C(EffectEntity *entity) {
    entity->pos = D_801B376C->unk0;
    entity->pos.vy = 0;
    entity->pc++;
}

void func_801B27CC(EffectEntity *entity) {
    EffectEntity *child;

    entity->pos.vy = D_801E9A9C.unk54 + 256;
    if (!(entity->unk024 & 1)) {
        child = effectSpawnTask(&D_801E64BC, func_801B26C4, sizeof(func_801A548C_arg0), entity);
        child->pos = entity->pos;
    }
    if (entity->unk024 >= 35) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B2874(EffectEntity *entity) {
}

static s32 func_801B287C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B278C, func_801B27CC, func_801B2874 };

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

void func_801B291C(EffectEntity *entity) {
    func_800BB084(D_801EE1F0);
    func_800BB084(D_801F6610);
    entity->unk040.vz = 12;
    entity->pc++;
}

void func_801B296C(EffectEntity *entity) {
    if (func_801A0298(1) != 0) {
        entity->pc++;
    }
}

void func_801B29B0(EffectEntity *entity) {
    if (func_801A0360(1) != 0) {
        func_800C4764(D_801B3770, 0, 128);
        entity->pc++;
    }
}

static void func_801B2A04(EffectEntity *entity) {
    if (func_801AEFA8() == 1) {
        entity->pc++;
    }
}

void func_801B2A48(EffectEntity *entity) {
    if (func_801A0298(2) != 0) {
        entity->pc++;
    }
}

void func_801B2A8C(EffectEntity *entity) {
    if (D_801E2888->unk166 == 0) {
        entity->pc++;
    }
}

void func_801B2AC0(EffectEntity *entity) {
    if (func_801A0298(3) != 0) {
        entity->pc++;
    }
}

void func_801B2B04(EffectEntity *entity) {
    if (func_801A0360(4) != 0) {
        entity->pc++;
    }
}

static void func_801B2B48(EffectEntity *entity) {
    if (D_801B376C->unk46 >= 46) {
        entity->pc++;
    }
}

void func_801B2B80(EffectEntity *entity) {
    if (func_801A0298(5) != 0) {
        entity->pc++;
    }
}

void func_801B2BC4(EffectEntity *entity) {
    if (func_801A0360(5) != 0) {
        entity->unk040.vz = 1;
        entity->pc++;
    }
}

void func_801B2C08(EffectEntity *entity) {
    if (--entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801B2C3C(EffectEntity *entity) {
    if (func_801A0298(6) != 0) {
        D_801B376C->unk48 = 1;
        entity->pc++;
    }
}

static void func_801B2C8C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2CA8(EffectEntity *entity) {
}

s32 func_801B2CB0(EffectEntity *entity) {
    EffectHandler handlers[15] = {
        func_801B291C, func_801B296C, func_801B29B0, func_801B2A04, func_801B2A48,
        func_801B2A8C, func_801B2AC0, func_801B2B04, func_801B2B48, func_801B2B80,
        func_801B2BC4, func_801B2C08, func_801B2C3C, func_801B2C8C, func_801B2CA8
    };

    func_801A02DC(entity);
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

void func_801B2D8C(EffectEntity *entity) {
}

void func_801B2D94(EffectEntity *entity) {
    func_801B2D94_task *task;

    switch (D_801B376C->unk40) {
    case 2:
        effectStartChildScript(entity, func_801AF954, D_801E9DBC, 0, 45, 2);
        func_801AFDD4(effectSpawnTask(&D_801E660C, func_801B1F74, sizeof(func_801AFDD4_arg0), entity), &D_801DE720, 3);
        effectSpawnTask(&D_801E61EC, func_801B2464, 176, entity);
        effectSpawnTask(&D_801E64BC, func_801B287C, 88, entity);
        effectSpawnTask(&D_801E61EC, func_801B0960, 176, entity);
        break;
    case 4:
        func_801AE3C4(entity, func_801AECFC, (EffectPoseModel *)D_801E2888->unk124[0], 192, 0, 0);
        task = effectSpawnTask(&D_801E2CDC, func_801A2594, sizeof(func_801B2D94_task), entity);
        task->unk34 = D_801E26EC;
        task->unk38 = 26;
        effectSpawnTask(&D_801E61EC, func_801B0A90, 176, entity);
        break;
    }
}

void func_801B2F08(EffectEntity *entity) {
    func_801B07A4(entity);
    func_801AEFFC();
    effectSpawnTask(&D_801E28FC, func_801AF41C, 48, entity);
    effectSpawnTask(&D_801E2A4C, func_801B2CB0, 72, entity);
    entity->pc++;
}

void func_801B2F80(EffectEntity *entity) {
    if (D_801B376C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B3000(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B376C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B3040(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3068(EffectEntity *entity) {
}

static s32 func_801B3070(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B2F08, func_801B2F80, func_801B3000,
                                  func_801B3040, func_801B3068 };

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

static void func_801B3130(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3144(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3158(EffectEntity *entity) {
    if (entity->wait == 0) {

        // both banks are carved out of the same byte arena
        g_effectEmitterBank = (EffectEmitter *)D_801E270C;
        D_801E270C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E270C;
        D_801E270C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B31C4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E322C, func_801B3070, 0x58, entity);
    entity->pc++;
}

static void func_801B321C(EffectEntity *entity) {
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

static void func_801B327C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B3290(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B32B8(EffectEntity *entity) {
    func_800B2FF8(D_801B5610, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B32FC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3324(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3340(EffectEntity *entity) {
}

s32 func_801B3348(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B3130, func_801B3144, func_801B3158, func_801B31C4, func_801B321C,
        func_801B327C, func_801B3290, func_801B32B8, func_801B32FC, func_801B3324,
        func_801B3340
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E2FD4;
        D_801E2FD0 = (s32)D_801E2FDC;
    } else {
        g_effectPrimCursor = D_801E2FD8;
        D_801E2FD0 = (s32)D_801E2FE0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E322C);
    entity->unk05E += func_800B2B68(&D_801E2A4C);
    entity->unk05E += func_800B2B68(&D_801E28FC);
    entity->unk05E += func_800B2B68(&D_801E660C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E61EC);
    entity->unk05E += func_800B2B68(&D_801E64BC);
    entity->unk05E += func_800B2B68(&D_801E732C);
    entity->unk05E += func_800B2B68(&D_801E2CDC);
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
