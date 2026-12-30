/**
 * @file effect_098.c
 * @brief ChocoFlare
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_098_9784.h"
#include "effect/effect_098.h"
#include "effect.h"
#include "effect/effect_098_A928.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 4096

#define D_801CB03C_ENTRY_SIZE 100

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801CA3CC = 0;
    D_801CA3D0 = 0;
    func_800B2A00(&D_801CB03C, D_801CAF6C, D_801CB03C_ENTRY_SIZE, 2);
    entity = effectSpawnTask(&D_801CB03C, func_801A063C, D_801CB03C_ENTRY_SIZE, NULL);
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
        func_800BB084(D_801A12B0);
    }
    D_801CA3DC = D_801A12B0;
    D_801CAF54 = D_801CA3DC;
    D_801CA3DC += EFFECT_BANK_SIZE;
    D_801CAF5C = D_801CA3DC;
    D_801CAF58 = D_801CA3DC;
    D_801CA3DC += EFFECT_BANK_SIZE;
    D_801CAF60 = D_801CA3DC;
    func_800B2A00(&D_801CB1AC, D_801CB04C, 88, 4);
    func_800B2A00(&D_801CA71C, D_801CA63C, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801CA74C, sizeof(EffectDrawScript), 3);
    func_800B2A00(&D_801D11DC, D_801CF04C, 0x864, 4);
    func_800B2A00(&D_801CEEEC, D_801CC32C, 112, 100);
    func_800B2A00(&D_801CF03C, D_801CEEFC, 0x140, 1);
    func_800B2A00(&D_801CA5CC, D_801CA56C, 48, 2);
    return &D_801CB03C;
}

s32 func_80190250(s16 arg0) {
    s32 changed = 0;

    if (D_801A0A44->unk44 == D_801A0A44->unk40 && D_801A0A44->unk44 == arg0 - 1) {
        D_801A0A44->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_80190294(EffectEntity *entity) {
    D_801A0A44->unk46++;
    if (D_801A0A44->unk40 != D_801A0A44->unk42) {
        D_801A0A44->unk40 = D_801A0A44->unk42;
        D_801A0A44->unk46 = 0;
        func_801A00A8(entity);
    }
    if (D_801A0A44->unk42 != D_801A0A44->unk44) {
        D_801A0A44->unk42 = D_801A0A44->unk44;
        func_801A00A0(entity);
    }
}

s32 func_80190318(s16 arg0) {
    return D_801A0A44->unk40 >= arg0;
}

s32 func_80190338(s16 arg0) {
    return D_801A0A44->unk42 >= arg0;
}
