/**
 * @file effect_251.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_251_4158.h"
#include "effect.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A716C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0088);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0208);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0338);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A096C);

static void func_801A0C44(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0CFC);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A0DB4);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A1460);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A14A8);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A1798);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A1AE0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A2068);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A2690);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A29BC);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A2D68);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A3330);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A39C0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A3BEC);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A3CA8);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A3D78);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251", func_801A3DFC);
