/**
 * @file effect_200.c
 * @brief No Mercy
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x6C - 0x28];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801A1920_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801A1920_prim;

func_801A1920_prim *func_801A12B8(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);

func_801A1920_prim *func_801A0D70(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);

func_801A1920_prim *func_801A0770(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);

func_801A1920_prim *func_801A0268(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);

extern s16 D_801B7252[];

extern u8 *D_801B52B4;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A6E20_unk078;

static void func_801A6D68(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A41D0_arg0;

s32 func_801A41D0(func_801A41D0_arg0 *arg0);

extern s32 D_801B7358;

extern func_800B2A84_List D_801B52A4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801B52A4_Node;

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0268);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0770);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0D70);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A12B8);

static func_801A1920_prim *func_801A1920(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0268(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0770(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D70(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A12B8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A1BB8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A1E90);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A21C0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2554);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2944);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2DA0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A32F0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A3800);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A3E10);

static s32 func_801A4054(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801B7252[-value];
    }
    return value;
}

void func_801A4088(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B7358;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A40D8(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A41D0);

void func_801A50B0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A41D0_arg0 *task;

    task = func_800B2A84(&D_801B52A4, func_801A41D0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801B7358 = 1;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5120);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A52A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A53E0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5A1C);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A5E90);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A62D4);

static void func_801A63A0(s32 (*arg0)(D_801B52A4_Node *)) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801A63CC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A66D8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A69D8);

static void func_801A6D68(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801A6E20(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A6D68(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A6E20_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A6EEC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7558);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A75A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7760);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7804);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A79A8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7ADC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A7EFC);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A81A0);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8400);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8928);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8AB4);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8B04);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8D24);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9128);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A95F8);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9778);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9908);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A9E4C);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA3F4);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA598);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA800);

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AA8CC);

static s32 func_801AAE7C(D_801B52A4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B52B4 + 0x1C000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801AAEE0);
