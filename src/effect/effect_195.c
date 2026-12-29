/**
 * @file effect_195.c
 * @brief Shot - Canister Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "effect/effect_195.h"

extern u8 *D_801D2D34;

extern func_800B2A84_List D_801D10E4;

extern s32 D_801D109C;

extern EffectAnimSet *D_801D1094;

extern u8 D_801A5AC0[];

void func_801A33D8(void);

#define BATTLE_STATE_UNK201 (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x24 - 0x20];
} D_801D1F04_Node;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D2D34 = D_801A5AC0;
    D_801D1094 = arg0;
    D_801D109C = arg0->slot;
    func_801A33D8();
    return &D_801D10E4;
}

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

static s32 func_801A01C8(D_801D1F04_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801D1F04_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_801A033C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A03C4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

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
