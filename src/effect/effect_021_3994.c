/**
 * @file effect_021_3994.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/effect_021.h"
#include "effect/effect_021_3994.h"

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021_3994", func_801A3994);

void func_801A3AA0(EffectEntity *entity, BattleSpriteAnim *anim,
                   CVECTOR *colour) {
    MATRIX m;
    void **head;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_801A037C(&m);
    func_801A03B4(&m, 0x400);
    m.t[0] = entity->pos.vx;
    m.t[1] = 0;
    m.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &g_effectPrimCursor;
    prim->anim = anim;
    prim->frame = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = *colour;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
}
