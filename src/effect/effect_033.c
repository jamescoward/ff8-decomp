/**
 * @file effect_033.c
 * @brief Shell
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_033.h"
#include "effect/effect_033_A608.h"

#define EFFECT_BANK_SIZE 0x6000

void *func_801A0000(EffectAnimSet *animSet) {
    u8 *bank0;
    EffectEntity *entity;
    u8 *bank1;
    u8 *frames;

    D_801DC994 = 0;
    D_801DC998 = 0;
    func_800B2A00(&D_801DD554, &D_801DD484, 0x64, 2);
    entity = effectSpawnTask(&D_801DD554, func_801AB044, 0x64, NULL);
    entity->animSet = animSet;
    entity->unk02C = animSet->anims[entity->unk02A].unk000;
    entity->unk02D =
        entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = animSet->anims->unk010;
    entity->unk058 = animSet->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(animSet->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(&D_801B2C88);
        func_800BB084(&D_801B3974);
    }
    D_801DC9A4 = &D_801B3974;
    bank0 = &D_801B3974;
    D_801DD46C = bank0;
    bank1 = bank0 + EFFECT_BANK_SIZE;
    D_801DD474 = bank0 + EFFECT_BANK_SIZE;
    D_801DC9A4 = bank0 + EFFECT_BANK_SIZE;
    frames = bank1;
    D_801DD470 = frames;
    frames += EFFECT_BANK_SIZE;
    D_801DC9A4 = frames;
    D_801DD478 = frames;
    func_800B2A00(&D_801DD6C4, &D_801DD564, 0x58, 4);
    func_800B2A00(&g_effectChildPool, &D_801DCC64, 0x2A4, 3);
    func_800B2A00(&D_801DF6F4, &D_801DD9B4, 0x2EC, 10);
    func_800B2A00(&D_801DCC34, &D_801DC9B4, 0x40, 0xA);
    return &D_801DD554;
}
