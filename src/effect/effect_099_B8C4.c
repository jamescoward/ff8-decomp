/**
 * @file effect_099_B8C4.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "effect/effect_099_B8C4.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_099_A720.h"
#include "effect/effect_099_1DA4.h"
#include "effect/effect_099_311C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_099.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "peripherals/vibration.h"
#include "effect/lib/func_801A199C.h"
#include "psxsdk/libc.h"
#include "effect/lib/scatter.h"
#include "effect/lib/sprite.h"

void func_8019B954(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out);

void func_8019B8C4(SVECTOR *arg0, MATRIX *arg1);

static s32 func_801A0670(EffectEntity *entity);

void func_801A03D4(EffectEntity *entity);

void func_801A0318(EffectEntity *entity);

void func_801A02AC(EffectEntity *entity);

void func_801A01A0(EffectEntity *entity);

void func_801A013C(EffectEntity *entity);

void func_801A00D8(EffectEntity *entity);

void func_801A007C(EffectEntity *entity);

void func_801A0024(EffectEntity *entity);

static void func_8019FFE0(EffectEntity *entity);

void func_8019FF90(EffectEntity *arg0);

s32 func_801A1AAC(EffectEntity *entity);

#define D_800EF738_COUNT 4

#define EFFECT_TINT_STEP 0x80

#define EFFECT_TINT_MAX 0x600

void func_801A0668(EffectEntity *arg0);

static void func_801A0620(EffectEntity *entity);

void func_801A05B4(EffectEntity *entity);

void func_801A0568(EffectEntity *entity);

void func_801A052C(EffectEntity *arg0);

void func_801A04A8(EffectEntity *entity);

extern u8 D_801A3778[];

extern u8 D_801A3A98[];

extern u8 D_801A3CC0[];

extern u8 D_801D6504[];

extern u8 D_801DB520[];

extern EffectPoseModel D_801DE788;

extern u8 D_801E100C[];

extern func_800BB368_out D_801CF3A8;

void func_801A2708(EffectEntity *entity);

void func_801A2334(EffectEntity *entity);

void func_801A2770(EffectEntity *entity);

void func_801A2884(EffectEntity *entity);

void func_801A2948(EffectEntity *entity);

s32 func_801A03DC(EffectEntity *entity);

static void func_8019BDEC(EffectPoseModel *arg0, s32 *arg1, s32 arg2);

extern func_8019EFE0_arg0 D_801CD944;

s32 func_8019F9C4(EffectEntity *entity);

extern func_8019EFE0_arg0 D_801CD98C;

extern func_8019EFE0_arg0 D_801CD9D4;

extern func_8019EFE0_arg0 D_801CDA1C;

extern func_8019EFE0_arg0 D_801CDAF4;

extern func_8019EFE0_arg0 D_801CDB3C;

static void func_801A08E0(EffectEntity *entity);

static void func_801A0E80(EffectEntity *entity, s16 arg1);

static void func_801A1250(EffectEntity *entity, s16 arg1);

s32 func_801A0CE8(EffectEntity *entity);

s32 func_801A10B4(EffectEntity *entity);

s32 func_801A096C(EffectEntity *entity);

void func_8019EFE0(func_8019EFE0_arg0 *arg0, SVECTOR *arg1, s16 arg2);

void func_8019E864(void);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_8019F5C0_arg0;

#define FUNC_8019F438_END 0x7FFF

#define FUNC_8019F39C_VALUE_7FFE 0x7FFE

s32 func_8019F438(D_801CD8F8_unk0 *arg0, s16 *arg1);

void func_8019F39C(D_801CD8F8_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_8019FCE0_record;

void func_801A0820(EffectEntity *entity);

void func_801A07B0(EffectEntity *entity);

void func_801A0774(EffectEntity *arg0);

void func_801A0734(EffectEntity *entity);

s32 func_8019CB24(EffectEntity *entity);

s32 func_8019C8E0(func_801A745C_arg0 *arg0);

/**
 * The 0x548-byte tasks that func_8019C868 spawns: func_801A745C_arg0 with a step for the position at 0x68, a counter at
 * 0x84 and, after the pose buffer, a copy of the last position.
 */
typedef struct {
    /** 0x000 */ u8 pad000[0x1C];
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ s16 unk24;
    /** 0x026 */ u16 flags;
    /** 0x028 */ u8 unk28;
    /** 0x029 */ u8 unk29;
    /** 0x02A */ u8 pad02A[0x50 - 0x2A];
    /** 0x050 */ VECTOR unk50;
    /** 0x060 */ SVECTOR unk60;
    /** 0x068 */ SVECTOR unk68;
    /** 0x070 */ u8 pad070[0x74 - 0x70];
    /** 0x074 */ EffectPoseModel *unk74;
    /** 0x078 */ s32 unk78;
    /** 0x07C */ u8 pad07C[0x84 - 0x7C];
    /** 0x084 */ s16 unk84;
    /** 0x086 */ u8 pad086[0x94 - 0x86];
    /** 0x094 */ s32 unk94[299];
    /** 0x540 */ SVECTOR unk540;
} func_8019D288_task; /* 0x548 */

// The 0xB0-byte task moves four sprites, whose positions and speeds are in bytes that EffectEntity gives to other fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x6C - 0x24];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
    /** 0xAC */ s16 unkAC;
    /** 0xAE */ s16 unkAE;
} func_801A0CE8_task; /* 0xB0 */

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_8019F834_arg1;

extern func_8019F834_arg1 D_801D6638;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_8019FA24_scratch;

s32 func_8019FA24(func_8019F834_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_8019F834(func_8019F834_arg0 *arg0, func_8019F834_arg1 *arg1, u16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019C248_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019C248_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019C248_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019C248_colour *colour;
    func_8019C248_depth *depth;
    func_8019C248_anim *anim;
} func_8019C248_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019C248_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019C248_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019C248_depthKey *depth;
    func_8019C248_animKey *anim;
} func_8019C248_table;

static s32 *func_8019C03C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019BFD4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019BFD4_arg1;

static void func_8019BFD4(s32 arg0, func_8019BFD4_arg1 *arg1, s32 *arg2);

#define FUNC_8019BF6C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019BF6C_arg1;

static void func_8019BF6C(s32 arg0, func_8019BF6C_arg1 *arg1, s16 *arg2);

s32 func_8019EA94(void);

s32 func_8019DDA4(void);

void func_801A1D6C(EffectEntity *entity);

void func_801A1D30(EffectEntity *entity);

void func_801A1CF0(EffectEntity *entity);

void func_801A1C40(EffectEntity *entity);

void func_801A1BF4(EffectEntity *entity);

void func_801A1BB0(EffectEntity *entity);

void func_801A0BC0(EffectEntity *entity);

void func_801A0A18(EffectEntity *entity);

void func_8019D6BC(EffectEntity *entity);

void func_8019D5D4(EffectEntity *entity);

void func_8019D564(EffectEntity *entity);

void func_8019D4AC(EffectEntity *entity);

void func_8019D42C(EffectEntity *entity);

void func_801A227C(EffectEntity *entity);

void func_801A221C(EffectEntity *entity);

void func_801A21E8(EffectEntity *entity);

void func_801A217C(EffectEntity *entity);

void func_801A2138(EffectEntity *entity);

void func_801A2080(EffectEntity *entity);

void func_801A2034(EffectEntity *entity);

void func_801A2000(EffectEntity *entity);

void func_801A1FBC(EffectEntity *entity);

void func_801A1F78(EffectEntity *entity);

void func_801A1ED0(EffectEntity *entity);

void func_801A1E60(EffectEntity *entity);

void func_801A1E1C(EffectEntity *entity);

void func_801A1708(EffectEntity *entity);

void func_801A16AC(EffectEntity *arg0);

void func_801A1694(EffectEntity *entity);

void func_801A15EC(EffectEntity *entity);

void func_801A1584(EffectEntity *entity);

void func_801A1534(EffectEntity *entity);

void func_801A148C(EffectEntity *entity);

void func_801A1424(EffectEntity *entity);

static void func_801A13D8(EffectEntity *entity);

void func_8019F78C(EffectEntity *entity);

void func_8019F744(EffectEntity *entity);

static void func_8019F6E8(EffectEntity *entity);

static s32 func_8019F530(D_801CD8F8_unk0 *arg0, s16 *arg1);

void func_8019E57C(EffectEntity *entity);

void func_8019E4D8(EffectEntity *entity);

void func_8019E2E8(EffectEntity *entity);

void func_8019E240(EffectEntity *entity);

void func_8019E19C(EffectEntity *entity);

void func_8019DF64(EffectEntity *entity);

void func_8019DAF0(EffectEntity *entity);

void func_8019DA98(EffectEntity *entity);

void func_8019DA2C(EffectEntity *entity);

void func_8019D984(EffectEntity *entity);

static void func_8019D92C(EffectEntity *entity);

static void func_8019D8C0(EffectEntity *entity);

void func_8019D818(EffectEntity *entity);

void func_8019D7D0(EffectEntity *entity);

void func_8019D774(EffectEntity *entity);

void func_8019D384(EffectEntity *entity);

void func_8019D288(EffectEntity *entity);

void func_8019D20C(EffectEntity *entity);

void func_8019D164(EffectEntity *entity);

void func_8019D10C(EffectEntity *entity);

void func_8019D0A4(EffectEntity *entity);

void func_8019CC68(EffectEntity *entity);

void func_8019CC20(EffectEntity *entity);

void func_8019CB88(EffectEntity *entity);

extern func_8019EFE0_arg0 D_801CD8FC;

typedef struct {
    /** 0x00 */ u8 pad00[0x08];
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ s32 unk1C;
} func_8019CDF0_unk74;

typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ union {
        EffectPoseModel *model;
        func_8019CDF0_unk74 *offsets;
        s32 *words;
    } unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[500];
} func_8019B8CC_task;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ s32 unk10;
} func_8019CFD4_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[299];
} func_8019DAC4_task;

typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ SVECTOR unk124;
        /** 0x12C */ u8 pad12C[0x13E - 0x12C];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801ADED8_arg0;

void func_8019B8C4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019B954(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_8019BA58(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_8019BA58_arg2 *req = (func_8019BA58_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;
    s32 cursor;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        // The match needs anim read back from the primitive here.
        func_8019B954((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk04 = (s32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_8019B8C4((SVECTOR *)arg1->rot, &m);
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
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    // The match needs the result to go through a local.
    cursor = func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    g_effectPrimCursor = (void *)cursor;
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_8019BDEC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019BF6C(s32 arg0, func_8019BF6C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019BF6C_END) {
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

static void func_8019BFD4(s32 arg0, func_8019BFD4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019BFD4_END) {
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

static s32 *func_8019C03C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801CDBCC != 0) {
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
        func_8019BFD4(arg4, (func_8019BFD4_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019BFD4(arg4, (func_8019BFD4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019BFD4(arg4, (func_8019BFD4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019C248(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019C248_table depthTab;
    func_8019C248_table animTab;
    u8 *entry;
    func_8019C248_slot slot;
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
        slot.word = func_8019C03C(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019C03C(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019C03C(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801CDBCC != 0) {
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
            func_8019BF6C(arg0[1], (func_8019BF6C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019BF6C(arg0[1], (func_8019BF6C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019BF6C(arg0[1], (func_8019BF6C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801CDBCC == 0) {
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
                if (depthKey == FUNC_8019BF6C_END) {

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
            if (D_801CDBCC == 0) {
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
                if (animKey == FUNC_8019BF6C_END) {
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
    if (D_801CDBCC == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_8019C868(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_8019C868_task *task;

    task = effectSpawnTask(&D_801D63E8, arg1, sizeof(func_8019C868_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_8019C8E0(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801CEC48;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    return func_8019C248(arg0->unk94, func_8019BA58, (EffectDrawRequest *)&req);
}

void func_8019CA04(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801CEC48;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    func_8019C248(arg0->unk94, func_8019BA58, (EffectDrawRequest *)&req);
}

s32 func_8019CB24(EffectEntity *entity) {
    func_8019C868_task *task = (func_8019C868_task *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801CEC48;
    return func_8019C248(task->unk94, func_8019BA58, (EffectDrawRequest *)&req);
}

void func_8019CB88(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019BDEC(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A3774->unk0;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    func_8019C8E0(model);
    func_800C4764(D_801A3778, 0, 128);
    model->unk29++;
}

void func_8019CC20(EffectEntity *entity) {
    if (func_8019C8E0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019CC68(EffectEntity *entity) {
}

static s32 func_8019CC70(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CB88, func_8019CC20, func_8019CC68 };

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

void func_8019CD10(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    func_8019BDEC(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk1C = D_801A3774->unk0;
    arg0->unk50.vz = 0x1000;
    arg0->unk50.vy = 0x1000;
    arg0->unk50.vx = 0x1000;
    arg0->unk1C.vy -= 0x180;
    func_8019C8E0(arg0);
    arg0->unk29++;
}

void func_8019CDA0(EffectEntity *entity) {
    if (func_8019C8E0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019CDE8(EffectEntity *entity) {
}

s32 func_8019CDF0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CD10, func_8019CDA0, func_8019CDE8 };
    func_8019B8CC_task *task = (func_8019B8CC_task *)entity;

    handlers[entity->pc](entity);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk08 / 4, 0xC);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk14 / 4, 0xC);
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

void func_8019CEF0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801A3774->unk0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk1C.vy -= 1024;
    task->unk1C.vz -= 384;
    entity->pc++;
}

void func_8019CF84(EffectEntity *entity) {
    if (func_8019C8E0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019CFCC(EffectEntity *entity) {
}

s32 func_8019CFD4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CEF0, func_8019CF84, func_8019CFCC };
    func_8019DAC4_task *task = (func_8019DAC4_task *)entity;
    func_8019CFD4_arg0 *model;

    handlers[entity->pc](entity);
    model = (func_8019CFD4_arg0 *)task->unk74;
    func_801A199C((s32 *)model + model->unk10 / 4, 18);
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

void func_8019D0A4(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0;
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    func_8019C8E0(task);
    task->unk29++;
}

void func_8019D10C(EffectEntity *entity) {
    if (func_80190350(8) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {

        func_8019C8E0((func_801A745C_arg0 *)entity);
    }
}

void func_8019D164(EffectEntity *entity) {
}

s32 func_8019D16C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019D0A4, func_8019D10C, func_8019D164 };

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

void func_8019D20C(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = -0x2000;
    task->unk1C.vz = 0;
    task->unk68.vx = -0x180;
    task->unk68.vy = 0x200;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = 0x100;
    func_8019C8E0((func_801A745C_arg0 *)task);
    task->unk29++;
}

void func_8019D288(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;

    if (task->unk50.vx < ONE) {
        task->unk50.vx += 0x300;
        if (task->unk50.vx >= ONE) {
            task->unk50.vx = ONE;
        }
        task->unk50.vy = task->unk50.vz = task->unk50.vx;
    }
    task->unk540 = task->unk1C;
    task->unk1C.vx += task->unk68.vx;
    task->unk1C.vy += task->unk68.vy;
    task->unk1C.vz += task->unk68.vz;
    task->unk60.vz = (task->unk60.vz + 0xFC0) & 0xFFF;
    if (func_80190350(8) != 0) {
        task->flags |= EFFECT_FLAG_STOP;
        task->unk29++;
    } else {
        func_8019C8E0((func_801A745C_arg0 *)task);
        func_801A0E80((EffectEntity *)task, 8);
    }
}

void func_8019D384(EffectEntity *entity) {
}

static s32 func_8019D38C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019D20C, func_8019D288, func_8019D384 };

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

void func_8019D42C(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0x1000;
    task->unk1C.vy = -0x1000;
    task->unk1C.vz = 0;
    task->unk68.vx = -0x180;
    task->unk68.vy = 0x200;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_8019C8E0((func_801A745C_arg0 *)task);
    task->unk29++;
}

void func_8019D4AC(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;

    task->unk540 = task->unk1C;
    task->unk1C.vx += task->unk68.vx;
    task->unk1C.vy += task->unk68.vy;
    task->unk1C.vz += task->unk68.vz;
    task->unk60.vz = (task->unk60.vz + 0xFC0) & 0xFFF;
    if (task->unk1C.vy >= 0) {
        task->unk84 = 10;
        task->unk29++;
    } else {
        func_8019C8E0((func_801A745C_arg0 *)task);
        func_801A0E80(entity, 10);
    }
}

void func_8019D564(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;

    task->unk84--;
    if (task->unk84 <= 0) {
        task->unk1C.vx = 0;
        task->unk1C.vy = 0x600;
        task->unk84 = 0;
        task->unk1C.vx -= task->unk68.vx * 5;
        task->unk1C.vy -= task->unk68.vy * 5;
        task->unk29++;
    }
}

void func_8019D5D4(EffectEntity *entity) {
    func_8019D288_task *task = (func_8019D288_task *)entity;
    u16 count = task->unk84++;

    if (count >= 3 && count < 8) {
        func_801A1250(entity, 10);
    }
    task->unk540 = task->unk1C;
    task->unk1C.vx += task->unk68.vx;
    task->unk1C.vy += task->unk68.vy;
    task->unk1C.vz += task->unk68.vz;
    task->unk60.vz = (task->unk60.vz + 0xFC0) & 0xFFF;
    if (func_80190350(10) != 0) {
        task->flags |= EFFECT_FLAG_STOP;
        task->unk29++;
    } else {
        func_8019C8E0((func_801A745C_arg0 *)task);
        func_801A0E80(entity, 10);
    }
}

void func_8019D6BC(EffectEntity *entity) {
}

s32 func_8019D6C4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019D42C, func_8019D4AC, func_8019D564,
                                  func_8019D5D4, func_8019D6BC };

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

void func_8019D774(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0x360;
    func_8019CB24(entity);
    entity->pc++;
}

void func_8019D7D0(EffectEntity *entity) {
    if (func_8019CB24(entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019D818(EffectEntity *entity) {
}

s32 func_8019D820(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019D774, func_8019D7D0, func_8019D818 };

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

static void func_8019D8C0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0x600;
    task->unk1C.vz = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_8019C8E0(task);
    task->unk29++;
}

static void func_8019D92C(EffectEntity *entity) {
    if (func_80190350(10) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019C8E0 only matches when its parameter already has the task's type.
        func_8019C8E0((func_801A745C_arg0 *)entity);
    }
}

void func_8019D984(EffectEntity *entity) {
}

s32 func_8019D98C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019D8C0, func_8019D92C, func_8019D984 };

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

void func_8019DA2C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019BDEC(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0x600;
    task->unk1C.vz = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_8019C8E0(task);
    task->unk29++;
}

void func_8019DA98(EffectEntity *entity) {
    if (func_80190350(10) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019C8E0 only matches when its parameter already has the task's type.
        func_8019C8E0((func_801A745C_arg0 *)entity);
    }
}

void func_8019DAF0(EffectEntity *entity) {
}

s32 func_8019DAF8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DA2C, func_8019DA98, func_8019DAF0 };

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

static void func_8019DB98(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CDBC8 == 1) {
            D_801CDBC8 = 0;
            D_801CDBCC = 0;
            func_800C5338(0);
        }
    } else if (D_801CDBC8 == 0) {
        D_801CDBC8 = 1;
        D_801CDBCC = 1;
        func_800C5338(1);
    }
}

void func_8019DC04(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CDBC8 == 1) {
            D_801CDBC8 = 0;
            D_801CDBCC = 0;
        }
    } else if (D_801CDBC8 == 0) {
        D_801CDBC8 = 1;
        D_801CDBCC = 1;
    }
}

void func_8019DC4C(s32 arg0) {
    func_800BB084(D_801CDD58->unkC);
    D_801CDD54->unk164 = 0;
}

void func_8019DC80(s32 arg0) {
    D_801CDD54->unk100 += D_801CDD58->unk8;
    D_801CDD54->unk164 = 0;
}

void func_8019DCA8(s32 arg0) {
    func_800C49A8(D_801CDD58->unkC, &D_801CDD54->unk16A);
    D_801CDD54->unk164 = 0;
}

void func_8019DCF0(s32 arg0) {
    D_801CDD54->unk100 += D_801CDD58->unk8;
    D_801CDD54->unk16A = 1;
    D_801CDD54->unk164 = 0;
}

void func_8019DD24(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD34(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD44(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD54(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD64(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD74(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD84(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

void func_8019DD94(s32 arg0) {
    D_801CDD54->unk164 = 0;
}

s32 func_8019DDA4(void) {
    if (D_801CDD54->unk166 != 0) {
        return 0;
    }
    if (D_801CDD58->unk0 != 0) {
        return 0;
    }
    D_801CDD54->unk166 = 1;
    D_801CDD58++;
    return 1;
}

void func_8019DDF8(void) {
    D_801CDD58 = D_801CD758;
    D_801CDD54 = &D_801CDBE8;
    effectZeroWords(D_801CDD54, sizeof(D_801CDD54_Struct));
    D_801CDD54->unk100 = D_801CDBD8;
    D_801CDBD8 += 0xA000;
    D_801CDD54->unk114[0] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk114[1] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk114[2] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk114[3] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk104.ptr[0] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk104.ptr[1] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk104.ptr[2] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk104.ptr[3] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk124.ptr[0] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk124.ptr[1] = PSX_RAM(u8, 0x801E8000);
    D_801CDD54->unk124.ptr[2] = PSX_RAM(u8, 0x801F0000);
    D_801CDD54->unk124.ptr[3] = PSX_RAM(u8, 0x801F3D08);
    D_801CDD54->unk124.ptr[4] = PSX_RAM(u8, 0x801F5F28);
    D_801CDD54->unk124.ptr[5] = PSX_RAM(u8, 0x801E4368);
    D_801CDD54->unk124.ptr[6] = PSX_RAM(u8, 0x801E703C);
    D_801CDD54->unk124.ptr[7] = PSX_RAM(u8, 0x801E9760);
    D_801CDD54->unk144.ptr[0] = PSX_RAM(u8, 0x801E22B8);
    D_801CDD54->unk144.ptr[1] = PSX_RAM(u8, 0x801E34F8);
    D_801CDD54->unk144.ptr[2] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk144.ptr[3] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk144.ptr[4] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk144.ptr[5] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk144.ptr[6] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk144.ptr[7] = PSX_RAM(u8, 0x801D8000);
    D_801CDD54->unk164 = 0;
    D_801CDD54->unk166 = 0;
}

static void func_8019DF10(void) {
    D_801CDD54->unk0[D_801CDD54->unk168] = D_801CDD58->unkC;
    D_801CDD54->unk80[D_801CDD54->unk168] = D_801CDD58->unkC + D_801CDD58->unk8;
    D_801CDD54->unk168++;
}

void func_8019DF64(EffectEntity *entity) {
    switch (D_801CDD58->unk0) {
    case 0:
        D_801CDD54->unk166 = 0;
        break;
    case 1:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk100;
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DC4C);
        entity->pc++;
        break;
    case 2:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk104.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD24);
        func_8019DF10();
        entity->pc++;
        break;
    case 3:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk124.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD44);
        func_8019DF10();
        entity->pc++;
        break;
    case 4:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk144.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD64);
        func_8019DF10();
        entity->pc++;
        break;
    case 5:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk114[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD84);
        func_8019DF10();
        entity->pc++;
        break;
    case 6:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk100;
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DCA8);
        entity->pc++;
        break;
    case 0xFF:
        D_801CDD54->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019E19C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CDD58->unk0 == 6) {
        if (D_801CDD54->unk164 == 0 && D_801CDD54->unk16A != 0) {
            D_801CDD54->unk16A = 0;
            D_801CDD58++;
            entity->pc--;
        }
    } else if (D_801CDD54->unk164 == 0) {
        D_801CDD58++;
        entity->pc--;
    }
}

void func_8019E240(EffectEntity *entity) {
}

s32 func_8019E248(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DF64, func_8019E19C, func_8019E240 };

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

void func_8019E2E8(EffectEntity *entity) {
    switch (D_801CDD58->unk0) {
    case 0:
        D_801CDD58++;
        D_801CDD54->unk166 = 1;
        break;
    case 1:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk100;
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DC80);
        entity->pc++;
        break;
    case 2:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk104.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD34);
        entity->pc++;
        break;
    case 3:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk124.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD54);
        entity->pc++;
        break;
    case 4:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk144.ptr[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD74);
        entity->pc++;
        break;
    case 5:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk114[D_801CDD58->unk4];
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DD94);
        entity->pc++;
        break;
    case 6:
        D_801CDD54->unk164 = 1;
        D_801CDD58->unkC = D_801CDD54->unk100;
        func_8009B5C4(D_801CDD58->unk2, D_801CDD58->unkC, 0, func_8019DCF0);
        entity->pc++;
        break;
    case 0xFF:
        D_801CDD54->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019E4D8(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CDD58->unk0 == 6) {
        if (D_801CDD54->unk164 == 0 && D_801CDD54->unk16A != 0) {
            D_801CDD54->unk16A = 0;
            D_801CDD58++;
            entity->pc--;
        }
    } else if (D_801CDD54->unk164 == 0) {
        D_801CDD58++;
        entity->pc--;
    }
}

void func_8019E57C(EffectEntity *entity) {
}

static s32 func_8019E584(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E2E8, func_8019E4D8, func_8019E57C };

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

void func_8019E624(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801CDD54->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801CDD54->unk0[i]);
        effectTextHex((u32)D_801CDD54->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019E6D4(SVECTOR *arg0) {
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

void func_8019E864(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CD8F8->unkDA);
    effectMatrixRotX(&mtx, D_801CD8F8->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801CD8F8->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801CD8F8->unkCE) {
    case 0:
        pos.vx = D_801CD8F8->unk5C.vx + moved.vx;
        pos.vy = D_801CD8F8->unk5C.vy + moved.vy;
        pos.vz = D_801CD8F8->unk5C.vz + moved.vz;
        D_801CD8F8->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801CD8F8->unk54.vx + moved.vx;
        pos.vy = D_801CD8F8->unk54.vy + moved.vy;
        pos.vz = D_801CD8F8->unk54.vz + moved.vz;
        D_801CD8F8->unk5C.vx = pos.vx + moved.vx;
        D_801CD8F8->unk5C.vy = pos.vy + moved.vy;
        D_801CD8F8->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801CD8F8->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801CD8F8->unkE0;
    D_800F02A0 = D_801CD8F8->unkDC;
}

s32 func_8019EA94(void) {
    s32 result = 0;

    D_801CD8F8->unkE2 = D_801CD8F8->unkE2 + 1;
    if (D_801CD8F8->unk50 == NULL) {
        D_801CD8F8->unkD2 = D_801CD8F8->unkD2 + D_801CD8F8->unkD4;
        if (D_801CD8F8->unkD4 > 0) {
            if (D_801CD8F8->unkD6 < D_801CD8F8->unkD2) {
                D_801CD8F8->unkD2 = D_801CD8F8->unkD6;
            }
        } else if (D_801CD8F8->unkD4 < 0) {
            if (D_801CD8F8->unkD2 < D_801CD8F8->unkD6) {
                D_801CD8F8->unkD2 = D_801CD8F8->unkD6;
            }
        }
        D_801CD8F8->unkD0 = D_801CD8F8->unkD0 + D_801CD8F8->unkD2;
    } else {
        D_801CD8F8->unkD0 = *D_801CD8F8->unk50;
        if (D_801CD8F8->unkD0 != 0x1000) {
            D_801CD8F8->unk50++;
        }
    }
    if (D_801CD8F8->unkD0 >= 0x1000) {
        D_801CD8F8->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801CD8F8->unkB4 == 0) {
        s16 a = D_801CD8F8->unkC2;
        s16 b = D_801CD8F8->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801CD8F8->unkD8 = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CD8F8->unkC2;
        s16 b = D_801CD8F8->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801CD8F8->unkD8 = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801CD8F8->unkB6) {
    case 0:
        {
            s16 a = D_801CD8F8->unkC6;
            s16 b = D_801CD8F8->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801CD8F8->unkDA = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801CD8F8->unkC6;
            s16 b = D_801CD8F8->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801CD8F8->unkDA = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801CD8F8->unkB8 == 0) {
        s16 a = D_801CD8F8->unkCA;
        s16 b = D_801CD8F8->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801CD8F8->unkDC = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CD8F8->unkCA;
        s16 b = D_801CD8F8->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801CD8F8->unkDC = (a + (b - a) * D_801CD8F8->unkD0 / 4096) & 0xFFF;
    }
    D_801CD8F8->unkE0 = D_801CD8F8->unkBA + (D_801CD8F8->unkBC - D_801CD8F8->unkBA) * D_801CD8F8->unkD0 / 4096;
    D_801CD8F8->unkDE = D_801CD8F8->unkBE + (D_801CD8F8->unkC0 - D_801CD8F8->unkBE) * D_801CD8F8->unkD0 / 4096;
    switch (D_801CD8F8->unkCE) {
    case 0:
        D_801CD8F8->unk5C.vx = D_801CD8F8->unk64.vx + (D_801CD8F8->unk6C.vx - D_801CD8F8->unk64.vx) * D_801CD8F8->unkD0 / 4096;
        D_801CD8F8->unk5C.vy = D_801CD8F8->unk64.vy + (D_801CD8F8->unk6C.vy - D_801CD8F8->unk64.vy) * D_801CD8F8->unkD0 / 4096;
        D_801CD8F8->unk5C.vz = D_801CD8F8->unk64.vz + (D_801CD8F8->unk6C.vz - D_801CD8F8->unk64.vz) * D_801CD8F8->unkD0 / 4096;
        break;
    case 1:
        D_801CD8F8->unk54.vx = D_801CD8F8->unk74.vx + (D_801CD8F8->unk7C.vx - D_801CD8F8->unk74.vx) * D_801CD8F8->unkD0 / 4096;
        D_801CD8F8->unk54.vy = D_801CD8F8->unk74.vy + (D_801CD8F8->unk7C.vy - D_801CD8F8->unk74.vy) * D_801CD8F8->unkD0 / 4096;
        D_801CD8F8->unk54.vz = D_801CD8F8->unk74.vz + (D_801CD8F8->unk7C.vz - D_801CD8F8->unk74.vz) * D_801CD8F8->unkD0 / 4096;
        break;
    }
    func_8019E864();
    return result;
}

void func_8019EFB0(void) {
    effectZeroWords(D_801CD8F8, sizeof(D_801CD8F8_Struct));
}

void func_8019EFD8(void) {
}

void func_8019EFE0(func_8019EFE0_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CD8F8->unkE8);
    D_801CD8F8->unkAC = arg0;
    D_801CD8F8->unkE2 = 0;
    D_801CD8F8->unkD0 = 0;
    D_801CD8F8->unk50 = arg0->unk0;
    D_801CD8F8->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801CD8F8->unkC2 = arg0->unk2A;
        D_801CD8F8->unkC6 = arg0->unk2E;
        D_801CD8F8->unkCA = arg0->unk32;
        D_801CD8F8->unkBA = arg0->unk36;
        D_801CD8F8->unkBE = arg0->unk26;
        break;
    case 1:
        D_801CD8F8->unkC2 = D_801CD8F8->unkD8;
        D_801CD8F8->unkC6 = D_801CD8F8->unkDA;
        D_801CD8F8->unkCA = D_801CD8F8->unkDC;
        D_801CD8F8->unkBA = D_801CD8F8->unkE0;
        D_801CD8F8->unkBE = D_801CD8F8->unkDE;
        break;
    }
    D_801CD8F8->unkD2 = arg0->unk3A;
    D_801CD8F8->unkD4 = arg0->unk3C;
    D_801CD8F8->unkD6 = arg0->unk3E;
    D_801CD8F8->unkCE = arg0->unk24;
    D_801CD8F8->unkC4 = arg0->unk2C;
    D_801CD8F8->unkC8 = arg0->unk30;
    D_801CD8F8->unkCC = arg0->unk34;
    D_801CD8F8->unkB4 = arg0->unk40;
    D_801CD8F8->unkB6 = arg0->unk42;
    D_801CD8F8->unkB8 = arg0->unk44;
    D_801CD8F8->unkBC = arg0->unk38;
    D_801CD8F8->unkC0 = arg0->unk28;
    D_801CD8F8->unkC6 = (D_801CD8F8->unkC6 + D_801CD8F8->unkE8) & 0xFFF;
    D_801CD8F8->unkC8 = (D_801CD8F8->unkC8 + D_801CD8F8->unkE8) & 0xFFF;
    switch (D_801CD8F8->unkCE) {
    case 0:
        D_801CD8F8->unk64 = D_801CD8F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801CD8F8->unk64.vx += out.vx;
        D_801CD8F8->unk64.vy += out.vy;
        D_801CD8F8->unk64.vz += out.vz;
        D_801CD8F8->unk6C = D_801CD8F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801CD8F8->unk6C.vx += out.vx;
        D_801CD8F8->unk6C.vy += out.vy;
        D_801CD8F8->unk6C.vz += out.vz;
        break;
    case 1:
        D_801CD8F8->unk74 = D_801CD8F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801CD8F8->unk74.vx += out.vx;
        D_801CD8F8->unk74.vy += out.vy;
        D_801CD8F8->unk74.vz += out.vz;
        D_801CD8F8->unk7C = D_801CD8F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801CD8F8->unk7C.vx += out.vx;
        D_801CD8F8->unk7C.vy += out.vy;
        D_801CD8F8->unk7C.vz += out.vz;
        break;
    }
    func_8019EA94();
}

void func_8019F39C(D_801CD8F8_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_8019F39C_VALUE_7FFE) {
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

s32 func_8019F438(D_801CD8F8_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_8019F438_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_8019F438_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801CD8F8->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

static s32 func_8019F530(D_801CD8F8_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_8019F438(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_8019F39C(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_8019F5C0(func_8019F5C0_arg0 *arg0) {
    D_801CD8F8->unkE6 = 0;
    D_801CD8F8->unk0[0].unk0 = arg0->unk0;
    D_801CD8F8->unk0[1].unk0 = arg0->unk4;
    D_801CD8F8->unk0[2].unk0 = arg0->unk8;
    D_801CD8F8->unk0[3].unk0 = arg0->unkC;
    func_8019F39C(&D_801CD8F8->unk0[0], &D_801CD8F8->unk5C.vy);
    func_8019F39C(&D_801CD8F8->unk0[1], &D_801CD8F8->unkDE);
    func_8019F39C(&D_801CD8F8->unk0[2], &D_801CD8F8->unkD8);
    func_8019F39C(&D_801CD8F8->unk0[3], &D_801CD8F8->unkDA);
}

void func_8019F660(void) {
    func_8019F530(&D_801CD8F8->unk0[0], &D_801CD8F8->unk5C.vy);
    func_8019F530(&D_801CD8F8->unk0[1], &D_801CD8F8->unkDE);
    func_8019F530(&D_801CD8F8->unk0[2], &D_801CD8F8->unkD8);
    func_8019F530(&D_801CD8F8->unk0[3], &D_801CD8F8->unkDA);
    D_801CD8F8->unkE6++;
    func_8019E864();
}

static void func_8019F6E8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_8019F744(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019F78C(EffectEntity *entity) {
}

s32 func_8019F794(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F6E8, func_8019F744, func_8019F78C };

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

static void func_8019F834(func_8019F834_arg0 *arg0, func_8019F834_arg1 *arg1, u16 arg2) {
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

void func_8019F8F4(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_8019F928(EffectEntity *entity) {
    func_8019F834_arg0 *task = (func_8019F834_arg0 *)entity;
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

s32 func_8019F9C4(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_8019FA24(func_8019F834_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_8019FA24_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_8019FA24_scratch));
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
    func_800B36B8(sizeof(func_8019FA24_scratch));
    return arg2;
}

static void func_8019FCC8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_8019FCE0(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_8019FCE0_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_8019FCE0_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_8019FDF0(EffectEntity *entity) {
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
    func_8019FCE0(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_B8C4", func_8019FDF0);
#endif

static void func_8019FED0(EffectEntity *arg0, void *arg1, func_8019F834_arg1 *arg2, u16 arg3) {
    func_8019F834(effectSpawnTask(&D_801D4428, arg1, sizeof(func_8019F834_arg0), arg0), arg2, arg3);
}

void func_8019FF28(EffectEntity *arg0) {
    effectZeroWords(D_801A3774, sizeof(D_801A3774_Struct));
    D_801A3774->unk0.vx = 0;
    D_801A3774->unk0.vy = 0;
    D_801A3774->unk0.vz = 0x800;
    func_80191DA4(&D_801A3774->unk8);
    if (D_801A3774->unk8.vx <= 0) {
        D_801A3774->unk8.vx = 0;
    }
}

void func_8019FF90(EffectEntity *entity) {
    func_8019EFB0();
    func_8019EFE0(&D_801CD8FC, &D_801A3774->unk0, 0);
    entity->pc++;
}

static void func_8019FFE0(EffectEntity *entity) {
    if (func_8019EA94() == 1) {
        entity->pc++;
    }
}

void func_801A0024(EffectEntity *entity) {
    if (func_80190370(2) != 0) {
        func_8019EFE0(&D_801CD944, &D_801A3774->unk0, 0);
        entity->pc++;
    }
}

void func_801A007C(EffectEntity *entity) {
    func_8019EA94();
    if (func_80190370(4) != 0) {
        func_8019EFE0(&D_801CD98C, &D_801A3774->unk0, 0);
        entity->pc++;
    }
}

void func_801A00D8(EffectEntity *entity) {
    SVECTOR pos;

    func_8019EA94();
    if (func_80190370(5) != 0) {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        func_8019EFE0(&D_801CD9D4, &pos, 0);
        entity->pc++;
    }
}

void func_801A013C(EffectEntity *entity) {
    SVECTOR pos;

    func_8019EA94();
    if (func_80190370(8) != 0) {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        func_8019EFE0(&D_801CDA1C, &pos, 0);
        entity->pc++;
    }
}

void func_801A01A0(EffectEntity *entity) {
    D_801CD8F8->unk86 += 0x10;
    if (D_801CD8F8->unk86 >= 0x80) {
        D_801CD8F8->unk86 = 0x80;
    }
    D_801CD8F8->unk5C.vy += D_801CD8F8->unk86;
    D_801CD8F8->unk8C++;
    if (D_801CD8F8->unk8C >= 0x20) {
        D_801CD8F8->unk8C = 0x20;
    }
    D_801CD8F8->unkD8 = (D_801CD8F8->unkD8 + D_801CD8F8->unk8C) & 0xFFF;
    if (D_801CD8F8->unkD8 < 0x800) {
        if (D_801CD8F8->unkD8 >= 0) {
            D_801CD8F8->unkD8 = 0;
        }
    }
    func_8019E864();
    if (func_80190370(10) != 0) {
        func_8019EFE0(&D_801CDAF4, &D_801A3774->unk8, 0);
        entity->pc++;
    }
}

void func_801A02AC(EffectEntity *entity) {
    if (func_8019EA94() == 1) {
        func_8019EFE0(&D_801CDB3C, &D_801A3774->unk8, 0);
        D_801CD8F8->unk8E = 6;
        entity->pc++;
    }
}

void func_801A0318(EffectEntity *entity) {
    func_8019EA94();
    if (D_801CD8F8->unkE2 >= 0x42) {
        D_801CD8F8->unk8E--;
        if (D_801CD8F8->unk8E < 0) {
            D_801CD8F8->unk8E = 0;
        }
    }
    D_801CD8F8->unkDA = (D_801CD8F8->unkDA + D_801CD8F8->unk8E) & 0xFFF;
    func_8019E864();
    if (func_80190370(11) != 0) {
        func_8019EFD8();
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A03D4(EffectEntity *entity) {
}

s32 func_801A03DC(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_8019FF90, func_8019FFE0, func_801A0024, func_801A007C, func_801A00D8,
        func_801A013C, func_801A01A0, func_801A02AC, func_801A0318, func_801A03D4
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

void func_801A04A8(EffectEntity *entity) {
    entity->unk04C = &D_801A3E48;
    entity->unk052 = 0x13;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pos = D_801A3774->unk0;
    entity->pos.vx = entity->pos.vx; // The original loads this field here and never uses it.
    entity->pos.vy -= 0x300;
    entity->unk054 = -0x100;
    entity->unk0AC = 4;
    entity->pos.vz -= 0x280;
    entity->pc++;
}

void func_801A052C(EffectEntity *arg0) {
    arg0->unk0AC--;
    if (arg0->unk0AC <= 0) {
        arg0->flags &= ~EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801A0568(EffectEntity *entity) {
    effectStepCounter(entity);
    if (entity->unk050 >= 9) {
        entity->unk0AC = 2;
        entity->pc++;
    }
}

void func_801A05B4(EffectEntity *entity) {
    effectStepCounter(entity);
    if (entity->unk050 >= 10) {
        entity->unk050 = 8;
    }
    entity->unk0AC--;
    if (entity->unk0AC <= 0) {
        entity->pc++;
    }
}

static void func_801A0620(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A0668(EffectEntity *arg0) {
}

static s32 func_801A0670(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A04A8, func_801A052C, func_801A0568,
        func_801A05B4, func_801A0620, func_801A0668
    };

    handlers[arg0->pc](arg0);
    func_801936DC(arg0, 0x800);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A0734(EffectEntity *entity) {
    entity->unk04C = &D_801A42F4;
    entity->unk052 = 14;
    entity->pos.vy = -0x2000;
    entity->unk0AC = 0x10;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801A0774(EffectEntity *arg0) {
    arg0->unk0AC--;
    if (arg0->unk0AC <= 0) {
        arg0->flags &= ~EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801A07B0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        func_8019C868(entity, func_8019D38C, D_801CDD54->unk124.parts.unk134, 0x2C, 4, 0);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A0820(EffectEntity *entity) {
}

s32 func_801A0828(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A0734, func_801A0774, func_801A07B0, func_801A0820 };

    handlers[entity->pc](entity);
    func_801936DC(entity, 0x1800);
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

static void func_801A08E0(EffectEntity *entity) {
    entity->unk04C = &D_801A45A0;
    entity->unk052 = 6;
    entity->pos.vy = -0x2000;
    entity->pc++;
}

void func_801A090C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(8) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A0964(EffectEntity *entity) {
}

s32 func_801A096C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A08E0, func_801A090C, func_801A0964 };

    handlers[entity->pc](entity);
    func_801936DC(entity, 0x1600);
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

void func_801A0A18(EffectEntity *entity) {
    MATRIX mtx;
    SVECTOR offset;
    EffectEntity *task;
    s32 i;

    for (i = 0; i < 2; i++) {
        task = effectSpawnTask(&D_801D3AA8, func_801A096C, 0xB0, entity);
        switch (rand() % 3) {
        case 0:
            task->unk04C = &D_801A45A0;
            break;
        case 1:
            task->unk04C = &D_801A4664;
            break;
        case 2:
            task->unk04C = &D_801A4728;
            break;
        }
        task->unk052 = 6;
        effectMatrixIdentity(&mtx);
        effectMatrixRotY(&mtx, rand() & 0xFFF);
        effectMatrixRotX(&mtx, rand() % 640 + 0x80);
        offset.vx = 0;
        offset.vy = -0x2400;
        offset.vz = 0;
        ApplyMatrixSV(&mtx, &offset, &task->pos);
    }
    if (func_80190350(8) != 0) {
        entity->pc++;
        entity->flags |= EFFECT_FLAG_STOP;
    }
}

void func_801A0BC0(EffectEntity *entity) {
}

s32 func_801A0BC8(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A0A18, func_801A0BC0 };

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

static void func_801A0C60(EffectEntity *entity) {
    entity->unk04C = &D_801A47EC;
    entity->unk052 = 11;
    entity->pc++;
}

void func_801A0C84(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(entity->unk0AE) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A0CE0(EffectEntity *entity) {
}

s32 func_801A0CE8(EffectEntity *entity) {
    func_801A0CE8_task *task = (func_801A0CE8_task *)entity;
    EffectHandler handlers[3] = { func_801A0C60, func_801A0C84, func_801A0CE0 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        task->unk8C[i].vx -= task->unk8C[i].vx / 8;
        task->unk8C[i].vy -= task->unk8C[i].vy / 8;
        task->unk8C[i].vz -= task->unk8C[i].vz / 8;
        task->unk6C[i].vx += task->unk8C[i].vx / 16;
        task->unk6C[i].vy += task->unk8C[i].vy / 16;
        task->unk6C[i].vz += task->unk8C[i].vz / 16;
        entity->pos = task->unk6C[i];
        effectDrawSprite(entity);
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

static void func_801A0E80(EffectEntity *entity, s16 arg1) {
    func_801A0CE8_task *task = effectSpawnTask(&D_801D3AA8, func_801A0CE8, sizeof(func_801A0CE8_task), entity);
    SVECTOR pos;
    SVECTOR step;
    s32 i;

    task->unkAE = arg1;
    pos = entity->pos;
    step.vx = (((func_8019D288_task *)entity)->unk540.vx - entity->pos.vx) / 4;
    step.vy = (((func_8019D288_task *)entity)->unk540.vy - entity->pos.vy) / 4;
    step.vz = (((func_8019D288_task *)entity)->unk540.vz - entity->pos.vz) / 4;
    for (i = 0; i < 4; i++) {
        task->unk1C = pos;
        effectScatter((EffectEntity *)task, 0x100);
        task->unk6C[i] = task->unk1C;
        task->unk8C[i].vx = (rand() & 0x3FF) - 0x200;
        task->unk8C[i].vy = (rand() & 0x3FF) - 0x200;
        task->unk8C[i].vz = (rand() & 0x3FF) - 0x200;
        pos.vx += step.vx;
        pos.vy += step.vy;
        pos.vz += step.vz;
    }
}

static void func_801A102C(EffectEntity *entity) {
    entity->unk04C = &D_801A41B0;
    entity->unk052 = 11;
    entity->pc++;
}

void func_801A1050(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(entity->unk0AE) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A10AC(EffectEntity *entity) {
}

s32 func_801A10B4(EffectEntity *entity) {
    func_801A0CE8_task *task = (func_801A0CE8_task *)entity;
    EffectHandler handlers[3] = { func_801A102C, func_801A1050, func_801A10AC };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        task->unk8C[i].vx -= task->unk8C[i].vx / 8;
        task->unk8C[i].vy -= task->unk8C[i].vy / 8;
        task->unk8C[i].vz -= task->unk8C[i].vz / 8;
        task->unk6C[i].vx += task->unk8C[i].vx / 16;
        task->unk6C[i].vy += task->unk8C[i].vy / 16;
        task->unk6C[i].vz += task->unk8C[i].vz / 16;
        entity->pos = task->unk6C[i];
        func_801936DC(entity, 0x2000);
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

static void func_801A1250(EffectEntity *entity, s16 arg1) {
    func_801A0CE8_task *task = effectSpawnTask(&D_801D3AA8, func_801A10B4, sizeof(func_801A0CE8_task), entity);
    s32 base;
    s16 angle;
    s16 distance;
    s16 speed;
    s16 rise;
    s32 i;

    task->unkAE = arg1;
    base = rand() & 0xFFF;
    for (i = 0; i < 4; i++) {
        task->unk6C[i] = entity->pos;
        angle = base;
        distance = rand() & 0x7F;
        distance += 0x80;
        task->unk6C[i].vx += rsin(angle) * distance / ONE;
        task->unk6C[i].vz += rcos(angle) * distance / ONE;
        speed = rand() & 0x7FF;
        speed += 0x400;
        rise = (rand() & 0x3FF) + 0x200;
        task->unk8C[i].vx = rsin(angle) * speed / ONE;
        task->unk8C[i].vy = rise;
        task->unk8C[i].vz = rcos(angle) * speed / ONE;
        base = (base + 0x400) & 0xFFF;
    }
}

static void func_801A13D8(EffectEntity *entity) {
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

void func_801A1424(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < D_800EF738_COUNT; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A148C(EffectEntity *entity) {
}

s32 func_801A1494(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A13D8, func_801A1424, func_801A148C };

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

void func_801A1534(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0x600;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_801A1584(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0xC00) {
        entity->pos.vx = 0xC00;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A15EC(EffectEntity *entity) {
}

static s32 func_801A15F4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1534, func_801A1584, func_801A15EC };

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

void func_801A1694(EffectEntity *entity) {
    entity->pos.vx = 0xC00;
    entity->pc++;
}

void func_801A16AC(EffectEntity *arg0) {

    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    arg0->pos.vx -= 0x80;
    if (arg0->pos.vx <= 0) {
        arg0->pos.vx = 0;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = arg0->pos.vx;
        tint++;
    }
}

void func_801A1708(EffectEntity *entity) {
}

s32 func_801A1710(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1694, func_801A16AC, func_801A1708 };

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

void func_801A17B0(EffectEntity *entity) {
    func_8019F834_arg0 *arg0 = (func_8019F834_arg0 *)entity;

    arg0->parts.unk30.pos = D_801A3774->unk0;
    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = 0x1800;
    func_8019F8F4(entity, 0);
    func_8019FCC8(entity, D_801CDB84, 0);
    entity->pc++;
}

void func_801A1840(EffectEntity *entity) {
    if (func_8019F9C4(entity) == 1) {
        func_8019F8F4(entity, 1);
        entity->pc++;
    }
}

void func_801A188C(EffectEntity *entity) {
    func_8019F928(entity);
    if (entity->unk136 >= 0) {
        func_8019F8F4(entity, 2);
        effectSpawnTask(&D_801D3AA8, func_801A0670, 0xB0, entity);
        entity->pc++;
    }
}

void func_801A18F8(EffectEntity *entity) {
    if (func_8019F9C4(entity) == 1 && func_80190350(1) != 0) {
        func_8019F8F4(entity, 3);
        func_800C4764(D_801A3930, 0, 0x80);
        entity->pc++;
    }
}

void func_801A1968(EffectEntity *entity) {
    func_8019F928(entity);
    if (func_80190288(2) != 0) {
        entity->pc++;
    }
}

void func_801A19B0(EffectEntity *entity) {
    func_8019F928(entity);
    if (entity->unk136 >= 50) {
        entity->pc++;
    }
}

void func_801A19FC(EffectEntity *entity) {
    func_8019F928(entity);
    if (func_80190288(4) != 0) {
        func_8019F8F4(entity, 4);
        entity->pc++;
    }
}

void func_801A1A4C(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    } else {
        func_8019F928(entity);
    }
}

void func_801A1AA4(EffectEntity *entity) {
}

s32 func_801A1AAC(EffectEntity *entity) {
    EffectHandler handlers[9] = {
        func_801A17B0, func_801A1840, func_801A188C, func_801A18F8, func_801A1968, func_801A19B0,
        func_801A19FC, func_801A1A4C, func_801A1AA4
    };

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor =
            (void *)func_8019FA24((func_8019F834_arg0 *)entity, &D_801CF3A8, (s32)g_effectPrimCursor);
        func_8019FDF0(entity);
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

void func_801A1BB0(EffectEntity *entity) {
    func_80192A08_arg0 *task = (func_80192A08_arg0 *)entity;

    task->unk4C = D_801CDD54->unk144.words[0];
    task->pos.vy = 0x1400;
    task->pos.vz = 0x2000;
    task->unk30.vx = 0x1000;
    task->unk30.vy = 0x2000;
    task->unk30.vz = 0x1000;
    entity->pc++;
}

void func_801A1BF4(EffectEntity *entity) {
    if (func_80190350(10) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1C40(EffectEntity *entity) {
}

s32 func_801A1C48(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1BB0, func_801A1BF4, func_801A1C40 };

    handlers[entity->pc](entity);
    func_80192A08(entity);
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

void func_801A1CF0(EffectEntity *entity) {
    func_80192A08_arg0 *task = (func_80192A08_arg0 *)entity;

    task->unk4C = D_801CDD54->unk144.words[1];
    task->unk30.vx = task->unk30.vy = task->unk30.vz = ONE;
    task->pos.vy = 0;
    task->unk54 = 0x10;
    task->pc++;
}

void func_801A1D30(EffectEntity *entity) {
    entity->unk054--;
    if (entity->unk054 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1D6C(EffectEntity *entity) {
}

s32 func_801A1D74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1CF0, func_801A1D30, func_801A1D6C };

    handlers[entity->pc](entity);
    func_80192A08(entity);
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

void func_801A1E1C(EffectEntity *entity) {
    if (func_80190288(10) != 0) {
        entity->pc++;
    }
}

void func_801A1E60(EffectEntity *entity) {
    if (func_80190350(10) != 0) {
        func_801903C4();
        func_80190528();
        func_800C4764(D_801A3CC0, 0, 0x80);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1ED0(EffectEntity *entity) {
}

s32 func_801A1ED8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1E1C, func_801A1E60, func_801A1ED0 };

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

void func_801A1F78(EffectEntity *entity) {
    if (func_80190288(8) != 0) {
        entity->pc++;
    }
}

void func_801A1FBC(EffectEntity *entity) {
    if (func_80190350(8) != 0) {
        entity->unk0AC = 0x22;
        entity->pc++;
    }
}

void func_801A2000(EffectEntity *entity) {
    entity->unk0AC--;
    if (entity->unk0AC <= 0) {
        entity->pc++;
    }
}

void func_801A2034(EffectEntity *entity) {
    if (func_80190288(9) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2080(EffectEntity *entity) {
}

s32 func_801A2088(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A1F78, func_801A1FBC, func_801A2000,
                                  func_801A2034, func_801A2080 };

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

void func_801A2138(EffectEntity *entity) {
    if (func_80190288(5) != 0) {
        entity->pc++;
    }
}

void func_801A217C(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        func_80190390();
        func_801904C0();
        func_800C4764(D_801A3A98, 0, 0x80);
        entity->unk0AC = 0x24;
        entity->pc++;
    }
}

void func_801A21E8(EffectEntity *entity) {
    entity->unk0AC--;
    if (entity->unk0AC <= 0) {
        entity->pc++;
    }
}

void func_801A221C(EffectEntity *entity) {
    if (func_80190288(7) != 0) {
        func_8019DB98(0);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        func_8019DB98(1);
    }
}

void func_801A227C(EffectEntity *entity) {
}

static s32 func_801A2284(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A2138, func_801A217C, func_801A21E8,
                                  func_801A221C, func_801A227C };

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

void func_801A2334(EffectEntity *entity) {
    D_801A3774->unk52 = startVibration(D_801D6504, 1, 0x80);
    effectStartChildScript(entity, func_8019F794, D_801DB520, 18, 45, 2);
    func_8019C868(entity, func_8019CC70, &D_801DE788, 0x4AC, 0, 0);
    effectSpawnTask(&D_801D3AA8, func_801A03DC, 0xB0, entity);
    func_800BB084(D_801E100C);
    entity->pc++;
}

static void func_801A2400(EffectEntity *entity) {
    if (func_8019DDA4() == 1) {
        entity->pc++;
    }
}

static void func_801A2444(EffectEntity *entity) {
    if (D_801CDD54->unk166 == 0) {
        func_8019DB98(0);
        entity->pc++;
    } else if (entity->unk024 >= 27) {
        func_8019DB98(1);
    }
}

void func_801A24B4(EffectEntity *arg0) {
    if (arg0->unk024 >= 0x1C) {
        func_8019F834(effectSpawnTask(&D_801D4428, func_801A1AAC, 0x140, arg0), &D_801D6638, 1);
        arg0->pc++;
    }
}

static void func_801A2528(EffectEntity *entity) {
    if (func_8019DDA4() == 1) {
        entity->pc++;
    }
}

void func_801A256C(EffectEntity *entity) {
    if (D_801CDD54->unk166 == 0 && func_80190288(1) != 0) {
        entity->pc++;
    }
}

void func_801A25C4(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->pc++;
    }
}

static void func_801A2608(EffectEntity *entity) {
    if (func_8019DDA4() == 1) {
        entity->pc++;
    }
}

void func_801A264C(EffectEntity *entity) {
    if (D_801CDD54->unk166 == 0) {
        entity->pc++;
    }
}

void func_801A2680(EffectEntity *entity) {
    if (func_80190288(3) != 0) {
        entity->pc++;
    }
}

void func_801A26C4(EffectEntity *entity) {
    if (func_80190350(4) != 0) {
        entity->unk040.vz = 0x10;
        entity->pc++;
    }
}

void func_801A2708(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        effectSpawnTask(&D_801D3AA8, func_801A2284, 0xB0, entity);
        entity->pc++;
    }
}

void func_801A2770(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        if (func_8019DDA4() == 1) {
            entity->pc++;
        }
    }
}

void func_801A27C8(EffectEntity *entity) {
    if (D_801CDD54->unk166 == 0) {
        entity->pc++;
    }
}

void func_801A27FC(EffectEntity *entity) {
    if (func_80190288(6) != 0) {
        entity->pc++;
    }
}

void func_801A2840(EffectEntity *entity) {
    if (func_80190350(9) != 0) {
        entity->unk040.vz = 0x20;
        entity->pc++;
    }
}

void func_801A2884(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        D_801A3774->unk48 = 1;
        entity->unk040.vz = 0x28;
        entity->pc++;
    }
}

void func_801A28C8(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801A28FC(EffectEntity *entity) {
    if (func_80190288(11) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2948(EffectEntity *entity) {
    if (func_80190350(11) != 0) {
        stopVibration(D_801A3774->unk52);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A29A8(EffectEntity *entity) {
}

s32 func_801A29B0(EffectEntity *entity) {
    EffectHandler handlers[21] = {
        func_801A2334, func_801A2400, func_801A2444, func_801A24B4, func_801A2528, func_801A256C,
        func_801A25C4, func_801A2608, func_801A264C, func_801A2680, func_801A26C4, func_801A2708,
        func_801A2770, func_801A27C8, func_801A27FC, func_801A2840, func_801A2884, func_801A28C8,
        func_801A28FC, func_801A2948, func_801A29A8
    };

    func_801902CC(entity);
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

void func_801A2A80(EffectEntity *entity) {
}
