/**
 * @file effect_198.c
 * @brief Shot - Hyper Shot
 */
#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A3940_unk078;

static void func_801A3888(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A0044);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A03D4);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A07C8);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A0B98);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A0FF4);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A1184);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A1458);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A1784);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A1C8C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A228C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A259C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A292C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A2E74);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3834);

static void func_801A3864(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A3888(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A3940(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A3888(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A3940_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3A0C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3ABC);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3B80);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3C08);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3C90);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A3DA8);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A40F4);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A42D0);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A44CC);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A4AD0);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A4E84);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A556C);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A5C28);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A6288);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A64AC);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A6CC0);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A6E04);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A6F74);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A7054);

INCLUDE_ASM("asm/ovl/effect_198/nonmatchings/effect_198", func_801A726C);
