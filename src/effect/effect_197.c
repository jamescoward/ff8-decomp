/**
 * @file effect_197.c
 * @brief Shot - Armor Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E7A84_Node;

extern u8 *D_801E96D4;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A0150_unk078;

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0044);

static void func_801A0074(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A0150(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0098(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A0150_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A021C);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A02CC);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0390);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0418);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A04A0);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A05B8);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0904);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0AC4);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0C88);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0DF4);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A13F8);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A16EC);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A194C);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1B18);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1D30);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1EAC);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A2444);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A2998);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A2C78);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3064);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3C84);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3DC8);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3F38);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A401C);

static s32 func_801A423C(D_801E7A84_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E96D4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A4294);
