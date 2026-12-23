/**
 * @file effect_163.c
 * @brief Rough Divide
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B1BE8_unk078;

static void func_801B1B30(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern func_800B2A84_List D_801EFA18;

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
} D_801EFA18_Node;

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B01B4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B06BC);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B0CBC);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B1204);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B186C);

static void func_801B1B04(s32 (*arg0)(D_801EFA18_Node *)) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801B1B30(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B1BE8(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B1B30(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B1BE8_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B1CB4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B23E0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B2430);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B2644);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B26D0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B2B94);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B3028);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B35D4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B3BA8);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B42A4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B42D8);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B44A0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B458C);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B4B18);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B4B90);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B5158);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B585C);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B5900);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B5D58);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B5EDC);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B5FD0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B61B0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B6378);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B64F4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B65D4);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B67D0);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B69D8);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B6F84);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B74D8);

INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B7530);
