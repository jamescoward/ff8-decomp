/**
 * @file effect_210.c
 * @brief Bloodfest
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_210_4BA0.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A8DE4(arg0);
}

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A05A0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A07B8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0900);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0C44);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0CD0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0DA8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0E10);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0F90);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A10C0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A16F4);

static void func_801A19CC(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A1A84);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A1B3C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A21E8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A2230);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A2520);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A2868);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A2DF0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A3418);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A3744);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A3AF0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A40B8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A4748);
