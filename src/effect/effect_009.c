/**
 * @file effect_009.c
 * @brief Doom Activation
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_009.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_009_789C.h"
#include "effect/effect_009_1D7C.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"

extern s32 D_801D3908;
extern u8 *D_801D3914;
extern u8 D_801AA47C[];
extern u8 D_801D3984[];
extern u8 D_801D3A74[];
extern u8 D_801D3D24[];
extern func_800B2A84_List D_801D3DF4;
extern u8 D_801D3E04[];
extern u8 D_801D4CC4[];
extern u8 D_801D50B4[];
extern u8 D_801D62C4[];
extern u8 D_801D6414[];

func_800B2A84_List *func_801A0000(EffectAnimSet *animSet) {
    u8 *bank0;
    EffectEntity *entity;
    u8 *bank1;
    u8 *frames;

    D_801D3904 = 0;
    D_801D3908 = 0;
    func_800B2A00(&D_801D3DF4, D_801D3D24, 0x64, 2);
    entity = effectSpawnTask(&D_801D3DF4, func_801A9F1C, 0x64, NULL);
    entity->animSet = animSet;
    entity->unk02C = animSet->anims[entity->unk02A].unk000;
    entity->unk02D = entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = animSet->anims->unk010;
    entity->unk058 = animSet->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(animSet->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801AA47C);
        func_800BB084(D_801AA6C0);
    }
    D_801D3914 = D_801AA6C0;
    bank0 = D_801AA6C0;
    D_801D3D14 = bank0;
    bank1 = bank0 + 0x10000;
    D_801D3D1C = bank0 + 0x10000;
    D_801D3914 = bank0 + 0x10000;
    frames = bank1;
    D_801D3D18 = frames;
    frames += 0x10000;
    D_801D3914 = frames;
    D_801D3D20 = frames;
    func_800B2A00(&D_801D3F64, D_801D3E04, 0x58, 4);
    func_800B2A00(&D_801D3A64, D_801D3984, 0x48, 3);
    func_800B2A00(&D_801D6FC4, D_801D6414, 0x3E4, 3);
    func_800B2A00(&D_801D50A4, D_801D4CC4, 0x7C, 8);
    func_800B2A00(&D_801D62B4, D_801D50B4, 0x5C, 50);
    func_800B2A00(&D_801D3CF4, D_801D3A74, 0x40, 10);
    func_800B2A00(&D_801D6404, D_801D62C4, 0x140, 1);
    return &D_801D3DF4;
}

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AA238->unk44 == D_801AA238->unk40 && D_801AA238->unk44 == arg0 - 1) {
        D_801AA238->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A4(EffectEntity *entity) {
    D_801AA238->unk46++;
    if (D_801AA238->unk40 != D_801AA238->unk42) {
        D_801AA238->unk40 = D_801AA238->unk42;
        D_801AA238->unk46 = 0;
        func_801A9A40(entity);
    }
    if (D_801AA238->unk42 != D_801AA238->unk44) {
        D_801AA238->unk42 = D_801AA238->unk44;
        func_801A9A38(entity);
    }
}

s32 func_801A0328(s16 arg0) {
    return D_801AA238->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AA238->unk42 >= arg0;
}

void func_801A0368(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A039C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03DC(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A043C(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0498(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0500(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0564(void) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C4(void) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0620(s16 arg0) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0690(s16 arg0) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06FC(s16 arg0) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A076C(s16 arg0) {
    D_801AA238_Struct *state = D_801AA238;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
