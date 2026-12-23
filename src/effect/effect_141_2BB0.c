#include "common.h"
#include "effect.h"

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2BB0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2F44);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A33D8);

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A3610);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A36DC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A37FC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A3ED0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4148);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A44CC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4B54);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4D1C);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5300);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5684);
