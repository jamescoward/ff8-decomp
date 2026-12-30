/**
 * @file effect_099.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_099_A720.h"
#include "effect/effect_099.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_099_B8C4.h"
#include "effect/effect_099_12A88.h"
#include "effect/effect_099_311C.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 4096

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801CDBC8 = 0;
    D_801CDBCC = 0;
    func_800B2A00(&D_801CEAC8, D_801CE9F8, 100, 2);
    entity = effectSpawnTask(&D_801CEAC8, func_801A3230, 100, NULL);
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
        func_800BB084(D_801A4930);
    }
    D_801CDBD8 = D_801A4930;
    D_801CE9E0 = D_801CDBD8;
    D_801CDBD8 += EFFECT_BANK_SIZE;
    D_801CE9E8 = D_801CDBD8;
    D_801CE9E4 = D_801CDBD8;
    D_801CDBD8 += EFFECT_BANK_SIZE;
    D_801CE9EC = D_801CDBD8;
    func_800B2A00(&D_801CEC38, D_801CEAD8, 88, 4);
    func_800B2A00(&D_801CDF18, D_801CDE38, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801CE1D8, sizeof(EffectDrawScript), 3);
    func_800B2A00(&D_801D63E8, D_801D4438, sizeof(func_8019C868_task), 6);
    func_800B2A00(&D_801D3AA8, D_801D03A8, 176, 80);
    func_800B2A00(&D_801D4198, D_801D3AB8, 88, 20);
    func_800B2A00(&D_801CE1A8, D_801CDF28, sizeof(func_801A2A88_task), 10);
    func_800B2A00(&D_801D4428, D_801D41A8, sizeof(func_8019F834_arg0), 2);
    func_800B2A00(&D_801CDDC8, D_801CDD68, 48, 2);
    return &D_801CEAC8;
}

s32 func_80190288(s16 arg0) {
    s32 changed = 0;

    if (D_801A3774->unk44 == D_801A3774->unk40 && D_801A3774->unk44 == arg0 - 1) {
        D_801A3774->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801902CC(EffectEntity *entity) {
    D_801A3774->unk46++;
    if (D_801A3774->unk40 != D_801A3774->unk42) {
        D_801A3774->unk40 = D_801A3774->unk42;
        D_801A3774->unk46 = 0;
        func_801A2A88(entity);
    }
    if (D_801A3774->unk42 != D_801A3774->unk44) {
        D_801A3774->unk42 = D_801A3774->unk44;
        func_801A2A80(entity);
    }
}

s32 func_80190350(s16 arg0) {
    return D_801A3774->unk40 >= arg0;
}

s32 func_80190370(s16 arg0) {
    return D_801A3774->unk42 >= arg0;
}

void func_80190390(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801903C4(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_80190404(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_80190464(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801904C0(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190528(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019058C(void) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801905EC(void) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190648(s16 arg0) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801906B8(s16 arg0) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190724(s16 arg0) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190794(s16 arg0) {
    D_801A3774_Struct *state = D_801A3774;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
