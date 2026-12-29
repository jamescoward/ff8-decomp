/**
 * @file effect_197.c
 * @brief Shot - Armor Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object12b.h"
#include "effect/effect_197.h"

extern func_800B2A84_List D_801E7A84;

extern u8 D_801A6770[];

void func_801A401C(void);

#define D_801E96DC_FLAG_1 0x1

#define D_801EC914_COUNT 5

extern s32 D_801ECC34;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[4];
} D_801EC914_Entry;

extern D_801EC914_Entry D_801EC914[D_801EC914_COUNT];

extern struct EffectMesh D_801EACD4;

extern s32 D_801E96DC;

extern func_800B2A84_List D_801E88A4;

extern s32 D_801E7A3C;

extern EffectAnimSet *D_801E7A34;

extern func_800B3B54_arg2 D_801A43A4;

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
} D_801E88A4_Node;

s32 func_801A05B8(D_801E88A4_Node *arg0);

static s32 func_801A021C(D_801E88A4_Node *arg0);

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

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E96D4 = D_801A6770;
    D_801E7A34 = arg0;
    D_801E7A3C = arg0->slot;
    func_801A401C();
    return &D_801E7A84;
}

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

static s32 func_801A021C(D_801E88A4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A02CC(D_801E88A4_Node *arg0) {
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

static void func_801A0390(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A0418(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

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

static s32 func_801A3DC8(D_801E88A4_Node *arg0) {
    D_801E88A4_Node *node;
    s32 i;

    if (!(D_800EEC5C & BATTLE_STATE_UNK201)) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801E7A3C], &D_801EACD4, &D_801A43A4);
            func_800C2AB0(&D_800EF2D0[D_801E7A3C], 1);
            node = func_800B2A84(&D_801E88A4, func_801A021C);
            node->unkC = 0;
            node->unkE = 8;
            node->unk18 = 0x800;
            node = func_800B2A84(&D_801E88A4, func_801A05B8);
            node->unkC = 0;
            D_801ECC34 = 999999;
            for (i = 0; i < D_801EC914_COUNT; i++) {
                D_801EC914[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801E96DC |= D_801E96DC_FLAG_1;
            D_801E7A34->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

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
