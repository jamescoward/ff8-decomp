/**
 * @file effect_046.c
 * @brief Sigh
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_046_1E2C.h"
#include "effect/effect_046_7444.h"
#include "effect/effect_046_78EC.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DEB4C = 0;
    D_801DEB50 = 0;
    func_800B2A00(&D_801DF70C, D_801DF63C, 100, 2);
    entity = effectSpawnTask(&D_801DF70C, func_801A8AC8, 100, NULL);
    entity->animSet = arg0;
    entity->unk02C = arg0->anims[entity->unk02A].unk000;
    entity->unk02D = entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801B5C58);
        func_800BB084(D_801B5CF8);
    }
    D_801DEB5C = D_801B5CF8;
    D_801DF624 = D_801DEB5C;
    D_801DEB5C += EFFECT_BANK_SIZE;
    D_801DF62C = D_801DEB5C;
    D_801DF628 = D_801DEB5C;
    D_801DEB5C += EFFECT_BANK_SIZE;
    D_801DF630 = D_801DEB5C;
    func_800B2A00(&D_801DF87C, D_801DF71C, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801DEE1C, 676, 3);
    func_800B2A00(&D_801DFABC, D_801DF88C, 140, 4);
    func_800B2A00(&D_801E268C, D_801DFACC, 140, 80);
    func_800B2A00(&D_801DEDEC, D_801DEB6C, 64, 10);
    return &D_801DF70C;
}
