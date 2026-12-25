#include "common.h"
#include "effect.h"

extern void *D_801D7668;

extern BattleSpriteAnim D_801D34C0;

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
} D_801D7654_Node;

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A02D8);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A047C);

static s32 func_801A0644(D_801D7654_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D7668;
    prim->anim = &D_801D34C0;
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

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A0724);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A0D3C);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A0EB0);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A1060);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A1730);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A1794);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A2548);

INCLUDE_ASM("asm/ovl/effect_313/nonmatchings/effect_313", func_801A26F0);
