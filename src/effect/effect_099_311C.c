/**
 * @file effect_099_311C.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_311C.h"
#include "effect/lib/common.h"
#include "character.h"
#include "effect/lib/tint.h"
#include "effect/effect_099_1DA4.h"
#include "effect/lib/func_801A199C.h"

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_311C", func_8019311C);

void func_801936DC(EffectEntity *arg0, s16 arg1) {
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
