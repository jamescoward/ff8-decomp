/**
 * @file effect_086_7478.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "effect/effect_086_7478.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_086.h"
#include "effect/effect_086_1F10.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/lib/step.h"
#include "psxsdk/libc.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"

extern s32 D_801AE348[];

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801ABF3C_task;

void func_801ADB28(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801AAB10(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AAEC8_record;

static void func_801AB2A0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x450-byte task that func_801A83C0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[239];
} func_801A8694_arg0;

static s32 func_801A7DA0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801A757C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801A8438(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AA994_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AA964_arg0;

void func_801AA63C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ s16 *unk0;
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
} func_801A9F34_arg0;

extern func_801A9F34_arg0 D_801E08CC;

extern func_801A9F34_arg0 D_801E0844;

extern func_801A9F34_arg0 D_801E07B4;

extern func_801A9F34_arg0 D_801E076C;

void func_801A9F34(func_801A9F34_arg0 *arg0, SVECTOR *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AAA1C_arg1;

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
        /** 0x136 */ u8 pad136[0x13E - 0x136];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ SVECTOR unk140;
        /** 0x148 */ SVECTOR unk148;
        /** 0x150 */ s32 unk150;
        /** 0x154 */ s16 unk154;
        /** 0x156 */ s16 unk156;
        /** 0x158 */ s16 unk158;
        /** 0x15A */ s16 unk15A;
        /** 0x15C */ s16 unk15C;
        /** 0x15E */ s16 unk15E;
    } parts;
} func_801AAA1C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AAC0C_scratch;

s32 func_801AAC0C(func_801AAA1C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E2C88;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A7DA0_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A7DA0_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A7DA0_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A7DA0_colour *colour;
    func_801A7DA0_depth *depth;
    func_801A7DA0_anim *anim;
} func_801A7DA0_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A7DA0_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A7DA0_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A7DA0_depthKey *depth;
    func_801A7DA0_animKey *anim;
} func_801A7DA0_table;

static s32 *func_801A7B94(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A7B2C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A7B2C_arg1;

static void func_801A7B2C(s32 arg0, func_801A7B2C_arg1 *arg1, s32 *arg2);

#define FUNC_801A7AC4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A7AC4_arg1;

static void func_801A7AC4(s32 arg0, func_801A7AC4_arg1 *arg1, s16 *arg2);

s32 func_801A99E8(void);

s32 func_801A8D30(void);

static void func_801AB110(SVECTOR *arg0);

static s32 func_801AD89C(EffectEntity *entity);

void func_801ABE60(EffectEntity *entity);

void func_801ABD38(EffectEntity *entity);

void func_801ABCE0(EffectEntity *entity);

void func_801AC020(EffectEntity *entity);

void func_801ABF3C(EffectEntity *entity);

void func_801ABF10(EffectEntity *entity);

void func_801AD894(EffectEntity *entity);

void func_801AD86C(EffectEntity *entity);

void func_801AD82C(EffectEntity *entity);

void func_801AD750(EffectEntity *entity);

void func_801AD6D8(EffectEntity *entity);

void func_801A94D0(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

void func_801A923C(EffectEntity *entity);

void func_801A9194(EffectEntity *entity);

void func_801A90F0(EffectEntity *entity);

void func_801A8EB8(EffectEntity *entity);

void func_801A88F8(EffectEntity *entity);

void func_801A88B0(EffectEntity *entity);

void func_801A884C(EffectEntity *entity);

void func_801A87A4(EffectEntity *entity);

void func_801A875C(EffectEntity *entity);

void func_801A86F8(EffectEntity *entity);

/**
 * The 0x98-byte tasks of func_801ABA48 and func_801ABC1C: they start like the record that func_801A5C04 draws, and
 * have a battle slot at 0x8C, where EffectEntity has a halfword.
 */
typedef struct {
    /** 0x00 */ func_801A5968_arg0 unk0;
    /** 0x54 */ RECT unk54;
    /** 0x5C */ u8 pad5C[0x8C - 0x5C];
    /** 0x8C */ BattleEffectSlot *unk8C;
    /** 0x90 */ u16 unk90;
    /** 0x92 */ u16 unk92;
    /** 0x94 */ u8 pad94[0x98 - 0x94];
} func_801ABA48_task;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
} D_801DBDA0_track; /* 0x14 */

#define D_801DBDA0_TRACK_7FFE 0x7FFE
#define D_801DBDA0_TRACK_7FFF 0x7FFF

typedef struct {
    /** 0x00 */ D_801DBDA0_track unk0[4];
    /** 0x50 */ s16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_801A9F34_arg0 *unkAC;
    /** 0xB0 */ u8 padB0[0xB4 - 0xB0];
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s16 unkB8;
    /** 0xBA */ s16 unkBA;
    /** 0xBC */ s16 unkBC;
    /** 0xBE */ s16 unkBE;
    /** 0xC0 */ s16 unkC0;
    /** 0xC2 */ s16 unkC2;
    /** 0xC4 */ s16 unkC4;
    /** 0xC6 */ s16 unkC6;
    /** 0xC8 */ s16 unkC8;
    /** 0xCA */ s16 unkCA;
    /** 0xCC */ s16 unkCC;
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ s16 unkD0;
    /** 0xD2 */ s16 unkD2;
    /** 0xD4 */ s16 unkD4;
    /** 0xD6 */ s16 unkD6;
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ s16 unkE2;
    /** 0xE4 */ s16 unkE4;
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ s16 unkE8;
    /** 0xEA */ u8 padEA[0xEC - 0xEA];
} D_801DBDA0_Struct;

extern D_801DBDA0_Struct *D_801DBDA0;

typedef struct {
    /** 0x00 */ s16 **unk0[4];
} func_801AA514_arg0;

extern func_801A9F34_arg0 D_801E06DC;

extern func_801A9F34_arg0 D_801E0724;

extern func_801A9F34_arg0 D_801E07FC;

extern s32 D_801AE3A8[];

extern s32 D_801B0350[];

extern s16 D_801E2674[];

extern EffectMesh D_801E9D64;

extern func_800B3B54_arg2 D_801E0914;

extern u8 D_801ADF00[];

extern u8 D_801AE08C[];

extern EffectPoseModel D_801E9D84;

extern EffectPoseModel D_801EA6AC;

extern EffectPoseModel D_801ECDF0;

extern func_800BB368_out D_801E9364[];

extern u8 D_801F07B8[];

extern func_801AAA1C_arg1 D_801DBDA8;

static void func_801AC62C(func_801AAA1C_arg0 *arg0);

s32 func_801AB848(EffectEntity *entity);

s32 func_801AD5A0(EffectEntity *entity);

void func_801A7478(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A757C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A569C_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it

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
        func_801A7478((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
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
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (req->unk56 == 2 && arg1->mesh == 3) {
        prim->unk10 = req->unk58;
        prim->unk18 = req->unk4C;
        prim->unk1A = 0;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = 128;
        prim->unk24.h = 256;
        g_effectPrimCursor = func_801A569C(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    } else {
        prim->unk10 = req->unk58;
        prim->unk18 = 0;
        prim->unk1A = 0;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
        g_effectPrimCursor = func_801A569C(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    }
    func_800B36B8(sizeof(func_801A569C_arg0));
}

static void func_801A7944(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801A7AC4(s32 arg0, func_801A7AC4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7AC4_END) {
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

static void func_801A7B2C(s32 arg0, func_801A7B2C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7B2C_END) {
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

static s32 *func_801A7B94(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E2698 != 0) {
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
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A7DA0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A7DA0_table depthTab;
    func_801A7DA0_table animTab;
    u8 *entry;
    func_801A7DA0_slot slot;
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
        slot.word = func_801A7B94(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A7B94(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A7B94(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E2698 != 0) {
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
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E2698 == 0) {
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
                if (depthKey == FUNC_801A7AC4_END) {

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
            if (D_801E2698 == 0) {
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
                if (animKey == FUNC_801A7AC4_END) {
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
    if (D_801E2698 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static EffectEntity *func_801A83C0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801A8694_arg0 *task;

    task = effectSpawnTask(&D_801E9244, arg1, 0x450, arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_801A8438(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801E2EF4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801A7DA0(arg0->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

void func_801A8568(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E2EF4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801A7DA0(arg0->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

void func_801A8694(EffectEntity *entity) {
    func_801A8694_arg0 *task = (func_801A8694_arg0 *)entity;
    func_801A757C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801E2EF4;
    func_801A7DA0(task->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

void func_801A86F8(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_801A7944(task->unk74, task->unk94, task->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -256;
    func_801A8438(task);
    entity->pc++;
}

void func_801A875C(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A87A4(EffectEntity *entity) {
}

static s32 func_801A87AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A86F8, func_801A875C, func_801A87A4 };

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

void func_801A884C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_801A7944(task->unk74, task->unk94, task->unk78);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk88 = -512;
    func_801A8438(task);
    entity->pc++;
}

void func_801A88B0(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A88F8(EffectEntity *entity) {
}

static s32 func_801A8900(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A884C, func_801A88B0, func_801A88F8 };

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

void func_801A89A0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_801A7944(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801ADEFC->unk8;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_801A8438(task);
    entity->pc++;
}

void func_801A8A24(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A8A6C(EffectEntity *entity) {
}

s32 func_801A8A74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A89A0, func_801A8A24, func_801A8A6C };

    handlers[entity->pc](entity);
    entity->unk08C = (entity->unk08C + 16) & 0x7F;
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

static void func_801A8B24(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E2694 == 1) {
            D_801E2694 = 0;
            D_801E2698 = 0;
            func_800C5338(0);
        }
    } else {
        if (D_801E2694 == 0) {
            D_801E2694 = 1;
            D_801E2698 = 1;
            func_800C5338(1);
        }
    }
}

void func_801A8B90(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E2694 == 1) {
            D_801E2694 = 0;
            D_801E2698 = 0;
        }
    } else {
        if (D_801E2694 == 0) {
            D_801E2694 = 1;
            D_801E2698 = 1;
        }
    }
}

void func_801A8BD8(s32 arg0) {
    func_800BB084(D_801E2824->unkC);
    D_801E2820->unk164 = 0;
}

void func_801A8C0C(s32 arg0) {
    D_801E2820->unk100 += D_801E2824->unk8;
    D_801E2820->unk164 = 0;
}

void func_801A8C34(s32 arg0) {
    func_800C49A8(D_801E2824->unkC, &D_801E2820->unk16A);
    D_801E2820->unk164 = 0;
}

void func_801A8C7C(s32 arg0) {
    D_801E2820->unk100 += D_801E2824->unk8;
    D_801E2820->unk16A = 1;
    D_801E2820->unk164 = 0;
}

void func_801A8CB0(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8CC0(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8CD0(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8CE0(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8CF0(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8D00(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8D10(s32 arg0) {
    D_801E2820->unk164 = 0;
}

void func_801A8D20(s32 arg0) {
    D_801E2820->unk164 = 0;
}

s32 func_801A8D30(void) {
    if (D_801E2820->unk166 == 0 && D_801E2824->unk0 == 0) {
        D_801E2820->unk166 = 1;
        D_801E2824++;
        return 1;
    }
    return 0;
}

static void func_801A8D84(void) {
    D_801E2824 = D_801DBD60;
    D_801E2820 = &D_801E26B4;
    effectZeroWords(D_801E2820, sizeof(D_801E2820_Struct));
    D_801E2820->unk100 = D_801E26A4;
    D_801E26A4 += 0xA000;
    D_801E2820->unk114[0] = PSX_RAM(u8, 0x801F0000);
    D_801E2820->unk114[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk114[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk114[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk104[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk104[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk104[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk104[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[2] = PSX_RAM(u8, 0x801D7548);
    D_801E2820->unk124[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[4] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[5] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[6] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk124[7] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[0] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[1] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[2] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[3] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[4] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[5] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[6] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk144[7] = PSX_RAM(u8, 0x801D4000);
    D_801E2820->unk164 = 0;
    D_801E2820->unk166 = 0;
}

static void func_801A8E64(void) {
    D_801E2820->unk0[D_801E2820->unk168] = D_801E2824->unkC;
    D_801E2820->unk80[D_801E2820->unk168] = D_801E2824->unkC + D_801E2824->unk8;
    D_801E2820->unk168++;
}

void func_801A8EB8(EffectEntity *entity) {
    switch (D_801E2824->unk0) {
    case 0:
        D_801E2820->unk166 = 0;
        break;
    case 1:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk100;
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8BD8);
        entity->pc++;
        break;
    case 2:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk104[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8CB0);
        func_801A8E64();
        entity->pc++;
        break;
    case 3:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk124[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8CD0);
        func_801A8E64();
        entity->pc++;
        break;
    case 4:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk144[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8CF0);
        func_801A8E64();
        entity->pc++;
        break;
    case 5:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk114[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8D10);
        func_801A8E64();
        entity->pc++;
        break;
    case 6:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk100;
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8C34);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2820->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801A90F0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A9194(EffectEntity *entity) {
}

static s32 func_801A919C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8EB8, func_801A90F0, func_801A9194 };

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

void func_801A923C(EffectEntity *entity) {
    switch (D_801E2824->unk0) {
    case 0:
        D_801E2820->unk166 = 1;
        D_801E2824++;
        break;
    case 1:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk100;
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8C0C);
        entity->pc++;
        break;
    case 2:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk104[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8CC0);
        entity->pc++;
        break;
    case 3:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk124[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8CE0);
        entity->pc++;
        break;
    case 4:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk144[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8D00);
        entity->pc++;
        break;
    case 5:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk114[D_801E2824->unk4];
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8D20);
        entity->pc++;
        break;
    case 6:
        D_801E2820->unk164 = 1;
        D_801E2824->unkC = D_801E2820->unk100;
        func_8009B5C4(D_801E2824->unk2, D_801E2824->unkC, 0, func_801A8C7C);
        entity->pc++;
        break;
    case 0xFF:
        D_801E2820->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801A942C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

static s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A923C, func_801A942C, func_801A94D0 };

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

void func_801A9578(void) {
    s32 i;
    s32 count;

    effectTextInit();
    count = D_801E2820->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        effectTextHex((u32)D_801E2820->unk0[i]);
        effectTextHex((u32)D_801E2820->unk80[i]);
        effectTextNewline();
    }
}

static void func_801A9628(SVECTOR *arg0) {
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

void func_801A97B8(void) {
    MATRIX mtx;
    SVECTOR in;
    SVECTOR out;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801DBDA0->unkDA);
    effectMatrixRotX(&mtx, D_801DBDA0->unkD8);
    in.vx = 0;
    in.vy = 0;
    in.vz = D_801DBDA0->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&in);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&out);
    switch (D_801DBDA0->unkCE) {
    case 0:
        pos.vx = D_801DBDA0->unk5C.vx + out.vx;
        pos.vy = D_801DBDA0->unk5C.vy + out.vy;
        pos.vz = D_801DBDA0->unk5C.vz + out.vz;
        D_801DBDA0->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801DBDA0->unk54.vx + out.vx;
        pos.vy = D_801DBDA0->unk54.vy + out.vy;
        pos.vz = D_801DBDA0->unk54.vz + out.vz;
        D_801DBDA0->unk5C.vx = pos.vx + out.vx;
        D_801DBDA0->unk5C.vy = pos.vy + out.vy;
        D_801DBDA0->unk5C.vz = pos.vz + out.vz;
        break;
    }
    D_800E3D78 = D_801DBDA0->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801DBDA0->unkE0;
    D_800F02A0 = D_801DBDA0->unkDC;
}

s32 func_801A99E8(void) {
    s32 result = 0;
    s16 from;
    s16 to;

    D_801DBDA0->unkE2++;
    if (D_801DBDA0->unk50 == NULL) {
        D_801DBDA0->unkD2 += D_801DBDA0->unkD4;
        if (D_801DBDA0->unkD4 > 0) {
            if (D_801DBDA0->unkD2 > D_801DBDA0->unkD6) {
                D_801DBDA0->unkD2 = D_801DBDA0->unkD6;
            }
        } else if (D_801DBDA0->unkD4 < 0) {
            if (D_801DBDA0->unkD2 < D_801DBDA0->unkD6) {
                D_801DBDA0->unkD2 = D_801DBDA0->unkD6;
            }
        }
        D_801DBDA0->unkD0 += D_801DBDA0->unkD2;
    } else {
        D_801DBDA0->unkD0 = *D_801DBDA0->unk50;
        if (D_801DBDA0->unkD0 != ONE) {
            D_801DBDA0->unk50++;
        }
    }
    if (D_801DBDA0->unkD0 >= ONE) {
        D_801DBDA0->unkD0 = ONE;
        result = 1;
    }
    if (D_801DBDA0->unkB4 == 0) {
        to = D_801DBDA0->unkC4;
        if (D_801DBDA0->unkC2 > to) {
            to += 4096;
        }
        D_801DBDA0->unkD8 = (D_801DBDA0->unkC2 + (to - D_801DBDA0->unkC2) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
    } else {
        from = D_801DBDA0->unkC2;
        if (from < D_801DBDA0->unkC4) {
            from += 4096;
        }
        D_801DBDA0->unkD8 = (from + (D_801DBDA0->unkC4 - from) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801DBDA0->unkB6) {
    case 0:
        to = D_801DBDA0->unkC8;
        if (D_801DBDA0->unkC6 > to) {
            to += 4096;
        }
        D_801DBDA0->unkDA = (D_801DBDA0->unkC6 + (to - D_801DBDA0->unkC6) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
        break;
    case 1:
        from = D_801DBDA0->unkC6;
        if (from < D_801DBDA0->unkC8) {
            from += 4096;
        }
        D_801DBDA0->unkDA = (from + (D_801DBDA0->unkC8 - from) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
        break;
    case 2:
        break;
    }
    if (D_801DBDA0->unkB8 == 0) {
        to = D_801DBDA0->unkCC;
        if (D_801DBDA0->unkCA > to) {
            to += 4096;
        }
        D_801DBDA0->unkDC = (D_801DBDA0->unkCA + (to - D_801DBDA0->unkCA) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
    } else {
        from = D_801DBDA0->unkCA;
        if (from < D_801DBDA0->unkCC) {
            from += 4096;
        }
        D_801DBDA0->unkDC = (from + (D_801DBDA0->unkCC - from) * D_801DBDA0->unkD0 / 4096) & 0xFFF;
    }
    D_801DBDA0->unkE0 = D_801DBDA0->unkBA + (D_801DBDA0->unkBC - D_801DBDA0->unkBA) * D_801DBDA0->unkD0 / 4096;
    D_801DBDA0->unkDE = D_801DBDA0->unkBE + (D_801DBDA0->unkC0 - D_801DBDA0->unkBE) * D_801DBDA0->unkD0 / 4096;
    switch (D_801DBDA0->unkCE) {
    case 0:
        D_801DBDA0->unk5C.vx = D_801DBDA0->unk64.vx + (D_801DBDA0->unk6C.vx - D_801DBDA0->unk64.vx) * D_801DBDA0->unkD0 / 4096;
        D_801DBDA0->unk5C.vy = D_801DBDA0->unk64.vy + (D_801DBDA0->unk6C.vy - D_801DBDA0->unk64.vy) * D_801DBDA0->unkD0 / 4096;
        D_801DBDA0->unk5C.vz = D_801DBDA0->unk64.vz + (D_801DBDA0->unk6C.vz - D_801DBDA0->unk64.vz) * D_801DBDA0->unkD0 / 4096;
        break;
    case 1:
        D_801DBDA0->unk54.vx = D_801DBDA0->unk74.vx + (D_801DBDA0->unk7C.vx - D_801DBDA0->unk74.vx) * D_801DBDA0->unkD0 / 4096;
        D_801DBDA0->unk54.vy = D_801DBDA0->unk74.vy + (D_801DBDA0->unk7C.vy - D_801DBDA0->unk74.vy) * D_801DBDA0->unkD0 / 4096;
        D_801DBDA0->unk54.vz = D_801DBDA0->unk74.vz + (D_801DBDA0->unk7C.vz - D_801DBDA0->unk74.vz) * D_801DBDA0->unkD0 / 4096;
        break;
    }
    func_801A97B8();
    return result;
}

void func_801A9F04(void) {
    effectZeroWords(D_801DBDA0, sizeof(D_801DBDA0_Struct));
}

void func_801A9F2C(void) {
}

void func_801A9F34(func_801A9F34_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801DBDA0->unkE8);
    D_801DBDA0->unkAC = arg0;
    D_801DBDA0->unkE2 = 0;
    D_801DBDA0->unkD0 = 0;
    D_801DBDA0->unk50 = arg0->unk0;
    D_801DBDA0->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801DBDA0->unkC2 = arg0->unk2A;
        D_801DBDA0->unkC6 = arg0->unk2E;
        D_801DBDA0->unkCA = arg0->unk32;
        D_801DBDA0->unkBA = arg0->unk36;
        D_801DBDA0->unkBE = arg0->unk26;
        break;
    case 1:
        D_801DBDA0->unkC2 = D_801DBDA0->unkD8;
        D_801DBDA0->unkC6 = D_801DBDA0->unkDA;
        D_801DBDA0->unkCA = D_801DBDA0->unkDC;
        D_801DBDA0->unkBA = D_801DBDA0->unkE0;
        D_801DBDA0->unkBE = D_801DBDA0->unkDE;
        break;
    }
    D_801DBDA0->unkD2 = arg0->unk3A;
    D_801DBDA0->unkD4 = arg0->unk3C;
    D_801DBDA0->unkD6 = arg0->unk3E;
    D_801DBDA0->unkCE = arg0->unk24;
    D_801DBDA0->unkC4 = arg0->unk2C;
    D_801DBDA0->unkC8 = arg0->unk30;
    D_801DBDA0->unkCC = arg0->unk34;
    D_801DBDA0->unkB4 = arg0->unk40;
    D_801DBDA0->unkB6 = arg0->unk42;
    D_801DBDA0->unkB8 = arg0->unk44;
    D_801DBDA0->unkBC = arg0->unk38;
    D_801DBDA0->unkC0 = arg0->unk28;
    D_801DBDA0->unkC6 = (D_801DBDA0->unkC6 + D_801DBDA0->unkE8) & 0xFFF;
    D_801DBDA0->unkC8 = (D_801DBDA0->unkC8 + D_801DBDA0->unkE8) & 0xFFF;
    switch (D_801DBDA0->unkCE) {
    case 0:
        D_801DBDA0->unk64 = D_801DBDA0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801DBDA0->unk64.vx += out.vx;
        D_801DBDA0->unk64.vy += out.vy;
        D_801DBDA0->unk64.vz += out.vz;
        D_801DBDA0->unk6C = D_801DBDA0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801DBDA0->unk6C.vx += out.vx;
        D_801DBDA0->unk6C.vy += out.vy;
        D_801DBDA0->unk6C.vz += out.vz;
        break;
    case 1:
        D_801DBDA0->unk74 = D_801DBDA0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801DBDA0->unk74.vx += out.vx;
        D_801DBDA0->unk74.vy += out.vy;
        D_801DBDA0->unk74.vz += out.vz;
        D_801DBDA0->unk7C = D_801DBDA0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801DBDA0->unk7C.vx += out.vx;
        D_801DBDA0->unk7C.vy += out.vy;
        D_801DBDA0->unk7C.vz += out.vz;
        break;
    }
    func_801A99E8();
}

static void func_801AA2F0(D_801DBDA0_track *arg0, s16 *arg1) {
    s16 *stream = *arg0->unk0;

    arg0->unk8 = *stream++;
    switch (arg0->unk8) {
    case 0:
        break;
    case 1:
        if (*stream == D_801DBDA0_TRACK_7FFE) {
            arg0->unkA = *arg1;
        } else {
            arg0->unkA = *stream;
        }
        stream++;
        arg0->unkC = *stream++;
        break;
    case 2:
        arg0->unk10 = *stream++;
        break;
    }
    arg0->unk4 = stream;
}

static s32 func_801AA38C(D_801DBDA0_track *arg0, s16 *arg1) {
    s16 value;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == D_801DBDA0_TRACK_7FFF) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == D_801DBDA0_TRACK_7FFF) {
            return 1;
        }
        arg0->unk4++;
        *arg1 = arg0->unkE = arg0->unkA + (arg0->unkC - arg0->unkA) * value / 4096;
        break;
    case 2:
        if (D_801DBDA0->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

static s32 func_801AA484(D_801DBDA0_track *arg0, s16 *arg1) {
    if (*arg0->unk0 == NULL) {
        return 1;
    }
    if (func_801AA38C(arg0, arg1) == 1) {
        arg0->unk0++;
        if (*arg0->unk0 == NULL) {
            return 1;
        }
        func_801AA2F0(arg0, arg1);
    }
    return 0;
}

void func_801AA514(func_801AA514_arg0 *arg0) {
    D_801DBDA0->unkE6 = 0;
    D_801DBDA0->unk0[0].unk0 = arg0->unk0[0];
    D_801DBDA0->unk0[1].unk0 = arg0->unk0[1];
    D_801DBDA0->unk0[2].unk0 = arg0->unk0[2];
    D_801DBDA0->unk0[3].unk0 = arg0->unk0[3];
    func_801AA2F0(&D_801DBDA0->unk0[0], &D_801DBDA0->unk5C.vy);
    func_801AA2F0(&D_801DBDA0->unk0[1], &D_801DBDA0->unkDE);
    func_801AA2F0(&D_801DBDA0->unk0[2], &D_801DBDA0->unkD8);
    func_801AA2F0(&D_801DBDA0->unk0[3], &D_801DBDA0->unkDA);
}

void func_801AA5B4(void) {
    func_801AA484(&D_801DBDA0->unk0[0], &D_801DBDA0->unk5C.vy);
    func_801AA484(&D_801DBDA0->unk0[1], &D_801DBDA0->unkDE);
    func_801AA484(&D_801DBDA0->unk0[2], &D_801DBDA0->unkD8);
    func_801AA484(&D_801DBDA0->unk0[3], &D_801DBDA0->unkDA);
    D_801DBDA0->unkE6++;
    func_801A97B8();
}

void func_801AA63C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801AA7B0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA834(s16 arg0, s16 arg1) {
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
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA8CC(s16 arg0, s16 arg1) {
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
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA964(func_801AA964_arg0 *arg0, s16 arg1) {
    func_801AA63C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AA994(func_801AA994_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AAA1C(func_801AAA1C_arg0 *arg0, func_801AAA1C_arg1 *arg1, u16 arg2) {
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

void func_801AAADC(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AAB10(EffectEntity *entity) {
    func_801AAA1C_arg0 *task = (func_801AAA1C_arg0 *)entity;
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

s32 func_801AABAC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AAC0C(func_801AAA1C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AAC0C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AAC0C_scratch));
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
    scratch->unk20.unk10 = D_801E2C88;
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
    func_800B36B8(sizeof(func_801AAC0C_scratch));
    return arg2;
}


static void func_801AAEB0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AAEC8(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AAEC8_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AAEC8_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801AAFD8(EffectEntity *entity) {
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
    func_801AAEC8(&((func_801AAA1C_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAFD8);
#endif

void func_801AB0B8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), func_801AAA1C_arg1 *arg2, u16 arg3) {
    func_801AAA1C(effectSpawnTask(&D_801E7854, arg1, sizeof(func_801AAA1C_arg0), arg0), arg2, arg3);
}

static void func_801AB110(SVECTOR *arg0) {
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

static void func_801AB2A0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AB110(&pos);
}

void func_801AB2D8(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DBDA4 >= 63) {
            D_801DBDA4 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DBDA4 < 0) {
            D_801DBDA4 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DBDA6 += 0x100;
        if (D_801DBDA6 > ONE) {
            D_801DBDA6 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DBDA6 -= 0x100;
        if (D_801DBDA6 < 0) {
            D_801DBDA6 = 0;
        }
    }
    func_801AB2A0(arg0, D_801DBDA4, D_801DBDA6);
}

void func_801AB3EC(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801ADEFC, sizeof(D_801ADEFC_Struct));
    func_801A1F10(&D_801ADEFC->unk8);
    D_801ADEFC->unk8.vy = 0;
    D_801ADEFC->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801ADEFC->unk8.vx - D_801ADEFC->unk0.vx;
    delta.vz = D_801ADEFC->unk8.vz - D_801ADEFC->unk0.vz;
    D_801ADEFC->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
}

void func_801AB4CC(EffectEntity *entity) {
    func_801A9F04();
    entity->pc++;
}

void func_801AB504(EffectEntity *entity) {
    func_801A99E8();
    if (func_801A0364(1) != 0) {
        func_801A9F34(&D_801E06DC, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB560(EffectEntity *entity) {
    func_801A99E8();
    if (func_801A0364(2) != 0) {
        func_801A9F34(&D_801E0724, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB5BC(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E076C, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB614(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E07B4, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB66C(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E07FC, &D_801ADEFC->unk8, 0);
        entity->pc++;
    }
}

void func_801AB6C8(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E0844, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB720(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E08CC, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

static void func_801AB778(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        entity->pc++;
    }
}

void func_801AB7BC(EffectEntity *entity) {
    if (func_801A0364(4) != 0) {
        entity->pc++;
    }
}

void func_801AB800(EffectEntity *entity) {
    func_801A9F2C();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB840(EffectEntity *entity) {
}

s32 func_801AB848(EffectEntity *entity) {
    EffectHandler handlers[12] = {
        func_801AB4CC, func_801AB504, func_801AB560, func_801AB5BC, func_801AB614, func_801AB66C,
        func_801AB6C8, func_801AB720, func_801AB778, func_801AB7BC, func_801AB800, func_801AB840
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

static void func_801AB904(func_801ABA48_task *arg0) {
    func_800B3960(arg0->unk8C, FUNC_800B3960_UNK_F1, 0, &arg0->unk0.unk1C);
    arg0->unk0.unk1C.vy = -256;
    arg0->unk0.unk1C.vz = D_800E3D70.vz + 1536;
}

void func_801AB958(EffectEntity *entity) {
    func_801ABA48_task *task = (func_801ABA48_task *)entity;

    func_801AB904(task);
    task->unk0.unk4C = D_801AE3A8;
    task->unk54.w = 128;
    task->unk54.h = 128;
    task->unk54.y = 0;
    task->unk54.x = 0;
    task->unk0.unk30.vx = task->unk0.unk30.vy = task->unk0.unk30.vz = ONE;
    task->unk0.unk50 = ONE;
    entity->pc++;
}

void func_801AB9C0(EffectEntity *entity) {
    func_801ABA48_task *task = (func_801ABA48_task *)entity;

    task->unk0.unk50 -= 256;
    if (task->unk0.unk50 < 2048) {
        task->unk0.unk50 = 2048;
    }
    func_801AB904(task);
    if (entity->unk024 >= 16) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ABA40(EffectEntity *entity) {
}

s32 func_801ABA48(EffectEntity *entity) {
    func_801ABA48_task *task = (func_801ABA48_task *)entity;
    EffectHandler handlers[3] = { func_801AB958, func_801AB9C0, func_801ABA40 };

    handlers[entity->pc](entity);
    task->unk92 = (task->unk92 - 16) & 0x7F;
    func_801A5C04(&task->unk0, &task->unk54, task->unk90, task->unk92);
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

static void func_801ABB0C(func_801ABA48_task *arg0) {
    func_800B3960(arg0->unk8C, FUNC_800B3960_UNK_F1, 0, &arg0->unk0.unk1C);
    arg0->unk0.unk1C.vy += 64;
}

void func_801ABB54(EffectEntity *entity) {
    func_801ABA48_task *task = (func_801ABA48_task *)entity;

    func_801ABB0C(task);
    task->unk0.unk4C = D_801B0350;
    task->unk0.unk44.vy = 2048;
    task->unk54.y = 128;
    task->unk54.w = 128;
    task->unk54.h = 128;
    task->unk54.x = 0;
    task->unk0.unk30.vx = task->unk0.unk30.vy = task->unk0.unk30.vz = ONE;
    entity->pc++;
}

void func_801ABBC0(EffectEntity *entity) {
    func_801ABB0C((func_801ABA48_task *)entity);
    if (entity->unk024 >= 16) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ABC14(EffectEntity *entity) {
}

s32 func_801ABC1C(EffectEntity *entity) {
    func_801ABA48_task *task = (func_801ABA48_task *)entity;
    EffectHandler handlers[3] = { func_801ABB54, func_801ABBC0, func_801ABC14 };

    handlers[entity->pc](entity);
    task->unk92 = (task->unk92 - 16) & 0x7F;
    func_801A5C04(&task->unk0, &task->unk54, task->unk90, task->unk92);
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

void func_801ABCE0(EffectEntity *entity) {
    func_801ABCE0_arg0 *task = (func_801ABCE0_arg0 *)entity;

    task->unk4C = D_801AE348;
    task->unk30.vx = task->unk30.vy = task->unk30.vz = ONE;
    task->unk44.vz = rand() & 0xFFF;
    entity->pc++;
}

void func_801ABD38(EffectEntity *entity) {
    func_801ABCE0_arg0 *task = (func_801ABCE0_arg0 *)entity;

    task->unk44.vz += 64;
    if (task->unk1C.vy >= 0) {
        task->unk1C.vy = 0;
    }
    if (task->unk24 >= 10) {
        task->unk30.vz -= 1024;
        if (task->unk30.vz <= 0) {
            task->unk30.vz = 16;
            task->flags |= EFFECT_FLAG_STOP;
            task->pc++;
        }
        task->unk30.vx = task->unk30.vy = task->unk30.vz;
    }
    task->unk74[1].vy += 128;
    task->unk74[1].vx -= task->unk74[1].vx / 16;
    task->unk74[1].vy -= task->unk74[1].vy / 16;
    task->unk74[1].vz -= task->unk74[1].vz / 16;
    task->unk1C.vx += task->unk74[1].vx / 16;
    task->unk1C.vy += task->unk74[1].vy / 16;
    task->unk1C.vz += task->unk74[1].vz / 16;
}

void func_801ABE60(EffectEntity *entity) {
}

static s32 func_801ABE68(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABCE0, func_801ABD38, func_801ABE60 };

    handlers[entity->pc](entity);
    func_801A5AC0(entity);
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

void func_801ABF10(EffectEntity *entity) {
    entity->unk04C = &D_801AE204;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801ABF3C(EffectEntity *entity) {
    func_801ABF3C_task *task = (func_801ABF3C_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801AC020(EffectEntity *entity) {
}

static s32 func_801AC028(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABF10, func_801ABF3C, func_801AC020 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

void func_801AC0D0(func_801AAA1C_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801ABF3C_task *task;
    func_801ABCE0_arg0 *task2;
    MATRIX mtx;
    SVECTOR unused; // never used, but the frame only has the original's size with it
    s32 count = 2;
    s32 i;

    if (arg1 < 4) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801E5334, func_801AC028, sizeof(func_801ABF3C_task), &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &task->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &task->unk1C);
            break;
        case 2:
        case 4:
            func_800B3960(slot, 28, 0, &task->unk1C);
            break;
        case 3:
        case 5:
            func_800B3960(slot, 29, 0, &task->unk1C);
            break;
        }
        if (arg1 < 4) {
            task->unk1C.vx += (rand() & 0xFF) - 128;
            task->unk1C.vz += (rand() & 0xFF) - 128;
            task->unk1C.vy = 0;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = (rand() & 0xFFF) + 512;
        } else {
            task->unk1C.vx += (rand() & 0x7F) - 64;
            task->unk1C.vz += (rand() & 0x7F) - 64;
            task->unk1C.vy = task->unk1C.vy * ((rand() & 0x3F) | 0xC0) / 256;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = 0;
        }
        ApplyMatrixSV(&mtx, &task->unk78, &task->unk78);
    }
    if (arg1 < 4) {
        count = 2;
        for (i = 0; i < count; i++) {
            task2 = effectSpawnTask(&D_801E76E4, func_801ABE68, sizeof(func_801ABA48_task), &arg0->entity);
            switch (arg1) {
            case 0:
                func_800B3960(slot, 30, 0, &task2->unk1C);
                break;
            case 1:
                func_800B3960(slot, 33, 0, &task2->unk1C);
                break;
            case 2:
                func_800B3960(slot, 28, 0, &task2->unk1C);
                break;
            case 3:
                func_800B3960(slot, 29, 0, &task2->unk1C);
                break;
            }
            task2->unk1C.vy = 0;
            effectMatrixIdentity(&mtx);
            effectMatrixRotY(&mtx, ((rand() & 0x1FF) - 256) & 0xFFF);
            effectMatrixRotX(&mtx, (rand() % 384 + 256) & 0xFFF);
            task2->unk74[1].vx = 0;
            task2->unk74[1].vy = 0;
            task2->unk74[1].vz = rand() % 2048 + 512;
            ApplyMatrixSV(&mtx, &task2->unk74[1], &task2->unk74[1]);
        }
    }
}

void func_801AC4EC(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    s32 count;
    MATRIX mtx;
    SVECTOR unused; // never used, but the frame only has the original's size with it
    func_801ABF3C_task *task;
    s32 i;

    for (i = 0, count = 2; i < count; i++) {
        task = effectSpawnTask(&D_801E5334, func_801AC028, sizeof(func_801ABF3C_task), &arg0->entity);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
        task->unk1C.vy = 0;
        task->unk1C.vx += (rand() & 0xFF) - 128;
        task->unk1C.vz += (rand() & 0xFF) - 128;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, rand() & 0xFFF);
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = (rand() & 0xFFF) + 512;
        ApplyMatrixSV(&mtx, &task->unk78, &task->unk78);
    }
}

static void func_801AC62C(func_801AAA1C_arg0 *arg0) {
    MATRIX unusedMtx; // never used, but the frame only has the original's size with it
    SVECTOR unusedVec;
    BattleEffectSlot *slot = &arg0->parts.unk30;

    arg0->parts.unk154 += arg0->parts.unk156;
    if (arg0->parts.unk154 >= ONE) {
        arg0->parts.unk154 = ONE;
        slot->pos = arg0->parts.unk148;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + (arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk154 / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + (arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk154 / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + (arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk154 / 4096;
    }
    slot->pos.vy += arg0->parts.unk158;
}

void func_801AC748(func_801AAA1C_arg0 *arg0) {
    MATRIX unusedMtx; // never used, but the frame only has the original's size with it
    SVECTOR unusedVec;
    BattleEffectSlot *slot = &arg0->parts.unk30;

    arg0->parts.unk154 = D_801E2674[arg0->parts.unk15E];
    if (arg0->parts.unk154 != ONE) {
        arg0->parts.unk15E++;
    }
    if (arg0->parts.unk154 == ONE) {
        slot->pos = arg0->parts.unk148;
    } else {
        slot->pos.vx = arg0->parts.unk140.vx + (arg0->parts.unk148.vx - arg0->parts.unk140.vx) * arg0->parts.unk154 / 4096;
        slot->pos.vy = arg0->parts.unk140.vy + (arg0->parts.unk148.vy - arg0->parts.unk140.vy) * arg0->parts.unk154 / 4096;
        slot->pos.vz = arg0->parts.unk140.vz + (arg0->parts.unk148.vz - arg0->parts.unk140.vz) * arg0->parts.unk154 / 4096;
    }
    slot->pos.vy += arg0->parts.unk158;
}

void func_801AC87C(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    func_800B3B54(owner, &D_801E9D64, &D_801E0914);
    func_800C2AB0(owner, 1);
    arg0->entity.flags |= EFFECT_FLAG_DONE;
    slot->pos = D_801ADEFC->unk0;
    slot->pos.vy = 0;
    slot->pos.vz += 0x1200;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801AAADC(&arg0->entity, 0);
    arg0->parts.unk150 = owner->flags;
    owner->flags |= BATTLE_SLOT_FLAG_UNK200;
    arg0->parts.unk134 = 0;
    arg0->entity.pc++;
}

void func_801AC988(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801ABA48_task *task;

    if (++arg0->parts.unk134 == 4) {
        func_800C4764(D_801ADF00, 1, 128);
    }
    if (func_801A0344(2) != 0) {
        task = effectSpawnTask(&D_801E76E4, func_801ABA48, sizeof(func_801ABA48_task), &arg0->entity);
        task->unk8C = slot;
        arg0->entity.unk128 = -256;
        arg0->entity.flags &= ~EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801ACA34(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];

    func_801AAB10(&arg0->entity);
    if (arg0->entity.unk136 >= 18) {
        func_801AAADC(&arg0->entity, 1);
        func_800C2AB0(owner, 2);
        arg0->entity.unk128 = 0;
        arg0->entity.pc++;
    }
}

void func_801ACAC4(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectEntity *task;

    func_801AABAC(&arg0->entity);
    if (arg0->entity.unk136 == 12) {
        task = func_801A83C0(&arg0->entity, func_801A87AC, &D_801E9D84, 56, 0, 0);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->pos);
        arg0->entity.pc++;
    }
}

void func_801ACB4C(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectEntity *task;
    func_801ABA48_task *task2;

    if (func_801AABAC(&arg0->entity) == 1) {
        if (func_801A0344(3) != 0) {
            func_801A8B24(0);
            func_800C4764(D_801AE08C, 1, 128);
            func_801AAADC(&arg0->entity, 2);
            arg0->parts.unk140 = slot->pos;
            arg0->parts.unk148 = D_801ADEFC->unk8;
            arg0->parts.unk154 = 0;
            arg0->parts.unk156 = 0x201;
            task = func_801A83C0(&arg0->entity, func_801A8900, &D_801EA6AC, 416, 1, 0);
            func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->pos);
            task2 = effectSpawnTask(&D_801E76E4, func_801ABC1C, sizeof(func_801ABA48_task), &arg0->entity);
            task2->unk8C = slot;
            arg0->entity.pc++;
        } else {
            func_801A8B24(1);
        }
    }
}

void func_801ACC98(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];

    func_801AAB10(&arg0->entity);
    func_801AC62C(arg0);
    if (arg0->parts.unk154 == ONE) {
        func_801AAADC(&arg0->entity, 3);
        func_801A83C0(&arg0->entity, func_801A8A74, &D_801ECDF0, 932, 2, 0);
        owner->flags &= ~BATTLE_SLOT_FLAG_UNK200;
        owner->flags |= arg0->parts.unk150 & BATTLE_SLOT_FLAG_UNK200;
        arg0->entity.pc++;
    }
}

void func_801ACD6C(func_801AAA1C_arg0 *arg0) {
    SVECTOR pos;

    if (func_801AABAC(&arg0->entity) == 1) {
        func_801AAADC(&arg0->entity, 4);
        pos = arg0->parts.unk140;
        arg0->parts.unk140 = arg0->parts.unk148;
        arg0->parts.unk148 = pos;
        arg0->parts.unk154 = 0;
        arg0->parts.unk156 = 0x112;
        arg0->parts.unk158 = 0;
        arg0->parts.unk15A = -512;
        arg0->parts.unk15C = 64;
        arg0->entity.pc++;
    }
}

void func_801ACE34(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];

    arg0->parts.unk15A += arg0->parts.unk15C;
    arg0->parts.unk158 += arg0->parts.unk15A;
    if (arg0->parts.unk158 > 0) {
        arg0->parts.unk158 = 0;
    }
    func_801AAB10(&arg0->entity);
    func_801AC62C(arg0);
    if (arg0->parts.unk154 == ONE) {
        func_801AAADC(&arg0->entity, 5);
        func_800C2AB0(owner, 3);
        arg0->entity.pc++;
    }
}

void func_801ACEF0(func_801AAA1C_arg0 *arg0) {
    if (func_801AABAC(&arg0->entity) == 1) {
        func_801AAADC(&arg0->entity, 6);
        arg0->entity.unk128 = 256;
        arg0->entity.pc++;
    }
}

void func_801ACF40(func_801AAA1C_arg0 *arg0) {
    func_801AAB10(&arg0->entity);
    if (arg0->entity.unk136 >= 18) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801ACF94(func_801AAA1C_arg0 *arg0) {
}

s32 func_801ACF9C(func_801AAA1C_arg0 *arg0) {
    BattleEffectSlot *slot;
    BattleEffectSlot *slot2;
    func_800BB368_out *out;
    void (*handlers[11])(func_801AAA1C_arg0 *) = {
        func_801AC87C, func_801AC988, func_801ACA34, func_801ACAC4, func_801ACB4C, func_801ACC98,
        func_801ACD6C, func_801ACE34, func_801ACEF0, func_801ACF40, func_801ACF94
    };

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vz += arg0->entity.unk128;
    slot->pos.vy += arg0->entity.unk126;
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        // The match needs the table in a local of its own.
        out = D_801E9364;
        g_effectPrimCursor = (void *)func_801AAC0C(arg0, out, (s32)g_effectPrimCursor);
        if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
            if (slot->unk060.unk00C.unk0.b == 0) {
                switch (slot->unk060.unk00C.unk6) {
                case 1:
                    func_801AC0D0(arg0, 2);
                    break;
                case 2:
                    func_801AC0D0(arg0, 1);
                    func_801AC0D0(arg0, 3);
                    break;
                case 4:
                    func_801AC0D0(arg0, 0);
                    break;
                }
            } else if (slot->unk060.unk00C.unk0.b == 1) {
                if (slot->unk060.unk00C.unk6 < 6) {
                    func_801AC0D0(arg0, 4);
                    func_801AC0D0(arg0, 5);
                }
            } else if (slot->unk060.unk00C.unk0.b == 5) {
                if (slot->unk060.unk00C.unk6 < 6) {
                    func_801AC4EC(arg0);
                }
            }
        }
    }
    D_800F1A30 = arg0->parts.unk30.mtx;
    slot2 = &arg0->parts.unk30;
    slot2->mtx.t[0] = slot2->pos.vx;
    slot2->mtx.t[1] = slot2->pos.vy;
    slot2->mtx.t[2] = slot2->pos.vz;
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

void func_801AD240(EffectEntity *entity) {
    func_800BB084(D_801F07B8);
    if (func_801A027C(1) != 0) {
        entity->pc++;
    }
}

void func_801AD290(EffectEntity *entity) {
    if (func_801A0344(1) != 0) {
        entity->pc++;
    }
}

static void func_801AD2D4(EffectEntity *entity) {
    if (func_801A8D30() == 1) {
        entity->pc++;
    }
}

static void func_801AD318(EffectEntity *entity) {
    if (D_801ADEFC->unk46 >= 15) {
        entity->pc++;
    }
}

void func_801AD350(EffectEntity *entity) {
    if (func_801A027C(2) != 0) {
        entity->pc++;
    }
}

void func_801AD394(EffectEntity *entity) {
    if (func_801A0344(2) != 0) {
        entity->pc++;
    }
}

void func_801AD3D8(EffectEntity *entity) {
    if (D_801E2820->unk166 == 0) {
        entity->pc++;
    }
}

void func_801AD40C(EffectEntity *entity) {
    if (func_801A027C(3) != 0) {
        entity->pc++;
    }
}

void func_801AD450(EffectEntity *entity) {
    if (func_801A0344(3) != 0) {
        entity->pc++;
    }
}

void func_801AD494(EffectEntity *entity) {
    if (D_801ADEFC->unk46 >= 50) {
        D_801ADEFC->unk48 = 1;
        entity->pc++;
    }
}

static void func_801AD4D0(EffectEntity *entity) {
    if (D_801ADEFC->unk46 >= 60) {
        entity->pc++;
    }
}

void func_801AD508(EffectEntity *entity) {
    if (func_801A027C(4) != 0) {
        entity->pc++;
    }
}

void func_801AD54C(EffectEntity *entity) {
    if (func_801A0344(4) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AD598(EffectEntity *entity) {
}

s32 func_801AD5A0(EffectEntity *entity) {
    EffectHandler handlers[14] = {
        func_801AD240, func_801AD290, func_801AD2D4, func_801AD318, func_801AD350, func_801AD394, func_801AD3D8,
        func_801AD40C, func_801AD450, func_801AD494, func_801AD4D0, func_801AD508, func_801AD54C, func_801AD598
    };

    func_801A02C0(entity);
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

void func_801AD674(EffectEntity *entity) {
}

void func_801AD67C(EffectEntity *entity) {
    if (D_801ADEFC->unk40 == 1) {
        func_801AAA1C(effectSpawnTask(&D_801E7854, func_801ACF9C, sizeof(func_801AAA1C_arg0), entity), &D_801DBDA8, 3);
    }
}

void func_801AD6D8(EffectEntity *entity) {
    func_801AB3EC(entity);
    func_801A8D84();
    effectSpawnTask(&D_801E2894, func_801A919C, 48, entity);
    effectSpawnTask(&D_801E29E4, func_801AD5A0, 72, entity);
    entity->pc++;
}

void func_801AD750(EffectEntity *entity) {
    s32 i;

    if (D_801ADEFC->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801AD82C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801ADEFC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AD86C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD894(EffectEntity *entity) {
}

static s32 func_801AD89C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AD6D8, func_801AD750, func_801AD82C,
                                  func_801AD86C, func_801AD894 };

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

static void func_801AD95C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD970(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD984(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801AD9AC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E2EE4, func_801AD89C, 0x58, entity);
    entity->pc++;
}

static void func_801ADA04(EffectEntity *entity) {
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

static void func_801ADA64(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ADA78(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ADAA0(EffectEntity *entity) {
    func_800B2FF8(D_801B2938, &entity->unk060[2]);
    entity->pc++;
}

static void func_801ADAE4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801ADB0C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ADB28(EffectEntity *entity) {
}

s32 func_801ADB30(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AD95C, func_801AD970, func_801AD984, func_801AD9AC, func_801ADA04,
        func_801ADA64, func_801ADA78, func_801ADAA0, func_801ADAE4, func_801ADB0C,
        func_801ADB28
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801E26A0 = (u8 *)view;
    D_801E269C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E2C8C;
        D_801E2C88 = (s32)D_801E2C94;
    } else {
        g_effectPrimCursor = D_801E2C90;
        D_801E2C88 = (s32)D_801E2C98;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801E2EE4);
    entity->unk05E += func_800B2B68(&D_801E29E4);
    entity->unk05E += func_800B2B68(&D_801E2894);
    entity->unk05E += func_800B2B68(&D_801E7854);
    entity->unk05E += func_800B2B68(&D_801E5334);
    entity->unk05E += func_800B2B68(&D_801E76E4);
    entity->unk05E += func_800B2B68(&D_801E9244);
    entity->unk05E += func_800B2B68(&D_801E2C74);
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
