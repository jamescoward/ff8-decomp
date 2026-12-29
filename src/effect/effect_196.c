/**
 * @file effect_196.c
 * @brief Shot - Quick Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/effect_196.h"

#define D_801C74D4_COUNT 150

#define D_801C56C4_COUNT 100

#define D_801C48A4_COUNT 4

extern s32 D_801C9418;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C74D4_Entry;

extern D_801C74D4_Entry D_801C82E4[D_801C74D4_COUNT];

extern D_801C74D4_Entry D_801C74D4[D_801C74D4_COUNT];

extern s32 D_801C6508;

extern s32 D_801C6504;

extern s32 D_801C6500;

extern s32 D_801C64FC;

extern func_800B2A84_List D_801C64E4;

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
} D_801C56C4_Node;

extern D_801C56C4_Node D_801C56D4[D_801C56C4_COUNT];

extern func_800B2A84_List D_801C56C4;

extern D_801C56C4_Node D_801C48B4[D_801C56C4_COUNT];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C48A4_Node;

extern D_801C48A4_Node D_801C4864[D_801C48A4_COUNT];

s32 func_801A1B28(D_801C48A4_Node *arg0);

s32 func_801A1580(D_801C48A4_Node *arg0);

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801C6514_Struct;

extern D_801C6514_Struct D_801C6514[];

extern void *D_801C64F8;

extern s32 D_801C3430[];

extern u8 *D_801C64F4;

extern func_800B2A84_List D_801C48A4;

extern s32 D_801C485C;

extern EffectAnimSet *D_801C4854;

extern u8 D_801A2724[];

static void func_801A1910(void);

#define BATTLE_STATE_UNK201 (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)

s32 func_801A16BC(D_801C56C4_Node *arg0);

s32 func_801A1090(D_801C56C4_Node *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C64F4 = D_801A2724;
    D_801C4854 = arg0;
    D_801C485C = arg0->slot;
    func_801A1910();
    return &D_801C48A4;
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

static s32 func_801A01C8(D_801C56C4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801C56C4_Node *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A044C);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A0564);

static s32 func_801A08B0(D_801C56C4_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    MATRIX unused;
    D_801C6514_Struct *place = &D_801C6514[arg0->unkE];
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = arg0->unk18;
    RotMatrixYXZ(&angle, &mtx);
    MulMatrix2(&place->unk08, &mtx);
    mtx.t[0] = place->unk00.vx;
    mtx.t[1] = place->unk00.vy;
    mtx.t[2] = place->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C3430;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC == 1) {
        prim->depth = 0xC00;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801C64F8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C64F8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC > 1 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A0A2C);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A0B90);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A1090);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A1580);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A16BC);

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A182C);

static void func_801A1910(void) {
    D_801C48A4_Node *task;
    D_801C56C4_Node *node;
    s32 i;

    switch (D_801C4854->unk008) {
    case 0:
        func_800B2A00(&D_801C48A4, D_801C4864, sizeof(D_801C48A4_Node), D_801C48A4_COUNT);
        task = func_800B2A84(&D_801C48A4, func_801A1B28);
        task->unkC = 0;
        func_800B2A00(&D_801C56C4, D_801C48B4, sizeof(D_801C56C4_Node), D_801C56C4_COUNT);
        func_800B2A00(&D_801C64E4, D_801C56D4, sizeof(D_801C56C4_Node), D_801C56C4_COUNT);
        node = func_800B2A84(&D_801C64E4, func_801A16BC);
        node->unkC = 0;
        D_801C64FC = 0;
        D_801C6500 = 0;
        D_801C6504 = 0;
        D_801C6508 = 0;
        D_801C9418 = 0;
        for (i = 0; i < D_801C74D4_COUNT; i++) {
            D_801C74D4[i].unk0 = D_801C82E4[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A2724);
        break;
    case 1:
        task = func_800B2A84(&D_801C48A4, func_801A1580);
        task->unkC = 0;
        break;
    case 2:
        node = func_800B2A84(&D_801C64E4, func_801A1090);
        if (node != NULL) {
            node->unkC = 0;
            node->unk18 = D_801C6500 + 3;
            node->unkE = D_801C6504 % D_801C56C4_COUNT;
            D_801C6504++;
            node->unk1A = D_801C4854->anims->parts->half[0].unk0;
            D_801C6500 = D_801C6500 < 2 ? D_801C6500 + 1 : 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/ovl/effect_196/nonmatchings/effect_196", func_801A1B28);
