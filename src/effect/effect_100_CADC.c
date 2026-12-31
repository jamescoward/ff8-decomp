/**
 * @file effect_100_CADC.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect/effect_100_CADC.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_100_B938.h"
#include "effect/effect_100_4400.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_100_1934.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_100.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "peripherals/vibration.h"
#include "effect/lib/func_801A199C.h"
#include "battle/bc_object1.h"

extern EffectPoseModel D_801E14FC;

s32 func_801A10E4(EffectEntity *entity);

static s32 func_8019DECC(EffectEntity *entity);

void func_801A10DC(EffectEntity *entity);

void func_801A109C(EffectEntity *entity);

void func_801A1054(EffectEntity *entity);

void func_801A0FF8(EffectEntity *entity);

void func_801A0F84(EffectEntity *entity);

void func_801A0F3C(EffectEntity *entity);

void func_801A0EE8(EffectEntity *entity);

void func_801A0E84(EffectEntity *entity);

void func_801A0E28(EffectEntity *entity);

void func_801A0DC8(EffectEntity *entity);

void func_801A0D6C(EffectEntity *entity);

void func_801A0D14(EffectEntity *entity);

static void func_801A0CD0(EffectEntity *entity);

void func_801A0C80(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ s32 unk10;
} func_8019E240_arg0;

void func_8019E238(EffectEntity *entity);

static void func_8019E1E0(EffectEntity *entity);

void func_8019E14C(EffectEntity *entity);

s32 func_801A2A18(EffectEntity *entity);

static void func_8019E4C4(s32 arg0);

s32 func_801A0618(EffectEntity *entity);

static void func_801A09B8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2);

#define D_800EF738_COUNT 4

#define EFFECT_TINT_STEP 0x80

#define EFFECT_TINT_MAX 0x600

extern u8 D_801A44D4[];

extern u8 D_801D505C[];

extern u8 D_801DA074[];

extern u8 D_801DE294[];

s32 func_801A06B4(EffectEntity *entity);

void func_8019F8E8(void);

s32 func_8019FE40(D_801CDE30_unk0 *arg0, s16 *arg1);

void func_8019F174(void);

static s32 func_8019FD48(D_801CDE30_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_8019FED0_arg0;

void func_8019FCAC(D_801CDE30_unk0 *arg0, s16 *arg1);

#define FUNC_8019FD48_END 0x7FFF

#define FUNC_8019FCAC_VALUE_7FFE 0x7FFE

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ u8 pad5E[2];
} func_801A202C_arg0;

// The 0xD0-byte task keeps a func_801A202C_arg0 at 0x6C, where other scripts have separate EffectEntity fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x6C];
    /** 0x6C */ func_801A202C_arg0 unk6C;
    /** 0xCC */ s16 unkCC;
    /** 0xCE */ u8 padCE[2];
} func_801A25A0_task;

typedef struct {
    /** 0x00 */ SVECTOR pos;
    /** 0x08 */ u32 screen;
    /** 0x0C */ s32 depth;
} func_801A1754_vertex; /* 0x10 */

typedef struct {
    /** 0x00 */ u32 screen[4];
    /** 0x10 */ SVECTOR projected;
    /** 0x18 */ u8 pad18[0x28 - 0x18];
    /** 0x28 */ SVECTOR delta;
    /** 0x30 */ s32 otz;
    /** 0x34 */ s32 nclip;
    /** 0x38 */ s32 idx0;
    /** 0x3C */ s32 idx1;
    /** 0x40 */ s32 idx2;
    /** 0x44 */ s32 idx3;
    /** 0x48 */ u32 triColour;
    /** 0x4C */ u32 quadColour;
    /** 0x50 */ u32 visible;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ s16 unk60;
    /** 0x62 */ u8 pad62[0x64 - 0x62];
} func_801A1754_work; /* 0x64 */

void func_801A1754(EffectMesh *arg0, u32 *arg1, s32 arg2, func_801A202C_arg0 *arg3);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801A09D0_record;

/**
 * The 0x540-byte task that func_8019DAC4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[299];
} func_8019DAC4_task;

static s32 func_8019D4A4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

static void func_8019E820(void);

void func_8019CC70(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_8019DB3C(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801A049C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801A046C_arg0;

void func_801A0144(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

extern func_801A0524_arg1 D_801D518C;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A0714_scratch;

u32 *func_801A0714(EffectEntity *arg0, func_800BB368_out *arg1, u32 *arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019D4A4_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019D4A4_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019D4A4_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019D4A4_colour *colour;
    func_8019D4A4_depth *depth;
    func_8019D4A4_anim *anim;
} func_8019D4A4_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019D4A4_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019D4A4_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019D4A4_depthKey *depth;
    func_8019D4A4_animKey *anim;
} func_8019D4A4_table;

static s32 *func_8019D298(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019D230_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019D230_arg1;

static void func_8019D230(s32 arg0, func_8019D230_arg1 *arg1, s32 *arg2);

#define FUNC_8019D1C8_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019D1C8_arg1;

static void func_8019D1C8(s32 arg0, func_8019D1C8_arg1 *arg1, s16 *arg2);

s32 func_8019F3A4(void);

extern func_8019F8F0_arg0 D_801CE02C;

extern func_8019F8F0_arg0 D_801CDEC4;

extern func_8019F8F0_arg0 D_801CDE7C;

extern func_800BB368_out D_801CF520;

void func_8019F8F0(func_8019F8F0_arg0 *arg0, SVECTOR *arg1, s16 arg2);

s32 func_8019E6D0(void);

void func_801A160C(EffectEntity *entity);

void func_801A2BF8(EffectEntity *entity);

void func_801A2C9C(EffectEntity *entity);

void func_801A2D04(EffectEntity *entity);

void func_801A2D50(EffectEntity *entity);

void func_801A2DA0(EffectEntity *entity);

void func_801A2E38(EffectEntity *entity);

void func_801A2EB8(EffectEntity *entity);

void func_801A2F08(EffectEntity *entity);

void func_801A2F5C(EffectEntity *entity);

void func_801A0AE0(EffectEntity *entity);

void func_801A15B0(EffectEntity *arg0);

void func_801A1598(EffectEntity *entity);

void func_801A14F0(EffectEntity *entity);

void func_801A1488(EffectEntity *entity);

static s32 func_801A1378(EffectEntity *arg0);

void func_801A1370(EffectEntity *arg0);

static void func_801A12BC(EffectEntity *arg0);

static void func_801A1270(EffectEntity *entity);

void func_801A1234(EffectEntity *arg0);

void func_801A11B0(EffectEntity *entity);

static void func_801A143C(EffectEntity *entity);

void func_801A009C(EffectEntity *entity);

void func_801A0054(EffectEntity *entity);

static void func_8019FFF8(EffectEntity *entity);

void func_8019EE8C(EffectEntity *entity);

void func_8019EDE8(EffectEntity *entity);

void func_8019EBF8(EffectEntity *entity);

void func_8019EB50(EffectEntity *entity);

void func_8019EAAC(EffectEntity *entity);

void func_8019E874(EffectEntity *entity);

void func_8019E41C(EffectEntity *entity);

void func_8019E3C4(EffectEntity *entity);

void func_8019E310(EffectEntity *entity);

void func_8019DEC4(EffectEntity *entity);

void func_8019DE7C(EffectEntity *entity);

void func_8019DDE4(EffectEntity *entity);

extern func_8019F8F0_arg0 D_801CDE34;

typedef struct {
    /** 0x00 */ u8 pad00[0x08];
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ s32 unk1C;
} func_8019E04C_unk74;

typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ union {
        EffectPoseModel *model;
        func_8019E04C_unk74 *offsets;
        s32 *words;
    } unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[500];
} func_8019B8CC_task;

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

extern func_8019F8F0_arg0 D_801CDF0C;

extern func_8019F8F0_arg0 D_801CDF54;

extern func_8019F8F0_arg0 D_801CDF9C;

extern func_8019F8F0_arg0 D_801CDFE4;

extern u8 D_801A4938[];

extern u8 D_801A47F4[];

extern s16 D_801CE0C0[];

extern EffectEntityUnk110 D_801CE094[];

extern D_801CE270_Struct D_801CDCD0[];

extern D_801CE26C_Struct D_801CE100;

extern EffectRenderPart D_801D5030;

void func_8019CADC(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019CB6C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_8019CC70(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_8019CC70_arg2 *req = (func_8019CC70_arg2 *)arg2;
    BattleEffectPrim *prim;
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
        func_8019CB6C((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk04 = (s32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_8019CADC((SVECTOR *)arg1->rot, &m);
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
            scaleMtx.m[1][0] = scaleMtx.m[2][0] = scaleMtx.m[0][1] = scaleMtx.m[2][1] = scaleMtx.m[0][2] = scaleMtx.m[1][2] = 0;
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
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    if (req->unk54 == 0) {
        // The match needs the ordering table held in a temporary.
        u32 *ot = D_800FA5E8->ot;

        g_effectPrimCursor = (void *)func_800CBC68(prim, ot, 2, (s32)g_effectPrimCursor);
    } else {
        g_effectPrimCursor = func_80193B58(prim, D_800FA5E8->ot, 2, (EffectTri *)g_effectPrimCursor, req->unk54);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_8019D048(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019D1C8(s32 arg0, func_8019D1C8_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019D1C8_END) {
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

static void func_8019D230(s32 arg0, func_8019D230_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019D230_END) {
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

static s32 *func_8019D298(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801CE0E4 != 0) {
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
        func_8019D230(arg4, (func_8019D230_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019D230(arg4, (func_8019D230_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019D230(arg4, (func_8019D230_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019D4A4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019D4A4_table depthTab;
    func_8019D4A4_table animTab;
    u8 *entry;
    func_8019D4A4_slot slot;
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
        slot.word = func_8019D298(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019D298(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019D298(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801CE0E4 != 0) {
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
            func_8019D1C8(arg0[1], (func_8019D1C8_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019D1C8(arg0[1], (func_8019D1C8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019D1C8(arg0[1], (func_8019D1C8_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801CE0E4 == 0) {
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
                if (depthKey == FUNC_8019D1C8_END) {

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
            if (D_801CE0E4 == 0) {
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
                if (animKey == FUNC_8019D1C8_END) {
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
    if (D_801CE0E4 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_8019DAC4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_8019DAC4_task *task;

    task = effectSpawnTask(&D_801D4F10, arg1, sizeof(func_8019DAC4_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_8019DB3C(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801CF400;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    return func_8019D4A4(arg0->unk94, func_8019CC70, (EffectDrawRequest *)&req);
}

void func_8019DC60(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801CF400;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    func_8019D4A4(arg0->unk94, func_8019CC70, (EffectDrawRequest *)&req);
}

void func_8019DD80(EffectEntity *entity) {
    func_8019DAC4_task *task = (func_8019DAC4_task *)entity;
    func_8019CC70_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801CF400;
    func_8019D4A4(task->unk94, func_8019CC70, (EffectDrawRequest *)&req);
}

void func_8019DDE4(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019D048(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A44D0->unk0;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    func_8019DB3C(model);
    func_800C4764(D_801A44D4, 0, 128);
    model->unk29++;
}

void func_8019DE7C(EffectEntity *entity) {
    if (func_8019DB3C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019DEC4(EffectEntity *entity) {
}

static s32 func_8019DECC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DDE4, func_8019DE7C, func_8019DEC4 };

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

void func_8019DF6C(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    func_8019D048(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk1C = D_801A44D0->unk0;
    arg0->unk50.vz = 0x1000;
    arg0->unk50.vy = 0x1000;
    arg0->unk50.vx = 0x1000;
    arg0->unk1C.vy -= 0x180;
    func_8019DB3C(arg0);
    arg0->unk29++;
}

void func_8019DFFC(EffectEntity *entity) {
    if (func_8019DB3C((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E044(EffectEntity *entity) {
}

s32 func_8019E04C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DF6C, func_8019DFFC, func_8019E044 };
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

void func_8019E14C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019D048(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801A44D0->unk0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk1C.vy -= 1024;
    task->unk1C.vz -= 384;
    entity->pc++;
}

static void func_8019E1E0(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {

        func_8019DB3C((func_801A745C_arg0 *)entity);
    }
}

void func_8019E238(EffectEntity *entity) {
}

s32 func_8019E240(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E14C, func_8019E1E0, func_8019E238 };
    func_8019DAC4_task *task = (func_8019DAC4_task *)entity;
    func_8019E240_arg0 *model;

    handlers[entity->pc](entity);
    model = (func_8019E240_arg0 *)task->unk74;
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

void func_8019E310(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019D048(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A44D0->unk8;
    model->unk60.vx = 0x480;
    model->unk50.vx = ONE;
    model->unk50.vy = ONE;
    model->unk50.vz = 0x2800;
    model->unk86 = -ONE;
    model->unk1C.vx = model->unk1C.vx;
    model->unk1C.vy -= 0x5800;
    model->unk1C.vz += 0x400;
    func_8019DB3C(model);
    model->unk29++;
}

void func_8019E3C4(EffectEntity *entity) {
    if (func_80190350(9) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {

        func_8019DB3C((func_801A745C_arg0 *)entity);
    }
}

void func_8019E41C(EffectEntity *entity) {
}

s32 func_8019E424(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E310, func_8019E3C4, func_8019E41C };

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

static void func_8019E4C4(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CE0E0 == 1) {
            D_801CE0E0 = 0;
            D_801CE0E4 = 0;
            func_800C5338(0);
        }
    } else if (D_801CE0E0 == 0) {
        D_801CE0E0 = 1;
        D_801CE0E4 = 1;
        func_800C5338(1);
    }
}

void func_8019E530(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CE0E0 == 1) {
            D_801CE0E0 = 0;
            D_801CE0E4 = 0;
        }
    } else if (D_801CE0E0 == 0) {
        D_801CE0E0 = 1;
        D_801CE0E4 = 1;
    }
}

void func_8019E578(s32 arg0) {
    func_800BB084(D_801CE270->unkC);
    D_801CE26C->unk164 = 0;
}

void func_8019E5AC(s32 arg0) {
    D_801CE26C->unk100 += D_801CE270->unk8;
    D_801CE26C->unk164 = 0;
}

void func_8019E5D4(s32 arg0) {
    func_800C49A8(D_801CE270->unkC, &D_801CE26C->unk16A);
    D_801CE26C->unk164 = 0;
}

void func_8019E61C(s32 arg0) {
    D_801CE26C->unk100 += D_801CE270->unk8;
    D_801CE26C->unk16A = 1;
    D_801CE26C->unk164 = 0;
}

void func_8019E650(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E660(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E670(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E680(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E690(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6A0(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6B0(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

void func_8019E6C0(s32 arg0) {
    D_801CE26C->unk164 = 0;
}

s32 func_8019E6D0(void) {
    if (D_801CE26C->unk166 != 0) {
        return 0;
    }
    if (D_801CE270->unk0 != 0) {
        return 0;
    }
    D_801CE26C->unk166 = 1;
    D_801CE270++;
    return 1;
}

void func_8019E724(void) {
    D_801CE270 = D_801CDCD0;
    D_801CE26C = &D_801CE100;
    effectZeroWords(D_801CE26C, sizeof(D_801CE26C_Struct));
    D_801CE26C->unk100 = D_801CE0F0;
    D_801CE0F0 += 0xA000;
    D_801CE26C->unk114.ptr[0] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk114.ptr[1] = PSX_RAM(u8, 0x801ED660);
    D_801CE26C->unk114.ptr[2] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk114.ptr[3] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk104[0] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk104[1] = PSX_RAM(u8, 0x801E8000);
    D_801CE26C->unk104[2] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk104[3] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk124.ptr[0] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk124.ptr[1] = PSX_RAM(u8, 0x801F4000);
    D_801CE26C->unk124.ptr[2] = PSX_RAM(u8, 0x801E9958);
    D_801CE26C->unk124.ptr[3] = PSX_RAM(u8, 0x801E1660);
    D_801CE26C->unk124.ptr[4] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk124.ptr[5] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk124.ptr[6] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk124.ptr[7] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[0] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[1] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[2] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[3] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[4] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[5] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[6] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk144[7] = PSX_RAM(u8, 0x801DA000);
    D_801CE26C->unk164 = 0;
    D_801CE26C->unk166 = 0;
}

static void func_8019E820(void) {
    D_801CE26C->unk0[D_801CE26C->unk168] = D_801CE270->unkC;
    D_801CE26C->unk80[D_801CE26C->unk168] = D_801CE270->unkC + D_801CE270->unk8;
    D_801CE26C->unk168++;
}

void func_8019E874(EffectEntity *entity) {
    switch (D_801CE270->unk0) {
    case 0:
        D_801CE26C->unk166 = 0;
        break;
    case 1:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk100;
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E578);
        entity->pc++;
        break;
    case 2:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk104[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E650);
        func_8019E820();
        entity->pc++;
        break;
    case 3:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk124.ptr[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E670);
        func_8019E820();
        entity->pc++;
        break;
    case 4:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk144[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E690);
        func_8019E820();
        entity->pc++;
        break;
    case 5:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk114.ptr[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E6B0);
        func_8019E820();
        entity->pc++;
        break;
    case 6:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk100;
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E5D4);
        entity->pc++;
        break;
    case 0xFF:
        D_801CE26C->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019EAAC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CE270->unk0 == 6) {
        if (D_801CE26C->unk164 == 0 && D_801CE26C->unk16A != 0) {
            D_801CE26C->unk16A = 0;
            D_801CE270++;
            entity->pc--;
        }
    } else if (D_801CE26C->unk164 == 0) {
        D_801CE270++;
        entity->pc--;
    }
}

void func_8019EB50(EffectEntity *entity) {
}

s32 func_8019EB58(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E874, func_8019EAAC, func_8019EB50 };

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

void func_8019EBF8(EffectEntity *entity) {
    switch (D_801CE270->unk0) {
    case 0:
        D_801CE270++;
        D_801CE26C->unk166 = 1;
        break;
    case 1:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk100;
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E5AC);
        entity->pc++;
        break;
    case 2:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk104[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E660);
        entity->pc++;
        break;
    case 3:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk124.ptr[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E680);
        entity->pc++;
        break;
    case 4:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk144[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E6A0);
        entity->pc++;
        break;
    case 5:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk114.ptr[D_801CE270->unk4];
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E6C0);
        entity->pc++;
        break;
    case 6:
        D_801CE26C->unk164 = 1;
        D_801CE270->unkC = D_801CE26C->unk100;
        func_8009B5C4(D_801CE270->unk2, D_801CE270->unkC, 0, func_8019E61C);
        entity->pc++;
        break;
    case 0xFF:
        D_801CE26C->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019EDE8(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CE270->unk0 == 6) {
        if (D_801CE26C->unk164 == 0 && D_801CE26C->unk16A != 0) {
            D_801CE26C->unk16A = 0;
            D_801CE270++;
            entity->pc--;
        }
    } else if (D_801CE26C->unk164 == 0) {
        D_801CE270++;
        entity->pc--;
    }
}

void func_8019EE8C(EffectEntity *entity) {
}

static s32 func_8019EE94(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EBF8, func_8019EDE8, func_8019EE8C };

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

void func_8019EF34(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801CE26C->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801CE26C->unk0[i]);
        effectTextHex((u32)D_801CE26C->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019EFE4(SVECTOR *arg0) {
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

void func_8019F174(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CDE30->unkDA);
    effectMatrixRotX(&mtx, D_801CDE30->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801CDE30->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801CDE30->unkCE) {
    case 0:
        pos.vx = D_801CDE30->unk5C.vx + moved.vx;
        pos.vy = D_801CDE30->unk5C.vy + moved.vy;
        pos.vz = D_801CDE30->unk5C.vz + moved.vz;
        D_801CDE30->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801CDE30->unk54.vx + moved.vx;
        pos.vy = D_801CDE30->unk54.vy + moved.vy;
        pos.vz = D_801CDE30->unk54.vz + moved.vz;
        D_801CDE30->unk5C.vx = pos.vx + moved.vx;
        D_801CDE30->unk5C.vy = pos.vy + moved.vy;
        D_801CDE30->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801CDE30->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801CDE30->unkE0;
    D_800F02A0 = D_801CDE30->unkDC;
}

s32 func_8019F3A4(void) {
    s32 result = 0;

    D_801CDE30->unkE2 = D_801CDE30->unkE2 + 1;
    if (D_801CDE30->unk50 == NULL) {
        D_801CDE30->unkD2 = D_801CDE30->unkD2 + D_801CDE30->unkD4;
        if (D_801CDE30->unkD4 > 0) {
            if (D_801CDE30->unkD6 < D_801CDE30->unkD2) {
                D_801CDE30->unkD2 = D_801CDE30->unkD6;
            }
        } else if (D_801CDE30->unkD4 < 0) {
            if (D_801CDE30->unkD2 < D_801CDE30->unkD6) {
                D_801CDE30->unkD2 = D_801CDE30->unkD6;
            }
        }
        D_801CDE30->unkD0 = D_801CDE30->unkD0 + D_801CDE30->unkD2;
    } else {
        D_801CDE30->unkD0 = *D_801CDE30->unk50;
        if (D_801CDE30->unkD0 != 0x1000) {
            D_801CDE30->unk50++;
        }
    }
    if (D_801CDE30->unkD0 >= 0x1000) {
        D_801CDE30->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801CDE30->unkB4 == 0) {
        s16 a = D_801CDE30->unkC2;
        s16 b = D_801CDE30->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801CDE30->unkD8 = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CDE30->unkC2;
        s16 b = D_801CDE30->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801CDE30->unkD8 = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801CDE30->unkB6) {
    case 0:
        {
            s16 a = D_801CDE30->unkC6;
            s16 b = D_801CDE30->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801CDE30->unkDA = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801CDE30->unkC6;
            s16 b = D_801CDE30->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801CDE30->unkDA = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801CDE30->unkB8 == 0) {
        s16 a = D_801CDE30->unkCA;
        s16 b = D_801CDE30->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801CDE30->unkDC = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CDE30->unkCA;
        s16 b = D_801CDE30->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801CDE30->unkDC = (a + (b - a) * D_801CDE30->unkD0 / 4096) & 0xFFF;
    }
    D_801CDE30->unkE0 = D_801CDE30->unkBA + (D_801CDE30->unkBC - D_801CDE30->unkBA) * D_801CDE30->unkD0 / 4096;
    D_801CDE30->unkDE = D_801CDE30->unkBE + (D_801CDE30->unkC0 - D_801CDE30->unkBE) * D_801CDE30->unkD0 / 4096;
    switch (D_801CDE30->unkCE) {
    case 0:
        D_801CDE30->unk5C.vx = D_801CDE30->unk64.vx + (D_801CDE30->unk6C.vx - D_801CDE30->unk64.vx) * D_801CDE30->unkD0 / 4096;
        D_801CDE30->unk5C.vy = D_801CDE30->unk64.vy + (D_801CDE30->unk6C.vy - D_801CDE30->unk64.vy) * D_801CDE30->unkD0 / 4096;
        D_801CDE30->unk5C.vz = D_801CDE30->unk64.vz + (D_801CDE30->unk6C.vz - D_801CDE30->unk64.vz) * D_801CDE30->unkD0 / 4096;
        break;
    case 1:
        D_801CDE30->unk54.vx = D_801CDE30->unk74.vx + (D_801CDE30->unk7C.vx - D_801CDE30->unk74.vx) * D_801CDE30->unkD0 / 4096;
        D_801CDE30->unk54.vy = D_801CDE30->unk74.vy + (D_801CDE30->unk7C.vy - D_801CDE30->unk74.vy) * D_801CDE30->unkD0 / 4096;
        D_801CDE30->unk54.vz = D_801CDE30->unk74.vz + (D_801CDE30->unk7C.vz - D_801CDE30->unk74.vz) * D_801CDE30->unkD0 / 4096;
        break;
    }
    func_8019F174();
    return result;
}

void func_8019F8C0(void) {
    effectZeroWords(D_801CDE30, sizeof(D_801CDE30_Struct));
}

void func_8019F8E8(void) {
}

void func_8019F8F0(func_8019F8F0_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CDE30->unkE8);
    D_801CDE30->unkAC = arg0;
    D_801CDE30->unkE2 = 0;
    D_801CDE30->unkD0 = 0;
    D_801CDE30->unk50 = arg0->unk0;
    D_801CDE30->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801CDE30->unkC2 = arg0->unk2A;
        D_801CDE30->unkC6 = arg0->unk2E;
        D_801CDE30->unkCA = arg0->unk32;
        D_801CDE30->unkBA = arg0->unk36;
        D_801CDE30->unkBE = arg0->unk26;
        break;
    case 1:
        D_801CDE30->unkC2 = D_801CDE30->unkD8;
        D_801CDE30->unkC6 = D_801CDE30->unkDA;
        D_801CDE30->unkCA = D_801CDE30->unkDC;
        D_801CDE30->unkBA = D_801CDE30->unkE0;
        D_801CDE30->unkBE = D_801CDE30->unkDE;
        break;
    }
    D_801CDE30->unkD2 = arg0->unk3A;
    D_801CDE30->unkD4 = arg0->unk3C;
    D_801CDE30->unkD6 = arg0->unk3E;
    D_801CDE30->unkCE = arg0->unk24;
    D_801CDE30->unkC4 = arg0->unk2C;
    D_801CDE30->unkC8 = arg0->unk30;
    D_801CDE30->unkCC = arg0->unk34;
    D_801CDE30->unkB4 = arg0->unk40;
    D_801CDE30->unkB6 = arg0->unk42;
    D_801CDE30->unkB8 = arg0->unk44;
    D_801CDE30->unkBC = arg0->unk38;
    D_801CDE30->unkC0 = arg0->unk28;
    D_801CDE30->unkC6 = (D_801CDE30->unkC6 + D_801CDE30->unkE8) & 0xFFF;
    D_801CDE30->unkC8 = (D_801CDE30->unkC8 + D_801CDE30->unkE8) & 0xFFF;
    switch (D_801CDE30->unkCE) {
    case 0:
        D_801CDE30->unk64 = D_801CDE30->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801CDE30->unk64.vx += out.vx;
        D_801CDE30->unk64.vy += out.vy;
        D_801CDE30->unk64.vz += out.vz;
        D_801CDE30->unk6C = D_801CDE30->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801CDE30->unk6C.vx += out.vx;
        D_801CDE30->unk6C.vy += out.vy;
        D_801CDE30->unk6C.vz += out.vz;
        break;
    case 1:
        D_801CDE30->unk74 = D_801CDE30->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801CDE30->unk74.vx += out.vx;
        D_801CDE30->unk74.vy += out.vy;
        D_801CDE30->unk74.vz += out.vz;
        D_801CDE30->unk7C = D_801CDE30->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801CDE30->unk7C.vx += out.vx;
        D_801CDE30->unk7C.vy += out.vy;
        D_801CDE30->unk7C.vz += out.vz;
        break;
    }
    func_8019F3A4();
}

void func_8019FCAC(D_801CDE30_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_8019FCAC_VALUE_7FFE) {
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

static s32 func_8019FD48(D_801CDE30_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_8019FD48_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_8019FD48_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801CDE30->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_8019FE40(D_801CDE30_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_8019FD48(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_8019FCAC(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_8019FED0(func_8019FED0_arg0 *arg0) {
    D_801CDE30->unkE6 = 0;
    D_801CDE30->unk0[0].unk0 = arg0->unk0;
    D_801CDE30->unk0[1].unk0 = arg0->unk4;
    D_801CDE30->unk0[2].unk0 = arg0->unk8;
    D_801CDE30->unk0[3].unk0 = arg0->unkC;
    func_8019FCAC(&D_801CDE30->unk0[0], &D_801CDE30->unk5C.vy);
    func_8019FCAC(&D_801CDE30->unk0[1], &D_801CDE30->unkDE);
    func_8019FCAC(&D_801CDE30->unk0[2], &D_801CDE30->unkD8);
    func_8019FCAC(&D_801CDE30->unk0[3], &D_801CDE30->unkDA);
}

void func_8019FF70(void) {
    func_8019FE40(&D_801CDE30->unk0[0], &D_801CDE30->unk5C.vy);
    func_8019FE40(&D_801CDE30->unk0[1], &D_801CDE30->unkDE);
    func_8019FE40(&D_801CDE30->unk0[2], &D_801CDE30->unkD8);
    func_8019FE40(&D_801CDE30->unk0[3], &D_801CDE30->unkDA);
    D_801CDE30->unkE6++;
    func_8019F174();
}

static void func_8019FFF8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A0054(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A009C(EffectEntity *entity) {
}

s32 func_801A00A4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019FFF8, func_801A0054, func_801A009C };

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

void func_801A0144(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801A02B8(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A0144(slot, arg0, arg1);
        }
    }
}

void func_801A033C(s16 arg0, s16 arg1) {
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
            func_801A0144(slot, arg0, arg1);
        }
    }
}

void func_801A03D4(s16 arg0, s16 arg1) {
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
            func_801A0144(slot, arg0, arg1);
        }
    }
}

void func_801A046C(func_801A046C_arg0 *arg0, s16 arg1) {
    func_801A0144(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801A049C(func_801A049C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

void func_801A0524(func_801A0524_arg0 *arg0, func_801A0524_arg1 *arg1, u16 arg2) {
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

void func_801A05E4(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801A0618(EffectEntity *entity) {
    func_801A0524_arg0 *task = (func_801A0524_arg0 *)entity;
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

s32 func_801A06B4(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

u32 *func_801A0714(EffectEntity *arg0, func_800BB368_out *arg1, u32 *arg2) {
    // This task keeps a BattleEffectSlot at 0x30, where other scripts keep separate EffectEntity fields.
    func_801A0524_arg0 *task = (func_801A0524_arg0 *)arg0;
    BattleEffectSlot *slot = &task->parts.unk30;
    struct EffectAttachment *attachment;
    func_801A0714_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801A0714_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &task->parts.unk114);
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
    // func_800BB1B4 and func_800BC060 take and return the packet pointer as an s32.
    arg2 = (u32 *)func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, (s32)arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (task->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * task->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * task->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * task->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * task->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = (u32 *)func_800BC060(slot, D_800FA5E8->unk4064, 16, (s32)arg2);
    }
    func_800B36B8(sizeof(func_801A0714_scratch));
    return arg2;
}

static void func_801A09B8(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801A09D0(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801A09D0_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801A09D0_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801A0AE0(EffectEntity *entity) {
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
    func_801A09D0(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_CADC", func_801A0AE0);
#endif

static void func_801A0BC0(EffectEntity *arg0, void *arg1, func_801A0524_arg1 *arg2, u16 arg3) {
    func_801A0524(effectSpawnTask(&D_801D3A00, arg1, sizeof(func_801A0524_arg0), arg0), arg2, arg3);
}

void func_801A0C18(EffectEntity *arg0) {
    effectZeroWords(D_801A44D0, sizeof(D_801A44D0_Struct));
    D_801A44D0->unk0.vx = 0;
    D_801A44D0->unk0.vy = 0;
    D_801A44D0->unk0.vz = 0x800;
    func_80191934(&D_801A44D0->unk8);
    if (D_801A44D0->unk8.vx <= 0) {
        D_801A44D0->unk8.vx = 0;
    }
}

void func_801A0C80(EffectEntity *entity) {
    func_8019F8C0();
    func_8019F8F0(&D_801CDE34, &D_801A44D0->unk0, 0);
    entity->pc++;
}

static void func_801A0CD0(EffectEntity *entity) {
    if (func_8019F3A4() == 1) {
        entity->pc++;
    }
}

void func_801A0D14(EffectEntity *entity) {
    if (func_80190370(2) != 0) {
        func_8019F8F0(&D_801CDE7C, &D_801A44D0->unk0, 0);
        entity->pc++;
    }
}

void func_801A0D6C(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190370(4) != 0) {
        func_8019F8F0(&D_801CDEC4, &D_801A44D0->unk0, 0);
        entity->pc++;
    }
}

void func_801A0DC8(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190370(5) != 0) {
        func_8019F8F0(&D_801CDF0C, &D_801A44D0->unk8, 0);
        entity->pc++;
    }
}

void func_801A0E28(EffectEntity *entity) {
    if (func_80190370(6) != 0) {
        func_8019F8F0(&D_801CDF54, &D_801A44D0->unk8, 0);
        entity->pc++;
    }
}

void func_801A0E84(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190370(8) != 0) {
        func_8019F8F0(&D_801CDF9C, &D_801A44D0->unk8, 0);
        entity->unk06C = 9;
        entity->pc++;
    }
}

void func_801A0EE8(EffectEntity *entity) {
    func_8019F3A4();
    entity->unk06C--;
    if (entity->unk06C <= 0) {
        entity->pc++;
    }
}

void func_801A0F3C(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190288(9) != 0) {
        entity->pc++;
    }
}

void func_801A0F84(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190370(9) != 0) {
        func_8019F8F0(&D_801CDFE4, &D_801A44D0->unk8, 0);
        func_800C4764(D_801A4938, 0, 0x80);
        entity->pc++;
    }
}

void func_801A0FF8(EffectEntity *entity) {
    if (func_8019F3A4() == 1) {
        func_8019F8F0(&D_801CE02C, &D_801A44D0->unk8, 0);
        entity->pc++;
    }
}

void func_801A1054(EffectEntity *entity) {
    func_8019F3A4();
    if (func_80190370(10) != 0) {
        entity->pc++;
    }
}

void func_801A109C(EffectEntity *entity) {
    func_8019F8E8();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A10DC(EffectEntity *entity) {
}

s32 func_801A10E4(EffectEntity *entity) {
    EffectHandler handlers[14] = {
        func_801A0C80, func_801A0CD0, func_801A0D14, func_801A0D6C, func_801A0DC8, func_801A0E28, func_801A0E84,
        func_801A0EE8, func_801A0F3C, func_801A0F84, func_801A0FF8, func_801A1054, func_801A109C, func_801A10DC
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

void func_801A11B0(EffectEntity *entity) {
    entity->unk04C = &D_801A4B40;
    entity->unk052 = 0x13;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pos = D_801A44D0->unk0;
    entity->pos.vx = entity->pos.vx; // The original loads this field here and never uses it.
    entity->pos.vy -= 0x300;
    entity->unk054 = -0x100;
    entity->unk06C = 4;
    entity->pos.vz -= 0x280;
    entity->pc++;
}

void func_801A1234(EffectEntity *entity) {
    entity->unk06C--;
    if (entity->unk06C <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801A1270(EffectEntity *entity) {
    effectStepCounter(entity);
    if (entity->unk050 >= 9) {
        entity->unk06C = 2;
        entity->pc++;
    }
}

static void func_801A12BC(EffectEntity *arg0) {
    effectStepCounter(arg0);
    if (arg0->unk050 >= 10) {
        arg0->unk050 = 8;
    }
    arg0->unk06C--;
    if (arg0->unk06C <= 0) {
        arg0->pc++;
    }
}

static void func_801A1328(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1370(EffectEntity *arg0) {
}

static s32 func_801A1378(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A11B0, func_801A1234, func_801A1270,
        func_801A12BC, func_801A1328, func_801A1370
    };

    handlers[arg0->pc](arg0);
    func_801949C0(arg0, 0x800);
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

static void func_801A143C(EffectEntity *entity) {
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

void func_801A1488(EffectEntity *entity) {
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

void func_801A14F0(EffectEntity *entity) {
}

s32 func_801A14F8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A143C, func_801A1488, func_801A14F0 };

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

void func_801A1598(EffectEntity *entity) {
    entity->pos.vx = 0x600;
    entity->pc++;
}

void func_801A15B0(EffectEntity *arg0) {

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

void func_801A160C(EffectEntity *entity) {
}

s32 func_801A1614(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1598, func_801A15B0, func_801A160C };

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

static void func_801A16B4(func_801A202C_arg0 *arg0, SVECTOR *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(func_801A202C_arg0));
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

void func_801A1754(EffectMesh *arg0, u32 *arg1, s32 arg2, func_801A202C_arg0 *arg3) {
    POLY_FT3 *ft3;
    func_801A1754_vertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    func_801A1754_work *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = arg0->parts;
    ft3 = *(POLY_FT3 **)arg3->unk4C;
    joints = arg0->skeleton->joints;
    vbuf = (func_801A1754_vertex *)arg3->unk44->unk004;
    count = *parts++;
    slot = arg3->unk48;
    s = func_800B3698(sizeof(func_801A1754_work));

    s->visible = slot->unk07C;
    s->triColour = slot->unk028.word & EFFECT_PRIM_RGB;
    s->quadColour = s->triColour | EFFECT_PRIM_CODE(0x2C);
    s->triColour |= EFFECT_PRIM_CODE(0x24);
    s->unk5C = arg3->unk58;
    s->unk5E = arg3->unk5A;
    s->unk5A = arg3->unk56 * s->unk5C / ONE;
    s->unk56 = arg3->unk54;
    s->unk60 = arg3->unk5C;
    gte_SetRotMatrix(&arg3->unk20);
    gte_SetTransMatrix(&arg3->unk20);
    for (part = 0; part < count; part++) {
        func_801A1754_vertex *vb = vbuf;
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

        if (!((s->visible >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            joint = &joints[*stream++].mtx;
            gte_SetLightMatrix(joint);
            gte_ldbkdir(joint->t[0], joint->t[1], joint->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->delta.vx = *stream++;
                s->delta.vy = *stream++;
                s->delta.vz = *stream++;
                gte_ldv0(&s->delta);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->delta);
                s->delta.vz -= s->delta.vz * s->unk5E / ONE;
                s->unk54 = (s->delta.vy * s->unk60) & 0xFFF;
                s->unk54 = (s->unk54 + s->unk56) & 0xFFF;
                s->unk58 = rcos(s->unk54) * s->unk5A / 0x8000;
                s->delta.vz += s->unk58;
                vb->pos = s->delta;
                vb++;
            }
        }
        // Project the vertices, walking the same stream again.
        stream = start;
        vb = vbuf;
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            stream++;
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->projected = vb->pos;
                stream += 3;
                gte_ldv0(&s->projected);
                gte_rtps();
                gte_stsxy(&vb->screen);
                gte_stsz(&vb->depth);
                vb++;
            }
        }
        // The face header begins on a word boundary after the vertex groups.
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->idx0 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->idx1 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->idx2 = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->screen;
            s->screen[0] = vb[s->idx0].screen;
            screen[1] = vb[s->idx1].screen;
            screen[2] = vb[s->idx2].screen;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->nclip);
            if (s->nclip > 0) {
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->x0 = s->screen[0];
                *(u32 *)&ft->x1 = screen[1];
                *(u32 *)&ft->x2 = screen[2];
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->triColour;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft, 1);
                }
                s->otz = (vb[s->idx0].depth + vb[s->idx1].depth +
                          vb[s->idx2].depth) / 3 >> arg2;
                addPrim(&arg1[s->otz], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->idx0 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->idx1 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->idx2 = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->screen;
            s->screen[0] = vb[s->idx0].screen;
            screen[1] = vb[s->idx1].screen;
            screen[2] = vb[s->idx2].screen;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->nclip);
            if (s->nclip > 0) {
                s->idx3 = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                screen[3] = vb[s->idx3].screen;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->x0 = s->screen[0];
                *(u32 *)&ft4->x1 = screen[1];
                *(u32 *)&ft4->x2 = screen[2];
                *(u32 *)&ft4->x3 = screen[3];
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->quadColour;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft4, 1);
                }
                s->otz = (vb[s->idx0].depth + vb[s->idx1].depth +
                          vb[s->idx2].depth + vb[s->idx3].depth) >> (arg2 + 2);
                addPrim(&arg1[s->otz], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    *(POLY_FT3 **)arg3->unk4C = ft3;
    func_800B36B8(sizeof(func_801A1754_work));
}

void func_801A202C(func_801A202C_arg0 *arg0) {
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
    func_801A1754(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801A1754(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

void func_801A2278(EffectEntity *entity) {
    ((func_801A25A0_task *)entity)->unkCC = 4;
    entity->pc++;
}

void func_801A2290(EffectEntity *entity) {
    func_801A202C_arg0 *draw = &((func_801A25A0_task *)entity)->unk6C;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    ((func_801A25A0_task *)entity)->unkCC--;
    if (((func_801A25A0_task *)entity)->unkCC <= 0) {
        func_801A16B4(draw, (SVECTOR *)D_801CE26C->unk100, &D_801D5030, &D_800EF2D0[entity->unk02D]);
        entity->flags |= 8;
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        draw->unk56 = slot->unk03C - slot->unk036;
        if (draw->unk56 <= 0x400) {
            draw->unk56 = 0x400;
        } else if (draw->unk56 >= 0x1000) {
            draw->unk56 = 0x1000;
        }
        draw->unk5C = slot->unk03C - slot->unk036;
        if (draw->unk5C <= 0x500) {
            draw->unk5C = 8;
        } else if (draw->unk5C <= 0x700) {
            draw->unk5C = 7;
        } else if (draw->unk5C <= 0x900) {
            draw->unk5C = 6;
        } else if (draw->unk5C <= 0xB00) {
            draw->unk5C = 5;
        } else if (draw->unk5C <= 0xD00) {
            draw->unk5C = 4;
        } else if (draw->unk5C <= 0xF00) {
            draw->unk5C = 3;
        } else {
            draw->unk5C = 2;
        }
        draw->unk5A = 0x1000;
        draw->unk58 = 0;
        slot->unkC = 0xC00;
        ((func_801A25A0_task *)entity)->unkCC = 45;
        entity->pc++;
    }
}

void func_801A241C(EffectEntity *entity) {
    func_801A25A0_task *task = (func_801A25A0_task *)entity;

    if (--task->unkCC <= 0) {
        entity->pc++;
    }
}

void func_801A2450(EffectEntity *entity) {
    func_801A202C_arg0 *draw = &((func_801A25A0_task *)entity)->unk6C;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    slot->unkC = (slot->unkC + 0x40) & 0xFFF;
    if ((s16)slot->unkC <= 0x800) {
        slot->unkC = 0;
        entity->pc++;
    }
    draw->unk58 += 0x200;
    if (draw->unk58 >= 0x1000) {
        draw->unk58 = 0x1000;
    }
}

void func_801A24DC(EffectEntity *entity) {
    func_801A202C_arg0 *draw = &((func_801A25A0_task *)entity)->unk6C;

    draw->unk58 -= 0x200;
    if (draw->unk58 <= 0) {
        draw->unk58 = 0;
        entity->pc++;
    }
    draw->unk5A = draw->unk58;
}

void func_801A251C(EffectEntity *entity) {
    func_801A25A0_task *task = (func_801A25A0_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    if (--task->unkCC <= 0) {
        entity->flags &= ~8;
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2598(EffectEntity *entity) {
}

s32 func_801A25A0(EffectEntity *entity) {
    EffectHandler handlers[7] = {
        func_801A2278, func_801A2290, func_801A241C, func_801A2450, func_801A24DC,
        func_801A251C, func_801A2598
    };
    func_801A202C_arg0 *draw;

    handlers[entity->pc](entity);
    if (entity->flags & 8) {
        draw = &((func_801A25A0_task *)entity)->unk6C;
        draw->unk54 = (draw->unk54 + 0x180) & 0xFFF;
        func_801A202C(draw);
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

void func_801A2690(EffectEntity *entity) {
    func_801A0524_arg0 *arg0 = (func_801A0524_arg0 *)entity;

    arg0->parts.unk30.pos = D_801A44D0->unk0;
    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = 0x1800;
    func_801A05E4(entity, 0);
    func_801A09B8(entity, D_801CE074, 0);
    entity->pc++;
}

void func_801A2720(EffectEntity *entity) {
    if (func_801A06B4(entity) == 1) {
        func_801A05E4(entity, 1);
        entity->pc++;
    }
}

void func_801A276C(EffectEntity *entity) {
    func_801A0618(entity);
    if (entity->unk136 >= 0) {
        func_801A05E4(entity, 2);
        effectSpawnTask(&D_801D30E0, func_801A1378, 0x70, entity);
        entity->pc++;
    }
}

void func_801A27D8(EffectEntity *entity) {
    if (func_801A06B4(entity) == 1 && func_80190350(1) != 0) {
        func_801A05E4(entity, 3);
        func_800C4764(D_801A468C, 0, 0x80);
        entity->pc++;
    }
}

void func_801A2848(EffectEntity *entity) {
    func_801A0618(entity);
    if (func_80190288(2) != 0) {
        entity->pc++;
    }
}

void func_801A2890(EffectEntity *entity) {
    func_801A0618(entity);
    if (entity->unk136 >= 50) {
        entity->pc++;
    }
}

void func_801A28DC(EffectEntity *entity) {
    func_801A0618(entity);
    if (func_80190288(4) != 0) {
        func_801A05E4(entity, 4);
        entity->pc++;
    }
}

void func_801A292C(EffectEntity *entity) {
    func_801A06B4(entity);
    if (entity->unk136 >= 16) {
        entity->pc++;
    }
}

void func_801A2978(EffectEntity *entity) {
    func_801A06B4(entity);
    if (func_80190288(5) != 0) {
        entity->pc++;
    }
}

void func_801A29C0(EffectEntity *entity) {
    func_801A06B4(entity);
    if (func_80190350(5) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A2A10(EffectEntity *entity) {
}

s32 func_801A2A18(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A2690, func_801A2720, func_801A276C, func_801A27D8, func_801A2848, func_801A2890,
        func_801A28DC, func_801A292C, func_801A2978, func_801A29C0, func_801A2A10
    };

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor = func_801A0714(entity, &D_801CF520, g_effectPrimCursor);
        func_801A0AE0(entity);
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

void func_801A2B28(func_801A0524_arg0 *arg0) {
    arg0->parts.unk13E = 0x2400;
    arg0->parts.unk13C = 0x1000;
    func_801A049C((func_801A049C_arg0 *)arg0);
}

void func_801A2B54(func_801A0524_arg0 *arg0) {
    if (arg0->parts.unk13E != 0x1000) {
        arg0->parts.unk13E -= 0x78;
        if (arg0->parts.unk13E <= 0x1400) {
            arg0->parts.unk13E = 0x1400;
        }
    }
    if (arg0->parts.unk13C != 0) {
        arg0->parts.unk13C -= 0x69;
        if (arg0->parts.unk13C <= 0x200) {
            arg0->parts.unk13C = 0x200;
        }
    }
    func_801A049C((func_801A049C_arg0 *)arg0);
}

void func_801A2BD0(func_801A0524_arg0 *arg0) {
    arg0->parts.unk13E = 0x1000;
    arg0->parts.unk13C = 0;
    func_801A049C((func_801A049C_arg0 *)arg0);
}

void func_801A2BF8(EffectEntity *entity) {
    func_801A0524_arg0 *task = (func_801A0524_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;

    slot->pos = D_801A44D0->unk8;
    slot->pos.vy = -0x5000;
    slot->unk030 = &task->parts.unk114;
    task->parts.unk114.vx = task->parts.unk114.vy = task->parts.unk114.vz = 0x2800;
    slot->facing = 0x800;
    func_801A05E4(entity, 0);
    task->parts.unk134 = 8;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801A2C9C(EffectEntity *entity) {
    func_801A0524_arg0 *task = (func_801A0524_arg0 *)entity;

    if (--task->parts.unk134 <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        func_801A2B28(task);
        task->parts.unk134 = 30;
        entity->pc++;
    }
}

void func_801A2D04(EffectEntity *entity) {
    if (--((func_801A0524_arg0 *)entity)->parts.unk134 <= 0) {
        entity->pc++;
    }
    func_801A2B54((func_801A0524_arg0 *)entity);
}

void func_801A2D50(EffectEntity *entity) {
    if (func_80190288(8) != 0) {
        ((func_801A0524_arg0 *)entity)->parts.unk134 = 0;
        ((func_801A0524_arg0 *)entity)->parts.unk126 = 0x200;
        entity->pc++;
    }
    func_801A2B54((func_801A0524_arg0 *)entity);
}

void func_801A2DA0(EffectEntity *entity) {
    if (++((func_801A0524_arg0 *)entity)->parts.unk134 == 4) {
        func_801A2BD0((func_801A0524_arg0 *)entity);
    }
    ((func_801A0524_arg0 *)entity)->parts.unk126 += 0x60;
    ((func_801A0524_arg0 *)entity)->parts.unk30.pos.vy += ((func_801A0524_arg0 *)entity)->parts.unk126;
    if (func_80190350(9) != 0) {
        ((func_801A0524_arg0 *)entity)->parts.unk134 = 0;
        ((func_801A0524_arg0 *)entity)->parts.unk30.pos.vy = D_801CE0C0[0];
        entity->pc++;
    }
    func_801A2B54((func_801A0524_arg0 *)entity);
}

void func_801A2E38(EffectEntity *entity) {
    func_801A0524_arg0 *task = (func_801A0524_arg0 *)entity;

    task->parts.unk134++;
    task->parts.unk30.pos.vy = D_801CE0C0[task->parts.unk134];
    if (task->parts.unk30.pos.vy == 0) {
        func_801A05E4(entity, 1);
        func_801A09B8(entity, D_801CE094, 0);
        entity->pc++;
    }
}

void func_801A2EB8(EffectEntity *entity) {
    if (func_801A06B4(entity) == 1) {
        func_801A05E4(entity, 2);
        ((func_801A0524_arg0 *)entity)->parts.unk134 = 10;
        entity->pc++;
    }
}

void func_801A2F08(EffectEntity *entity) {
    func_801A0618(entity);
    if (--((func_801A0524_arg0 *)entity)->parts.unk134 <= 0) {
        entity->pc++;
    }
}

void func_801A2F5C(EffectEntity *entity) {
    ((func_801A0524_arg0 *)entity)->parts.unk13A += 0x100;
    if (((func_801A0524_arg0 *)entity)->parts.unk13A >= 0x1000) {
        ((func_801A0524_arg0 *)entity)->parts.unk13A = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    ((func_801A0524_arg0 *)entity)->parts.unk13C = ((func_801A0524_arg0 *)entity)->parts.unk13A;
    func_801A046C((func_801A046C_arg0 *)entity, 1);
    func_801A049C((func_801A049C_arg0 *)entity);
}

void func_801A2FDC(EffectEntity *entity) {
}

s32 func_801A2FE4(EffectEntity *arg0) {
    EffectHandler handlers[10] = {
        func_801A2BF8, func_801A2C9C, func_801A2D04, func_801A2D50, func_801A2DA0,
        func_801A2E38, func_801A2EB8, func_801A2F08, func_801A2F5C, func_801A2FDC
    };

    handlers[arg0->pc](arg0);
    if (!(arg0->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor = func_801A0714(arg0, &D_801CF520, g_effectPrimCursor);
        func_801A0AE0(arg0);
    }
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

void func_801A30EC(EffectEntity *entity) {
    D_801A44D0->unk52 = startVibration(D_801D505C, 1, 0x80);
    effectStartChildScript(entity, func_801A00A4, D_801DE294, 18, 45, 2);
    func_8019DAC4(entity, func_8019DECC, &D_801E14FC, 0x4AC, 0, 0);
    effectSpawnTask(&D_801D30E0, func_801A10E4, 0x70, entity);
    func_800BB084(D_801DA074);
    entity->pc++;
}

static void func_801A31B8(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

static void func_801A31FC(EffectEntity *entity) {
    if (D_801CE26C->unk166 == 0) {
        func_8019E4C4(0);
        entity->pc++;
    } else if (entity->unk024 >= 27) {
        func_8019E4C4(1);
    }
}

void func_801A326C(EffectEntity *arg0) {
    if (arg0->unk024 >= 0x1C) {
        func_801A0524(effectSpawnTask(&D_801D3A00, func_801A2A18, 0x140, arg0), &D_801D518C, 1);
        arg0->pc++;
    }
}

static void func_801A32E0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

void func_801A3324(EffectEntity *entity) {
    if (D_801CE26C->unk166 == 0 && func_80190288(1) != 0) {
        entity->pc++;
    }
}

void func_801A337C(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->pc++;
    }
}

static void func_801A33C0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

void func_801A3404(EffectEntity *entity) {
    if (D_801CE26C->unk166 == 0) {
        entity->pc++;
    }
}

void func_801A3438(EffectEntity *entity) {
    if (func_80190288(3) != 0) {
        entity->pc++;
    }
}

void func_801A347C(EffectEntity *entity) {
    if (func_80190350(4) != 0) {
        entity->pc++;
    }
}

static void func_801A34C0(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

void func_801A3504(EffectEntity *entity) {
    if (D_801CE26C->unk166 == 0) {
        entity->pc++;
    }
}

void func_801A3538(EffectEntity *entity) {
    if (func_80190288(6) != 0) {
        entity->pc++;
    }
}

void func_801A357C(EffectEntity *entity) {
    if (func_80190350(6) != 0) {
        entity->unk040.vz = entity->unk024;
        func_800C4764(D_801A47F4, 0, 0x80);
        entity->pc++;
    }
}

static void func_801A35D8(EffectEntity *entity) {
    if (func_8019E6D0() == 1) {
        entity->pc++;
    }
}

void func_801A361C(EffectEntity *entity) {
    if (D_801CE26C->unk166 == 0) {
        entity->pc++;
    }
}

void func_801A3650(EffectEntity *entity) {
    if (func_80190288(7) != 0) {
        entity->pc++;
    }
}

void func_801A3694(EffectEntity *entity) {
    if (entity->unk024 - entity->unk040.vz >= 20) {
        entity->pc++;
    }
}

void func_801A36C8(EffectEntity *entity) {
    if (func_80190350(8) != 0) {
        entity->unk040.vz = 0x64;
        entity->pc++;
    }
}

void func_801A370C(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz < 19) {
        D_801A44D0->unk48 = 1;
        entity->pc++;
    }
}

void func_801A3754(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801A3788(EffectEntity *entity) {
    if (func_80190288(10) != 0) {
        stopVibration(D_801A44D0->unk52);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A37E8(EffectEntity *entity) {
}

s32 func_801A37F0(EffectEntity *entity) {
    EffectHandler handlers[24] = {
        func_801A30EC, func_801A31B8, func_801A31FC, func_801A326C, func_801A32E0, func_801A3324,
        func_801A337C, func_801A33C0, func_801A3404, func_801A3438, func_801A347C, func_801A34C0,
        func_801A3504, func_801A3538, func_801A357C, func_801A35D8, func_801A361C, func_801A3650,
        func_801A3694, func_801A36C8, func_801A370C, func_801A3754, func_801A3788, func_801A37E8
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

void func_801A38B4(EffectEntity *entity) {
}
