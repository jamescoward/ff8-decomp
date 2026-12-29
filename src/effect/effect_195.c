/**
 * @file effect_195.c
 * @brief Shot - Canister Shot
 */
#include "common.h"
#include "effect/effect_195.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"

extern u8 *D_801D2D34;

extern func_800B2A84_List D_801D10E4;

extern EffectAnimSet *D_801D1094;

extern u8 D_801A5AC0[];

void func_801A33D8(void);

#define D_801D7874_COUNT 5

#define D_801D7874_JOINT_COUNT 4

extern s32 D_801D7B94;

extern MATRIX D_801D7B14[D_801D7874_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801D7874_JOINT_COUNT];
} D_801D7874_Struct; /* 0x84 */

extern D_801D7874_Struct D_801D7874[D_801D7874_COUNT];

extern s32 D_801D109C;

extern u32 D_801D1080[D_801D7874_COUNT];

static void func_801A044C(BattleEffectSlot *arg0);

static void func_801A03C4(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A033C(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A044C_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} D_801D1F04_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

extern func_800B2A84_List D_801D1F04;

extern func_800B3B54_arg2 D_801A36F4;

extern struct EffectMesh D_801D4334;

#define D_801D2D3C_FLAG_1 0x1

#define D_801D2D3C_FLAG_2 0x2

#define D_801D2D3C_FLAG_4 0x4

extern s32 D_801D2D3C;

extern s32 D_801D7B98;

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
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801D1F04_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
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

static void func_801A044C(BattleEffectSlot *arg0) {
    func_801A044C_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A044C_work));
    if (arg0->unk078 != NULL && !(arg0->flags & BATTLE_SLOT_FLAG_UNK200)) {
        CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        attach = arg0->unk078;
        work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
        work->unk20.unk10 = D_800FA4FC;
        work->unk20.unk1C.word = arg0->unk028.word;
        work->unk20.unk20 = -1;
        work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
        CompMatrix(&work->unk0, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A044C_work));
}

static s32 func_801A0564(D_801D1F04_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801D7874_COUNT);
    D_801D7874[current].unk0 = 1;
    func_801A033C(D_800EF2D0[D_801D109C].unk078, D_801D7874[current].unk4);
    func_801A033C(D_800EF2D0[D_801D109C].unk078, D_801D7B14);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801D109C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801D7874_COUNT;
    }
    if (arg0->unkC < D_801D7B94) {
        count = D_801D7874_COUNT;
    } else {
        count = D_801D7874_COUNT - (arg0->unkC - D_801D7B94);
    }
    for (i = 0; i < count; i++) {
        if (D_801D7874[current].unk0 == 0) {
            break;
        }
        func_801A03C4(D_800EF2D0[D_801D109C].unk078, D_801D7874[current].unk4);
        *(u32 *)&D_800EF2D0[D_801D109C].unk028 = D_801D1080[i];
        current--;
        func_801A044C(&D_800EF2D0[D_801D109C]);
        if (current < 0) {
            current = D_801D7874_COUNT - 1;
        }
    }
    func_801A03C4(D_800EF2D0[D_801D109C].unk078, D_801D7B14);
    *(u32 *)&D_800EF2D0[D_801D109C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801D7B94 + D_801D7874_COUNT ? 2 : 0;
}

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

static s32 func_801A3040(D_801D6CE0_Node *arg0) {
    D_801D1F04_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801D2D3C & D_801D2D3C_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801D109C], 2);
            task = func_800B2A84(&D_801D1F04, func_801A0278);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801D7B94 = D_801D7B98;
        }
        if (arg0->unkC == 2) {
            func_800C00D8(D_801D1094->anims->parts, D_801D1094->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 14) {
            D_801D2D3C |= D_801D2D3C_FLAG_2;
            D_801D1094->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A3184(D_801D1F04_Node *arg0) {
    D_801D1F04_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801D109C], &D_801D4334, &D_801A36F4);
            func_800C2AB0(&D_800EF2D0[D_801D109C], 1);
            task = func_800B2A84(&D_801D1F04, func_801A01C8);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801D1F04, func_801A0564);
            task->unkC = 0;
            D_801D7B94 = 999999;
            for (i = 0; i < D_801D7874_COUNT; i++) {
                D_801D7874[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801D2D3C |= D_801D2D3C_FLAG_1;
            D_801D1094->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A32F4(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D2D3C & D_801D2D3C_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801D1094->unk008 = 2;
            D_801D1094->unk009 = 0;
            func_801A33D8();
        } else {
            D_801D1094->unk008 = 1;
            D_801D1094->unk009 = 0;
            func_801A33D8();
        }
    }
    if (D_801D1094->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A33D8);

INCLUDE_ASM("asm/ovl/effect_195/nonmatchings/effect_195", func_801A3620);
