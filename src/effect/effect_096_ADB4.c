/**
 * @file effect_096_ADB4.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "effect/effect_096_ADB4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_096_9C10.h"
#include "effect/effect_096_1D88.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_096.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "snd_init.h"
#include "peripherals/vibration.h"
#include "effect/lib/func_801A199C.h"

void func_8019EE68(EffectEntity *entity);

void func_8019EE28(EffectEntity *entity);

void func_8019EDE4(EffectEntity *entity);

static void func_8019EDA0(EffectEntity *entity);

void func_8019ED44(EffectEntity *entity);

void func_8019ECEC(EffectEntity *entity);

void func_8019EC94(EffectEntity *entity);

void func_8019EC3C(EffectEntity *entity);

void func_8019EBE4(EffectEntity *entity);

void func_8019EB8C(EffectEntity *entity);

void func_8019EB34(EffectEntity *entity);

void func_8019EADC(EffectEntity *entity);

void func_8019EA84(EffectEntity *entity);

void func_8019E9D0(EffectEntity *entity);

void func_8019E97C(EffectEntity *arg0);

s32 func_8019E3CC(EffectEntity *entity);

void func_8019E2FC(EffectEntity *entity, s16 arg1);

void func_8019D6B8(void);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_8019DCA0_arg0;

void func_8019DA7C(D_801CA1EC_unk0 *arg0, s16 *arg1);

#define FUNC_8019DA7C_VALUE_7FFE 0x7FFE

void func_801A0490(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_8019E330(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_8019E6E8_record;

/**
 * The 0x51C-byte task that func_8019BD38 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[290];
} func_8019BD38_task;

static s32 func_8019B718(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_8019AF48(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

void func_8019DF14(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_8019E23C_arg1;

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
} func_8019E23C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_8019E42C_scratch;

s32 func_8019E42C(func_8019E23C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_8019E23C(func_8019E23C_arg0 *arg0, func_8019E23C_arg1 *arg1, u16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019B718_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019B718_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019B718_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019B718_colour *colour;
    func_8019B718_depth *depth;
    func_8019B718_anim *anim;
} func_8019B718_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B718_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019B718_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019B718_depthKey *depth;
    func_8019B718_animKey *anim;
} func_8019B718_table;

static s32 *func_8019B50C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019B4A4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B4A4_arg1;

static void func_8019B4A4(s32 arg0, func_8019B4A4_arg1 *arg1, s32 *arg2);

#define FUNC_8019B43C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019B43C_arg1;

static void func_8019B43C(s32 arg0, func_8019B43C_arg1 *arg1, s16 *arg2);

struct func_8019D6C0_arg0 {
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

extern func_8019D6C0_arg0 D_801D12E0;

extern func_8019D6C0_arg0 D_801D1328;

extern func_8019D6C0_arg0 D_801D1370;

extern func_8019D6C0_arg0 D_801D13B8;

extern func_8019D6C0_arg0 D_801D1400;

extern func_8019D6C0_arg0 D_801D1448;

extern func_8019D6C0_arg0 D_801D1490;

extern func_8019D6C0_arg0 D_801D14D8;

extern func_8019D6C0_arg0 D_801D1520;

extern func_8019D6C0_arg0 D_801D1568;

extern func_8019D6C0_arg0 D_801D1298;

extern func_8019D6C0_arg0 D_801D1250;

void func_8019D6C0(func_8019D6C0_arg0 *arg0, SVECTOR *arg1, s16 arg2);

s32 func_8019D174(void);

s32 func_8019C4CC(void);

static s32 func_801A01B8(EffectEntity *entity);

void func_801A01B0(EffectEntity *entity);

void func_801A0188(EffectEntity *entity);

void func_801A0148(EffectEntity *entity);

void func_801A006C(EffectEntity *entity);

void func_8019FFF4(EffectEntity *entity);

static void func_8019E930(EffectEntity *arg0);

void func_8019C520(void);

s32 func_8019FDD8(EffectEntity *entity);

void func_8019F59C(EffectEntity *entity);

void func_8019F538(EffectEntity *entity);

void func_8019F4F4(EffectEntity *entity);

void func_8019F4A4(EffectEntity *entity);

void func_8019F460(EffectEntity *entity);

void func_8019F3B8(EffectEntity *entity);

void func_8019F35C(EffectEntity *entity);

void func_8019F320(EffectEntity *entity);

void func_8019F278(EffectEntity *entity);

void func_8019F204(EffectEntity *entity);

void func_8019F1F0(EffectEntity *entity);

void func_8019F148(EffectEntity *entity);

static void func_8019F0EC(EffectEntity *entity);

void func_8019F0B0(EffectEntity *entity);

void func_8019F008(EffectEntity *entity);

void func_8019EF78(EffectEntity *entity);

static void func_8019EF2C(EffectEntity *entity);

void func_8019EA2C(EffectEntity *entity);

void func_8019DE6C(EffectEntity *entity);

void func_8019DE24(EffectEntity *entity);

static void func_8019DDC8(EffectEntity *entity);

void func_8019CC5C(EffectEntity *entity);

void func_8019CBB8(EffectEntity *entity);

void func_8019C9C8(EffectEntity *entity);

void func_8019C920(EffectEntity *entity);

void func_8019C87C(EffectEntity *entity);

void func_8019C644(EffectEntity *entity);

void func_8019C0E0(EffectEntity *entity);

s32 func_8019BDB0(func_801A745C_arg0 *arg0);

#define FUNC_8019DB18_END 0x7FFF

static s32 func_8019DB18(D_801CA1EC_unk0 *arg0, s16 *arg1);

s32 func_8019DC10(D_801CA1EC_unk0 *arg0, s16 *arg1);

void func_8019CF44(void);

#define EFFECT_TINT_STEP 0x100

extern D_801D1774_Struct D_801D1608;

extern D_801D1778_Struct D_801CA18C[];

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

typedef struct {
    /** 0x00 */ u8 pad00[0x3C];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x54 - 0x48];
    /** 0x54 */ s32 unk54;
    /** 0x58 */ s32 unk58;
} func_8019C130_offsets;

typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ union {
        func_8019C130_offsets *offsets;
        s32 *words;
    } unk74;
} func_8019C130_task;

extern u8 D_801A0890[];

extern u8 D_801A0924[];

extern func_8019E23C_arg1 D_801CA1F0;

extern EffectEntityUnk110 D_801D15B0[];

extern EffectEntityUnk110 D_801D15C0[];

extern func_800BB368_out D_801D23D8;

extern u8 D_801D5764[];

extern u8 D_801D58A4[];

extern u8 D_801DA410[];

extern EffectPoseModel D_801DD7E4;

void func_8019ADB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019AE44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_8019AF48(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_8019AF48_arg2 *req = (func_8019AF48_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;
    s32 head;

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
        func_8019AE44((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk04 = (s32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_8019ADB4((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    // The match needs pos read a second time.
    pos.vx = pos.vx;
    pos.vy = pos.vy;
    pos.vz = pos.vz;
    gte_SetRotMatrix(&req->unk0);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(m.t);
    MulMatrix2(&req->unk0, &m);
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
        prim->flags = 0x2000;
    } else {
        prim->flags = 0x2030;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    // The match needs the call result held in a temporary.
    head = func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    g_effectPrimCursor = (void *)head;
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_8019B2BC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019B43C(s32 arg0, func_8019B43C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B43C_END) {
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

static void func_8019B4A4(s32 arg0, func_8019B4A4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B4A4_END) {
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

static s32 *func_8019B50C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801D15EC != 0) {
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
        func_8019B4A4(arg4, (func_8019B4A4_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019B4A4(arg4, (func_8019B4A4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019B4A4(arg4, (func_8019B4A4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019B718(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019B718_table depthTab;
    func_8019B718_table animTab;
    u8 *entry;
    func_8019B718_slot slot;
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
        slot.word = func_8019B50C(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019B50C(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019B50C(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801D15EC != 0) {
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
            func_8019B43C(arg0[1], (func_8019B43C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019B43C(arg0[1], (func_8019B43C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019B43C(arg0[1], (func_8019B43C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801D15EC == 0) {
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
                if (depthKey == FUNC_8019B43C_END) {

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
            if (D_801D15EC == 0) {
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
                if (animKey == FUNC_8019B43C_END) {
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
    if (D_801D15EC == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_8019BD38(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_8019BD38_task *task;

    task = effectSpawnTask(&D_801D5648, arg1, sizeof(func_8019BD38_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_8019BDB0(func_801A745C_arg0 *arg0) {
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
    req.unk48 = (SVECTOR *)&D_801D15E8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    return func_8019B718(arg0->unk94, func_8019AF48, (EffectDrawRequest *)&req);
}

void func_8019BED4(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = (SVECTOR *)&D_801D15E8;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    func_8019B718(arg0->unk94, func_8019AF48, (EffectDrawRequest *)&req);
}

void func_8019BFF4(EffectEntity *entity) {
    func_8019BD38_task *task = (func_8019BD38_task *)entity;
    func_8019AF48_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = (SVECTOR *)&D_801D15E8;
    func_8019B718(task->unk94, func_8019AF48, (EffectDrawRequest *)&req);
}

void func_8019C058(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019B2BC(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A088C->unk0;
    model->unk1C.vy = 0;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    func_8019BDB0(model);
    model->unk29++;
}

void func_8019C0E0(EffectEntity *entity) {
    if (func_8019BDB0((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019C128(EffectEntity *entity) {
}

s32 func_8019C130(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C058, func_8019C0E0, func_8019C128 };
    func_8019C130_task *task = (func_8019C130_task *)entity;

    handlers[entity->pc](entity);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk3C / 4, 2);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk40 / 4, 2);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk44 / 4, 2);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk54 / 4, 2);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk58 / 4, 2);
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

static void func_8019C2C0(s32 arg0) {
    if (arg0 == 0) {
        if (D_801D15E8 == 1) {
            D_801D15E8 = 0;
            D_801D15EC = 0;
            func_800C5338(0);
        }
    } else if (D_801D15E8 == 0) {
        D_801D15E8 = 1;
        D_801D15EC = 1;
        func_800C5338(1);
    }
}

void func_8019C32C(s32 arg0) {
    if (arg0 == 0) {
        if (D_801D15E8 == 1) {
            D_801D15E8 = 0;
            D_801D15EC = 0;
        }
    } else if (D_801D15E8 == 0) {
        D_801D15E8 = 1;
        D_801D15EC = 1;
    }
}

void func_8019C374(s32 arg0) {
    func_800BB084(D_801D1778->unkC);
    D_801D1774->unk164 = 0;
}

void func_8019C3A8(s32 arg0) {
    D_801D1774->unk100 += D_801D1778->unk8;
    D_801D1774->unk164 = 0;
}

void func_8019C3D0(s32 arg0) {
    func_800C49A8(D_801D1778->unkC, &D_801D1774->unk16A);
    D_801D1774->unk164 = 0;
}

void func_8019C418(s32 arg0) {
    D_801D1774->unk100 += D_801D1778->unk8;
    D_801D1774->unk16A = 1;
    D_801D1774->unk164 = 0;
}

void func_8019C44C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C45C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C46C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C47C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C48C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C49C(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C4AC(s32 arg0) {
    D_801D1774->unk164 = 0;
}

void func_8019C4BC(s32 arg0) {
    D_801D1774->unk164 = 0;
}

s32 func_8019C4CC(void) {
    if (D_801D1774->unk166 != 0) {
        return 0;
    }
    if (D_801D1778->unk0 != 0) {
        return 0;
    }
    D_801D1774->unk166 = 1;
    D_801D1778++;
    return 1;
}

void func_8019C520(void) {
    D_801D1778 = D_801CA18C;
    D_801D1774 = &D_801D1608;
    effectZeroWords(D_801D1774, sizeof(D_801D1774_Struct));
    D_801D1774->unk100 = D_801D15F8;
    D_801D15F8 += 0xA000;
    D_801D1774->unk114[0] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk114[1] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk114[2] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk114[3] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk104[0] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk104[1] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk104[2] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk104[3] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[0] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[1] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[2] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[3] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[4] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[5] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[6] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk124[7] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[0] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[1] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[2] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[3] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[4] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[5] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[6] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk144[7] = PSX_RAM(u8, 0x801E0000);
    D_801D1774->unk164 = 0;
    D_801D1774->unk166 = 0;
}

static void func_8019C5F0(void) {
    D_801D1774->unk0[D_801D1774->unk168] = D_801D1778->unkC;
    D_801D1774->unk80[D_801D1774->unk168] = D_801D1778->unkC + D_801D1778->unk8;
    D_801D1774->unk168++;
}

void func_8019C644(EffectEntity *entity) {
    switch (D_801D1778->unk0) {
    case 0:
        D_801D1774->unk166 = 0;
        break;
    case 1:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk100;
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C374);
        entity->pc++;
        break;
    case 2:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk104[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C44C);
        func_8019C5F0();
        entity->pc++;
        break;
    case 3:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk124[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C46C);
        func_8019C5F0();
        entity->pc++;
        break;
    case 4:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk144[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C48C);
        func_8019C5F0();
        entity->pc++;
        break;
    case 5:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk114[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C4AC);
        func_8019C5F0();
        entity->pc++;
        break;
    case 6:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk100;
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C3D0);
        entity->pc++;
        break;
    case 0xFF:
        D_801D1774->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019C87C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D1778->unk0 == 6) {
        if (D_801D1774->unk164 == 0 && D_801D1774->unk16A != 0) {
            D_801D1774->unk16A = 0;
            D_801D1778++;
            entity->pc--;
        }
    } else if (D_801D1774->unk164 == 0) {
        D_801D1778++;
        entity->pc--;
    }
}

void func_8019C920(EffectEntity *entity) {
}

static s32 func_8019C928(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C644, func_8019C87C, func_8019C920 };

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

void func_8019C9C8(EffectEntity *entity) {
    switch (D_801D1778->unk0) {
    case 0:
        D_801D1774->unk166 = 1;
        D_801D1778++;
        break;
    case 1:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk100;
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C3A8);
        entity->pc++;
        break;
    case 2:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk104[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C45C);
        entity->pc++;
        break;
    case 3:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk124[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C47C);
        entity->pc++;
        break;
    case 4:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk144[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C49C);
        entity->pc++;
        break;
    case 5:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk114[D_801D1778->unk4];
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C4BC);
        entity->pc++;
        break;
    case 6:
        D_801D1774->unk164 = 1;
        D_801D1778->unkC = D_801D1774->unk100;
        func_8009B5C4(D_801D1778->unk2, D_801D1778->unkC, 0, func_8019C418);
        entity->pc++;
        break;
    case 0xFF:
        D_801D1774->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019CBB8(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801D1778->unk0 == 6) {
        if (D_801D1774->unk164 == 0 && D_801D1774->unk16A != 0) {
            D_801D1774->unk16A = 0;
            D_801D1778++;
            entity->pc--;
        }
    } else if (D_801D1774->unk164 == 0) {
        D_801D1778++;
        entity->pc--;
    }
}

void func_8019CC5C(EffectEntity *entity) {
}

static s32 func_8019CC64(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C9C8, func_8019CBB8, func_8019CC5C };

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

void func_8019CD04(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801D1774->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801D1774->unk0[i]);
        effectTextHex((u32)D_801D1774->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019CDB4(SVECTOR *arg0) {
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

void func_8019CF44(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CA1EC->unkDA);
    effectMatrixRotX(&mtx, D_801CA1EC->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801CA1EC->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801CA1EC->unkCE) {
    case 0:
        pos.vx = D_801CA1EC->unk5C.vx + moved.vx;
        pos.vy = D_801CA1EC->unk5C.vy + moved.vy;
        pos.vz = D_801CA1EC->unk5C.vz + moved.vz;
        D_801CA1EC->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801CA1EC->unk54.vx + moved.vx;
        pos.vy = D_801CA1EC->unk54.vy + moved.vy;
        pos.vz = D_801CA1EC->unk54.vz + moved.vz;
        D_801CA1EC->unk5C.vx = pos.vx + moved.vx;
        D_801CA1EC->unk5C.vy = pos.vy + moved.vy;
        D_801CA1EC->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801CA1EC->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801CA1EC->unkE0;
    D_800F02A0 = D_801CA1EC->unkDC;
}

s32 func_8019D174(void) {
    s32 result = 0;

    D_801CA1EC->unkE2 = D_801CA1EC->unkE2 + 1;
    if (D_801CA1EC->unk50 == NULL) {
        D_801CA1EC->unkD2 = D_801CA1EC->unkD2 + D_801CA1EC->unkD4;
        if (D_801CA1EC->unkD4 > 0) {
            if (D_801CA1EC->unkD6 < D_801CA1EC->unkD2) {
                D_801CA1EC->unkD2 = D_801CA1EC->unkD6;
            }
        } else if (D_801CA1EC->unkD4 < 0) {
            if (D_801CA1EC->unkD2 < D_801CA1EC->unkD6) {
                D_801CA1EC->unkD2 = D_801CA1EC->unkD6;
            }
        }
        D_801CA1EC->unkD0 = D_801CA1EC->unkD0 + D_801CA1EC->unkD2;
    } else {
        D_801CA1EC->unkD0 = *D_801CA1EC->unk50;
        if (D_801CA1EC->unkD0 != 0x1000) {
            D_801CA1EC->unk50++;
        }
    }
    if (D_801CA1EC->unkD0 >= 0x1000) {
        D_801CA1EC->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801CA1EC->unkB4 == 0) {
        s16 a = D_801CA1EC->unkC2;
        s16 b = D_801CA1EC->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801CA1EC->unkD8 = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CA1EC->unkC2;
        s16 b = D_801CA1EC->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801CA1EC->unkD8 = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801CA1EC->unkB6) {
    case 0:
        {
            s16 a = D_801CA1EC->unkC6;
            s16 b = D_801CA1EC->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801CA1EC->unkDA = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801CA1EC->unkC6;
            s16 b = D_801CA1EC->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801CA1EC->unkDA = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801CA1EC->unkB8 == 0) {
        s16 a = D_801CA1EC->unkCA;
        s16 b = D_801CA1EC->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801CA1EC->unkDC = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CA1EC->unkCA;
        s16 b = D_801CA1EC->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801CA1EC->unkDC = (a + (b - a) * D_801CA1EC->unkD0 / 4096) & 0xFFF;
    }
    D_801CA1EC->unkE0 = D_801CA1EC->unkBA + (D_801CA1EC->unkBC - D_801CA1EC->unkBA) * D_801CA1EC->unkD0 / 4096;
    D_801CA1EC->unkDE = D_801CA1EC->unkBE + (D_801CA1EC->unkC0 - D_801CA1EC->unkBE) * D_801CA1EC->unkD0 / 4096;
    switch (D_801CA1EC->unkCE) {
    case 0:
        D_801CA1EC->unk5C.vx = D_801CA1EC->unk64.vx + (D_801CA1EC->unk6C.vx - D_801CA1EC->unk64.vx) * D_801CA1EC->unkD0 / 4096;
        D_801CA1EC->unk5C.vy = D_801CA1EC->unk64.vy + (D_801CA1EC->unk6C.vy - D_801CA1EC->unk64.vy) * D_801CA1EC->unkD0 / 4096;
        D_801CA1EC->unk5C.vz = D_801CA1EC->unk64.vz + (D_801CA1EC->unk6C.vz - D_801CA1EC->unk64.vz) * D_801CA1EC->unkD0 / 4096;
        break;
    case 1:
        D_801CA1EC->unk54.vx = D_801CA1EC->unk74.vx + (D_801CA1EC->unk7C.vx - D_801CA1EC->unk74.vx) * D_801CA1EC->unkD0 / 4096;
        D_801CA1EC->unk54.vy = D_801CA1EC->unk74.vy + (D_801CA1EC->unk7C.vy - D_801CA1EC->unk74.vy) * D_801CA1EC->unkD0 / 4096;
        D_801CA1EC->unk54.vz = D_801CA1EC->unk74.vz + (D_801CA1EC->unk7C.vz - D_801CA1EC->unk74.vz) * D_801CA1EC->unkD0 / 4096;
        break;
    }
    func_8019CF44();
    return result;
}

void func_8019D690(void) {
    effectZeroWords(D_801CA1EC, sizeof(D_801CA1EC_Struct));
}

void func_8019D6B8(void) {
}

void func_8019D6C0(func_8019D6C0_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CA1EC->unkE8);
    D_801CA1EC->unkAC = arg0;
    D_801CA1EC->unkE2 = 0;
    D_801CA1EC->unkD0 = 0;
    D_801CA1EC->unk50 = arg0->unk0;
    D_801CA1EC->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801CA1EC->unkC2 = arg0->unk2A;
        D_801CA1EC->unkC6 = arg0->unk2E;
        D_801CA1EC->unkCA = arg0->unk32;
        D_801CA1EC->unkBA = arg0->unk36;
        D_801CA1EC->unkBE = arg0->unk26;
        break;
    case 1:
        D_801CA1EC->unkC2 = D_801CA1EC->unkD8;
        D_801CA1EC->unkC6 = D_801CA1EC->unkDA;
        D_801CA1EC->unkCA = D_801CA1EC->unkDC;
        D_801CA1EC->unkBA = D_801CA1EC->unkE0;
        D_801CA1EC->unkBE = D_801CA1EC->unkDE;
        break;
    }
    D_801CA1EC->unkD2 = arg0->unk3A;
    D_801CA1EC->unkD4 = arg0->unk3C;
    D_801CA1EC->unkD6 = arg0->unk3E;
    D_801CA1EC->unkCE = arg0->unk24;
    D_801CA1EC->unkC4 = arg0->unk2C;
    D_801CA1EC->unkC8 = arg0->unk30;
    D_801CA1EC->unkCC = arg0->unk34;
    D_801CA1EC->unkB4 = arg0->unk40;
    D_801CA1EC->unkB6 = arg0->unk42;
    D_801CA1EC->unkB8 = arg0->unk44;
    D_801CA1EC->unkBC = arg0->unk38;
    D_801CA1EC->unkC0 = arg0->unk28;
    D_801CA1EC->unkC6 = (D_801CA1EC->unkC6 + D_801CA1EC->unkE8) & 0xFFF;
    D_801CA1EC->unkC8 = (D_801CA1EC->unkC8 + D_801CA1EC->unkE8) & 0xFFF;
    switch (D_801CA1EC->unkCE) {
    case 0:
        D_801CA1EC->unk64 = D_801CA1EC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801CA1EC->unk64.vx += out.vx;
        D_801CA1EC->unk64.vy += out.vy;
        D_801CA1EC->unk64.vz += out.vz;
        D_801CA1EC->unk6C = D_801CA1EC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801CA1EC->unk6C.vx += out.vx;
        D_801CA1EC->unk6C.vy += out.vy;
        D_801CA1EC->unk6C.vz += out.vz;
        break;
    case 1:
        D_801CA1EC->unk74 = D_801CA1EC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801CA1EC->unk74.vx += out.vx;
        D_801CA1EC->unk74.vy += out.vy;
        D_801CA1EC->unk74.vz += out.vz;
        D_801CA1EC->unk7C = D_801CA1EC->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801CA1EC->unk7C.vx += out.vx;
        D_801CA1EC->unk7C.vy += out.vy;
        D_801CA1EC->unk7C.vz += out.vz;
        break;
    }
    func_8019D174();
}

void func_8019DA7C(D_801CA1EC_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_8019DA7C_VALUE_7FFE) {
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

static s32 func_8019DB18(D_801CA1EC_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_8019DB18_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_8019DB18_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801CA1EC->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_8019DC10(D_801CA1EC_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_8019DB18(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_8019DA7C(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_8019DCA0(func_8019DCA0_arg0 *arg0) {
    D_801CA1EC->unkE6 = 0;
    D_801CA1EC->unk0[0].unk0 = arg0->unk0;
    D_801CA1EC->unk0[1].unk0 = arg0->unk4;
    D_801CA1EC->unk0[2].unk0 = arg0->unk8;
    D_801CA1EC->unk0[3].unk0 = arg0->unkC;
    func_8019DA7C(&D_801CA1EC->unk0[0], &D_801CA1EC->unk5C.vy);
    func_8019DA7C(&D_801CA1EC->unk0[1], &D_801CA1EC->unkDE);
    func_8019DA7C(&D_801CA1EC->unk0[2], &D_801CA1EC->unkD8);
    func_8019DA7C(&D_801CA1EC->unk0[3], &D_801CA1EC->unkDA);
}

void func_8019DD40(void) {
    func_8019DC10(&D_801CA1EC->unk0[0], &D_801CA1EC->unk5C.vy);
    func_8019DC10(&D_801CA1EC->unk0[1], &D_801CA1EC->unkDE);
    func_8019DC10(&D_801CA1EC->unk0[2], &D_801CA1EC->unkD8);
    func_8019DC10(&D_801CA1EC->unk0[3], &D_801CA1EC->unkDA);
    D_801CA1EC->unkE6++;
    func_8019CF44();
}

static void func_8019DDC8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_8019DE24(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019DE6C(EffectEntity *entity) {
}

static s32 func_8019DE74(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019DDC8, func_8019DE24, func_8019DE6C };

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

void func_8019DF14(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_8019E088(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_8019DF14(slot, arg0, arg1);
        }
    }
}

void func_8019E10C(s16 arg0, s16 arg1) {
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
            func_8019DF14(slot, arg0, arg1);
        }
    }
}

void func_8019E1A4(s16 arg0, s16 arg1) {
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
            func_8019DF14(slot, arg0, arg1);
        }
    }
}

static void func_8019E23C(func_8019E23C_arg0 *arg0, func_8019E23C_arg1 *arg1, u16 arg2) {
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

void func_8019E2FC(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_8019E330(EffectEntity *entity) {
    func_8019E23C_arg0 *task = (func_8019E23C_arg0 *)entity;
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

s32 func_8019E3CC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_8019E42C(func_8019E23C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_8019E42C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_8019E42C_scratch));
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
    func_800B36B8(sizeof(func_8019E42C_scratch));
    return arg2;
}


static void func_8019E6D0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_8019E6E8(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_8019E6E8_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_8019E6E8_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_8019E7F8(EffectEntity *entity) {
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
    func_8019E6E8(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E7F8);
#endif

static void func_8019E8D8(EffectEntity *arg0, void *arg1, func_8019E23C_arg1 *arg2, u16 arg3) {
    func_8019E23C(effectSpawnTask(&D_801D4BF8, arg1, sizeof(func_8019E23C_arg0), arg0), arg2, arg3);
}

static void func_8019E930(EffectEntity *arg0) {
    effectZeroWords(D_801A088C, sizeof(*D_801A088C));
    D_801A088C->unk0.vx = 0;
    D_801A088C->unk0.vy = -0x100;
    D_801A088C->unk0.vz = 0;
    func_80191D88(&D_801A088C->unk8);
}

void func_8019E97C(EffectEntity *arg0) {
    func_8019D690();
    func_8019D6C0(&D_801D1250, &D_801A088C->unk8, 0);
    arg0->pc++;
}

void func_8019E9D0(EffectEntity *entity) {
    func_8019D174();
    if (func_80190354(2) != 0) {
        func_8019D6C0(&D_801D1298, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EA2C(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D12E0, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EA84(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1328, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EADC(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1370, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EB34(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D13B8, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EB8C(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1400, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EBE4(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1448, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EC3C(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1490, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019EC94(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D14D8, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019ECEC(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1520, &D_801A088C->unk0, 0);
        entity->pc++;
    }
}

void func_8019ED44(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        func_8019D6C0(&D_801D1568, &D_801A088C->unk8, 0);
        entity->pc++;
    }
}

static void func_8019EDA0(EffectEntity *entity) {
    if (func_8019D174() == 1) {
        entity->pc++;
    }
}

void func_8019EDE4(EffectEntity *entity) {
    if (func_80190354(4) != 0) {
        entity->pc++;
    }
}

void func_8019EE28(EffectEntity *entity) {
    func_8019D6B8();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019EE68(EffectEntity *entity) {
}

static s32 func_8019EE70(EffectEntity *entity) {
    EffectHandler handlers[16] = {
        func_8019E97C, func_8019E9D0, func_8019EA2C, func_8019EA84,
        func_8019EADC, func_8019EB34, func_8019EB8C, func_8019EBE4,
        func_8019EC3C, func_8019EC94, func_8019ECEC, func_8019ED44,
        func_8019EDA0, func_8019EDE4, func_8019EE28, func_8019EE68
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

static void func_8019EF2C(EffectEntity *entity) {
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

void func_8019EF78(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        func_80190374();
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_8019F008(EffectEntity *entity) {
}

static s32 func_8019F010(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EF2C, func_8019EF78, func_8019F008 };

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

void func_8019F0B0(EffectEntity *entity) {
    func_801903A8();
    entity->pos.vx = 0x1000;
    entity->pc++;
}

static void func_8019F0EC(EffectEntity *entity) {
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

void func_8019F148(EffectEntity *entity) {
}

static s32 func_8019F150(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F0B0, func_8019F0EC, func_8019F148 };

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

void func_8019F1F0(EffectEntity *entity) {
    entity->pc++;
    entity->pos.vx = 0;
}

void func_8019F204(EffectEntity *entity) {
    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        func_801904A4();
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_8019E10C(entity->pos.vx, 3);
}

void func_8019F278(EffectEntity *entity) {
}

static s32 func_8019F280(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F1F0, func_8019F204, func_8019F278 };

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

void func_8019F320(EffectEntity *entity) {
    func_8019050C();
    entity->pos.vx = 0x1000;
    entity->pc++;
}

void func_8019F35C(EffectEntity *entity) {
    entity->pos.vx -= 0x100;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    func_8019E10C(entity->pos.vx, 3);
}

void func_8019F3B8(EffectEntity *entity) {
}

static s32 func_8019F3C0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F320, func_8019F35C, func_8019F3B8 };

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

void func_8019F460(EffectEntity *entity) {
    if (func_80190334(2) != 0) {
        entity->pos.vx = 0x7F;
        entity->pc++;
    }
}

void func_8019F4A4(EffectEntity *entity) {
    entity->pos.vx -= 8;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->pc++;
    }
    sndCmdC0(0, entity->pos.vx);
}

void func_8019F4F4(EffectEntity *entity) {
    if (func_80190334(4) != 0) {
        entity->pc++;
    }
}

void func_8019F538(EffectEntity *entity) {
    entity->pos.vx += 8;
    if (entity->pos.vx >= 0x7F) {
        entity->pos.vx = 0x7F;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    sndCmdC0(0, entity->pos.vx);
}

void func_8019F59C(EffectEntity *entity) {
}

static s32 func_8019F5A4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019F460, func_8019F4A4, func_8019F4F4,
                                  func_8019F538, func_8019F59C };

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

void func_8019F654(EffectEntity *entity) {
    func_8019E23C_arg0 *arg0 = (func_8019E23C_arg0 *)entity;

    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk30.pos = D_801A088C->unk0;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_8019E2FC(entity, 0);
    func_8019E6D0(entity, D_801D15B0, 1);
    func_800C4764(D_801A0924, 1, 0x80);
    entity->pc++;
}

void func_8019F6F8(EffectEntity *entity) {
    if (entity->unk024 == 20) {
        func_8019E6D0(entity, D_801D15C0, 0);
    }
    if (func_8019E3CC(entity) == 1) {
        func_8019E2FC(entity, 1);
        entity->pc++;
    }
}

void func_8019F764(EffectEntity *entity) {
    if (func_8019E3CC(entity) == 1) {
        func_8019E2FC(entity, 1);
        entity->pc++;
    }
}

void func_8019F7B0(EffectEntity *entity) {
    if (func_8019E3CC(entity) == 1) {
        func_8019E2FC(entity, 2);
        func_8019E6D0(entity, D_801D15D0, 0);
        entity->pc++;
    }
}

void func_8019F810(EffectEntity *entity) {
    func_8019E23C_arg0 *arg0 = (func_8019E23C_arg0 *)entity;

    func_8019E330(&arg0->entity);
    if (arg0->entity.unk136 >= 31) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_8019F864(EffectEntity *entity) {
}

s32 func_8019F86C(EffectEntity *entity) {
    EffectHandler handlers[6] = {
        func_8019F654, func_8019F6F8, func_8019F764, func_8019F7B0, func_8019F810, func_8019F864
    };

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor = (void *)func_8019E42C((func_8019E23C_arg0 *)entity, &D_801D23D8, (s32)g_effectPrimCursor);
        func_8019E7F8(entity);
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

void func_8019F960(EffectEntity *entity) {
    if (func_8019026C(1) != 0) {
        entity->pc++;
    }
}

void func_8019F9A4(EffectEntity *entity) {
    if (func_80190334(1) != 0) {
        func_800C4764(D_801A0890, 0, 0x80);
        effectSpawnTask(&D_801D49B8, func_8019EE70, 0x70, entity);
        effectSpawnTask(&D_801D49B8, func_8019F010, 0x70, entity);
        effectSpawnTask(&D_801D49B8, func_8019F5A4, 0x70, entity);
        D_801A088C->unk52 = startVibration(D_801D5764, 1, 0x80);
        entity->unk040.vz = 12;
        entity->pc++;
    }
}

void func_8019FA78(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        effectSpawnTask(&D_801D49B8, func_8019F280, 0x70, entity);
        entity->unk040.vz = entity->unk024;
        entity->pc++;
    }
}

static void func_8019FAE4(EffectEntity *entity) {
    if (func_8019C4CC() == 1) {
        entity->pc++;
    }
}

void func_8019FB28(EffectEntity *entity) {
    if (D_801D1774->unk166 == 0) {
        entity->pc++;
    }
}

void func_8019FB5C(EffectEntity *entity) {
    if (entity->unk024 - entity->unk040.vz >= 20) {
        entity->pc++;
    }
}

void func_8019FB90(EffectEntity *entity) {
    if (func_8019026C(2) != 0) {
        entity->pc++;
    }
}

void func_8019FBD4(EffectEntity *entity) {
    if (func_80190334(2) != 0) {
        entity->unk040.vz = 0x90;
        entity->pc++;
    }
}

void func_8019FC18(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_8019FC4C(EffectEntity *entity) {
    if (func_8019026C(3) != 0) {
        entity->pc++;
    }
}

void func_8019FC90(EffectEntity *entity) {
    if (func_80190334(3) != 0) {
        effectSpawnTask(&D_801D49B8, func_8019F150, 0x70, entity);
        effectSpawnTask(&D_801D49B8, func_8019F3C0, 0x70, entity);
        entity->unk040.vz = 30;
        entity->pc++;
    }
}

void func_8019FD14(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_8019FD48(EffectEntity *entity) {
    if (func_8019026C(4) != 0) {
        stopVibration(D_801A088C->unk52);
        D_801A088C->unk48 = 1;
        entity->pc++;
    }
}

static void func_8019FDB4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019FDD0(EffectEntity *entity) {
}

s32 func_8019FDD8(EffectEntity *entity) {
    EffectHandler handlers[15] = {
        func_8019F960, func_8019F9A4, func_8019FA78, func_8019FAE4, func_8019FB28,
        func_8019FB5C, func_8019FB90, func_8019FBD4, func_8019FC18, func_8019FC4C,
        func_8019FC90, func_8019FD14, func_8019FD48, func_8019FDB4, func_8019FDD0
    };
    DR_MODE *prim;

    func_801902B0(entity);
    handlers[entity->pc](entity);
    prim = g_effectPrimCursor;
    prim->tag = 2;
    prim->code[0] = _get_mode(0, 0, 0x20);
    prim->code[1] = 0;
    AddPrim(&D_800FA5E8->ot[4368], prim);
    prim++;
    g_effectPrimCursor = prim;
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

void func_8019FF00(EffectEntity *entity) {
}

void func_8019FF08(EffectEntity *entity) {
    switch (D_801A088C->unk40) {
    case 2:
        effectStartChildScript(entity, func_8019DE74, D_801D58A4, 0, 45, 2);
        func_8019BD38(entity, func_8019C130, &D_801DD7E4, 0x488, 0, 0);
        func_8019E23C(effectSpawnTask(&D_801D4BF8, func_8019F86C, sizeof(func_8019E23C_arg0), entity), &D_801CA1F0, 3);
        effectStartChildScript(entity, func_8019DE74, D_801DA410, 110, 45, 2);
        break;
    }
}

void func_8019FFF4(EffectEntity *entity) {
    func_8019E930(entity);
    func_8019C520();
    effectSpawnTask(&D_801D17E8, func_8019C928, 0x30, entity);
    effectSpawnTask(&D_801D1938, func_8019FDD8, 0x48, entity);
    entity->pc++;
}

void func_801A006C(EffectEntity *entity) {
    s32 i;

    if (D_801A088C->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A0148(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A088C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A0188(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A01B0(EffectEntity *entity) {
}

static s32 func_801A01B8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019FFF4, func_801A006C, func_801A0148,
                                  func_801A0188, func_801A01B0 };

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

static void func_801A0278(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A028C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A02A0(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D15F8;
        D_801D15F8 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D15F8;
        D_801D15F8 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A0314(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D23C8, func_801A01B8, 0x58, entity);
    entity->pc++;
}

static void func_801A036C(EffectEntity *entity) {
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

static void func_801A03CC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A03E0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A0408(EffectEntity *entity) {
    func_800B2FF8(D_801A0D64, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A044C(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A0474(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0490(EffectEntity *entity) {
}

s32 func_801A0498(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A0278, func_801A028C, func_801A02A0, func_801A0314, func_801A036C,
        func_801A03CC, func_801A03E0, func_801A0408, func_801A044C, func_801A0474,
        func_801A0490
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801D2170;
        D_801D216C = (s32)D_801D2178;
    } else {
        D_801D8F20 = D_801D2174;
        D_801D216C = (s32)D_801D217C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D23C8);
    entity->unk05E += func_800B2B68(&D_801D1938);
    entity->unk05E += func_800B2B68(&D_801D17E8);
    entity->unk05E += func_800B2B68(&D_801D4BF8);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D5648);
    entity->unk05E += func_800B2B68(&D_801D49B8);
    entity->unk05E += func_800B2B68(&D_801D4AA8);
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
