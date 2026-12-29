/**
 * @file effect_188.c
 * @brief Shot - Normal Shot
 */
#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801CE158_Node;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801CEFA8_Struct;

extern D_801CEFA8_Struct D_801CEFA8[];
extern void *D_801CEF8C;
extern BattleSpriteAnim D_801CC1EC;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0000);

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

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A01C8);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0278);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A033C);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A03C4);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A044C);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0564);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A08B0);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0A2C);

s32 func_801A0C00(D_801CE158_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801CEFA8[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CEF8C;
    prim->anim = &D_801CC1EC;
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

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0CF8);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0E50);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1350);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1910);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1A5C);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1BCC);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1CB0);

INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1EC8);
