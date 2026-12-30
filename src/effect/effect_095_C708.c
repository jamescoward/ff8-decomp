/**
 * @file effect_095_C708.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "effect/effect_095_C708.h"
#include "effect/effect_095_4804.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_095_B568.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/tint.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_095.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "peripherals/vibration.h"

struct func_801A0178_arg0 {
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

extern func_801A0178_arg0 D_801C3580;

extern func_801A0178_arg0 D_801C35C8;

void func_801A0178(func_801A0178_arg0 *arg0, SVECTOR *arg1, s16 arg2);

s32 func_801A7F8C(EffectEntity *entity);

void func_801A1E7C(EffectEntity *entity);

static s32 func_8019F3E0(EffectEntity *entity);

void func_8019EF8C(void);

void func_8019ED98(s32 arg0);

void func_801A0170(void);

s32 func_801A06C8(D_801C3288_unk0 *arg0, s16 *arg1);

void func_8019F9FC(void);

extern SVECTOR D_801C3E10[];
extern SVECTOR D_801C3D10[];

void func_801A2FA4(EffectEntity *entity);
void func_801A3020(EffectEntity *entity);

static s32 func_801A05D0(D_801C3288_unk0 *arg0, s16 *arg1);

#define FUNC_801A05D0_END 0x7FFF

#define FUNC_801A0534_VALUE_7FFE 0x7FFE

void func_801A8AF0(EffectEntity *entity);

s32 func_801A187C(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

#define FUNC_801A4A14_FLAG_1 0x1

// unk30 to unk38 are three words here, where EffectEntity has two SVECTORs that other scripts use.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x00 */ u8 pad0[0x30];
        /** 0x30 */ s32 unk30;
        /** 0x34 */ s32 unk34;
        /** 0x38 */ s32 unk38;
        /** 0x3C */ u8 pad3C[0x48 - 0x3C];
        /** 0x48 */ s16 unk48;
        /** 0x4A */ u8 pad4A[0x60 - 0x4A];
        /** 0x60 */ u16 unk60;
    } parts;
} func_801A4A14_arg0;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801A1C34_record;

// The task keeps four positions and four velocities from 0x6C on, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
} func_801A2438_arg0; /* 0xAC */

// The task keeps vector arrays at 0x6C and 0xAC, where EffectEntity has separate fields.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x00 */ u8 pad0[0x6C];
        /** 0x6C */ SVECTOR unk6C[4];
        /** 0x8C */ u8 pad8C[0xAC - 0x8C];
        /** 0xAC */ SVECTOR unkAC[4];
        /** 0xCC */ s16 unkCC[4];
        /** 0xD4 */ s16 unkD4[4];
    } parts;
} func_801A3080_arg0;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_801A0758_arg0;

/**
 * The 0x534-byte task that func_8019D7E8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[296];
} func_8019DABC_arg0;

static s32 func_8019D1C8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_8019C80C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_8019D860(func_801A745C_arg0 *arg0);

void func_801A1460(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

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
} func_801A1788_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A1978_scratch;

s32 func_801A1978(func_801A1788_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_801A1788(func_801A1788_arg0 *arg0, func_801A1788_arg1 *arg1, u16 arg2);

EffectEntity *func_8019D7E8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                            s16 arg3, s16 arg4, s16 arg5);

s32 func_8019DC14(EffectEntity *entity);
s32 func_8019DDC8(EffectEntity *entity);
s32 func_8019E04C(EffectEntity *entity);
s32 func_801A7618(EffectEntity *entity);

#define FUNC_801A0C50_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A0C50_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A0C50_arg0;

#define FUNC_801A08C8_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A08C8_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A08C8_arg0;

static void func_8019ED2C(s32 arg0);

void func_801A0F84(EffectEntity *entity);

static void func_801A0F64(EffectEntity *entity);

void func_801A0F0C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019D1C8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019D1C8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019D1C8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019D1C8_colour *colour;
    func_8019D1C8_depth *depth;
    func_8019D1C8_anim *anim;
} func_8019D1C8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019D1C8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019D1C8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019D1C8_depthKey *depth;
    func_8019D1C8_animKey *anim;
} func_8019D1C8_table;

static s32 *func_8019CFBC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019CF54_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019CF54_arg1;

static void func_8019CF54(s32 arg0, func_8019CF54_arg1 *arg1, s32 *arg2);

#define FUNC_8019CEEC_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019CEEC_arg1;

static void func_8019CEEC(s32 arg0, func_8019CEEC_arg1 *arg1, s16 *arg2);

s32 func_8019FC2C(void);

s32 func_8019EF38(void);

static s32 func_801A881C(EffectEntity *entity);

void func_801A5408(EffectEntity *entity);

void func_801A5290(EffectEntity *entity);

void func_801A5264(EffectEntity *entity);

void func_801A5208(EffectEntity *entity);

void func_801A4960(EffectEntity *entity);

static void func_801A4A14(func_801A4A14_arg0 *arg0);
static void func_801A4D10(EffectEntity *entity);

void func_801A474C(EffectEntity *entity);

void func_801A4738(EffectEntity *entity);

void func_801A46F8(EffectEntity *entity);

void func_801A3C38(EffectEntity *entity);

void func_801A3B14(EffectEntity *entity);

static void func_801A3B00(EffectEntity *entity);

void func_801A3AC0(EffectEntity *entity);

void func_801A3A0C(EffectEntity *entity);

void func_801A3918(EffectEntity *entity);

static void func_801A3904(EffectEntity *entity);

void func_801A38B8(EffectEntity *entity);

void func_801A3644(EffectEntity *entity);

void func_801A35EC(EffectEntity *entity);

void func_801A3570(EffectEntity *entity);

void func_801A34BC(EffectEntity *entity);

void func_801A3384(EffectEntity *entity);

static void func_801A3370(EffectEntity *entity);

void func_801A3324(EffectEntity *entity);

void func_801A2EF0(EffectEntity *entity);

void func_801A2DC4(EffectEntity *entity);

static void func_801A2DB0(EffectEntity *entity);

void func_801A2D64(EffectEntity *entity);

void func_8019E40C(EffectEntity *entity);

void func_8019E398(EffectEntity *entity);

void func_8019E36C(EffectEntity *entity);

void func_8019E300(EffectEntity *entity);

void func_801A8814(EffectEntity *entity);

void func_801A87EC(EffectEntity *entity);

void func_801A87AC(EffectEntity *entity);

void func_801A86D0(EffectEntity *entity);

void func_801A8658(EffectEntity *entity);

void func_801A67A8(EffectEntity *arg0);

void func_801A66E0(EffectEntity *arg0);

void func_801A664C(EffectEntity *arg0);

void func_801A6504(EffectEntity *arg0);

void func_801A649C(EffectEntity *entity);

void func_801A63CC(EffectEntity *entity);

void func_8019EAE0(EffectEntity *arg0);

void func_8019EA88(EffectEntity *arg0);

void func_8019EA30(EffectEntity *arg0);

void func_8019E9F0(EffectEntity *arg0);

void func_8019E9C4(EffectEntity *entity);

void func_8019E968(EffectEntity *entity);

void func_8019E8B0(EffectEntity *entity);

void func_8019E83C(EffectEntity *entity);

void func_8019E79C(EffectEntity *entity);

void func_8019E770(EffectEntity *entity);

void func_8019E704(EffectEntity *entity);

void func_8019E64C(EffectEntity *entity);

void func_8019E5D8(EffectEntity *entity);

void func_8019E558(EffectEntity *entity);

void func_8019E52C(EffectEntity *entity);

void func_8019E4C0(EffectEntity *entity);

void func_8019E248(EffectEntity *entity);

void func_8019E200(EffectEntity *entity);

void func_8019E1A4(EffectEntity *entity);

void func_8019E178(EffectEntity *entity);

void func_8019E10C(EffectEntity *entity);

void func_801A0B84(EffectEntity *entity);

void func_801A08C8(EffectEntity *entity);

void func_801A0880(EffectEntity *entity);

void func_801A0534(D_801C3288_unk0 *arg0, s16 *arg1);

void func_801A0758(func_801A0758_arg0 *arg0);

void func_801A701C(EffectEntity *entity);

void func_801A6FC0(EffectEntity *entity);

void func_801A6F44(EffectEntity *entity);

void func_801A6E9C(EffectEntity *entity);

void func_801A6E24(EffectEntity *entity);

static void func_801A6DD4(EffectEntity *entity);

void func_801A4F28(EffectEntity *entity);

void func_801A4EAC(EffectEntity *entity);

void func_801A4E3C(EffectEntity *entity);

void func_801A4650(EffectEntity *entity);

void func_801A40D0(EffectEntity *entity);

void func_801A3DC0(EffectEntity *entity);

void func_801A43A4(EffectEntity *entity);

void func_801A4268(EffectEntity *entity);

void func_801A2764(EffectEntity *entity);

void func_801A25E4(EffectEntity *entity);

void func_801A232C(EffectEntity *entity);

void func_801A29E0(EffectEntity *entity);

static void func_801A25D0(EffectEntity *entity);

void func_801A13B8(EffectEntity *entity);

void func_801A134C(EffectEntity *entity);

void func_801A12E8(EffectEntity *entity);

void func_801A1240(EffectEntity *entity);

void func_801A11F8(EffectEntity *entity);

static void func_801A119C(EffectEntity *entity);

void func_801A10F4(EffectEntity *entity);

void func_801A10AC(EffectEntity *entity);

static void func_801A1050(EffectEntity *entity);

void func_8019F714(EffectEntity *entity);

void func_8019F670(EffectEntity *entity);

void func_8019F480(EffectEntity *entity);

void func_8019F3D8(EffectEntity *entity);

void func_8019F334(EffectEntity *entity);

void func_8019F0FC(EffectEntity *entity);

void func_8019EC84(EffectEntity *entity);

void func_8019EC3C(EffectEntity *entity);

void func_8019EBA0(EffectEntity *entity);

void func_801A0C50(EffectEntity *entity);

void func_8019C708(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019C80C);

static void func_8019CD6C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019CEEC(s32 arg0, func_8019CEEC_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019CEEC_END) {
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

static void func_8019CF54(s32 arg0, func_8019CF54_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019CF54_END) {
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

static s32 *func_8019CFBC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801C3724 != 0) {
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
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019D1C8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019D1C8_table depthTab;
    func_8019D1C8_table animTab;
    u8 *entry;
    func_8019D1C8_slot slot;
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
        slot.word = func_8019CFBC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019CFBC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019CFBC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801C3724 != 0) {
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
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801C3724 == 0) {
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
                if (depthKey == FUNC_8019CEEC_END) {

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
            if (D_801C3724 == 0) {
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
                if (animKey == FUNC_8019CEEC_END) {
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
    if (D_801C3724 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019D7E8);

s32 func_8019D860(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801C5D40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_8019D1C8(arg0->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

void func_8019D990(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801C5D40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_8019D1C8(arg0->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

void func_8019DABC(EffectEntity *entity) {
    func_8019DABC_arg0 *task = (func_8019DABC_arg0 *)entity;
    func_8019C80C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801C5D40;
    func_8019D1C8(task->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DB20);

static void func_8019DBB4(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019D860 only matches when its parameter already has the task's type.
        func_8019D860((func_801A745C_arg0 *)entity);
    }
}

void func_8019DC0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DC14);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DCD4);

static void func_8019DD68(EffectEntity *entity) {
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019D860 only matches when its parameter already has the task's type.
        func_8019D860((func_801A745C_arg0 *)entity);
    }
}

void func_8019DDC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DDC8);

void func_8019DE78(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0;
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    func_8019D860(task);
    task->unk29++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DEE0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DF4C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019DFDC);

void func_8019E044(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E04C);

void func_8019E10C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x800;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x3000;
    task->unk50.vy = 0x3000;
    task->unk50.vx = 0x3000;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E178(EffectEntity *entity) {
    if (entity->unk024 >= 24) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E1A4);

void func_8019E200(EffectEntity *entity) {
    if (func_8019D860((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E248(EffectEntity *entity) {
}

static s32 func_8019E250(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E10C, func_8019E178, func_8019E1A4,
                                  func_8019E200, func_8019E248 };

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

void func_8019E300(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x400;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x600;
    task->unk50.vy = 0x600;
    task->unk50.vx = 0x600;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E36C(EffectEntity *entity) {
    if (entity->unk024 >= 50) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E398);

void func_8019E40C(EffectEntity *entity) {
}

static s32 func_8019E414(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_8019E300, func_8019E36C, func_8019E398,
                                  func_8019E40C };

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

void func_8019E4C0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x400;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x600;
    task->unk50.vy = 0x600;
    task->unk50.vx = 0x600;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E52C(EffectEntity *entity) {
    if (entity->unk024 >= 80) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E558);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E5D8);

void func_8019E64C(EffectEntity *entity) {
}

static s32 func_8019E654(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E4C0, func_8019E52C, func_8019E558,
                                  func_8019E5D8, func_8019E64C };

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

void func_8019E704(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x800;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E770(EffectEntity *entity) {
    if (entity->unk024 >= 130) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E79C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E83C);

void func_8019E8B0(EffectEntity *entity) {
}

static s32 func_8019E8B8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E704, func_8019E770, func_8019E79C,
                                  func_8019E83C, func_8019E8B0 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E968);

void func_8019E9C4(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019E9F0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019EA30);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019EA88);

void func_8019EAE0(EffectEntity *arg0) {
}

static s32 func_8019EAE8(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_8019E968, func_8019E9C4, func_8019E9F0, func_8019EA30,
        func_8019EA88, func_8019EAE0
    };

    handlers[arg0->pc](arg0);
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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019EBA0);

void func_8019EC3C(EffectEntity *entity) {
    if (func_8019D860((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019EC84(EffectEntity *entity) {
}

static s32 func_8019EC8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EBA0, func_8019EC3C, func_8019EC84 };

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

static void func_8019ED2C(s32 arg0) {
    if (arg0 == 0) {
        if (D_801C3720 == 1) {
            D_801C3720 = 0;
            D_801C3724 = 0;
            func_800C5338(0);
        }
    } else if (D_801C3720 == 0) {
        D_801C3720 = 1;
        D_801C3724 = 1;
        func_800C5338(1);
    }
}

void func_8019ED98(s32 arg0) {
    if (arg0 == 0) {
        if (D_801C3720 == 1) {
            D_801C3720 = 0;
            D_801C3724 = 0;
        }
    } else if (D_801C3720 == 0) {
        D_801C3720 = 1;
        D_801C3724 = 1;
    }
}

void func_8019EDE0(s32 arg0) {
    func_800BB084(D_801C38B0->unkC);
    D_801C38AC->unk164 = 0;
}

void func_8019EE14(s32 arg0) {
    D_801C38AC->unk100 += D_801C38B0->unk8;
    D_801C38AC->unk164 = 0;
}

void func_8019EE3C(s32 arg0) {
    func_800C49A8(D_801C38B0->unkC, &D_801C38AC->unk16A);
    D_801C38AC->unk164 = 0;
}

void func_8019EE84(s32 arg0) {
    D_801C38AC->unk100 += D_801C38B0->unk8;
    D_801C38AC->unk16A = 1;
    D_801C38AC->unk164 = 0;
}

void func_8019EEB8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEC8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EED8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEE8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEF8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF08(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF18(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF28(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

s32 func_8019EF38(void) {
    if (D_801C38AC->unk166 != 0) {
        return 0;
    }
    if (D_801C38B0->unk0 != 0) {
        return 0;
    }
    D_801C38AC->unk166 = 1;
    D_801C38B0++;
    return 1;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_8019EF8C);

static void func_8019F0A8(void) {
    D_801C38AC->unk0[D_801C38AC->unk168] = D_801C38B0->unkC;
    D_801C38AC->unk80[D_801C38AC->unk168] = D_801C38B0->unkC + D_801C38B0->unk8;
    D_801C38AC->unk168++;
}

void func_8019F0FC(EffectEntity *entity) {
    switch (D_801C38B0->unk0) {
    case 0:
        D_801C38AC->unk166 = 0;
        break;
    case 1:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EDE0);
        entity->pc++;
        break;
    case 2:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk104.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEB8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 3:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk124.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EED8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 4:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk144.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEF8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 5:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk114.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF18);
        func_8019F0A8();
        entity->pc++;
        break;
    case 6:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE3C);
        entity->pc++;
        break;
    case 0xFF:
        D_801C38AC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019F334(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C38B0->unk0 == 6) {
        if (D_801C38AC->unk164 == 0 && D_801C38AC->unk16A != 0) {
            D_801C38AC->unk16A = 0;
            D_801C38B0++;
            entity->pc--;
        }
    } else if (D_801C38AC->unk164 == 0) {
        D_801C38B0++;
        entity->pc--;
    }
}

void func_8019F3D8(EffectEntity *entity) {
}

static s32 func_8019F3E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F0FC, func_8019F334, func_8019F3D8 };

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

void func_8019F480(EffectEntity *entity) {
    switch (D_801C38B0->unk0) {
    case 0:
        D_801C38AC->unk166 = 1;
        D_801C38B0++;
        break;
    case 1:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE14);
        entity->pc++;
        break;
    case 2:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk104.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEC8);
        entity->pc++;
        break;
    case 3:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk124.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEE8);
        entity->pc++;
        break;
    case 4:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk144.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF08);
        entity->pc++;
        break;
    case 5:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk114.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF28);
        entity->pc++;
        break;
    case 6:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE84);
        entity->pc++;
        break;
    case 0xFF:
        D_801C38AC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019F670(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C38B0->unk0 == 6) {
        if (D_801C38AC->unk164 == 0 && D_801C38AC->unk16A != 0) {
            D_801C38AC->unk16A = 0;
            D_801C38B0++;
            entity->pc--;
        }
    } else if (D_801C38AC->unk164 == 0) {
        D_801C38B0++;
        entity->pc--;
    }
}

void func_8019F714(EffectEntity *entity) {
}

static s32 func_8019F71C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F480, func_8019F670, func_8019F714 };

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

void func_8019F7BC(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801C38AC->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801C38AC->unk0[i]);
        effectTextHex((u32)D_801C38AC->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019F86C(SVECTOR *arg0) {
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

void func_8019F9FC(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801C3288->unkDA);
    effectMatrixRotX(&mtx, D_801C3288->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801C3288->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801C3288->unkCE) {
    case 0:
        pos.vx = D_801C3288->unk5C.vx + moved.vx;
        pos.vy = D_801C3288->unk5C.vy + moved.vy;
        pos.vz = D_801C3288->unk5C.vz + moved.vz;
        D_801C3288->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801C3288->unk54.vx + moved.vx;
        pos.vy = D_801C3288->unk54.vy + moved.vy;
        pos.vz = D_801C3288->unk54.vz + moved.vz;
        D_801C3288->unk5C.vx = pos.vx + moved.vx;
        D_801C3288->unk5C.vy = pos.vy + moved.vy;
        D_801C3288->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801C3288->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801C3288->unkE0;
    D_800F02A0 = D_801C3288->unkDC;
}

s32 func_8019FC2C(void) {
    s32 result = 0;

    D_801C3288->unkE2 = D_801C3288->unkE2 + 1;
    if (D_801C3288->unk50 == NULL) {
        D_801C3288->unkD2 = D_801C3288->unkD2 + D_801C3288->unkD4;
        if (D_801C3288->unkD4 > 0) {
            if (D_801C3288->unkD6 < D_801C3288->unkD2) {
                D_801C3288->unkD2 = D_801C3288->unkD6;
            }
        } else if (D_801C3288->unkD4 < 0) {
            if (D_801C3288->unkD2 < D_801C3288->unkD6) {
                D_801C3288->unkD2 = D_801C3288->unkD6;
            }
        }
        D_801C3288->unkD0 = D_801C3288->unkD0 + D_801C3288->unkD2;
    } else {
        D_801C3288->unkD0 = *D_801C3288->unk50;
        if (D_801C3288->unkD0 != 0x1000) {
            D_801C3288->unk50++;
        }
    }
    if (D_801C3288->unkD0 >= 0x1000) {
        D_801C3288->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801C3288->unkB4 == 0) {
        s16 a = D_801C3288->unkC2;
        s16 b = D_801C3288->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801C3288->unkD8 = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801C3288->unkC2;
        s16 b = D_801C3288->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801C3288->unkD8 = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801C3288->unkB6) {
    case 0:
        {
            s16 a = D_801C3288->unkC6;
            s16 b = D_801C3288->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801C3288->unkDA = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801C3288->unkC6;
            s16 b = D_801C3288->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801C3288->unkDA = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801C3288->unkB8 == 0) {
        s16 a = D_801C3288->unkCA;
        s16 b = D_801C3288->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801C3288->unkDC = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801C3288->unkCA;
        s16 b = D_801C3288->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801C3288->unkDC = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    }
    D_801C3288->unkE0 = D_801C3288->unkBA + (D_801C3288->unkBC - D_801C3288->unkBA) * D_801C3288->unkD0 / 4096;
    D_801C3288->unkDE = D_801C3288->unkBE + (D_801C3288->unkC0 - D_801C3288->unkBE) * D_801C3288->unkD0 / 4096;
    switch (D_801C3288->unkCE) {
    case 0:
        D_801C3288->unk5C.vx = D_801C3288->unk64.vx + (D_801C3288->unk6C.vx - D_801C3288->unk64.vx) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk5C.vy = D_801C3288->unk64.vy + (D_801C3288->unk6C.vy - D_801C3288->unk64.vy) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk5C.vz = D_801C3288->unk64.vz + (D_801C3288->unk6C.vz - D_801C3288->unk64.vz) * D_801C3288->unkD0 / 4096;
        break;
    case 1:
        D_801C3288->unk54.vx = D_801C3288->unk74.vx + (D_801C3288->unk7C.vx - D_801C3288->unk74.vx) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk54.vy = D_801C3288->unk74.vy + (D_801C3288->unk7C.vy - D_801C3288->unk74.vy) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk54.vz = D_801C3288->unk74.vz + (D_801C3288->unk7C.vz - D_801C3288->unk74.vz) * D_801C3288->unkD0 / 4096;
        break;
    }
    func_8019F9FC();
    return result;
}

void func_801A0148(void) {
    effectZeroWords(D_801C3288, sizeof(D_801C3288_Struct));
}

void func_801A0170(void) {
}

void func_801A0178(func_801A0178_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801C3288->unkE8);
    D_801C3288->unkAC = arg0;
    D_801C3288->unkE2 = 0;
    D_801C3288->unkD0 = 0;
    D_801C3288->unk50 = arg0->unk0;
    D_801C3288->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801C3288->unkC2 = arg0->unk2A;
        D_801C3288->unkC6 = arg0->unk2E;
        D_801C3288->unkCA = arg0->unk32;
        D_801C3288->unkBA = arg0->unk36;
        D_801C3288->unkBE = arg0->unk26;
        break;
    case 1:
        D_801C3288->unkC2 = D_801C3288->unkD8;
        D_801C3288->unkC6 = D_801C3288->unkDA;
        D_801C3288->unkCA = D_801C3288->unkDC;
        D_801C3288->unkBA = D_801C3288->unkE0;
        D_801C3288->unkBE = D_801C3288->unkDE;
        break;
    }
    D_801C3288->unkD2 = arg0->unk3A;
    D_801C3288->unkD4 = arg0->unk3C;
    D_801C3288->unkD6 = arg0->unk3E;
    D_801C3288->unkCE = arg0->unk24;
    D_801C3288->unkC4 = arg0->unk2C;
    D_801C3288->unkC8 = arg0->unk30;
    D_801C3288->unkCC = arg0->unk34;
    D_801C3288->unkB4 = arg0->unk40;
    D_801C3288->unkB6 = arg0->unk42;
    D_801C3288->unkB8 = arg0->unk44;
    D_801C3288->unkBC = arg0->unk38;
    D_801C3288->unkC0 = arg0->unk28;
    D_801C3288->unkC6 = (D_801C3288->unkC6 + D_801C3288->unkE8) & 0xFFF;
    D_801C3288->unkC8 = (D_801C3288->unkC8 + D_801C3288->unkE8) & 0xFFF;
    switch (D_801C3288->unkCE) {
    case 0:
        D_801C3288->unk64 = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801C3288->unk64.vx += out.vx;
        D_801C3288->unk64.vy += out.vy;
        D_801C3288->unk64.vz += out.vz;
        D_801C3288->unk6C = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801C3288->unk6C.vx += out.vx;
        D_801C3288->unk6C.vy += out.vy;
        D_801C3288->unk6C.vz += out.vz;
        break;
    case 1:
        D_801C3288->unk74 = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801C3288->unk74.vx += out.vx;
        D_801C3288->unk74.vy += out.vy;
        D_801C3288->unk74.vz += out.vz;
        D_801C3288->unk7C = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801C3288->unk7C.vx += out.vx;
        D_801C3288->unk7C.vy += out.vy;
        D_801C3288->unk7C.vz += out.vz;
        break;
    }
    func_8019FC2C();
}

void func_801A0534(D_801C3288_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_801A0534_VALUE_7FFE) {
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

static s32 func_801A05D0(D_801C3288_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_801A05D0_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_801A05D0_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801C3288->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_801A06C8(D_801C3288_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_801A05D0(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_801A0534(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_801A0758(func_801A0758_arg0 *arg0) {
    D_801C3288->unkE6 = 0;
    D_801C3288->unk0[0].unk0 = arg0->unk0;
    D_801C3288->unk0[1].unk0 = arg0->unk4;
    D_801C3288->unk0[2].unk0 = arg0->unk8;
    D_801C3288->unk0[3].unk0 = arg0->unkC;
    func_801A0534(&D_801C3288->unk0[0], &D_801C3288->unk5C.vy);
    func_801A0534(&D_801C3288->unk0[1], &D_801C3288->unkDE);
    func_801A0534(&D_801C3288->unk0[2], &D_801C3288->unkD8);
    func_801A0534(&D_801C3288->unk0[3], &D_801C3288->unkDA);
}

void func_801A07F8(void) {
    func_801A06C8(&D_801C3288->unk0[0], &D_801C3288->unk5C.vy);
    func_801A06C8(&D_801C3288->unk0[1], &D_801C3288->unkDE);
    func_801A06C8(&D_801C3288->unk0[2], &D_801C3288->unkD8);
    func_801A06C8(&D_801C3288->unk0[3], &D_801C3288->unkDA);
    D_801C3288->unkE6++;
    func_8019F9FC();
}

void func_801A0880(EffectEntity *entity) {
    if (D_801C3720 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A08C8(EffectEntity *entity) {
    func_801A08C8_arg0 *script = (func_801A08C8_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801C3720 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801C3720 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A08C8_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(0, 0);
        quad->xy1 = FUNC_801A08C8_XY(160, 0);
        quad->xy2 = FUNC_801A08C8_XY(0, 120);
        quad->xy3 = FUNC_801A08C8_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(160, 0);
        quad->xy1 = FUNC_801A08C8_XY(320, 0);
        quad->xy2 = FUNC_801A08C8_XY(160, 120);
        quad->xy3 = FUNC_801A08C8_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(0, 120);
        quad->xy1 = FUNC_801A08C8_XY(160, 120);
        quad->xy2 = FUNC_801A08C8_XY(0, 240);
        quad->xy3 = FUNC_801A08C8_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(160, 120);
        quad->xy1 = FUNC_801A08C8_XY(320, 120);
        quad->xy2 = FUNC_801A08C8_XY(160, 240);
        quad->xy3 = FUNC_801A08C8_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A0B84(EffectEntity *entity) {
}

s32 func_801A0B8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A0880, func_801A08C8, func_801A0B84 };

    handlers[entity->pc](entity);
    if (D_801C3720 == 0) {
        entity->unk038.vz++;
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

void func_801A0C50(EffectEntity *entity) {
    func_801A0C50_arg0 *script = (func_801A0C50_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801C3720 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801C3720 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A0C50_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(0, 0);
        quad->xy1 = FUNC_801A0C50_XY(160, 0);
        quad->xy2 = FUNC_801A0C50_XY(0, 120);
        quad->xy3 = FUNC_801A0C50_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(160, 0);
        quad->xy1 = FUNC_801A0C50_XY(320, 0);
        quad->xy2 = FUNC_801A0C50_XY(160, 120);
        quad->xy3 = FUNC_801A0C50_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(0, 120);
        quad->xy1 = FUNC_801A0C50_XY(160, 120);
        quad->xy2 = FUNC_801A0C50_XY(0, 240);
        quad->xy3 = FUNC_801A0C50_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(160, 120);
        quad->xy1 = FUNC_801A0C50_XY(320, 120);
        quad->xy2 = FUNC_801A0C50_XY(160, 240);
        quad->xy3 = FUNC_801A0C50_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A0F0C(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A0C50(entity);
        entity->pc++;
    }
}

static void func_801A0F64(EffectEntity *entity) {
    func_801A0C50(entity);
}

void func_801A0F84(EffectEntity *entity) {
}

s32 func_801A0F8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A0F0C, func_801A0F64, func_801A0F84 };

    handlers[entity->pc](entity);
    if (D_801C3720 == 0) {
        entity->unk038.vz++;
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

static void func_801A1050(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A10AC(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A10F4(EffectEntity *entity) {
}

static s32 func_801A10FC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1050, func_801A10AC, func_801A10F4 };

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

static void func_801A119C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A11F8(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1240(EffectEntity *entity) {
}

static s32 func_801A1248(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A119C, func_801A11F8, func_801A1240 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A12E8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A134C);

void func_801A13B8(EffectEntity *entity) {
}

static s32 func_801A13C0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A12E8, func_801A134C, func_801A13B8 };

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

void func_801A1460(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801A15D4(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1460(slot, arg0, arg1);
        }
    }
}

void func_801A1658(s16 arg0, s16 arg1) {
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
            func_801A1460(slot, arg0, arg1);
        }
    }
}

void func_801A16F0(s16 arg0, s16 arg1) {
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
            func_801A1460(slot, arg0, arg1);
        }
    }
}

static void func_801A1788(func_801A1788_arg0 *arg0, func_801A1788_arg1 *arg1, u16 arg2) {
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

void func_801A1848(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801A187C(EffectEntity *entity) {
    func_801A1788_arg0 *task = (func_801A1788_arg0 *)entity;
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

s32 func_801A1918(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801A1978(func_801A1788_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801A1978_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801A1978_scratch));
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
    func_800B36B8(sizeof(func_801A1978_scratch));
    return arg2;
}


static void func_801A1C1C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801A1C34(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801A1C34_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801A1C34_record *)(entry->unk30 + entry->unk30[arg1]);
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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A1D44);

static void func_801A1E24(EffectEntity *arg0, void *arg1, func_801A1788_arg1 *arg2, u16 arg3) {
    func_801A1788(effectSpawnTask(&D_801D0A00, arg1, sizeof(func_801A1788_arg0), arg0), arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A1E7C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A1ED4);

static void func_801A1EF4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1F3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A1F44);

static void func_801A2114(EffectEntity *entity) {
    entity->unk04C = &D_801A9B30;
    entity->unk056 = -0x10;
    entity->unk052 = 10;
    entity->pc++;
}

static void func_801A2140(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2188(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A2190);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A232C);

static void func_801A23E8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2430(EffectEntity *entity) {
}

s32 func_801A2438(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A232C, func_801A23E8, func_801A2430 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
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

static void func_801A25D0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A25E4);

void func_801A2764(EffectEntity *entity) {
}

static s32 func_801A276C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A25D0, func_801A25E4, func_801A2764 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A280C);

static void func_801A282C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2874(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A287C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A29E0);

void func_801A2A5C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A2AB4(EffectEntity *entity) {
}

s32 func_801A2ABC(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A29E0, func_801A2A5C, func_801A2AB4 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy - 0x80;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x2000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3D10[arg0->parts.unkCC[i]];
        next = &D_801C3D10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        sv.vx += arg0->parts.unkAC[i].vx;
        sv.vy += arg0->parts.unkAC[i].vy;
        sv.vz += arg0->parts.unkAC[i].vz;
        gte_ldv0(&sv);
        gte_rt();
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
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

void func_801A2D64(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x2000;
    entity->pc++;
}

static void func_801A2DB0(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A2DC4);

void func_801A2EF0(EffectEntity *entity) {
}

static s32 func_801A2EF8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A2D64, func_801A2DB0, func_801A2DC4,
                                  func_801A2EF0 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A2FA4);

void func_801A3020(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3078(EffectEntity *entity) {
}

s32 func_801A3080(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A2FA4, func_801A3020, func_801A3078 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x2000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3E10[arg0->parts.unkCC[i]];
        next = &D_801C3E10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        sv.vx += arg0->parts.unkAC[i].vx;
        sv.vy += arg0->parts.unkAC[i].vy;
        sv.vz += arg0->parts.unkAC[i].vz;
        gte_ldv0(&sv);
        gte_rt();
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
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

void func_801A3324(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x2000;
    entity->pc++;
}

static void func_801A3370(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3384);

void func_801A34BC(EffectEntity *entity) {
}

static s32 func_801A34C4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3324, func_801A3370, func_801A3384,
                                  func_801A34BC };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3570);

void func_801A35EC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3644(EffectEntity *entity) {
}

s32 func_801A364C(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A3570, func_801A35EC, func_801A3644 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x1000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3F10[arg0->parts.unkCC[i]];
        next = &D_801C3F10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        gte_ldv0(&sv);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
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

void func_801A38B8(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x1000;
    entity->pc++;
}

static void func_801A3904(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3918);

void func_801A3A0C(EffectEntity *entity) {
}

static s32 func_801A3A14(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A38B8, func_801A3904, func_801A3918,
                                  func_801A3A0C };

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

void func_801A3AC0(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pc++;
}

static void func_801A3B00(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3B14);

void func_801A3C38(EffectEntity *entity) {
}

static s32 func_801A3C40(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3AC0, func_801A3B00, func_801A3B14,
                                  func_801A3C38 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3CEC);

void func_801A3D5C(EffectEntity *entity) {
    if (func_80190350(3) != 0 || effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3DB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3DC0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3F58);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A3FD4);

void func_801A406C(EffectEntity *entity) {
    if (func_80190350(3) != 0 || effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A40C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A40D0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4268);

void func_801A43A4(EffectEntity *entity) {
    BattleEffectSlot *slot;
    func_801A2438_arg0 *task;
    s32 i;
    s32 value;
    u16 pos; // The match keeps this sum narrow so unk034 loads unsigned.

    if (entity->unk024 & 1) {
        slot = &D_800EF2D0[entity->unk02D];
        task = effectSpawnTask(&D_801CF130, func_801A3DC0, 0xE0, entity);
        // The match needs the rand call ahead of the position sum.
        for (i = 0; i < 4; i++) {
            value = rand();
            pos = slot->pos.vx + slot->unk034;
            value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
            if (value < 0) {
                value += 0xFFF;
            }
            task->unk6C[i].vx = pos + (value >> 12);
            task->unk6C[i].vy = -(rand() & 0x1FF);
            value = rand();
            pos = slot->pos.vz + slot->unk038;
            value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
            if (value < 0) {
                value += 0xFFF;
            }
            task->unk6C[i].vz = pos + (value >> 12);
            task->unk8C[i].vy = -(rand() & 0x3FF);
        }
    }
    slot = &D_800EF2D0[entity->unk02D];
    task = effectSpawnTask(&D_801CF130, func_801A40D0, 0xE0, entity);
    for (i = 0; i < 4; i++) {
        value = rand();
        pos = slot->pos.vx + slot->unk034;
        value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vx = pos + (value >> 12);
        task->unk6C[i].vy = -(rand() & 0x1FF);
        value = rand();
        pos = slot->pos.vz + slot->unk038;
        value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vz = pos + (value >> 12);
        task->unk8C[i].vx = (rand() & 0x7FF) - 0x400;
        task->unk8C[i].vz = (rand() & 0x7FF) - 0x400;
        task->unk8C[i].vy = -(rand() & 0x7FF) - 0x600;
    }
    entity->unk0DC--;
    if (func_80190350(3) != 0 || entity->unk0DC <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4650(EffectEntity *entity) {
}

static s32 func_801A4658(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4268, func_801A43A4, func_801A4650 };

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

void func_801A46F8(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4738);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A474C);

void func_801A4960(EffectEntity *entity) {
}

static s32 func_801A4968(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A46F8, func_801A4738, func_801A474C,
                                  func_801A4960 };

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

static void func_801A4A14(func_801A4A14_arg0 *arg0) {
    s32 temp; // the match needs the values negated through an s32
    s16 value;

    arg0->entity.unk04C = D_801C38AC->unk144.anim[0];
    arg0->entity.unk052 = -512;
    if (rand() & 1) {
        arg0->entity.pos.vx = rand() % 600 - 300;
        value = rand() % 30 + 120;
        arg0->entity.pos.vy = value;
        if (arg0->parts.unk60 & FUNC_801A4A14_FLAG_1) {
            temp = value;
            arg0->entity.pos.vy = -temp;
        }
    } else {
        value = rand() % 150 + 150;
        arg0->entity.pos.vx = value;
        if (arg0->parts.unk60 & FUNC_801A4A14_FLAG_1) {
            temp = value;
            arg0->entity.pos.vx = -temp;
        }
        arg0->entity.pos.vy = rand() % 240 - 120;
    }
    arg0->entity.pos.vz = D_801C3288->unkE0 * 2;
    arg0->entity.unk054 = rand() % 3 + 2;
    if (rand() & 1) {
        temp = arg0->entity.unk054;
        arg0->entity.unk054 = -temp;
    }
    arg0->parts.unk30 = arg0->parts.unk34 = arg0->parts.unk38 = rand() % 4095 + 1024;
    arg0->parts.unk48 = rand() & 0xFFF;
    arg0->entity.unk05E = (rand() & 0xF) + 16;
    arg0->entity.unk050 = 4096;
    arg0->entity.pc++;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4C7C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4CDC);

static void func_801A4D10(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4D58(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4D60);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4E3C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4EAC);

void func_801A4F28(EffectEntity *entity) {
}

static s32 func_801A4F30(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4E3C, func_801A4EAC, func_801A4F28 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A4FD0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A5044);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A50A4);

static void func_801A50D8(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5120(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A5128);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A5208);

void func_801A5264(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A5290);

void func_801A5408(EffectEntity *entity) {
}

static s32 func_801A5410(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A5208, func_801A5264, func_801A5290,
                                  func_801A5408 };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A54BC);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A580C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A5908);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A63CC);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A649C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6504);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A664C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A66E0);

void func_801A67A8(EffectEntity *arg0) {
}

static s32 func_801A67B0(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A63CC, func_801A649C, func_801A6504, func_801A664C,
        func_801A66E0, func_801A67A8
    };

    handlers[arg0->pc](arg0);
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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6868);

static void func_801A68D0(EffectEntity *entity) {
    if (func_8019FC2C() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6914);

void func_801A6970(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(3) != 0) {
        func_801A0178(&D_801C3580, &D_801A9128->unk0, 0);
        entity->pc++;
    }
}

void func_801A69CC(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(4) != 0) {
        func_801A0178(&D_801C35C8, &D_801A9128->unk0, 0);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6A28);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6A78);

void func_801A6AD4(EffectEntity *entity) {
    if (func_80190288(5) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6B18);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6B74);

void func_801A6BC8(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190288(6) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6C10);

void func_801A6C70(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(8) != 0) {
        entity->pc++;
    }
}

void func_801A6CB8(EffectEntity *entity) {
    func_801A0170();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A6CF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6D00);

static void func_801A6DD4(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6E24);

void func_801A6E9C(EffectEntity *entity) {
}

static s32 func_801A6EA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6DD4, func_801A6E24, func_801A6E9C };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6F44);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A6FC0);

void func_801A701C(EffectEntity *entity) {
}

static s32 func_801A7024(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6F44, func_801A6FC0, func_801A701C };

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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A70C4);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A71DC);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A72F8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7370);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A73C0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A743C);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A74E4);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7570);

void func_801A75C0(EffectEntity *entity) {
    func_801A187C(entity);
    if (func_80190350(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7610(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7618);

static void func_801A7714(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7758);

void func_801A77D8(EffectEntity *entity) {
    if (func_80190288(1) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A781C);

static void func_801A7870(EffectEntity *entity) {
    if (D_801C38AC->unk166 == 0) {
        func_8019ED98(0);
        entity->pc++;
    } else if (D_801A9128->unk46 >= 29) {
        func_8019ED98(1);
    }
}

static void func_801A78EC(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 30) {
        entity->pc++;
    }
}

void func_801A7924(EffectEntity *entity) {
    if (func_80190288(2) != 0) {
        entity->pc++;
    }
}

void func_801A7968(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->pc++;
    }
}

static void func_801A79AC(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A79F0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7A70);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7AEC);

void func_801A7B40(EffectEntity *entity) {
    if (func_80190350(3) != 0) {
        func_801904C0();
        entity->pc++;
    }
}

static void func_801A7B8C(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 46) {
        entity->pc++;
    }
}

void func_801A7BC4(EffectEntity *entity) {
    if (func_80190288(4) != 0) {
        entity->pc++;
    }
}

void func_801A7C08(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        func_80190528();
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7C54);

static void func_801A7CA8(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

static void func_801A7CEC(EffectEntity *entity) {
    if (D_801C38AC->unk166 == 0) {
        func_8019ED2C(0);
        entity->pc++;
    } else if (D_801A9128->unk46 >= 29) {
        func_8019ED2C(1);
    }
}

static void func_801A7D68(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 31) {
        entity->pc++;
    }
}

void func_801A7DA0(EffectEntity *entity) {
    if (func_80190288(7) != 0) {
        entity->pc++;
    }
}

void func_801A7DE4(EffectEntity *entity) {
    if (func_80190350(7) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7E28);

void func_801A7E68(EffectEntity *entity) {
    if (--entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801A7E9C(EffectEntity *entity) {
    if (func_80190288(8) != 0) {
        stopVibration(D_801A9128->unk52);
        entity->pc++;
    }
}

void func_801A7EF4(EffectEntity *entity) {
    if (func_80190350(8) != 0) {
        entity->pc++;
    }
}

void func_801A7F38(EffectEntity *entity) {
    if (func_80190288(9) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7F84(void) {
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A7F8C);

void func_801A8050(EffectEntity *entity) {
}

#ifdef NON_MATCHING
void func_801A8058(EffectEntity *entity) {
    EffectEntity *task;
    s32 i;
    s32 j;

    switch (D_801A9128->unk40) {
    case 1:
        func_8019D7E8(entity, func_8019DC14, &D_801D4F64, 148, 0, 0);
        effectSpawnTask(&D_801CF130, func_801A2EF8, 0xE0, entity);
        effectSpawnTask(&D_801CF130, func_801A34C4, 0xE0, entity);
        effectSpawnTask(&D_801CF130, func_801A6EA4, 0xE0, entity);
        break;
    case 2:
        func_8019D7E8(entity, func_8019DDC8, D_801C38AC->unk124.model[1], 72, 1, 0);
        effectSpawnTask(&D_801CF130, func_801A3A14, 0xE0, entity);
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801CF130, func_801A4658, 0xE0, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        break;
    case 3:
        func_801A1788(effectSpawnTask(&D_801D0A00, func_801A7618, 0x140, entity), D_801C38AC->unk114.arg[0], 0);
        func_8019D7E8(entity, func_8019E04C, D_801C38AC->unk124.model[2], 552, 2, 0);
        func_8019D7E8(entity, func_8019E250, D_801C38AC->unk124.model[3], 1184, 3, 0);
        func_8019D7E8(entity, func_8019EAE8, D_801C38AC->unk124.model[5], 236, 5, 0);
        effectSpawnTask(&D_801CF130, func_801A4968, 0xE0, entity);
        break;
    case 4:
        func_8019D7E8(entity, func_8019E414, D_801C38AC->unk124.model[4], 1184, 4, 0);
        func_8019D7E8(entity, func_8019E654, D_801C38AC->unk124.model[4], 1184, 4, 0);
        func_8019D7E8(entity, func_8019E8B8, D_801C38AC->unk124.model[4], 1184, 4, 0);
        effectSpawnTask(&D_801D08B0, func_801A4F30, 0x64, entity);
        for (j = 0; j < 4; j++) {
            task = effectSpawnTask(&D_801CF130, func_801A67B0, 0xE0, entity);
            task->unk0DE = j;
        }
        break;
    case 6:
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801D08B0, func_801A5410, 0x64, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = effectSpawnTask(&D_801CF130, func_801A276C, 0xE0, entity);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        break;
    case 7:
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            task = func_8019D7E8(entity, func_8019EC8C, D_801C38AC->unk124.model[6], 320, 6, 0);
            task->unk02D = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
        }
        effectStartChildScript(entity, func_801A10FC, D_801C38AC->unk104.stream[2], 0, 45, 0);
        break;
    case 8:
        effectSpawnTask(&D_801CF130, func_801A7024, 0xE0, entity);
        break;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A8058);
#endif

void func_801A8658(EffectEntity *entity) {
    func_801A1E7C(entity);
    func_8019EF8C();
    effectSpawnTask(&D_801C3920, func_8019F3E0, 48, entity);
    effectSpawnTask(&D_801C3A70, func_801A7F8C, 72, entity);
    entity->pc++;
}

void func_801A86D0(EffectEntity *entity) {
    s32 i;

    if (D_801A9128->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A87AC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A9128->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A87EC(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8814(EffectEntity *entity) {
}

static s32 func_801A881C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8658, func_801A86D0, func_801A87AC,
                                  func_801A87EC, func_801A8814 };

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

static void func_801A88DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A88F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8904(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801C3730;
        D_801C3730 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801C3730;
        D_801C3730 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A8974(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C5D30, func_801A881C, 0x58, entity);
    entity->pc++;
}

static void func_801A89CC(EffectEntity *entity) {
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

static void func_801A8A2C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8A40(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8A68(EffectEntity *entity) {
    func_800B2FF8(D_801A9EE0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A8AAC(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A8AD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8AF0(EffectEntity *entity) {
}

s32 func_801A8AF8(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A88DC, func_801A88F0, func_801A8904, func_801A8974, func_801A89CC,
        func_801A8A2C, func_801A8A40, func_801A8A68, func_801A8AAC, func_801A8AD4,
        func_801A8AF0
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801C5AD8;
        D_801C5AD4 = (s32)D_801C5AE0;
    } else {
        D_801D8F20 = D_801C5ADC;
        D_801C5AD4 = (s32)D_801C5AE4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801C5D30);
    entity->unk05E += func_800B2B68(&D_801C3A70);
    entity->unk05E += func_800B2B68(&D_801C3920);
    entity->unk05E += func_800B2B68(&D_801D0A00);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D33B0);
    entity->unk05E += func_800B2B68(&D_801CF130);
    entity->unk05E += func_800B2B68(&D_801D08B0);
    entity->unk05E += func_800B2B68(&D_801C3D00);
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
