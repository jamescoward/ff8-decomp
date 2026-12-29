/**
 * @file effect_008.c
 * @brief Doom
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_008_B7C8.h"
#include "effect/effect_008.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_008_D3EC.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_008_1F2C.h"
#include "effect/effect_008_C73C.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E26FC = 0;
    D_801E2700 = 0;
    func_800B2A00(&D_801E30BC, D_801E2FEC, 100, 2);
    entity = effectSpawnTask(&D_801E30BC, func_801B3348, 100, NULL);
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
        func_800C3BE0(D_801B42E4);
        func_800BB084(D_801B5610);
    }
    D_801E270C = D_801B5610;
    D_801E2FD4 = D_801E270C;
    D_801E270C += EFFECT_BANK_SIZE;
    D_801E2FDC = D_801E270C;
    D_801E2FD8 = D_801E270C;
    D_801E270C += EFFECT_BANK_SIZE;
    D_801E2FE0 = D_801E270C;
    func_800B2A00(&D_801E322C, D_801E30CC, 88, 4);
    func_800B2A00(&D_801E2A4C, D_801E296C, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801E2D0C, 676, 1);
    func_800B2A00(&D_801E732C, D_801E661C, 1112, 3);
    func_800B2A00(&D_801E61EC, D_801E3F8C, 176, 50);
    func_800B2A00(&D_801E64BC, D_801E61FC, 88, 8);
    func_800B2A00(&D_801E2CDC, D_801E2A5C, 64, 10);
    func_800B2A00(&D_801E660C, D_801E64CC, 320, 1);
    func_800B2A00(&D_801E28FC, D_801E289C, 48, 2);
    return &D_801E30BC;
}

s32 func_801A0298(s16 arg0) {
    s32 changed = 0;

    if (D_801B376C->unk44 == D_801B376C->unk40 && D_801B376C->unk44 == arg0 - 1) {
        D_801B376C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02DC(EffectEntity *entity) {
    D_801B376C->unk46++;
    if (D_801B376C->unk40 != D_801B376C->unk42) {
        D_801B376C->unk40 = D_801B376C->unk42;
        D_801B376C->unk46 = 0;
        func_801B2D94(entity);
    }
    if (D_801B376C->unk42 != D_801B376C->unk44) {
        D_801B376C->unk42 = D_801B376C->unk44;
        func_801B2D8C(entity);
    }
}

s32 func_801A0360(s16 arg0) {
    return D_801B376C->unk40 >= arg0;
}

s32 func_801A0380(s16 arg0) {
    return D_801B376C->unk42 >= arg0;
}

void func_801A03A0(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03D4(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A0414(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0474(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04D0(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0538(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A059C(void) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05FC(void) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0658(s16 arg0) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06C8(s16 arg0) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0734(s16 arg0) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A07A4(s16 arg0) {
    D_801B376C_Struct *state = D_801B376C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
