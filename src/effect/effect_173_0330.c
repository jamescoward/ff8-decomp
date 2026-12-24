/**
 * @file effect_173_0330.c
 * @brief Ice Breath
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E819C_Node;

extern u8 *D_801E8FCC;

#define FUNC_801A0968_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A0968_arg1;

#define FUNC_801A0900_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A0900_arg1;

void func_801A0330(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A0434);

static void func_801A0780(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801A0900(s32 arg0, func_801A0900_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0900_END) {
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

static void func_801A0968(s32 arg0, func_801A0968_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A0968_END) {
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

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A09D0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A0BE0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1210);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1878);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1924);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1C80);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1D2C);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A1FC0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A2034);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A20D8);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A25AC);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A277C);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A28B8);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A2E80);

static void func_801A301C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3040);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A34D0);

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3790);

static s32 func_801A3D48(D_801E819C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E8FCC, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_173/nonmatchings/effect_173_0330", func_801A3DA0);
