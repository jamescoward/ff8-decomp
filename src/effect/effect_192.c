/**
 * @file effect_192.c
 * @brief Shot - Scatter Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/effect_192.h"

extern func_800B2A84_List D_801D6CE0;

extern s32 D_801D6C98;

extern EffectAnimSet *D_801D6C90;

extern u8 D_801A4184[];

void func_801A2894(void);

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801D8950_Struct;

extern D_801D8950_Struct D_801D8950[];

extern void *D_801D8934;

extern BattleSpriteAnim D_801D5084;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801D7B00_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node;

extern u8 *D_801D8930;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D8930 = D_801A4184;
    D_801D6C90 = arg0;
    D_801D6C98 = arg0->slot;
    func_801A2894();
    return &D_801D6CE0;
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

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A01C8);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A0278);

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

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A044C);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A0564);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A08B0);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A0A2C);

s32 func_801A0C00(D_801D7B00_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801D8950[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8934;
    prim->anim = &D_801D5084;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A0CF8);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A0EB8);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A1010);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A1540);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A16D4);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A1AB8);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A1C18);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A24FC);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A2640);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A27B0);

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A2894);

static s32 func_801A2AAC(D_801D6CE0_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D8930, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A2B04);
