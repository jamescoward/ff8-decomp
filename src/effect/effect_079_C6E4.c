/**
 * @file effect_079_C6E4.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/effect_079_C6E4.h"
#include "effect.h"
#include "memcard_utils.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A520C.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_079_B544.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/step.h"
#include "battle/bc_object10.h"
#include "effect/effect_079.h"
#include "effect/effect_079_6404.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/rot.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"
#include "snd_init.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_079_1F2C.h"

void func_801B0714(EffectEntity *entity);

s32 func_801B28F8(EffectEntity *entity);

void func_801AF9F8(EffectEntity *entity);

static s32 func_801AE670(EffectEntity *entity);

void func_801AE24C(void);

static void func_801ADFEC(s32 arg0);

void func_801B2F0C(EffectEntity *entity);

void func_801B2F70(EffectEntity *entity);

void func_801B2FC8(EffectEntity *entity);

void func_801B309C(EffectEntity *entity);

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
} func_801AF4D4_record;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ EffectRenderPart *unk60;
    /** 0x64 */ BattleEffectSlot *unk64;
    /** 0x68 */ void **unk68;
    /** 0x6C */ void **unk6C;
    /** 0x70 */ SVECTOR unk70;
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ u8 pad80[0x90 - 0x80];
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s16 unk94;
    /** 0x96 */ u8 pad96[0x98 - 0x96];
    /** 0x98 */ SVECTOR unk98;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ s16 unkA2;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
    /** 0xA8 */ s16 unkA8;
    /** 0xAA */ u8 padAA[0xAC - 0xAA];
    /** 0xAC */ VECTOR unkAC;
    /** 0xBC */ SVECTOR unkBC;
    /** 0xC4 */ u8 padC4[0xC6 - 0xC4];
    /** 0xC6 */ s16 unkC6;
    /** 0xC8 */ u8 padC8[0xD0 - 0xC8];
    /** 0xD0 */ s16 unkD0;
} D_801EA26C_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
} func_801B0CF0_vertex;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24[4];
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ u8 pad3C[0x4C - 0x3C];
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ u8 pad64[0x78 - 0x64];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ u32 unk90;
    /** 0x94 */ u32 unk94;
    /** 0x98 */ u32 unk98;
    /** 0x9C */ u16 unk9C;
    /** 0x9E */ u16 unk9E;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ s16 unkA2;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
} func_801B0CF0_scratch;

extern D_801EA26C_Struct D_801EA26C;

extern func_801B0CF0_vertex D_801E476C[];

extern EffectRenderPart D_801E473C;

extern EffectPoseTables D_801EA370;

extern EffectPoseTables D_801F1E88;

extern u8 D_801B34D0[];

void func_801B1A20(EffectEntity *entity, D_801EA26C_Struct *arg1);

void func_801B1C10(EffectEntity *entity, s16 arg1);

void func_801B1B94(EffectEntity *arg0);

static void func_801B17D8(D_801EA26C_Struct *arg0);

static void func_801B0CF0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801EA26C_Struct *arg3);

static void func_801AF8AC(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x2C0-byte task that func_801AD5F8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[139];
} func_801AD5F8_task;

typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[1];
    /** 0x74 */ u8 pad74[0xB4 - 0x74];
} func_801B062C_task;

// The task keeps two points and how far each moves at 0x6C and 0x8C, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[2];
    /** 0x7C */ u8 pad7C[0x8C - 0x7C];
    /** 0x8C */ SVECTOR unk8C[2];
    /** 0x9C */ u8 pad9C[0xB4 - 0x9C];
} func_801AFB74_arg0;

typedef struct {
    /** 0x00 */ EffectPoseModel unk0;
    /** 0x08 */ s32 unk8[1]; // byte offsets from the start of this struct
} func_801AC7E8_model;

// The start of a pose buffer, which the tasks keep as an array of words.
typedef struct {
    /** 0x00 */ func_801AC7E8_model *unk0;
} func_801AC7E8_arg0;

typedef void (*func_801ACFD8_arg1)(func_801AC7E8_arg0 *arg0, EffectPartPose *arg1, func_801A66E0_arg2 *arg2);

static s32 func_801ACFD8(s32 *arg0, func_801ACFD8_arg1 arg1, func_801A66E0_arg2 *arg2);

static void func_801AC7E8(func_801AC7E8_arg0 *arg0, EffectPartPose *arg1, func_801A66E0_arg2 *arg2);

s32 func_801AD670(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AEFA0_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AEF70_arg0;

void func_801AEC48(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AF028_arg1;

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
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801AF028_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AF218_scratch;

s32 func_801AF218(func_801AF028_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_801AF028(func_801AF028_arg0 *arg0, func_801AF028_arg1 *arg1, u16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801ACFD8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801ACFD8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801ACFD8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801ACFD8_colour *colour;
    func_801ACFD8_depth *depth;
    func_801ACFD8_anim *anim;
} func_801ACFD8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ACFD8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801ACFD8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801ACFD8_depthKey *depth;
    func_801ACFD8_animKey *anim;
} func_801ACFD8_table;

static s32 *func_801ACDCC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801ACD64_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801ACD64_arg1;

static void func_801ACD64(s32 arg0, func_801ACD64_arg1 *arg1, s32 *arg2);

#define FUNC_801ACCFC_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801ACCFC_arg1;

static void func_801ACCFC(s32 arg0, func_801ACCFC_arg1 *arg1, s16 *arg2);

s32 func_801AE1F8(void);

static void func_801AF71C(SVECTOR *arg0);

static s32 func_801B2CD8(EffectEntity *entity);

void func_801B04FC(EffectEntity *entity);

void func_801B0498(EffectEntity *entity);

void func_801B0414(EffectEntity *entity);

void func_801B03B4(EffectEntity *entity);

void func_801B2CD0(EffectEntity *entity);

void func_801B2CA8(EffectEntity *entity);

void func_801B2C68(EffectEntity *entity);

void func_801B2BE8(EffectEntity *entity);

void func_801B2B70(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B0B3C(EffectEntity *entity);

void func_801B0AE0(EffectEntity *entity);

void func_801B0AB4(EffectEntity *entity);

void func_801B0A0C(EffectEntity *entity);

static void func_801B09A4(EffectEntity *entity);

static void func_801B0958(EffectEntity *entity);

void func_801B08B0(EffectEntity *entity);

void func_801B0854(EffectEntity *entity);

void func_801B083C(EffectEntity *entity);

void func_801AFF0C(EffectEntity *entity);

void func_801AFEB0(EffectEntity *entity);

void func_801AFCD4(EffectEntity *entity);

void func_801B01EC(EffectEntity *entity, s16 arg1, s16 arg2);

void func_801AFE98(EffectEntity *entity);

void func_801AEBA0(EffectEntity *entity);

void func_801AEB58(EffectEntity *entity);

static void func_801AEAFC(EffectEntity *entity);

void func_801AE9A4(EffectEntity *entity);

void func_801AE900(EffectEntity *entity);

void func_801AE710(EffectEntity *entity);

void func_801AE668(EffectEntity *entity);

void func_801AE5C4(EffectEntity *entity);

void func_801AE38C(EffectEntity *entity);

void func_801ADF44(EffectEntity *entity);

void func_801ADED0(EffectEntity *entity);

void func_801ADE44(EffectEntity *entity);

void func_801ADD9C(EffectEntity *entity);

void func_801ADD54(EffectEntity *entity);

void func_801ADC98(EffectEntity *entity);

void func_801ADBF0(EffectEntity *entity);

void func_801ADB7C(EffectEntity *entity);

void func_801ADADC(EffectEntity *entity);

void func_801ADA34(EffectEntity *entity);

void func_801AD9EC(EffectEntity *entity);

void func_801AD930(EffectEntity *entity);

extern u8 D_801EA36C;

extern u8 D_801F398C[];

extern u8 D_801F5594[];

void func_801AC6E4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_801AC7E8(func_801AC7E8_arg0 *arg0, EffectPartPose *arg1, func_801A66E0_arg2 *arg2) {
    func_801A4EC0_arg0 *prim;
    func_801AC7E8_model *model;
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
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    model = arg0->unk0;
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    // The primitive keeps the animation as a stream of words, and its vertices as words that are indexed one by one.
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
        // The match needs anim read back from the primitive here.
        func_801AC6E4((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, arg2->unk48);
        prim->unk4 = (u32 *)arg2->unk48;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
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
        gte_SetRotMatrix(&arg2->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&arg2->unk0, &m);
    }
    m.t[0] += arg2->unk0.t[0];
    m.t[1] += arg2->unk0.t[1];
    m.t[2] += arg2->unk0.t[2];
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
    prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk10 = arg2->unk58;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    D_800FA5F0 = (s32)func_801A4EC0(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801ACB7C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801ACCFC(s32 arg0, func_801ACCFC_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACCFC_END) {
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

static void func_801ACD64(s32 arg0, func_801ACD64_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801ACD64_END) {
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

static s32 *func_801ACDCC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801DE150 != 0) {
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
        func_801ACD64(arg4, (func_801ACD64_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801ACD64(arg4, (func_801ACD64_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801ACD64(arg4, (func_801ACD64_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801ACFD8(s32 *arg0, func_801ACFD8_arg1 arg1, func_801A66E0_arg2 *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801ACFD8_table depthTab;
    func_801ACFD8_table animTab;
    u8 *entry;
    func_801ACFD8_slot slot;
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
        slot.word = func_801ACDCC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801ACDCC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801ACDCC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801DE150 != 0) {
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
            func_801ACCFC(arg0[1], (func_801ACCFC_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801ACCFC(arg0[1], (func_801ACCFC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801ACCFC(arg0[1], (func_801ACCFC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801DE150 == 0) {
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
                if (depthKey == FUNC_801ACCFC_END) {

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
            if (D_801DE150 == 0) {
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
                if (animKey == FUNC_801ACCFC_END) {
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
        arg1((func_801AC7E8_arg0 *)arg0, &part, arg2);
    }
    if (D_801DE150 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_801AD5F8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801AD5F8_task *task;

    task = effectSpawnTask(&D_801E472C, arg1, sizeof(func_801AD5F8_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801AD670(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801DF1CC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801ACFD8(arg0->unk94, func_801AC7E8, &req);
}

void func_801AD7A0(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801DF1CC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801ACFD8(arg0->unk94, func_801AC7E8, &req);
}

void func_801AD8CC(EffectEntity *entity) {
    func_801AD5F8_task *task = (func_801AD5F8_task *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801DF1CC;
    func_801ACFD8(task->unk94, func_801AC7E8, &req);
}

void func_801AD930(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;

    slot = &D_800EF2D0[arg0->unk2C];
    func_801ACB7C(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk1C = slot->pos;
    arg0->unk88 = -0x200;
    arg0->unk1C.vy -= 0x800;
    func_801AD670(arg0);
    arg0->unk29++;
}

void func_801AD9EC(EffectEntity *entity) {
    if (func_801AD670((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADA34(EffectEntity *entity) {
}

static s32 func_801ADA3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AD930, func_801AD9EC, func_801ADA34 };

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

void func_801ADADC(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    if (arg0->unk24 >= 4) {
        func_801ACB7C(arg0->unk74, arg0->unk94, arg0->unk78);
        arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
        arg0->unk1C = D_801EA26C.unk78;
        arg0->unk88 = -0x200;
        func_801AD670(arg0);
        arg0->unk29++;
    }
}

void func_801ADB7C(EffectEntity *entity) {
    entity->pos = D_801EA26C.unk78;
    if (func_801AD670((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADBF0(EffectEntity *entity) {
}

static s32 func_801ADBF8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADADC, func_801ADB7C, func_801ADBF0 };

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

void func_801ADC98(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot;

    slot = &D_800EF2D0[arg0->unk2C];
    func_801ACB7C(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk1C = slot->pos;
    arg0->unk88 = -0x200;
    arg0->unk1C.vy -= 0x800;
    func_801AD670(arg0);
    arg0->unk29++;
}

void func_801ADD54(EffectEntity *entity) {
    if (func_801AD670((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADD9C(EffectEntity *entity) {
}

static s32 func_801ADDA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADC98, func_801ADD54, func_801ADD9C };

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

void func_801ADE44(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    func_801ACB7C(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk1C = D_801EA26C.unk78;
    arg0->unk88 = -0x200;
    func_801AD670(arg0);
    arg0->unk29++;
}

void func_801ADED0(EffectEntity *entity) {
    entity->pos = D_801EA26C.unk78;
    if (func_801AD670((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ADF44(EffectEntity *entity) {
}

static s32 func_801ADF4C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ADE44, func_801ADED0, func_801ADF44 };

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

static void func_801ADFEC(s32 arg0) {
    if (arg0 == 0) {
        if (D_801DE14C == 1) {
            D_801DE14C = 0;
            D_801DE150 = 0;
            func_800C5338(0);
        }
    } else if (D_801DE14C == 0) {
        D_801DE14C = 1;
        D_801DE150 = 1;
        func_800C5338(1);
    }
}

void func_801AE058(s32 arg0) {
    if (arg0 == 0) {
        if (D_801DE14C == 1) {
            D_801DE14C = 0;
            D_801DE150 = 0;
        }
    } else if (D_801DE14C == 0) {
        D_801DE14C = 1;
        D_801DE150 = 1;
    }
}

void func_801AE0A0(s32 arg0) {
    func_800BB084(D_801DE2DC->unkC);
    D_801DE2D8->unk164 = 0;
}

void func_801AE0D4(s32 arg0) {
    D_801DE2D8->unk100 += D_801DE2DC->unk8;
    D_801DE2D8->unk164 = 0;
}

void func_801AE0FC(s32 arg0) {
    func_800C49A8(D_801DE2DC->unkC, &D_801DE2D8->unk16A);
    D_801DE2D8->unk164 = 0;
}

void func_801AE144(s32 arg0) {
    D_801DE2D8->unk100 += D_801DE2DC->unk8;
    D_801DE2D8->unk16A = 1;
    D_801DE2D8->unk164 = 0;
}

void func_801AE178(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE188(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE198(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1A8(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1B8(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1C8(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1D8(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

void func_801AE1E8(s32 arg0) {
    D_801DE2D8->unk164 = 0;
}

s32 func_801AE1F8(void) {
    if (D_801DE2D8->unk166 != 0) {
        return 0;
    }
    if (D_801DE2DC->unk0 != 0) {
        return 0;
    }
    D_801DE2D8->unk166 = 1;
    D_801DE2DC++;
    return 1;
}

void func_801AE24C(void) {
    D_801DE2DC = D_801DE0D8;
    D_801DE2D8 = &D_801DE16C;
    effectZeroWords(D_801DE2D8, sizeof(D_801DE2D8_Struct));
    D_801DE2D8->unk100 = D_801DE15C;
    D_801DE15C += 0xA000;
    D_801DE2D8->unk114[0] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk114[1] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk114[2] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk114[3] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk104[0] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk104[1] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk104[2] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk104[3] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk124[0] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk124[1] = PSX_RAM(u8, 0x801F74AC);
    D_801DE2D8->unk124[2] = PSX_RAM(u8, 0x801F86A8);
    D_801DE2D8->unk124[3] = PSX_RAM(u8, 0x801F9868);
    D_801DE2D8->unk124[4] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk124[5] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk124[6] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk124[7] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[0] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[1] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[2] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[3] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[4] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[5] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[6] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk144[7] = PSX_RAM(u8, 0x801F6000);
    D_801DE2D8->unk164 = 0;
    D_801DE2D8->unk166 = 0;
}

static void func_801AE338(void) {
    D_801DE2D8->unk0[D_801DE2D8->unk168] = D_801DE2DC->unkC;
    D_801DE2D8->unk80[D_801DE2D8->unk168] = D_801DE2DC->unkC + D_801DE2DC->unk8;
    D_801DE2D8->unk168++;
}

void func_801AE38C(EffectEntity *entity) {
    switch (D_801DE2DC->unk0) {
    case 0:
        D_801DE2D8->unk166 = 0;
        break;
    case 1:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk100;
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE0A0);
        entity->pc++;
        break;
    case 2:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk104[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE178);
        func_801AE338();
        entity->pc++;
        break;
    case 3:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk124[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE198);
        func_801AE338();
        entity->pc++;
        break;
    case 4:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk144[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE1B8);
        func_801AE338();
        entity->pc++;
        break;
    case 5:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk114[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE1D8);
        func_801AE338();
        entity->pc++;
        break;
    case 6:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk100;
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE0FC);
        entity->pc++;
        break;
    case 0xFF:
        D_801DE2D8->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AE5C4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801DE2DC->unk0 == 6) {
        if (D_801DE2D8->unk164 == 0 && D_801DE2D8->unk16A != 0) {
            D_801DE2D8->unk16A = 0;
            D_801DE2DC++;
            entity->pc--;
        }
    } else if (D_801DE2D8->unk164 == 0) {
        D_801DE2DC++;
        entity->pc--;
    }
}

void func_801AE668(EffectEntity *entity) {
}

static s32 func_801AE670(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE38C, func_801AE5C4, func_801AE668 };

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

void func_801AE710(EffectEntity *entity) {
    switch (D_801DE2DC->unk0) {
    case 0:
        D_801DE2D8->unk166 = 1;
        D_801DE2DC++;
        break;
    case 1:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk100;
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE0D4);
        entity->pc++;
        break;
    case 2:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk104[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE188);
        entity->pc++;
        break;
    case 3:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk124[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE1A8);
        entity->pc++;
        break;
    case 4:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk144[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE1C8);
        entity->pc++;
        break;
    case 5:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk114[D_801DE2DC->unk4];
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE1E8);
        entity->pc++;
        break;
    case 6:
        D_801DE2D8->unk164 = 1;
        D_801DE2DC->unkC = D_801DE2D8->unk100;
        func_8009B5C4(D_801DE2DC->unk2, D_801DE2DC->unkC, 0, func_801AE144);
        entity->pc++;
        break;
    case 0xFF:
        D_801DE2D8->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801AE900(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801DE2DC->unk0 == 6) {
        if (D_801DE2D8->unk164 == 0 && D_801DE2D8->unk16A != 0) {
            D_801DE2D8->unk16A = 0;
            D_801DE2DC++;
            entity->pc--;
        }
    } else if (D_801DE2D8->unk164 == 0) {
        D_801DE2DC++;
        entity->pc--;
    }
}

void func_801AE9A4(EffectEntity *entity) {
}

static s32 func_801AE9AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AE710, func_801AE900, func_801AE9A4 };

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

void func_801AEA4C(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801DE2D8->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801DE2D8->unk0[i]);
        effectTextHex((u32)D_801DE2D8->unk80[i]);
        effectTextNewline();
    }
}

static void func_801AEAFC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AEB58(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AEBA0(EffectEntity *entity) {
}

static s32 func_801AEBA8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AEAFC, func_801AEB58, func_801AEBA0 };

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

void func_801AEC48(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801AEDBC(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AEC48(slot, arg0, arg1);
        }
    }
}

void func_801AEE40(s16 arg0, s16 arg1) {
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
            func_801AEC48(slot, arg0, arg1);
        }
    }
}

void func_801AEED8(s16 arg0, s16 arg1) {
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
            func_801AEC48(slot, arg0, arg1);
        }
    }
}

void func_801AEF70(func_801AEF70_arg0 *arg0, s16 arg1) {
    func_801AEC48(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AEFA0(func_801AEFA0_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AF028(func_801AF028_arg0 *arg0, func_801AF028_arg1 *arg1, u16 arg2) {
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

void func_801AF0E8(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AF11C(EffectEntity *entity) {
    func_801AF028_arg0 *task = (func_801AF028_arg0 *)entity;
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

s32 func_801AF1B8(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AF218(func_801AF028_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AF218_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AF218_scratch));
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
    scratch->unk20.unk10 = D_800FA4FC;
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
    func_800B36B8(sizeof(func_801AF218_scratch));
    return arg2;
}


static void func_801AF4BC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AF4D4(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AF4D4_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AF4D4_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801AF5E4(EffectEntity *entity) {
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
    func_801AF4D4((BattleEffectSlot *)&entity->unk030, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_C6E4", func_801AF5E4);
#endif

static void func_801AF6C4(EffectEntity *arg0, void *arg1, func_801AF028_arg1 *arg2, u16 arg3) {
    func_801AF028(effectSpawnTask(&D_801E3C1C, arg1, sizeof(func_801AF028_arg0), arg0), arg2, arg3);
}

static void func_801AF71C(SVECTOR *arg0) {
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

static void func_801AF8AC(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AF71C(&pos);
}

void func_801AF8E4(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DE148 >= 63) {
            D_801DE148 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DE148 < 0) {
            D_801DE148 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DE14A += 0x100;
        if (D_801DE14A > ONE) {
            D_801DE14A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DE14A -= 0x100;
        if (D_801DE14A < 0) {
            D_801DE14A = 0;
        }
    }
    func_801AF8AC(arg0, D_801DE148, D_801DE14A);
}

void func_801AF9F8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B34CC, sizeof(D_801B34CC_Struct));
    D_801B34CC->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801B34CC->unk0.vx = 0;
    D_801B34CC->unk0.vy = 0;
    D_801B34CC->unk0.vz = 0;
    delta.vx = D_801B34CC->unk8.vx - D_801B34CC->unk0.vx;
    delta.vz = D_801B34CC->unk8.vz - D_801B34CC->unk0.vz;
    D_801B34CC->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
    effectMatrixIdentity(&D_800F1A30);
    effectMatrixRotY(&D_800F1A30, D_801B34CC->unk4A);
}

static void func_801AFAF8(EffectEntity *entity) {
    entity->unk04C = &D_801B3BF0;
    entity->unk056 = -0x80;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801AFB24(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AFB6C(EffectEntity *entity) {
}

s32 func_801AFB74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFAF8, func_801AFB24, func_801AFB6C };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 2; i++) {
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vx += ((func_801AFB74_arg0 *)entity)->unk8C[i].vx / 16;
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vy += ((func_801AFB74_arg0 *)entity)->unk8C[i].vy / 16;
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vz += ((func_801AFB74_arg0 *)entity)->unk8C[i].vz / 16;
    }
    for (i = 0; i < 2; i++) {
        entity->pos = ((func_801AFB74_arg0 *)entity)->unk6C[i];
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

void func_801AFCD4(EffectEntity *entity) {
    func_801AFB74_arg0 *task;
    MATRIX mtx;
    SVECTOR offset;
    s32 i;
    s32 j;
    s32 count;

    func_800B3960(&D_800EF2D0[entity->unk02C], 0x31, 0, &entity->pos);
    // The match needs the loop bound in a local.
    count = 1;
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801E37FC, func_801AFB74, sizeof(func_801AFB74_arg0), entity);
        for (j = 0; j < 2; j++) {
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, rand() & 0xFFF);
            effectMatrixRotX(&mtx, rand() & 0xFFF);
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = (rand() & 0x1FF) + 0x200;
            ApplyMatrixSV(&mtx, &offset, &offset);
            task->unk6C[j] = entity->pos;
            task->unk6C[j].vx += offset.vx;
            task->unk6C[j].vy += offset.vy;
            task->unk6C[j].vz += offset.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = (rand() & 0x1FF) + 0x200;
            ApplyMatrixSV(&mtx, &offset, &task->unk8C[j]);
        }
    }
}

void func_801AFE98(EffectEntity *entity) {
    entity->unk0B0 = 50;
    entity->pc++;
}

void func_801AFEB0(EffectEntity *entity) {
    func_801AFCD4(entity);
    entity->unk0B0--;
    if (entity->unk0B0 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AFF0C(EffectEntity *entity) {
}

static s32 func_801AFF14(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFE98, func_801AFEB0, func_801AFF0C };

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

static void func_801AFFB4(EffectEntity *entity) {
    entity->unk04C = &D_801B38CC;
    entity->unk056 = -0x40;
    entity->unk052 = 21;
    entity->pc++;
}

static void func_801AFFE0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0028(EffectEntity *entity) {
}

static s32 func_801B0030(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFB4, func_801AFFE0, func_801B0028 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 2; i++) {
        ((func_801AFB74_arg0 *)entity)->unk8C[i].vy += 0x100;
        ((func_801AFB74_arg0 *)entity)->unk8C[i].vx -= ((func_801AFB74_arg0 *)entity)->unk8C[i].vx / 8;
        ((func_801AFB74_arg0 *)entity)->unk8C[i].vy -= ((func_801AFB74_arg0 *)entity)->unk8C[i].vy / 8;
        ((func_801AFB74_arg0 *)entity)->unk8C[i].vz -= ((func_801AFB74_arg0 *)entity)->unk8C[i].vz / 8;
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vx += ((func_801AFB74_arg0 *)entity)->unk8C[i].vx / 16;
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vy += ((func_801AFB74_arg0 *)entity)->unk8C[i].vy / 16;
        ((func_801AFB74_arg0 *)entity)->unk6C[i].vz += ((func_801AFB74_arg0 *)entity)->unk8C[i].vz / 16;
    }
    for (i = 0; i < 2; i++) {
        entity->pos = ((func_801AFB74_arg0 *)entity)->unk6C[i];
        func_801A5F7C(entity, 0x2000);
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

void func_801B01EC(EffectEntity *entity, s16 arg1, s16 arg2) {
    BattleEffectSlot *slot;
    func_801AFB74_arg0 *task;
    MATRIX mtx;
    s32 count;
    s32 i;
    s32 j;
    s32 neg;

    slot = &D_800EF2D0[entity->unk02C];
    if (arg1 == 1) {
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, 0x800);
        effectMatrixRotX(&mtx, arg2);
        func_800B3960(slot, 0x31, 0, &entity->pos);
    } else {
        func_801A6404(slot, 0x31, 0, &mtx);
        entity->pos.vx = mtx.t[0];
        entity->pos.vy = mtx.t[1];
        entity->pos.vz = mtx.t[2];
    }
    // The match needs the loop setup split, with the constants loaded in this order.
    i = 0;
    neg = -0x1000;
    count = 1;
    for (; i < count; i++) {
        task = effectSpawnTask(&D_801E37FC, func_801B0030, sizeof(func_801AFB74_arg0), entity);
        for (j = 0; j < 2; j++) {
            task->unk6C[j] = entity->pos;
            task->unk8C[j].vx = (rand() & 0x7FF) - 0x400;
            task->unk8C[j].vy = (rand() & 0x7FF) - 0x400;
            task->unk8C[j].vz = neg - (rand() & 0x7FF);
            ApplyMatrixSV(&mtx, &task->unk8C[j], &task->unk8C[j]);
        }
    }
}

void func_801B03B4(EffectEntity *entity) {
    if (entity->unk024 >= 90) {
        entity->unk0B0 = 8;
        func_800C4764(D_801B36A0, 0, 0x80);
        entity->pc++;
    }
}

void func_801B0414(EffectEntity *entity) {
    entity->unk0B2 = (entity->unk0B2 - 0x40) & 0xFFF;
    func_801B01EC(entity, 1, entity->unk0B2);
    entity->unk0B2 = (entity->unk0B2 - 0x40) & 0xFFF;
    func_801B01EC(entity, 1, entity->unk0B2);
    entity->unk0B0--;
    if (entity->unk0B0 <= 0) {
        entity->unk0B0 = 52;
        entity->pc++;
    }
}

void func_801B0498(EffectEntity *entity) {
    func_801B01EC(entity, 0, 0);
    entity->unk0B0--;
    if (entity->unk0B0 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B04FC(EffectEntity *entity) {
}

static s32 func_801B0504(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B03B4, func_801B0414, func_801B0498,
                                  func_801B04FC };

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

static void func_801B05B0(EffectEntity *entity) {
    entity->unk04C = &D_801B3B14;
    entity->unk056 = -0x80;
    entity->unk052 = 7;
    entity->pc++;
}

static void func_801B05DC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B0624(EffectEntity *entity) {
}

s32 func_801B062C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B05B0, func_801B05DC, func_801B0624 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 1; i++) {
        entity->pos = ((func_801B062C_task *)entity)->unk6C[i];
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

void func_801B0714(EffectEntity *entity) {
    func_801B062C_task *task;
    s32 count;
    s32 i;
    s32 j;

    func_800B3960(&D_800EF2D0[entity->unk02C], FUNC_800B3960_UNK_F1, 0, &entity->pos);
    for (i = 0, count = 1; i < count; i++) {
        task = effectSpawnTask(&D_801E37FC, func_801B062C, sizeof(func_801B062C_task), entity);
        for (j = 0; j < 1; j++) {
            task->unk6C[j] = entity->pos;
            task->unk6C[j].vx += (rand() & 0x7FF) - 0x400;
            task->unk6C[j].vy += (rand() & 0x7FF) - 0x400;
            task->unk6C[j].vz += (rand() & 0x1FF) - 0x100;
        }
    }
}

void func_801B083C(EffectEntity *entity) {
    entity->unk0B0 = 38;
    entity->pc++;
}

void func_801B0854(EffectEntity *entity) {
    func_801B0714(entity);
    entity->unk0B0--;
    if (entity->unk0B0 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B08B0(EffectEntity *entity) {
}

static s32 func_801B08B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B083C, func_801B0854, func_801B08B0 };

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

static void func_801B0958(EffectEntity *entity) {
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

static void func_801B09A4(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 160;
    if (entity->pos.vx >= 2048) {
        entity->pos.vx = 2048;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B0A0C(EffectEntity *entity) {
}

static s32 func_801B0A14(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0958, func_801B09A4, func_801B0A0C };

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

void func_801B0AB4(EffectEntity *entity) {
    if (entity->unk024 >= 91) {
        entity->pos.vx = 2048;
        entity->pc++;
    }
}

void func_801B0AE0(EffectEntity *entity) {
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

void func_801B0B3C(EffectEntity *entity) {
}

static s32 func_801B0B44(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0AB4, func_801B0AE0, func_801B0B3C };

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

static void func_801B0BE4(D_801EA26C_Struct *arg0, void *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3, s32 arg4) {
    effectZeroWords(arg0, sizeof(D_801EA26C_Struct));
    arg0->unk60 = arg2;
    arg0->unk64 = arg3;
    arg0->unk68 = (void **)&D_800FA5F0;
    arg0->unk6C = (void **)&D_800FA5F0;
    arg0->unkA8 = arg4;
    arg2->unk004 = arg1;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk018 = 320;
    arg2->unk01A = 0;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

s32 func_801B0C90(s32 arg0) {
    s32 root;
    s32 last;

    if (arg0 > 0) {
        root = arg0;
        do {
            last = root;
            root = (arg0 / last + last) >> 1;
        } while (root < last);
        return root;
    }
    return 0;
}

static void func_801B0CF0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801EA26C_Struct *arg3) {
    POLY_FT3 *ft3;
    func_801B0CF0_vertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    func_801B0CF0_scratch *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = arg0->parts;
    ft3 = *arg3->unk68;
    joints = arg0->skeleton->joints;
    vbuf = arg3->unk60->unk004;
    count = *parts++;
    slot = arg3->unk64;
    s = func_800B3698(sizeof(func_801B0CF0_scratch));

    s->unk9E = arg3->unkA0;
    s->unk9C = ONE - s->unk9E;
    s->unk5C = arg3->unk70;
    s->unkA0 = arg3->unkA2;
    s->unkA2 = arg3->unkA4;
    s->unkA4 = arg3->unkA6;
    s->unkA6 = arg3->unkD0;
    s->unk98 = slot->unk07C;
    s->unk90 = slot->unk028.word & EFFECT_PRIM_RGB;
    s->unk94 = s->unk90 | EFFECT_PRIM_CODE(0x2C);
    s->unk90 |= EFFECT_PRIM_CODE(0x24);
    s->unk0 = arg3->unk0;
    if (arg3->unk98.vx != 0) {
        effectMatrixRotX(&s->unk0, arg3->unk98.vx);
    }
    if (arg3->unk98.vz != 0) {
        effectMatrixRotZ(&s->unk0, arg3->unk98.vz);
    }
    if (arg3->unk98.vy != 0) {
        effectMatrixRotY(&s->unk0, arg3->unk98.vy);
    }
    gte_SetColorMatrix(&s->unk0);
    gte_SetRotMatrix(&arg3->unk40);
    gte_SetTransMatrix(&arg3->unk40);
    for (part = 0; part < count; part++) {
        func_801B0CF0_vertex *vb = vbuf;
        s16 *stream = (s16 *)((u8 *)arg0->parts + *parts++);
        s16 *start = stream;
        s32 groups;
        s32 n;
        s32 tris;
        s32 quads;
        s32 g;
        s32 v;
        MATRIX *joint;
        EffectMeshTri *tri;
        EffectMeshQuad *quad;
        POLY_FT3 *ft;
        u32 *screen;

        if (!((s->unk98 >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            joint = &joints[*stream++].mtx;
            gte_SetLightMatrix(joint);
            gte_ldbkdir(joint->t[0], joint->t[1], joint->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk4C.vx = *stream++;
                s->unk4C.vy = *stream++;
                s->unk4C.vz = *stream++;
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx -= s->unk5C.vx;
                s->unk4C.vy -= s->unk5C.vy;
                s->unk4C.vz -= s->unk5C.vz;
                s->unk54 = s->unk4C;
                VectorNormalSS(&s->unk4C, &s->unk4C);
                s->unk4C.vx = s->unk4C.vx * s->unkA0 / ONE;
                s->unk4C.vy = s->unk4C.vy * s->unkA2 / ONE;
                s->unk4C.vz = s->unk4C.vz * s->unkA4 / ONE;
                gte_lddp(s->unk9C);
                gte_ldsv(&s->unk54);
                gte_gpf1();
                gte_lddp(s->unk9E);
                gte_ldsv(&s->unk4C);
                gte_gpl1();
                gte_stsv(&s->unk4C);
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 2, 0, 3, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx += s->unk5C.vx;
                s->unk4C.vy += s->unk5C.vy;
                s->unk4C.vz += s->unk5C.vz;
                vb->unk0 = s->unk4C;
                vb++;
            }
        }
        stream = start;
        vb = vbuf;
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            stream++;
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk34 = vb->unk0;
                stream += 3;
                gte_ldv0(&s->unk34);
                gte_rtps();
                gte_stsxy(&vb->unk8);
                gte_stsz(&vb->unkC);
                vb++;
            }
        }
        // The triangle and quad data starts at the next 4-byte boundary. The cast assumes 32-bit pointers.
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->unk80 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            screen[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->x0 = screen[0];
                *(u32 *)&ft->x1 = screen[1];
                *(u32 *)&ft->x2 = screen[2];
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->unk90;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC) / 3 >> arg2;
                s->unk78 += s->unkA6;
                if (s->unk78 < 0) {
                    s->unk78 = 0;
                }
                addPrim(&arg1[s->unk78], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->unk80 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            screen[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                s->unk8C = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                screen[3] = vb[s->unk8C].unk8;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->x0 = screen[0];
                *(u32 *)&ft4->x1 = screen[1];
                *(u32 *)&ft4->x2 = screen[2];
                *(u32 *)&ft4->x3 = screen[3];
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->unk94;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft4, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC + vb[s->unk8C].unkC) >> (arg2 + 2);
                s->unk78 += s->unkA6;
                if (s->unk78 < 0) {
                    s->unk78 = 0;
                }
                addPrim(&arg1[s->unk78], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    *arg3->unk68 = ft3;
    func_800B36B8(sizeof(func_801B0CF0_scratch));
}

static void func_801B17D8(D_801EA26C_Struct *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkA8];

    arg0->unk20 = slot->mtx;
    func_800BC420(&slot->unk060);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk20, &arg0->unk40);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk20.t);
    gte_rt();
    gte_stlvnl(arg0->unk40.t);
    func_801B0CF0(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801B0CF0(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(&slot->unk060);
}

void func_801B1A20(EffectEntity *entity, D_801EA26C_Struct *arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    SVECTOR pos;
    MATRIX mtx;

    mtx = slot->mtx;
    pos = slot->pos;
    slot->pos.vx = 0;
    slot->pos.vy = 0;
    slot->pos.vz = 0;
    effectMatrixIdentity(&slot->mtx);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &arg1->unk70);
    arg1->unk70.vx -= slot->pos.vx;
    arg1->unk70.vy -= slot->pos.vy;
    arg1->unk70.vz -= slot->pos.vz;
    slot->mtx = mtx;
    slot->pos = pos;
}

void func_801B1B94(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02C];

    slot->flags |= BATTLE_SLOT_FLAG_UNK800;
    if (arg0->unk024 & 1) {
        slot->unk028.cv.r = slot->unk028.cv.g = slot->unk028.cv.b = 0xFF;
    } else {
        slot->unk028.cv.r = slot->unk028.cv.g = slot->unk028.cv.b = 0x40;
    }
    if (arg0->unk0AE >= 0x1000) {
        arg0->unk0AE = 0x1000;
    }
}

void func_801B1C10(EffectEntity *entity, s16 arg1) {
    D_801EA26C_Struct *p = &D_801EA26C;

    p->unk92 += p->unkC6;
    if (arg1 == 1) {
        p->unk90 -= p->unk90 / 16;
        p->unk92 -= p->unk92 / 16;
        p->unk94 -= p->unk94 / 16;
    }
    p->unk78.vx += p->unk90 / 16;
    p->unk78.vy += p->unk92 / 16;
    p->unk78.vz += p->unk94 / 16;
    p->unk98.vx = (p->unk98.vx - 0x80) & 0xFFF;
}

void func_801B1D04(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    D_801EA26C_Struct *arg = &D_801EA26C;

    func_800C2AB0(slot, 0x11);
    func_801B0BE4(arg, D_801E476C, &D_801E473C, slot, entity->unk02C);
    arg->unkBC = slot->pos;
    effectStartChildScript(entity, func_801AEBA8, &D_801EA370, 0, 0xF, 0);
    func_800C4764(D_801B34D0, 0, 0x80);
    entity->pc++;
}

void func_801B1E00(EffectEntity *arg0) {
    BattleEffectSlot *slot;
    D_801EA26C_Struct *arg;

    slot = &D_800EF2D0[arg0->unk02C];
    arg = &D_801EA26C;
    if (func_801A0360(2) != 0) {
        arg->unk92 = -0x3000;
        arg->unk94 = -0x2000;
        arg->unkC6 = 0x200;
        arg0->flags |= EFFECT_FLAG_UNK08;
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801B1A20(arg0, arg);
        arg->unkA4 = 0x1F6;
        arg->unkA6 = 0x1F6;
        arg->unkA2 = 0x1F6;
        effectMatrixIdentity(&arg->unk0);
        arg->unk78 = slot->pos;
        arg->unk78.vy += arg->unk70.vy;
        arg0->unk0B0 = 0x10;
        arg0->pc++;
    }
}

void func_801B1F08(EffectEntity *entity) {
    D_801EA26C_Struct *arg = &D_801EA26C;

    if (entity->unk0B0 >= 12) {
        func_801B1C10(entity, 0);
    } else {
        func_801B1C10(entity, 1);
    }
    func_801B1A20(entity, arg);
    entity->unk0B0--;
    if (entity->unk0B0 <= 0) {
        func_801AD5F8(entity, func_801ADF4C, (EffectPoseModel *)D_801DE2D8->unk124[3], 0x218, 3, 0);
        entity->pc++;
    }
}

void func_801B1FC4(EffectEntity *arg0) {
    D_801EA26C_Struct *arg1 = &D_801EA26C;

    func_801B1C10(arg0, 1);
    func_801B1A20(arg0, arg1);
    arg1->unkA0 += 0x80;
    if (arg1->unkA0 >= 0x1000) {
        arg1->unkA0 = 0x1000;
        arg1->unkC6 = -0x200;
        arg0->pc++;
    }
}

void func_801B204C(EffectEntity *entity) {
    D_801EA26C_Struct *arg = &D_801EA26C;

    func_801B1C10(entity, 1);
    func_801B1A20(entity, arg);
    if (arg->unk92 < -0x7FF) {
        arg->unkC6 = 0x100;
        entity->pc++;
    }
}

void func_801B20BC(EffectEntity *entity) {
    D_801EA26C_Struct *arg = &D_801EA26C;

    func_801B1C10(entity, 1);
    func_801B1A20(entity, arg);
    if (arg->unk92 >= 0) {
        entity->pc++;
    }
}

void func_801B2124(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    D_801EA26C_Struct *arg = &D_801EA26C;

    func_801B1A20(entity, arg);
    effectStartChildScript(entity, func_801AEBA8, &D_801F398C, 0, 15, 0);
    arg->unkAC.vz = 0x800;
    arg->unkAC.vy = 0x800;
    arg->unkAC.vx = 0x800;
    slot->unk030 = &arg->unkAC;
    func_801AEC48(slot, entity->unk0AC, 0);
    entity->pc++;
}

void func_801B21EC(EffectEntity *entity) {
    D_801EA26C_Struct *arg = &D_801EA26C;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    slot->pos = arg->unk78;
    slot->pos.vx += 0x80;
    slot->pos.vy -= 0x20;
    slot->pos.vz -= 0x150;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    slot->flags |= BATTLE_SLOT_FLAG_UNK800;
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    entity->unk0AC = 0x1000;
    func_801AEC48(slot, 0x1000, 0);
    func_800C4764(D_801B37F0, 0, 0x80);
    entity->pc++;
}

void func_801B22E0(EffectEntity *entity) {
    D_801EA26C_Struct *arg = &D_801EA26C;
    BattleEffectSlot *slot2D = &D_800EF2D0[entity->unk02D];
    BattleEffectSlot *slot2C;

    entity->unk0AE += 0x200;
    slot2C = &D_800EF2D0[entity->unk02C];
    if (entity->unk0AE >= 0x1000) {
        entity->unk0AE = 0x1000;
    }
    func_801AEC48(slot2C, entity->unk0AE, 0);

    arg->unkAC.vz += 0x100;
    arg->unkA6 = arg->unkA2;
    arg->unkA4 = arg->unkA2;
    if (arg->unkAC.vz >= 0x1000) {
        arg->unkAC.vz = 0x1000;
        slot2D->unk030 = NULL;
        entity->flags |= EFFECT_FLAG_DONE;
        entity->pc++;
    }
    arg->unkAC.vy = arg->unkAC.vz;
    arg->unkAC.vx = arg->unkAC.vz;
}

void func_801B23E4(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    s16 temp;

    temp = entity->unk0AC - 0x200;
    entity->unk0AC = temp;
    if (temp <= 0) {
        entity->unk0AC = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_801AEC48(slot, entity->unk0AC, 0);
}

void func_801B2464(EffectEntity *entity) {
}

static s32 func_801B246C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B1D04, func_801B1E00, func_801B1F08, func_801B1FC4, func_801B204C,
        func_801B20BC, func_801B2124, func_801B21EC, func_801B22E0, func_801B23E4,
        func_801B2464
    };
    D_801EA26C_Struct *arg = &D_801EA26C;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        if (!(entity->flags & EFFECT_FLAG_DONE)) {
            slot->pos.vx = arg->unk78.vx - arg->unk70.vx;
            slot->mtx.t[0] = slot->pos.vx;
            slot->pos.vy = arg->unk78.vy - arg->unk70.vy;
            slot->mtx.t[1] = slot->pos.vy;
            slot->pos.vz = arg->unk78.vz - arg->unk70.vz;
            slot->mtx.t[2] = slot->pos.vz;
            func_801B17D8(arg);
        }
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

void func_801B25F8(EffectEntity *entity) {
    if (func_801A0298(1) != 0) {
        D_801B34CC->unk52 = startVibration(D_801F5594, 1, 0x80);
        sndCmdC1(0, 0x5A, 0);
        entity->pc++;
    }
}

void func_801B2668(EffectEntity *entity) {
    if (func_801A0360(1) != 0) {
        func_801A059C();
        entity->pc++;
    }
}

static void func_801B26B4(EffectEntity *entity) {
    if (func_801AE1F8() == 1) {
        entity->pc++;
    }
}

static void func_801B26F8(EffectEntity *entity) {
    if (D_801DE2D8->unk166 == 0) {
        func_801ADFEC(0);
        entity->pc++;
    } else if (D_801B34CC->unk46 >= 98) {
        func_801ADFEC(1);
    }
}

static void func_801B2774(EffectEntity *entity) {
    if (D_801B34CC->unk46 >= 99) {
        entity->pc++;
    }
}

void func_801B27AC(EffectEntity *entity) {
    if (func_801A0298(2) != 0) {
        entity->pc++;
    }
}

void func_801B27F0(EffectEntity *entity) {
    if (func_801A0360(2) != 0) {
        entity->pc++;
    }
}

void func_801B2834(EffectEntity *entity) {
    if (D_801B34CC->unk46 >= 90) {
        D_801B34CC->unk48 = 1;
        entity->pc++;
    }
}

void func_801B2870(EffectEntity *entity) {
    if (func_801A0298(3) != 0) {
        func_801A05FC();
        stopVibration(D_801B34CC->unk52);
        entity->pc++;
    }
}

static void func_801B28D4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B28F0(EffectEntity *entity) {
}

s32 func_801B28F8(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B25F8, func_801B2668, func_801B26B4, func_801B26F8, func_801B2774, func_801B27AC,
        func_801B27F0, func_801B2834, func_801B2870, func_801B28D4, func_801B28F0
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

void func_801B29D4(EffectEntity *entity) {
}

void func_801B29DC(EffectEntity *entity) {
    switch (D_801B34CC->unk40) {
    case 1:
        effectSpawnTask(&D_801E37FC, func_801B246C, 0xB4, entity);
        effectSpawnTask(&D_801E37FC, func_801B0504, 0xB4, entity);
        effectSpawnTask(&D_801E37FC, func_801B0A14, 0xB4, entity);
        break;
    case 2:
        effectStartChildScript(entity, func_801AEBA8, &D_801F1E88, 0, 15, 0);
        effectSpawnTask(&D_801E37FC, func_801B08B8, 0xB4, entity);
        effectSpawnTask(&D_801E37FC, func_801AFF14, 0xB4, entity);
        func_801AD5F8(entity, func_801ADA3C, (EffectPoseModel *)D_801DE2D8->unk124[0], 236, 0, 0);
        func_801AD5F8(entity, func_801ADBF8, (EffectPoseModel *)D_801DE2D8->unk124[1], 308, 1, 0);
        func_801AD5F8(entity, func_801ADDA4, (EffectPoseModel *)D_801DE2D8->unk124[2], 308, 2, 0);
        effectSpawnTask(&D_801E37FC, func_801B0B44, 0xB4, entity);
        break;
    case 3:
        break;
    }
}

void func_801B2B70(EffectEntity *entity) {
    func_801AF9F8(entity);
    func_801AE24C();
    effectSpawnTask(&D_801DE34C, func_801AE670, 48, entity);
    effectSpawnTask(&D_801DE49C, func_801B28F8, 72, entity);
    entity->pc++;
}

void func_801B2BE8(EffectEntity *entity) {
    if (D_801B34CC->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B2C68(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B34CC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B2CA8(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B2CD0(EffectEntity *entity) {
}

static s32 func_801B2CD8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B2B70, func_801B2BE8, func_801B2C68,
                                  func_801B2CA8, func_801B2CD0 };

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

void func_801B2D98(s32 arg0) {
    D_801EA36C = VERSION_USA;
}

static void func_801B2DA8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2DBC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2DD0(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DE15C;
        D_801DE15C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DE15C;
        D_801DE15C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B2E40(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DF1BC, func_801B2CD8, 0x58, entity);
    entity->pc++;
}

static void func_801B2E98(EffectEntity *entity) {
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

static void func_801B2EF8(EffectEntity *entity) {
    entity->pc++;
}

void func_801B2F0C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        D_801EA36C = 0;
        func_8009B5C4(0x191, D_801B4C8C, 0, func_801B2D98);
        entity->pc++;
    }
}

void func_801B2F70(EffectEntity *entity) {
    if (D_801EA36C == 1) {
        D_801EA36C = 0;
        func_800B3270((func_800B3270_arg0 *)D_801B4C8C, &D_801EA36C); // the same byte buffer holds a TIM, work memory and this sound data in turn
        entity->pc++;
    }
}

void func_801B2FC8(EffectEntity *entity) {
    if (D_801EA36C != 0) {
        func_800B32E0(0, 0x7F);
        entity->pc++;
    }
}

static void func_801B3014(EffectEntity *entity) {
    func_800B2FF8(D_801B4C8C, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B3058(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B3080(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B309C(EffectEntity *entity) {
}

s32 func_801B30A4(EffectEntity *entity) {
    EffectHandler handlers[13] = {
        func_801B2DA8, func_801B2DBC, func_801B2DD0, func_801B2E40, func_801B2E98,
        func_801B2EF8, func_801B2F0C, func_801B2F70, func_801B2FC8, func_801B3014,
        func_801B3058, func_801B3080, func_801B309C
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DEF64;
        D_801DEF60 = (s32)D_801DEF6C;
    } else {
        g_effectPrimCursor = D_801DEF68;
        D_801DEF60 = (s32)D_801DEF70;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801DF1BC);
    entity->unk05E += func_800B2B68(&D_801DE49C);
    entity->unk05E += func_800B2B68(&D_801DE34C);
    entity->unk05E += func_800B2B68(&D_801E3C1C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801E37FC);
    entity->unk05E += func_800B2B68(&D_801E3ACC);
    entity->unk05E += func_800B2B68(&D_801E472C);
    entity->unk05E += func_800B2B68(&D_801DE72C);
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
