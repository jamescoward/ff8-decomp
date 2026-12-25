/**
 * @file effect_172.c
 * @brief Morph
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_172.h"

#define D_801D86A4_COUNT 100

#define D_801C63F4_COUNT 100

#define D_801C63D4_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x14];
} D_801D86A4_Entry;

extern D_801D86A4_Entry D_801D86A4[D_801D86A4_COUNT];

extern func_800B2A84_List D_801C7204;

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
} D_801C63F4_Node;

extern D_801C63F4_Node D_801C63F4[D_801C63F4_COUNT];

extern func_800B2A84_List D_801C63E4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C63D4_Node;

extern D_801C63D4_Node D_801C63D4[D_801C63D4_COUNT];

extern s32 D_801C63CC;

extern s32 D_801C63C8;

extern EffectAnimSet *D_801C63C4;

extern u8 D_801A25D0[];

extern u8 D_801A246C[];

s32 func_801A2400(D_801C63D4_Node *arg0);

s32 func_801A21EC(D_801C63F4_Node *arg0);

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0xBC - 0x2C];
    /** 0xBC */ MATRIX unkBC;
} func_801A1234_arg0;

s32 func_801A0FB0(EffectMesh *arg0, func_801A1234_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C63D4_Node *task;
    D_801C63F4_Node *node;
    s32 i;

    D_801C63C4 = arg0;
    D_801C63C8 = arg0->anims->parts->half[0].unk0;
    D_801C63CC = arg0->slot;
    func_800B2A00(&D_801C63E4, D_801C63D4, sizeof(D_801C63D4_Node), D_801C63D4_COUNT);
    task = func_800B2A84(&D_801C63E4, func_801A2400);
    task->unkC = 0;
    func_800B2A00(&D_801C7204, D_801C63F4, sizeof(D_801C63F4_Node), D_801C63F4_COUNT);
    node = func_800B2A84(&D_801C7204, func_801A21EC);
    node->unkC = 0;
    for (i = 0; i < D_801D86A4_COUNT; i++) {
        D_801D86A4[i].unk0 = 0;
    }
    func_800C3BE0(D_801A246C);
    func_800BB084(D_801A25D0);
    return &D_801C63E4;
}

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0CE4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0FB0);

static void func_801A1234(func_801A1234_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unkBC);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A0FB0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A13C8);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A144C);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1578);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A16A4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1814);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1988);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1DC0);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1FEC);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A21EC);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A2400);
