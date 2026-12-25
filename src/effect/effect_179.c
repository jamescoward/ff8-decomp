#include "common.h"
#include "effect.h"
#include "effect/effect_179.h"

#define D_801C6490_COUNT 1
#define D_801C64B0_COUNT 100
#define D_801D72E0_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C6490_Node;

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
} D_801C64B0_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x14];
} D_801D72E0_Entry;

extern EffectAnimSet *D_801C6480;
extern s32 D_801C6484;
extern s32 D_801C6488;
extern D_801C6490_Node D_801C6490[D_801C6490_COUNT];
extern func_800B2A84_List D_801C64A0;
extern D_801C64B0_Node D_801C64B0[D_801C64B0_COUNT];
extern func_800B2A84_List D_801C72C0;
extern D_801D72E0_Entry D_801D72E0[D_801D72E0_COUNT];
extern u8 D_801A19B4[];
extern u8 D_801A1AEC[];

s32 func_801A1948(D_801C6490_Node *arg0);
s32 func_801A17DC(D_801C64B0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C6490_Node *task;
    D_801C64B0_Node *node;
    s32 i;

    D_801C6480 = arg0;
    D_801C6484 = arg0->anims->parts->half[0].unk0;
    D_801C6488 = arg0->slot;
    func_800B2A00(&D_801C64A0, D_801C6490, sizeof(D_801C6490_Node), D_801C6490_COUNT);
    task = func_800B2A84(&D_801C64A0, func_801A1948);
    task->unkC = 0;
    func_800B2A00(&D_801C72C0, D_801C64B0, sizeof(D_801C64B0_Node), D_801C64B0_COUNT);
    node = func_800B2A84(&D_801C72C0, func_801A17DC);
    node->unkC = 0;
    for (i = 0; i < D_801D72E0_COUNT; i++) {
        D_801D72E0[i].unk0 = 0;
    }
    func_800C3BE0(D_801A19B4);
    func_800BB084(D_801A1AEC);
    return &D_801C64A0;
}

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A09F0);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A0CBC);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A0F60);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A11B4);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A1398);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A17DC);

INCLUDE_ASM("asm/ovl/effect_179/nonmatchings/effect_179", func_801A1948);
