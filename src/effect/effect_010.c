/**
 * @file effect_010.c
 * @brief Ray-Bomb
 */
#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00000 */ u8 unk0[2][0x8000];
    /** 0x10000 */ u8 unk10000[1]; // the real length isn't known
} D_801D71E0_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6834_Node;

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
} D_801D71D0_Node;

extern BattleSpriteAnim D_801D34E4;
extern D_801D71E0_Struct *D_801D71E0;
extern void *D_801D71E4;

static s32 func_801A0644(D_801D71D0_Node *arg0);
static s32 func_801A1730(D_801D6834_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A02D8);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A047C);

static s32 func_801A0644(D_801D71D0_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D71E4;
    prim->anim = &D_801D34E4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0724);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0D3C);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0EB0);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A1060);

static s32 func_801A1730(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D71E0->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A1794);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A2458);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A2600);
