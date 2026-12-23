/**
 * @file effect_195.c
 * @brief Shot - Canister Shot
 */
#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0000);

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A00FC(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0044(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A01C8);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0278);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A033C);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A03C4);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A044C);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0564);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A08B0);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A09A8);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0B48);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0D44);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A0F78);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A1470);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A1A78);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A1B54);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A1CE8);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A2270);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A24EC);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A2718);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A3040);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A32F4);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A33D8);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A3620);
