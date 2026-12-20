/**
 * @file effect_098_18FC.c
 * @brief ChocoFlare
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/effect_098_18FC.h"

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_18FC", func_801918FC);

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_18FC", func_80191A2C);

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_18FC", func_80191B2C);

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_18FC", func_80191C58);

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_18FC", func_8019224C);

void func_8019280C(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}
