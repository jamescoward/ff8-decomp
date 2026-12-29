/**
 * @file effect_324.c
 * @brief Tonberry King Death
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_324.h"

#define D_801C3528_COUNT 100

#define D_801B26F8_COUNT 100

#define D_801B26D8_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x14];
} D_801C3528_Entry;

extern D_801C3528_Entry D_801C3528[D_801C3528_COUNT];

extern func_800B2A84_List D_801B3508;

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
    /** 0x22 */ s16 unk22;
} D_801B26F8_Node;

extern D_801B26F8_Node D_801B26F8[D_801B26F8_COUNT];

extern func_800B2A84_List D_801B26E8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B26D8_Node;

extern D_801B26D8_Node D_801B26D8[D_801B26D8_COUNT];

extern s32 D_801B26D0;

extern s32 D_801B26CC;

extern EffectAnimSet *D_801B26C8;

extern u8 D_801A19F0[];

extern u8 D_801A18B4[];

s32 func_801A1848(D_801B26D8_Node *arg0);

s32 func_801A15D0(D_801B26F8_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B26D8_Node *task;
    D_801B26F8_Node *node;
    s32 i;

    D_801B26C8 = arg0;
    D_801B26CC = arg0->anims->parts->half[0].unk0;
    D_801B26D0 = arg0->slot;
    func_800B2A00(&D_801B26E8, D_801B26D8, sizeof(D_801B26D8_Node), D_801B26D8_COUNT);
    task = func_800B2A84(&D_801B26E8, func_801A1848);
    task->unkC = 0;
    func_800B2A00(&D_801B3508, D_801B26F8, sizeof(D_801B26F8_Node), D_801B26F8_COUNT);
    node = func_800B2A84(&D_801B3508, func_801A15D0);
    node->unkC = 0;
    for (i = 0; i < D_801C3528_COUNT; i++) {
        D_801C3528[i].unk0 = 0;
    }
    func_800C3BE0(D_801A18B4);
    func_800BB084(D_801A19F0);
    return &D_801B26E8;
}

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A06B4);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A0C14);

static void func_801A0E1C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A0EA4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A0F2C);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A101C);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A1464);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A15D0);

INCLUDE_ASM("asm/ovl/effect_324/nonmatchings/effect_324", func_801A1848);
