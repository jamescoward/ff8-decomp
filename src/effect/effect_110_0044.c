/**
 * @file effect_110_0044.c
 * @brief Biggs + Wedge 1st Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_110_0044.h"

extern void *D_801CE434;

extern BattleSpriteAnim D_801A5034;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1334_arg0;

static void func_801A0044(s16 arg0, MATRIX *arg1);
static void func_801A00B8(s16 arg0, MATRIX *arg1);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static void func_801A00B8(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A012C);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0604);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0BCC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0D44);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0E44);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0EDC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0F68);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1148);

s32 func_801A1334(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5034;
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

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1418);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A14FC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1818);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A18CC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A2128);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A24BC);
