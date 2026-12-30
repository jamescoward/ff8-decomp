/**
 * @file effect_021_3994.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/effect_021.h"
#include "effect/effect_021_3994.h"
#include "battle/bc_object11.h"
#include "battle/bc_object16.h"

void func_801A3994(EffectEntity *entity) {
    MATRIX m;
    BattleSpritePrim *prim;

    if (((func_801A4EFC_task *)entity)->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_801A037C(&m);
    func_801A0544(&m, ((func_801A4EFC_task *)entity)->unk40.vy);
    func_801A03B4(&m, ((func_801A4EFC_task *)entity)->unk40.vx);
    m.t[0] = ((func_801A4EFC_task *)entity)->unk1C.vx;
    m.t[1] = ((func_801A4EFC_task *)entity)->unk1C.vy;
    m.t[2] = ((func_801A4EFC_task *)entity)->unk1C.vz;
    ScaleMatrix(&m, &((func_801A4EFC_task *)entity)->unk30);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = ((func_801A4EFC_task *)entity)->unk4C;
    prim->frame = ((func_801A4EFC_task *)entity)->unk50;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = ((func_801A4EFC_task *)entity)->unk48;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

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
