#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_068.h"
#include "effect/effect_068_382C.h"

extern u8 D_801DDA78[];

extern u8 D_801DB808[];

extern u8 D_801DAE98[];

extern u8 D_801DAD28[];

extern func_800B2A84_List D_801DAD18;

extern u8 D_801DAC48[];

extern u8 D_801AD228[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    u8 slot = arg0->anims->parts->half[0].unk0;
    EffectEntity *entity;

    func_800B2A00(&D_801DAD18, D_801DAC48, 0x64, 2);
    entity = effectSpawnTask(&D_801DAD18, func_801A97EC, 0x64, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800BB084(D_801AD228);
    }
    D_801DAC34 = D_801AD228;
    D_801DAC38 = D_801AD228 + 0x4000;
    func_800B2A00(&D_801DAE88, D_801DAD28, 0x58, 4);
    func_800B2A00(&D_801DB7F8, D_801DAE98, 0x78, 20);
    func_800B2A00(&D_801DDA68, D_801DB808, 0x58, 100);
    func_800B2A00(&D_801DE2E8, D_801DDA78, 0x6C, 20);
    return &D_801DAD18;
}
