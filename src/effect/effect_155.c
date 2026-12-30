/**
 * @file effect_155.c
 * @brief Sand Storm
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_155.h"

#define D_801D1B6C_COUNT 100

#define D_801D120C_COUNT 100

#define D_801BEABC_COUNT 100

#define D_801BEA9C_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D120C_Entry;

extern D_801D120C_Entry D_801D1B6C[D_801D1B6C_COUNT];

extern D_801D120C_Entry D_801D120C[D_801D120C_COUNT];

extern func_800B2A84_List D_801BF8CC;

#define D_801BF8DC_HALF 0x8000

extern u8 D_801BF8DC[];

extern void *D_801CF8DC;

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
} D_801BEABC_Node;

extern D_801BEABC_Node D_801BEABC[D_801BEABC_COUNT];

extern func_800B2A84_List D_801BEAAC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801BEA9C_Node;

extern D_801BEA9C_Node D_801BEA9C[D_801BEA9C_COUNT];

extern s32 D_801BEA94;

extern s32 D_801BEA90;

extern EffectAnimSet *D_801BEA8C;

extern u8 D_801A1904[];

extern u8 D_801A1834[];

static s32 func_801A17C8(D_801BEA9C_Node *arg0);

s32 func_801A1240(D_801BEABC_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801BEA9C_Node *root;
    D_801BEABC_Node *task;
    s32 i;

    D_801BEA8C = arg0;
    D_801BEA90 = arg0->anims->parts->half[0].unk0;
    D_801BEA94 = arg0->slot;
    func_800B2A00(&D_801BEAAC, D_801BEA9C, sizeof(D_801BEA9C_Node), D_801BEA9C_COUNT);
    root = func_800B2A84(&D_801BEAAC, func_801A17C8);
    root->unkC = 0;
    func_800B2A00(&D_801BF8CC, D_801BEABC, sizeof(D_801BEABC_Node), D_801BEABC_COUNT);
    task = func_800B2A84(&D_801BF8CC, func_801A1240);
    task->unkC = 0;
    for (i = 0; i < D_801D120C_COUNT; i++) {
        D_801D120C[i].unk0 = 0;
    }
    for (i = 0; i < D_801D1B6C_COUNT; i++) {
        D_801D1B6C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1834);
    func_800BB084(D_801A1904);
    return &D_801BEAAC;
}

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0114);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0280);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A03C0);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0A28);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0DE8);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A1240);

static s32 func_801A17C8(D_801BEA9C_Node *arg0) {
    s32 active;

    D_801CF8DC = (arg0->unkC & 1) ? D_801BF8DC + D_801BF8DC_HALF : D_801BF8DC;
    active = func_800B2B68(&D_801BF8CC);
    arg0->unkC++;
    return (active == 0) * 2;
}
