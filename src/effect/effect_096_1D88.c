/**
 * @file effect_096_1D88.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/common.h"

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_1D88", func_80191D88);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_1D88", func_80191EB8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_1D88", func_80191FB8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_1D88", func_801920E4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_1D88", func_801926D8);

void func_80192C98(EffectEntity *arg0, s16 arg1) {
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
