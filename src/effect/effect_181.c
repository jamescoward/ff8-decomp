/**
 * @file effect_181.c
 * @brief Kamikaze
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

extern BattleSpriteAnim D_801CBE28;
extern void *D_801CFD18;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x24 - 0x1E];
} func_801A1F68_arg0;

static s32 func_801A1F68(func_801A1F68_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A010C);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0590);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A07DC);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0984);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0AA8);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A106C);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1228);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A13C0);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1814);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1B38);

static s32 func_801A1F68(func_801A1F68_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CFD18;
    prim->anim = &D_801CBE28;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vz += arg0->unk1A;
    arg0->unk10.vy += 2;
    arg0->unkC++;
    // Masking after the shift is needed for the match.
    return (prim->nextOffset >> 14) & (BATTLE_SPRITE_NEXT_UNK8000 >> 14);
}

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A2070);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A262C);
