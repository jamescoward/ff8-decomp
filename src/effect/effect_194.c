/**
 * @file effect_194.c
 * @brief Shot - Flame Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"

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
} func_801A16FC_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801A16FC_prim;

func_801A16FC_prim *func_801A1094(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);

func_801A16FC_prim *func_801A0B4C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);

func_801A16FC_prim *func_801A054C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);

func_801A16FC_prim *func_801A0044(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A1BE0_unk078;

static void func_801A1B28(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A0044);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A054C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A0B4C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1094);

static func_801A16FC_prim *func_801A16FC(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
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
        arg3 = func_801A0044(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A054C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0B4C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1094(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_801A1994(SubEntry *arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR sum;
    SVECTOR pos;
    s32 i;

    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < arg1; i++) {
        func_800C6DEC(&D_800EF2D0[arg0[i].half[0].unk0], &pos);
        sum.vx += pos.vx;
        sum.vy += pos.vy;
        sum.vz += pos.vz;
    }
    sum.vx /= arg1;
    sum.vy /= arg1;
    sum.vz /= arg1;
    *arg2 = sum;
}

static void func_801A1B28(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A1BE0(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A1B28(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A1BE0_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1CAC);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1D5C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1E20);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1EA8);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A1F30);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2048);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2394);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2540);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2638);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A280C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2964);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2A88);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2D80);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A35D4);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A392C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3A70);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3C4C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3E44);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A42EC);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A4DF8);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A4F3C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A50AC);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A5190);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A53B0);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A5408);
