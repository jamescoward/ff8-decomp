/**
 * @file effect_013_0BBC.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "effect/effect_013_0BBC.h"

extern MATRIX D_801DE880[];

static void func_801A0DAC(s32 *arg0);
static void func_801A0D00(EffectSkeletonRef *ref, EffectPose *pose);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A0BBC);

static void func_801A0D00(EffectSkeletonRef *ref, EffectPose *pose) {
    MATRIX *offset = D_801DE880;
    EffectSkeleton *skeleton = ref->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(&pose->world, &joint->mtx, offset);
        CompMatrix(&pose->view, &joint->mtx, &joint->mtx);
        joint++;
        offset++;
    }
}

static void func_801A0DAC(s32 *arg0) {
    s32 *base;
    s32 count;
    s32 i;

    base = arg0;
    count = *arg0;
    // indexing arg0 instead of advancing it does not match
    for (i = 0; i < count; i++) {
        arg0++;
        // the entries are 32-bit and have the table's own address subtracted from them
        *arg0 -= (s32)base;
    }
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A0DEC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A10D8);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A1194);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A125C);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A19D0);
