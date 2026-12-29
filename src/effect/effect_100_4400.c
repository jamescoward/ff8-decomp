/**
 * @file effect_100_4400.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_100_4400.h"
#include "effect/lib/common.h"
#include "character.h"
#include "effect/effect_100_1934.h"
#include "effect/lib/func_801A199C.h"

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_4400", func_80194400);

void func_801949C0(EffectEntity *arg0, s16 arg1) {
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
