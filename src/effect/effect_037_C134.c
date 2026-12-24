/**
 * @file effect_037_C134.c
 * @brief Drink Magic
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/effect_037_C134.h"

void func_801AC134(EffectEntity *entity) {
    MATRIX m;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, entity->unk040.vy);
    effectMatrixRotZ(&m, entity->unk040.vz);
    effectMatrixRotX(&m, entity->unk040.vx);
    m.t[0] = entity->pos.vx;
    m.t[1] = entity->pos.vy;
    m.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = entity->unk04C;
    prim->frame = entity->unk050;
    prim->flags = 0;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}
