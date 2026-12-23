/**
 * @file effect_035.c
 * @brief Life
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_035.h"
#include "effect/effect_035_1944.h"

#define EFFECT_BANK_SIZE 0x2000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801C4504, D_801C4434, 100, 2);
    entity = effectSpawnTask(&D_801C4504, func_801A28BC, 100, NULL);
    entity->animSet = arg0;
    entity->pc = 0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A31C4);
        func_800BB084(D_801A37F4);
    }
    D_801C442C = D_801A37F4;
    D_801C4430 = D_801A37F4 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C46A4, D_801C4514, 100, 4);
    func_800B2A00(&D_801C7EF4, D_801C46B4, 48, 300);
    func_800B2A00(&D_801D0244, D_801C7F04, 112, 300);
    func_800B2A00(&D_801D2644, D_801D0254, 92, 100);
    return &D_801C4504;
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A0168);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A02B8);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A0364);

void func_801A0384(void) {
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A038C);

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A0488);
