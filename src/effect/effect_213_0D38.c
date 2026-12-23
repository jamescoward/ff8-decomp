/**
 * @file effect_213_0D38.c
 * @brief Storm Breath
 */
#include "common.h"
#include "effect/effect_213_0D38.h"
#include "battle.h"
#include "effect.h"

extern void *D_801D3044;

extern BattleSpriteAnim D_801A6690;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A227C_arg0;

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A0D38);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A0F8C);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1000);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1074);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A154C);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1A8C);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1B14);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1C8C);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1D8C);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1E24);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1EB0);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2090);

s32 func_801A227C(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D3044;
    prim->anim = &D_801A6690;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2360);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A24C0);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A25A4);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2688);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A3530);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A3958);
