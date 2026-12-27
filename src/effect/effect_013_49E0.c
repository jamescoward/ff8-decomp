/**
 * @file effect_013_49E0.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "effect/effect_013_49E0.h"
#include "effect/lib/common.h"

void func_801A49E0(EffectEntity *entity) {
    void **head;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&entity->pos, 0x1000, entity->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &g_effectPrimCursor;
    prim->anim = entity->unk04C;
    prim->frame = entity->unk050;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = *(CVECTOR *)entity->unk048;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
}
