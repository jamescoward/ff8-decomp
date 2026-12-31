/**
 * @file effect_090_6E64.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "effect/effect_090_6E64.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_090.h"
#include "effect/effect_090_1DD8.h"
#include "effect/effect_090_5CF0.h"
#include "effect/effect_090_11F8.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"
#include "stage/stage.h"

static s32 func_8019D11C(EffectEntity *entity);

void func_8019B0AC(EffectEntity *entity);

static s32 func_80198CE8(EffectEntity *entity);

void func_80199A50(void);

s32 func_80199FD0(D_8019E294_unk0 *arg0, s16 *arg1);

void func_80199304(void);

static s32 func_80199ED8(D_8019E294_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_8019A060_arg0;

void func_80199E3C(D_8019E294_unk0 *arg0, s16 *arg1);

struct func_80199A80_arg0 {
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

extern func_80199A80_arg0 D_801A5770;

extern func_80199A80_arg0 D_801A5890;

extern func_80199A80_arg0 D_801A58D8;

extern func_80199A80_arg0 D_801A5920;

extern func_80199A80_arg0 D_801A5968;

extern func_80199A80_arg0 D_801A59B0;

extern func_8019A060_arg0 D_801A5760;

void func_8019A100(func_8019A060_arg0 *arg0);

void func_80199A80(func_80199A80_arg0 *arg0, SVECTOR *arg1, s16 arg2);

#define FUNC_80199ED8_END 0x7FFF

#define FUNC_80199E3C_VALUE_7FFE 0x7FFE

void func_8019D704(EffectEntity *entity);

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
} func_8019AA14_record;

static void func_8019ADEC(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

void func_8019BA7C(EffectEntity *entity);

void func_8019BA0C(EffectEntity *entity);

void func_8019B9D8(EffectEntity *entity);

void func_8019B984(EffectEntity *entity);

void func_8019B634(EffectEntity *entity);

void func_8019B5B4(EffectEntity *entity);

void func_8019B56C(EffectEntity *entity);

void func_8019B4A8(EffectEntity *entity);

void func_8019B44C(EffectEntity *entity);

void func_8019B404(EffectEntity *entity);

void func_8019B350(EffectEntity *entity);

void func_8019B2B0(EffectEntity *entity);

void func_8019B260(EffectEntity *entity);

void func_8019B1D0(EffectEntity *arg0);

static s32 func_801977B0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

static void func_80196F68(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_8019A4E0_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_8019A4B0_arg0;

void func_8019A188(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_8019A568_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_8019A758_scratch;

s32 func_8019A758(func_8019A568_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801A601C;

extern s16 *D_801A6014;

extern SVECTOR D_801A6008;

extern s16 D_801A6010;

extern s16 D_8019E1DC[];

extern s16 D_8019E1F0[];

extern s16 D_8019E204[];

extern s16 D_8019E218[];

extern s16 D_8019E22C[];

extern s16 D_8019E240[];

extern func_80199A80_arg0 D_801A5848;

extern func_800BB368_out D_801A6E78;

extern EffectPoseModel D_801CDD74;

extern BattleSpriteAnim D_8019E0C4;

extern u8 D_8019DAE0[];

extern u8 D_8019DD10[];

extern u8 D_801A59F8[];

extern u8 D_801A5A18[];

extern u8 D_801ABCD0[];

// Offset 0x70 is a halfword in this script but a BattleSpriteAnim pointer in other scripts.
typedef struct {
    /** 0x00 */ u8 pad00[0x29];
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x4C - 0x2A];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ u8 pad50[2];
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[2];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[0x6C - 0x58];
    /** 0x6C */ s16 unk6C;
    /** 0x6E */ s16 unk6E;
    /** 0x70 */ s16 unk70;
} func_8019C038_arg0;

typedef struct {
    /** 0x00 */ EffectPoseModel unk0;
    /** 0x08 */ s32 unk8[1]; // byte offsets from the start of this struct
} func_80198108_model;

extern BattleSpriteAnim D_8019DFD8;

extern BattleSpriteAnim D_8019E000;

extern BattleSpriteAnim D_8019DEF4;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801977B0_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801977B0_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801977B0_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801977B0_colour *colour;
    func_801977B0_depth *depth;
    func_801977B0_anim *anim;
} func_801977B0_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801977B0_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801977B0_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801977B0_depthKey *depth;
    func_801977B0_animKey *anim;
} func_801977B0_table;

static s32 *func_801975A4(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

static void func_801988E0(void);

#define FUNC_8019753C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019753C_arg1;

static void func_8019753C(s32 arg0, func_8019753C_arg1 *arg1, s32 *arg2);

#define FUNC_801974D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801974D4_arg1;

static void func_801974D4(s32 arg0, func_801974D4_arg1 *arg1, s16 *arg2);

s32 func_80199534(void);

s32 func_8019888C(void);

void func_8019AC5C(SVECTOR *arg0);

static s32 func_8019D478(EffectEntity *entity);

static void func_8019C5CC(EffectEntity *entity);

static void func_8019C61C(func_8019A568_arg0 *arg0);

void func_8019C228(EffectEntity *entity);

void func_8019C128(EffectEntity *entity);

void func_8019C038(EffectEntity *entity);

void func_8019BBAC(EffectEntity *entity);

void func_8019BB64(EffectEntity *entity);

void func_8019BB3C(EffectEntity *entity);

void func_8019D470(EffectEntity *entity);

void func_8019D448(EffectEntity *entity);

void func_8019D408(EffectEntity *entity);

void func_8019D388(EffectEntity *entity);

void func_8019D310(EffectEntity *entity);

void func_8019BF80(EffectEntity *entity);

void func_8019BEF0(EffectEntity *entity);

void func_8019BEC0(EffectEntity *entity);

void func_8019BE40(EffectEntity *entity);

static void func_8019BDD4(EffectEntity *entity);

void func_8019CD7C(EffectEntity *entity);

void func_8019CE24(EffectEntity *entity);

void func_8019D01C(EffectEntity *entity);

void func_8019D060(EffectEntity *entity);

void func_8019CD20(EffectEntity *entity);

void func_8019CCF4(EffectEntity *entity);

void func_8019CC4C(EffectEntity *entity);

void func_8019CBE4(EffectEntity *entity);

void func_8019CB98(EffectEntity *entity);

void func_8019901C(EffectEntity *entity);

void func_80198F78(EffectEntity *entity);

void func_80198D88(EffectEntity *entity);

void func_80198CE0(EffectEntity *entity);

void func_80198C3C(EffectEntity *entity);

void func_80198A04(EffectEntity *entity);

void func_801985D8(EffectEntity *entity);

void func_80198530(EffectEntity *entity);

void func_8019849C(EffectEntity *entity);

void func_80196E64(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_80196F68(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_80196F68_arg2 *req = (func_80196F68_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it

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
        func_80196E64((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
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
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk14 = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk14 = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk14 |= 0xC;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk10 = req->unk58;
    if (req->unk56 == 0) {
        prim->unk10 = D_801A6014[arg1->mesh];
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
        D_800FA5F0 = (s32)func_8019493C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    } else {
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
        D_800FA5F0 = (s32)func_8019493C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_80197354(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801974D4(s32 arg0, func_801974D4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801974D4_END) {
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

static void func_8019753C(s32 arg0, func_8019753C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019753C_END) {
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

static s32 *func_801975A4(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801A5CB4 != 0) {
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
        func_8019753C(arg4, (func_8019753C_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019753C(arg4, (func_8019753C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019753C(arg4, (func_8019753C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801977B0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801977B0_table depthTab;
    func_801977B0_table animTab;
    u8 *entry;
    func_801977B0_slot slot;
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
        slot.word = func_801975A4(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801975A4(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801975A4(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801A5CB4 != 0) {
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
            func_801974D4(arg0[1], (func_801974D4_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801974D4(arg0[1], (func_801974D4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801974D4(arg0[1], (func_801974D4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801A5CB4 == 0) {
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
                if (depthKey == FUNC_801974D4_END) {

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
            if (D_801A5CB4 == 0) {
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
                if (animKey == FUNC_801974D4_END) {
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
    if (D_801A5CB4 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_80197DD0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_80197DD0_task *task;

    task = effectSpawnTask(&D_801ABA98, arg1, sizeof(func_80197DD0_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_80197E48(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801A6288;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801977B0(arg0->unk94, func_80196F68, (EffectDrawRequest *)&req);
}

void func_80197F78(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801A6288;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801977B0(arg0->unk94, func_80196F68, (EffectDrawRequest *)&req);
}

void func_801980A4(EffectEntity *entity) {
    func_80197DD0_task *task = (func_80197DD0_task *)entity;
    func_80196F68_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801A6288;
    func_801977B0(task->unk94, func_80196F68, (EffectDrawRequest *)&req);
}

void func_80198108(func_801A745C_arg0 *arg0) {
    func_80198108_model *model = (func_80198108_model *)arg0->unk74;
    func_80195E84_arg1 bounds;
    s32 offset;

    offset = (model->unk8[7] / 4) * 4;
    bounds.unk0 = bounds.unk2 = bounds.unk4 = 0x7FFF;
    bounds.unk6 = bounds.unk8 = bounds.unkA = -0x7FFF;
    func_80195E84((s32 *)((u8 *)model + offset), &bounds);
    func_80196BF8(&arg0->unk1C, (func_80195F7C_arg1 *)&bounds);
}

void func_80198188(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;
    SVECTOR vec;

    if (arg0->unk24 >= 6) {
        func_80197354(arg0->unk74, arg0->unk94, arg0->unk78);
        arg0->unk1C = D_8019DADC->unk0;
        arg0->unk1C.vy = 0;
        func_801911F8(arg0->unk60.vy, 0x180, &vec);
        arg0->unk1C.vx += vec.vx;
        arg0->unk1C.vy += vec.vy;
        arg0->unk1C.vz += vec.vz;
        D_801A6014 = D_8019E1DC;
        arg0->unk50.vz = 0x1000;
        arg0->unk50.vy = 0x1000;
        arg0->unk50.vx = 0x1000;
        func_80198108(arg0);
        arg0->unk29++;
    }
}

void func_80198274(EffectEntity *entity) {
    if (func_8019024C(2) != 0) {
        entity->pc++;
    }
}

void func_801982B8(EffectEntity *entity) {
    if (func_80190314(2) != 0) {
        func_80197E48((func_801A745C_arg0 *)entity);
        entity->pc++;
    }
}

void func_80198304(EffectEntity *entity) {
    // The drawer reads the same task as a different struct: from 0x30 on, its fields don't fit EffectEntity's.
    if (func_80190314(3) != 0 || func_80197E48((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_80198360(EffectEntity *entity) {
}

s32 func_80198368(EffectEntity *entity) {
    EffectHandler handlers[5] = {
        func_80198188, func_80198274, func_801982B8, func_80198304, func_80198360
    };

    if (D_8019DADC->unk46 == 0x1E) {
        D_801A6014 = D_8019E1F0;
    } else if (D_8019DADC->unk46 == 0x5A) {
        D_801A6014 = D_8019E204;
    } else if (D_8019DADC->unk46 == 0x64) {
        D_801A6014 = D_8019E218;
    } else if (D_8019DADC->unk46 == 0x69) {
        D_801A6014 = D_8019E22C;
    } else if (D_8019DADC->unk46 == 0x71) {
        D_801A6014 = D_8019E240;
    }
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

void func_8019849C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_80197354(task->unk74, task->unk94, task->unk78);
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    // The match needs the store before the copy that overwrites it.
    task->unk1C.vy = 0;
    task->unk1C = D_801A6008;
    task->unk88 = D_801A6010;
    func_80197E48(task);
    task->unk29++;
}

void func_80198530(EffectEntity *entity) {
    entity->pos = D_801A6008;
    ((func_801A745C_arg0 *)entity)->unk88 = D_801A6010;
    if (D_801A6008.vx == 0x7FFF) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    if (func_80197E48((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801985D8(EffectEntity *entity) {
}

static s32 func_801985E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019849C, func_80198530, func_801985D8 };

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

static void func_80198680(s32 arg0) {
    if (arg0 == 0) {
        if (D_801A5CB0 == 1) {
            D_801A5CB0 = 0;
            D_801A5CB4 = 0;
            func_800C5338(0);
        }
    } else if (D_801A5CB0 == 0) {
        D_801A5CB0 = 1;
        D_801A5CB4 = 1;
        func_800C5338(1);
    }
}

void func_801986EC(s32 arg0) {
    if (arg0 == 0) {
        if (D_801A5CB0 == 1) {
            D_801A5CB0 = 0;
            D_801A5CB4 = 0;
        }
    } else if (D_801A5CB0 == 0) {
        D_801A5CB0 = 1;
        D_801A5CB4 = 1;
    }
}

void func_80198734(s32 arg0) {
    func_800BB084(D_801A5E38->unkC);
    D_801A5E34->unk164 = 0;
}

void func_80198768(s32 arg0) {
    D_801A5E34->unk100 += D_801A5E38->unk8;
    D_801A5E34->unk164 = 0;
}

void func_80198790(s32 arg0) {
    func_800C49A8(D_801A5E38->unkC, &D_801A5E34->unk16A);
    D_801A5E34->unk164 = 0;
}

void func_801987D8(s32 arg0) {
    D_801A5E34->unk100 += D_801A5E38->unk8;
    D_801A5E34->unk16A = 1;
    D_801A5E34->unk164 = 0;
}

void func_8019880C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019881C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019882C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019883C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019884C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019885C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019886C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

void func_8019887C(s32 arg0) {
    D_801A5E34->unk164 = 0;
}

s32 func_8019888C(void) {
    if (D_801A5E34->unk166 != 0) {
        return 0;
    }
    if (D_801A5E38->unk0 != 0) {
        return 0;
    }
    D_801A5E34->unk166 = 1;
    D_801A5E38++;
    return 1;
}

static void func_801988E0(void) {
    D_801A5E38 = D_8019E254;
    D_801A5E34 = &D_801A5CC8;
    effectZeroWords(D_801A5E34, sizeof(D_801A5E34_Struct));
    D_801A5E34->unk100 = D_801A5CC0;
    D_801A5CC0 += 0xA000;
    D_801A5E34->unk114[0] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk114[1] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk114[2] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk114[3] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk104[0] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk104[1] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk104[2] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk104[3] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[0] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[1] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[2] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[3] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[4] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[5] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[6] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk124[7] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[0] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[1] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[2] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[3] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[4] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[5] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[6] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk144[7] = PSX_RAM(u8, 0x801E0000);
    D_801A5E34->unk164 = 0;
    D_801A5E34->unk166 = 0;
}

static void func_801989B0(void) {
    D_801A5E34->unk0[D_801A5E34->unk168] = D_801A5E38->unkC;
    D_801A5E34->unk80[D_801A5E34->unk168] = D_801A5E38->unkC + D_801A5E38->unk8;
    D_801A5E34->unk168++;
}

void func_80198A04(EffectEntity *entity) {
    switch (D_801A5E38->unk0) {
    case 0:
        D_801A5E34->unk166 = 0;
        break;
    case 1:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk100;
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_80198734);
        entity->pc++;
        break;
    case 2:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk104[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019880C);
        func_801989B0();
        entity->pc++;
        break;
    case 3:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk124[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019882C);
        func_801989B0();
        entity->pc++;
        break;
    case 4:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk144[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019884C);
        func_801989B0();
        entity->pc++;
        break;
    case 5:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk114[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019886C);
        func_801989B0();
        entity->pc++;
        break;
    case 6:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk100;
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_80198790);
        entity->pc++;
        break;
    case 0xFF:
        D_801A5E34->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_80198C3C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801A5E38->unk0 == 6) {
        if (D_801A5E34->unk164 == 0 && D_801A5E34->unk16A != 0) {
            D_801A5E34->unk16A = 0;
            D_801A5E38++;
            entity->pc--;
        }
    } else if (D_801A5E34->unk164 == 0) {
        D_801A5E38++;
        entity->pc--;
    }
}

void func_80198CE0(EffectEntity *entity) {
}

static s32 func_80198CE8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80198A04, func_80198C3C, func_80198CE0 };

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

void func_80198D88(EffectEntity *entity) {
    switch (D_801A5E38->unk0) {
    case 0:
        D_801A5E34->unk166 = 1;
        D_801A5E38++;
        break;
    case 1:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk100;
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_80198768);
        entity->pc++;
        break;
    case 2:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk104[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019881C);
        entity->pc++;
        break;
    case 3:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk124[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019883C);
        entity->pc++;
        break;
    case 4:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk144[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019885C);
        entity->pc++;
        break;
    case 5:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk114[D_801A5E38->unk4];
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_8019887C);
        entity->pc++;
        break;
    case 6:
        D_801A5E34->unk164 = 1;
        D_801A5E38->unkC = D_801A5E34->unk100;
        func_8009B5C4(D_801A5E38->unk2, D_801A5E38->unkC, 0, func_801987D8);
        entity->pc++;
        break;
    case 0xFF:
        D_801A5E34->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_80198F78(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801A5E38->unk0 == 6) {
        if (D_801A5E34->unk164 == 0 && D_801A5E34->unk16A != 0) {
            D_801A5E34->unk16A = 0;
            D_801A5E38++;
            entity->pc--;
        }
    } else if (D_801A5E34->unk164 == 0) {
        D_801A5E38++;
        entity->pc--;
    }
}

void func_8019901C(EffectEntity *entity) {
}

static s32 func_80199024(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80198D88, func_80198F78, func_8019901C };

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

void func_801990C4(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801A5E34->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801A5E34->unk0[i]);
        effectTextHex((u32)D_801A5E34->unk80[i]);
        effectTextNewline();
    }
}

static void func_80199174(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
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
    g_effectPrimCursor = line;
}

void func_80199304(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_8019E294->unkDA);
    effectMatrixRotX(&mtx, D_8019E294->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_8019E294->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_8019E294->unkCE) {
    case 0:
        pos.vx = D_8019E294->unk5C.vx + moved.vx;
        pos.vy = D_8019E294->unk5C.vy + moved.vy;
        pos.vz = D_8019E294->unk5C.vz + moved.vz;
        D_8019E294->unk54 = pos;
        break;
    case 1:
        pos.vx = D_8019E294->unk54.vx + moved.vx;
        pos.vy = D_8019E294->unk54.vy + moved.vy;
        pos.vz = D_8019E294->unk54.vz + moved.vz;
        D_8019E294->unk5C.vx = pos.vx + moved.vx;
        D_8019E294->unk5C.vy = pos.vy + moved.vy;
        D_8019E294->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_8019E294->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_8019E294->unkE0;
    D_800F02A0 = D_8019E294->unkDC;
}

s32 func_80199534(void) {
    s32 result = 0;

    D_8019E294->unkE2 = D_8019E294->unkE2 + 1;
    if (D_8019E294->unk50 == NULL) {
        D_8019E294->unkD2 = D_8019E294->unkD2 + D_8019E294->unkD4;
        if (D_8019E294->unkD4 > 0) {
            if (D_8019E294->unkD6 < D_8019E294->unkD2) {
                D_8019E294->unkD2 = D_8019E294->unkD6;
            }
        } else if (D_8019E294->unkD4 < 0) {
            if (D_8019E294->unkD2 < D_8019E294->unkD6) {
                D_8019E294->unkD2 = D_8019E294->unkD6;
            }
        }
        D_8019E294->unkD0 = D_8019E294->unkD0 + D_8019E294->unkD2;
    } else {
        D_8019E294->unkD0 = *D_8019E294->unk50;
        if (D_8019E294->unkD0 != 0x1000) {
            D_8019E294->unk50++;
        }
    }
    if (D_8019E294->unkD0 >= 0x1000) {
        D_8019E294->unkD0 = 0x1000;
        result = 1;
    }
    if (D_8019E294->unkB4 == 0) {
        s16 a = D_8019E294->unkC2;
        s16 b = D_8019E294->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_8019E294->unkD8 = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_8019E294->unkC2;
        s16 b = D_8019E294->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_8019E294->unkD8 = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
    }
    switch (D_8019E294->unkB6) {
    case 0:
        {
            s16 a = D_8019E294->unkC6;
            s16 b = D_8019E294->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_8019E294->unkDA = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_8019E294->unkC6;
            s16 b = D_8019E294->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_8019E294->unkDA = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_8019E294->unkB8 == 0) {
        s16 a = D_8019E294->unkCA;
        s16 b = D_8019E294->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_8019E294->unkDC = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_8019E294->unkCA;
        s16 b = D_8019E294->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_8019E294->unkDC = (a + (b - a) * D_8019E294->unkD0 / 4096) & 0xFFF;
    }
    D_8019E294->unkE0 = D_8019E294->unkBA + (D_8019E294->unkBC - D_8019E294->unkBA) * D_8019E294->unkD0 / 4096;
    D_8019E294->unkDE = D_8019E294->unkBE + (D_8019E294->unkC0 - D_8019E294->unkBE) * D_8019E294->unkD0 / 4096;
    switch (D_8019E294->unkCE) {
    case 0:
        D_8019E294->unk5C.vx = D_8019E294->unk64.vx + (D_8019E294->unk6C.vx - D_8019E294->unk64.vx) * D_8019E294->unkD0 / 4096;
        D_8019E294->unk5C.vy = D_8019E294->unk64.vy + (D_8019E294->unk6C.vy - D_8019E294->unk64.vy) * D_8019E294->unkD0 / 4096;
        D_8019E294->unk5C.vz = D_8019E294->unk64.vz + (D_8019E294->unk6C.vz - D_8019E294->unk64.vz) * D_8019E294->unkD0 / 4096;
        break;
    case 1:
        D_8019E294->unk54.vx = D_8019E294->unk74.vx + (D_8019E294->unk7C.vx - D_8019E294->unk74.vx) * D_8019E294->unkD0 / 4096;
        D_8019E294->unk54.vy = D_8019E294->unk74.vy + (D_8019E294->unk7C.vy - D_8019E294->unk74.vy) * D_8019E294->unkD0 / 4096;
        D_8019E294->unk54.vz = D_8019E294->unk74.vz + (D_8019E294->unk7C.vz - D_8019E294->unk74.vz) * D_8019E294->unkD0 / 4096;
        break;
    }
    func_80199304();
    return result;
}

void func_80199A50(void) {
    effectZeroWords(D_8019E294, sizeof(D_8019E294_Struct));
}

void func_80199A78(void) {
}

void func_80199A80(func_80199A80_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_8019E294->unkE8);
    D_8019E294->unkAC = arg0;
    D_8019E294->unkE2 = 0;
    D_8019E294->unkD0 = 0;
    D_8019E294->unk50 = arg0->unk0;
    D_8019E294->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_8019E294->unkC2 = arg0->unk2A;
        D_8019E294->unkC6 = arg0->unk2E;
        D_8019E294->unkCA = arg0->unk32;
        D_8019E294->unkBA = arg0->unk36;
        D_8019E294->unkBE = arg0->unk26;
        break;
    case 1:
        D_8019E294->unkC2 = D_8019E294->unkD8;
        D_8019E294->unkC6 = D_8019E294->unkDA;
        D_8019E294->unkCA = D_8019E294->unkDC;
        D_8019E294->unkBA = D_8019E294->unkE0;
        D_8019E294->unkBE = D_8019E294->unkDE;
        break;
    }
    D_8019E294->unkD2 = arg0->unk3A;
    D_8019E294->unkD4 = arg0->unk3C;
    D_8019E294->unkD6 = arg0->unk3E;
    D_8019E294->unkCE = arg0->unk24;
    D_8019E294->unkC4 = arg0->unk2C;
    D_8019E294->unkC8 = arg0->unk30;
    D_8019E294->unkCC = arg0->unk34;
    D_8019E294->unkB4 = arg0->unk40;
    D_8019E294->unkB6 = arg0->unk42;
    D_8019E294->unkB8 = arg0->unk44;
    D_8019E294->unkBC = arg0->unk38;
    D_8019E294->unkC0 = arg0->unk28;
    D_8019E294->unkC6 = (D_8019E294->unkC6 + D_8019E294->unkE8) & 0xFFF;
    D_8019E294->unkC8 = (D_8019E294->unkC8 + D_8019E294->unkE8) & 0xFFF;
    switch (D_8019E294->unkCE) {
    case 0:
        D_8019E294->unk64 = D_8019E294->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_8019E294->unk64.vx += out.vx;
        D_8019E294->unk64.vy += out.vy;
        D_8019E294->unk64.vz += out.vz;
        D_8019E294->unk6C = D_8019E294->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_8019E294->unk6C.vx += out.vx;
        D_8019E294->unk6C.vy += out.vy;
        D_8019E294->unk6C.vz += out.vz;
        break;
    case 1:
        D_8019E294->unk74 = D_8019E294->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_8019E294->unk74.vx += out.vx;
        D_8019E294->unk74.vy += out.vy;
        D_8019E294->unk74.vz += out.vz;
        D_8019E294->unk7C = D_8019E294->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_8019E294->unk7C.vx += out.vx;
        D_8019E294->unk7C.vy += out.vy;
        D_8019E294->unk7C.vz += out.vz;
        break;
    }
    func_80199534();
}

void func_80199E3C(D_8019E294_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_80199E3C_VALUE_7FFE) {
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

static s32 func_80199ED8(D_8019E294_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_80199ED8_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_80199ED8_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_8019E294->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_80199FD0(D_8019E294_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_80199ED8(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_80199E3C(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_8019A060(func_8019A060_arg0 *arg0) {
    D_8019E294->unkE6 = 0;
    D_8019E294->unk0[0].unk0 = arg0->unk0;
    D_8019E294->unk0[1].unk0 = arg0->unk4;
    D_8019E294->unk0[2].unk0 = arg0->unk8;
    D_8019E294->unk0[3].unk0 = arg0->unkC;
    func_80199E3C(&D_8019E294->unk0[0], &D_8019E294->unk5C.vy);
    func_80199E3C(&D_8019E294->unk0[1], &D_8019E294->unkDE);
    func_80199E3C(&D_8019E294->unk0[2], &D_8019E294->unkD8);
    func_80199E3C(&D_8019E294->unk0[3], &D_8019E294->unkDA);
}

void func_8019A100(func_8019A060_arg0 *arg0) {
    func_80199FD0(&D_8019E294->unk0[0], &D_8019E294->unk5C.vy);
    func_80199FD0(&D_8019E294->unk0[1], &D_8019E294->unkDE);
    func_80199FD0(&D_8019E294->unk0[2], &D_8019E294->unkD8);
    func_80199FD0(&D_8019E294->unk0[3], &D_8019E294->unkDA);
    D_8019E294->unkE6++;
    func_80199304();
}

void func_8019A188(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_8019A2FC(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_8019A188(slot, arg0, arg1);
        }
    }
}

void func_8019A380(s16 arg0, s16 arg1) {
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
            func_8019A188(slot, arg0, arg1);
        }
    }
}

void func_8019A418(s16 arg0, s16 arg1) {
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
            func_8019A188(slot, arg0, arg1);
        }
    }
}

void func_8019A4B0(func_8019A4B0_arg0 *arg0, s16 arg1) {
    func_8019A188(&arg0->unk30, arg0->unk13A, arg1);
}

void func_8019A4E0(func_8019A4E0_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_8019A568(func_8019A568_arg0 *arg0, func_8019A568_arg1 *arg1, u16 arg2) {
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

void func_8019A628(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_8019A65C(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;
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

s32 func_8019A6F8(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_8019A758(func_8019A568_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_8019A758_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_8019A758_scratch));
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
    scratch->unk20.unk10 = D_801A601C;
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
    func_800B36B8(sizeof(func_8019A758_scratch));
    return arg2;
}


static void func_8019A9FC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_8019AA14(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_8019AA14_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_8019AA14_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_8019AB24(EffectEntity *entity) {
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
    func_8019AA14((BattleEffectSlot *)&entity->unk030, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AB24);
#endif

static void func_8019AC04(EffectEntity *arg0, void *arg1, func_8019A568_arg1 *arg2, u16 arg3) {
    func_8019A568(effectSpawnTask(&D_801AB048, arg1, sizeof(func_8019A568_arg0), arg0), arg2, arg3);
}

void func_8019AC5C(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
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
    g_effectPrimCursor = line;
}

static void func_8019ADEC(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_8019AC5C(&pos);
}

void func_8019AE24(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_8019E298 >= 63) {
            D_8019E298 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_8019E298 < 0) {
            D_8019E298 = 0;
        }
    }
    if (buttons & PADLright) {
        D_8019E29A += 0x100;
        if (D_8019E29A > ONE) {
            D_8019E29A = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_8019E29A -= 0x100;
        if (D_8019E29A < 0) {
            D_8019E29A = 0;
        }
    }
    func_8019ADEC(arg0, D_8019E298, D_8019E29A);
}

void func_8019AF38(BattleEffectSlot *arg0, func_8019AF38_arg1 *arg1) {
    SVECTOR a;
    SVECTOR b;
    MATRIX m;

    a.vx = arg0->unk034;
    a.vy = arg0->unk036;
    a.vz = arg0->unk038;
    b.vx = arg0->unk03A;
    b.vy = arg0->unk03C;
    b.vz = arg0->unk03E;
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, arg0->facing);
    ApplyMatrixSV(&m, &a, &a);
    ApplyMatrixSV(&m, &b, &b);
    a.vx += arg0->pos.vx;
    a.vy += arg0->pos.vy;
    a.vz += arg0->pos.vz;
    a.vx += arg0->pos.vx;
    b.vx += arg0->pos.vx;
    b.vy += arg0->pos.vy;
    b.vz += arg0->pos.vz;
    arg1->unk0 = a.vx;
    arg1->unk2 = a.vy;
    arg1->unk4 = a.vz;
    arg1->unk6 = b.vx;
    arg1->unk8 = b.vy;
    arg1->unkA = b.vz;
}

void func_8019B0AC(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_8019DADC, sizeof(D_8019DADC_Struct));
    func_800B3960(&D_800EF2D0[entity->unk02D], FUNC_800B3960_UNK_F0, 0, &D_8019DADC->unk8);
    D_8019DADC->unk8.vy = 0;
    D_8019DADC->unk0 = D_8019DADC->unk8;
    D_8019DADC->unk0.vz += 0xC00;
    delta.vx = D_8019DADC->unk8.vx - D_8019DADC->unk0.vx;
    delta.vz = D_8019DADC->unk8.vz - D_8019DADC->unk0.vz;
    D_8019DADC->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
    D_8019DADC->unk4E = D_800EF2D0[entity->unk02D].unk026;
}

void func_8019B1D0(EffectEntity *arg0) {
    func_80199A50();
    arg0->pc++;
}

void func_8019B208(EffectEntity *entity) {
    if (func_80190334(2) != 0) {
        func_80199A80(&D_801A5770, &D_8019DADC->unk0, 0);
        entity->pc++;
    }
}

void func_8019B260(EffectEntity *entity) {
    if (func_80199534() == 1) {
        func_8019A060(&D_801A5760);
        entity->unk074 = 99;
        entity->pc++;
    }
}

void func_8019B2B0(EffectEntity *entity) {
    func_8019A100(&D_801A5760);
    entity->unk074--;
    if (entity->unk074 <= 0) {
        entity->pc++;
    }
}

void func_8019B30C(EffectEntity *entity) {
    if (func_8019024C(3) != 0) {
        entity->pc++;
    }
}

void func_8019B350(EffectEntity *entity) {
    func_80199534();
    if (func_80190334(3) != 0) {
        func_800C4764(D_8019DD10, 0, 0x80);
        func_80199A80(&D_801A5848, &D_8019DADC->unk0, 0);
        entity->pc++;
    }
}

static void func_8019B3C0(EffectEntity *entity) {
    if (func_80199534() == 1) {
        entity->pc++;
    }
}

void func_8019B404(EffectEntity *entity) {
    func_80199534();
    if (func_8019024C(4) != 0) {
        entity->pc++;
    }
}

void func_8019B44C(EffectEntity *entity) {
    func_80199534();
    if (func_80190334(4) != 0) {
        func_80199A80(&D_801A5890, &D_8019DADC->unk0, 0);
        entity->pc++;
    }
}

void func_8019B4A8(EffectEntity *entity) {
    func_80199534();
    if (func_80190334(6) != 0) {
        D_8019DADC_Struct *state = D_8019DADC;
        if (state->unk4E < 0x1000) {
            func_80199A80(&D_801A58D8, &state->unk8, 0);
        } else {
            func_80199A80(&D_801A5920, &state->unk8, 0);
        }
        entity->pc++;
    }
}

static void func_8019B528(EffectEntity *entity) {
    if (func_80199534() == 1) {
        entity->pc++;
    }
}

void func_8019B56C(EffectEntity *entity) {
    func_80199534();
    if (func_8019024C(7) != 0) {
        entity->pc++;
    }
}

void func_8019B5B4(EffectEntity *entity) {
    func_80199534();
    if (func_80190334(7) != 0) {
        D_8019DADC_Struct *state = D_8019DADC;
        if (state->unk4E < 0x1000) {
            func_80199A80(&D_801A5968, &state->unk8, 0);
        } else {
            func_80199A80(&D_801A59B0, &state->unk8, 0);
        }
        entity->pc++;
    }
}

void func_8019B634(EffectEntity *entity) {
    func_80199534();
    if (func_80190334(9) != 0) {
        entity->pc++;
    }
}

void func_8019B67C(EffectEntity *entity) {
    func_80199A78();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019B6BC(EffectEntity *entity) {
}

static s32 func_8019B6C4(EffectEntity *entity) {
    EffectHandler handlers[16] = {
        func_8019B1D0, func_8019B208, func_8019B260, func_8019B2B0,
        func_8019B30C, func_8019B350, func_8019B3C0, func_8019B404,
        func_8019B44C, func_8019B4A8, func_8019B528, func_8019B56C,
        func_8019B5B4, func_8019B634, func_8019B67C, func_8019B6BC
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

void func_8019B780(EffectEntity *entity) {
    entity->pos.vx = 64;
    entity->pos.vy = -28;
    entity->pos.vz = D_8019E294->unkE0;
    entity->unk04C = &D_8019DEF4;
    entity->unk056 = -256;
    entity->unk052 = 5;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_8019B7D8(EffectEntity *entity) {
    if (entity->unk024 >= 20) {
        entity->unk074 = 4;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_8019B810(EffectEntity *entity) {
    effectStepCounter(entity);
    if (entity->unk050 >= 5) {
        entity->unk050 = 3;
        entity->unk074--;
        if (entity->unk074 <= 0) {
            entity->pc++;
        }
    }
}

static void func_8019B878(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019B8C0(EffectEntity *entity) {
}

s32 func_8019B8C8(EffectEntity *entity) {
    EffectHandler handlers[5] = {
        func_8019B780, func_8019B7D8, func_8019B810, func_8019B878, func_8019B8C0
    };

    handlers[entity->pc](entity);
    func_801A6204(entity, 0x100);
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

void func_8019B984(EffectEntity *entity) {
    entity->pos.vx = -0x38;
    entity->pos.vy = -0x58;
    entity->pos.vz = D_8019E294->unkE0;
    entity->unk04C = &D_8019DFD8;
    entity->unk056 = -0x100;
    entity->unk052 = 0;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_8019B9D8(EffectEntity *entity) {
    if (entity->unk024 >= 0) {
        entity->unk06E = 0x18;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_8019BA0C(EffectEntity *entity) {
    entity->pos.vy += entity->unk06E / 16;
    if (func_80190314(7) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_8019BA7C(EffectEntity *entity) {
}

s32 func_8019BA84(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_8019B984, func_8019B9D8, func_8019BA0C, func_8019BA7C };

    handlers[entity->pc](entity);
    func_801A6204(entity, 0x100);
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

void func_8019BB3C(EffectEntity *entity) {
    entity->unk04C = &D_8019E000;
    entity->unk056 = 0;
    entity->unk052 = 6;
    entity->pc++;
}

void func_8019BB64(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_8019BBAC(EffectEntity *entity) {
}

static s32 func_8019BBB4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019BB3C, func_8019BB64, func_8019BBAC };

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

static s32 func_8019BC5C(EffectEntity *entity, u8 *arg1, s16 arg2, s16 arg3) {
    s32 i;
    s16 count = arg1[arg2];

    if (count == 0x7F) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        EffectEntity *child = effectSpawnTask(&D_801AAEE8, func_8019BBB4, 0x7C, entity);
        s16 angle = rand() & 0xFFF;
        s16 radius = entity->unk078 + rand() % arg3;

        child->pos = entity->pos;
        child->pos.vx += rsin(angle) * radius / 4096;
        child->pos.vz += rcos(angle) * radius / 4096;
    }
    return 1;
}

static void func_8019BDD4(EffectEntity *entity) {
    if (entity->unk024 > 40) {
        entity->pos = D_8019DADC->unk0;
        entity->unk078 = 64;
        entity->unk074 = 0;
        entity->pos.vz += 288;
        entity->pc++;
    }
}

void func_8019BE40(EffectEntity *entity) {
    if (func_8019BC5C(entity, D_801A59F8, entity->unk074, 0x20) == 0) {
        entity->pc++;
    }
    entity->unk074++;
    entity->unk078 += 8;
    if (entity->unk078 >= 0xC1) {
        entity->unk078 = 0xC0;
    }
}

void func_8019BEC0(EffectEntity *entity) {
    if (entity->unk024 >= 0x52) {
        entity->unk078 = 0x80;
        entity->unk074 = 0;
        entity->pc++;
    }
}

void func_8019BEF0(EffectEntity *entity) {
    if (entity->unk024 >= 0x5C && entity->unk024 <= 0x64) {
        entity->pos.vz -= 0x10;
    }
    if (func_8019BC5C(entity, D_801A5A18, entity->unk074, 0x80) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    entity->unk074++;
}

void func_8019BF80(EffectEntity *entity) {
}

static s32 func_8019BF88(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019BDD4, func_8019BE40, func_8019BEC0,
                                  func_8019BEF0, func_8019BF80 };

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

void func_8019C038(EffectEntity *entity) {
    func_8019C038_arg0 *arg0 = (func_8019C038_arg0 *)entity;

    arg0->unk4C = &D_8019E0C4;
    arg0->unk56 = 0;
    arg0->unk52 = 9;
    arg0->unk6C = rand() % 768 - 0x180;
    arg0->unk6E = -0x280 - rand() % 768;
    arg0->unk70 = rand() % 768 + 0x280;
    arg0->unk29++;
}

void func_8019C128(EffectEntity *entity) {
    entity->unk06E += 0x60;
    entity->unk06C -= entity->unk06C / 8;
    entity->unk06E -= entity->unk06E / 8;
    ((func_8019C038_arg0 *)entity)->unk70 -= ((func_8019C038_arg0 *)entity)->unk70 / 8;
    entity->pos.vx += entity->unk06C / 16;
    entity->pos.vy += entity->unk06E / 16;
    entity->pos.vz += ((func_8019C038_arg0 *)entity)->unk70 / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_8019C228(EffectEntity *entity) {
}

static s32 func_8019C230(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C038, func_8019C128, func_8019C228 };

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

void func_8019C2D8(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;

    D_801A6010 = 0;
    slot->unk030 = &task->parts.unk114;
    slot->pos = D_8019DADC->unk0;
    task->parts.unk114.vx = task->parts.unk114.vy = task->parts.unk114.vz = ONE;
    entity->flags |= EFFECT_FLAG_DONE;
    slot->flags |= BATTLE_SLOT_FLAG_UNK20;
    func_8019A628(entity, 3);
    func_800C4764(D_8019DAE0, 0, 128);
    func_800C47CC((s32)D_801ABCD0, 128, 1, 127);
    entity->pc++;
}

void func_8019C3A0(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;

    if (entity->unk024 >= 0x1C) {
        task->parts.unk13A = 0x1000;
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->parts.unk13C = task->parts.unk13A;
    func_8019A4B0((func_8019A4B0_arg0 *)entity, 0);
}

void func_8019C3F8(EffectEntity *entity) {
    func_8019A568_arg0 *arg0 = (func_8019A568_arg0 *)entity;
    s16 value;

    if (arg0->entity.unk024 >= 0x28) {
        arg0->parts.unk13A = 0;
        func_8019A628(&arg0->entity, 0);
        arg0->entity.pc++;
    } else {
        value = arg0->parts.unk13A - 0x155;
        arg0->parts.unk13A = value;
        if (value < 0) {
            arg0->parts.unk13A = 0;
        }
    }
    arg0->parts.unk13C = arg0->parts.unk13A;
    func_8019A4B0((func_8019A4B0_arg0 *)arg0, 0);
}

void func_8019C480(EffectEntity *entity) {
    EffectEntity *child;
    s32 angle;
    s32 i;

    if (entity->unk136 >= 0x4D && entity->unk136 <= 0x54) {
        for (i = 0; i < 1; i++) {
            angle = rand() & 0xFFF;
            child = effectSpawnTask(&D_801AAEE8, func_8019C230, 0x7C, entity);
            child->pos.vx = (rand() & 0xFF) - 0x80;
            child->pos.vy = (rand() & 0xFF) - 0x80;
            child->pos.vz = (rand() & 0xFF) - 0x80;
            func_800B3960(&((func_8019A568_arg0 *)entity)->parts.unk30, 0xD, angle, &child->pos);
        }
    }
    if (entity->unk136 == 0x5A) {
        D_801A6010 = -0x100;
        func_80197DD0(entity, func_801985E0, &D_801CDD74, 0x14, 1, 0);
    }
    if (func_8019A6F8(entity) == 1) {
        func_801911F8(((func_8019A568_arg0 *)entity)->parts.unk30.facing, -0x130, &((func_8019A568_arg0 *)entity)->parts.unk124);
        func_8019A628(entity, 1);
        entity->pc++;
    }
}

static void func_8019C5CC(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;

    func_8019A65C(entity);
    if (func_80190314(3) != 0) {
        task->parts.unk30.flags &= ~BATTLE_SLOT_FLAG_UNK20;
        entity->pc++;
    }
}

static void func_8019C61C(func_8019A568_arg0 *arg0) {
    func_8019A65C(&arg0->entity);
    if (arg0->entity.unk138 >= 3) {
        arg0->parts.unk140 = arg0->parts.unk124;
        arg0->entity.pc++;
    }
}

static void func_8019C688(func_8019A568_arg0 *arg0) {
    if (func_8019024C(6) != 0) {
        func_8019A65C(&arg0->entity);
        func_80198680(0);
        arg0->parts.unk124 = arg0->parts.unk140;
        arg0->entity.pc++;
    } else {
        func_80198680(1);
        arg0->entity.unk128 = 0;
        arg0->entity.unk126 = 0;
        arg0->entity.unk124 = 0;
    }
}

void func_8019C714(func_8019A568_arg0 *arg0) {
    SVECTOR vec;

    func_8019A65C(&arg0->entity);
    if (func_80190314(6) != 0) {
        BattleEffectSlot *slot = &arg0->parts.unk30;

        slot->facing = D_8019DADC->unk4A;
        slot->pos = D_8019DADC->unk8;
        func_801911F8(slot->facing, -0x130, &arg0->parts.unk124);
        func_801911F8(slot->facing, -0x180, &vec);
        slot->pos.vx -= vec.vx;
        slot->pos.vy -= vec.vy;
        slot->pos.vz -= vec.vz;
        func_801911F8(slot->facing, -0x17C, &vec);
        slot->pos.vx -= vec.vx;
        slot->pos.vy -= vec.vy;
        slot->pos.vz -= vec.vz;
        arg0->entity.pc++;
    }
}

void func_8019C830(EffectEntity *arg0) {
    func_8019A65C(arg0);
    if (arg0->unk138 >= 4) {
        arg0->unk128 = 0;
        arg0->unk126 = 0;
        arg0->unk124 = 0;
        func_8019A628(arg0, 2);
        arg0->pc++;
    }
}

void func_8019C890(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;

    if (entity->unk136 == 0x1E) {
        func_800C4A00(0x80, 1, 0x7F);
    }
    if (func_8019A6F8(entity) == 1) {
        task->parts.unk134 = 0x3C;
        entity->pc++;
    }
}

void func_8019C8F4(EffectEntity *entity) {
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;

    if (func_8019024C(8) != 0) {
        task->parts.unk134 = 10;
        entity->pc++;
    }
}

void func_8019C938(func_8019A568_arg0 *arg0) {
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.pc++;
    }
}

void func_8019C96C(func_8019A568_arg0 *arg0) {
    arg0->parts.unk13A += 0x100;
    if (arg0->parts.unk13A >= 0x1000) {
        arg0->parts.unk13A = 0x1000;
        arg0->entity.flags |= EFFECT_FLAG_DONE;
        D_801A6008.vx = 0x7FFF;
        arg0->entity.flags |= EFFECT_FLAG_STOP;
        arg0->entity.pc++;
    }
    arg0->parts.unk13C = arg0->parts.unk13A;
    func_8019A4B0((func_8019A4B0_arg0 *)arg0, 1);
    func_8019A4E0((func_8019A4E0_arg0 *)arg0);
}

void func_8019CA04(void) {
}

s32 func_8019CA0C(EffectEntity *entity) {
    EffectHandler handlers[14] = {
        func_8019C2D8, func_8019C3A0, func_8019C3F8, func_8019C480,
        func_8019C5CC, (EffectHandler)func_8019C61C, (EffectHandler)func_8019C688, (EffectHandler)func_8019C714,
        func_8019C830, func_8019C890, func_8019C8F4, (EffectHandler)func_8019C938,
        (EffectHandler)func_8019C96C, (EffectHandler)func_8019CA04
    };
    func_8019A568_arg0 *task = (func_8019A568_arg0 *)entity;
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    slot = &task->parts.unk30;
    slot->pos.vx += task->parts.unk124.vx / 16;
    slot->pos.vy += task->parts.unk124.vy / 16;
    slot->pos.vz += task->parts.unk124.vz / 16;
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor = (void *)func_8019A758(task, &D_801A6E78, (s32)g_effectPrimCursor);
        func_800B3960(slot, 0x18, 0x9FC, &D_801A6008);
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

void func_8019CB98(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->unk076 = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->unk076;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_8019CBE4(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->unk076 += 0x100;
    if (entity->unk076 >= 0x400) {
        entity->unk076 = 0x400;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->unk076;
        tint++;
    }
}

void func_8019CC4C(EffectEntity *entity) {
}

static s32 func_8019CC54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CB98, func_8019CBE4, func_8019CC4C };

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

void func_8019CCF4(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        entity->unk076 = 0x400;
        entity->pc++;
    }
}

void func_8019CD20(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->unk076 -= 0x100;
    if (entity->unk076 <= 0) {
        entity->unk076 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < STAGE_PART_COUNT; i++) {
        tint->level = entity->unk076;
        tint++;
    }
}

void func_8019CD7C(EffectEntity *entity) {
}

static s32 func_8019CD84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CCF4, func_8019CD20, func_8019CD7C };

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

void func_8019CE24(EffectEntity *entity) {
    D_8019DADC->unk52 = startVibration(D_801ABBB4, 1, 0x80);
    effectSpawnTask(&D_801AAEE8, func_8019B6C4, 0x7C, entity);
    entity->pc++;
}

void func_8019CE94(EffectEntity *entity) {
    if (func_8019024C(1) != 0) {
        entity->pc++;
    }
}

void func_8019CED8(EffectEntity *entity) {
    if (func_80190314(1) != 0) {
        entity->pc++;
    }
}

void func_8019CF1C(EffectEntity *entity) {
    if (func_80190314(3) != 0) {
        entity->pc++;
    }
}

static void func_8019CF60(EffectEntity *entity) {
    if (func_8019888C() == 1) {
        entity->pc++;
    }
}

void func_8019CFA4(EffectEntity *entity) {
    if (D_801A5E34->unk166 == 0) {
        entity->pc++;
    }
}

void func_8019CFD8(EffectEntity *entity) {
    if (func_8019024C(5) != 0) {
        entity->pc++;
    }
}

void func_8019D01C(EffectEntity *entity) {
    if (func_80190314(7) != 0) {
        entity->unk040.vz = 0x2C;
        entity->pc++;
    }
}

void func_8019D060(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        D_8019DADC->unk48 = 1;
        entity->pc++;
    }
}

void func_8019D0A0(EffectEntity *entity) {
    if (func_8019024C(9) != 0) {
        stopVibration(D_8019DADC->unk52);
        entity->pc++;
    }
}

static void func_8019D0F8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D114(EffectEntity *entity) {
}

static s32 func_8019D11C(EffectEntity *entity) {
    EffectHandler handlers[12] = {
        func_8019CE24, func_8019CE94, func_8019CED8, func_8019CF1C, func_8019CF60, func_8019CFA4,
        func_8019CFD8, func_8019D01C, func_8019D060, func_8019D0A0, func_8019D0F8, func_8019D114
    };

    func_80190290(entity);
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

void func_8019D1E0(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D1E8);

void func_8019D310(EffectEntity *entity) {
    func_8019B0AC(entity);
    func_801988E0();
    effectSpawnTask(&D_801A5EA8, func_80198CE8, 48, entity);
    effectSpawnTask(&D_801A5FF8, func_8019D11C, 72, entity);
    entity->pc++;
}

void func_8019D388(EffectEntity *entity) {
    if (D_8019DADC->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_8019D408(EffectEntity *entity) {
    if (entity->wait == 0 || D_8019DADC->unk4C == 1) {
        entity->pc++;
    }
}

void func_8019D448(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D470(EffectEntity *entity) {
}

static s32 func_8019D478(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019D310, func_8019D388, func_8019D408,
                                  func_8019D448, func_8019D470 };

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

static void func_8019D538(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D54C(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D560(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_8019D588(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801A6278, func_8019D478, 0x58, entity);
    entity->pc++;
}

static void func_8019D5E0(EffectEntity *entity) {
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

static void func_8019D640(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D654(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_8019D67C(EffectEntity *entity) {
    func_800B2FF8(D_801CEDC0, &entity->unk060[2]);
    entity->pc++;
}

static void func_8019D6C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_8019D6E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D704(EffectEntity *entity) {
}

s32 func_8019D70C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_8019D538, func_8019D54C, func_8019D560, func_8019D588, func_8019D5E0,
        func_8019D640, func_8019D654, func_8019D67C, func_8019D6C0, func_8019D6E8,
        func_8019D704
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801A5CBC = (u8 *)view;
    D_801A5CB8 = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801A6020;
        D_801A601C = (s32)D_801A6028;
    } else {
        g_effectPrimCursor = D_801A6024;
        D_801A601C = (s32)D_801A602C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801A6278);
    entity->unk05E += func_800B2B68(&D_801A5FF8);
    entity->unk05E += func_800B2B68(&D_801A5EA8);
    entity->unk05E += func_800B2B68(&D_801AB048);
    entity->unk05E += func_800B2B68(&D_801AAEE8);
    entity->unk05E += func_800B2B68(&D_801ABA98);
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
