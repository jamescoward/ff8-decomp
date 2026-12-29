/**
 * @file effect_083.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_083_B25C.h"
#include "effect/effect_083.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_083_C1D4.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_083_1DEC.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DA964 = 0;
    D_801DA968 = 0;
    func_800B2A00(&D_801DB134, D_801DB064, 100, 2);
    entity = effectSpawnTask(&D_801DB134, func_801AF47C, 100, NULL);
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
        func_800C3BE0(D_801AFA9C);
        func_800BB084(D_801AFD2C);
    }
    D_801DA974 = D_801AFD2C;
    D_801DB04C = D_801DA974;
    D_801DA974 += EFFECT_BANK_SIZE;
    D_801DB054 = D_801DA974;
    D_801DB050 = D_801DA974;
    D_801DA974 += EFFECT_BANK_SIZE;
    D_801DB058 = D_801DA974;
    func_800B2A00(&D_801DB2A4, D_801DB144, 88, 4);
    func_800B2A00(&D_801DAAC4, D_801DA9E4, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801DAD84, 676, 1);
    func_800B2A00(&D_801DB994, D_801DB2B4, 176, 10);
    func_800B2A00(&D_801DBFE4, D_801DB9A4, 200, 8);
    func_800B2A00(&D_801DAD54, D_801DAAD4, 64, 10);
    func_800B2A00(&D_801DC134, D_801DBFF4, 320, 1);
    return &D_801DB134;
}

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AF7C8->unk44 == D_801AF7C8->unk40 && D_801AF7C8->unk44 == arg0 - 1) {
        D_801AF7C8->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A4(EffectEntity *entity) {
    D_801AF7C8->unk46++;
    if (D_801AF7C8->unk40 != D_801AF7C8->unk42) {
        D_801AF7C8->unk40 = D_801AF7C8->unk42;
        D_801AF7C8->unk46 = 0;
        func_801AEF90(entity);
    }
    if (D_801AF7C8->unk42 != D_801AF7C8->unk44) {
        D_801AF7C8->unk42 = D_801AF7C8->unk44;
        func_801AEF88(entity);
    }
}

s32 func_801A0328(s16 arg0) {
    return D_801AF7C8->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AF7C8->unk42 >= arg0;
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
    D_801AF7C8_Struct *state = D_801AF7C8;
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
    D_801AF7C8_Struct *state = D_801AF7C8;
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
    D_801AF7C8_Struct *state = D_801AF7C8;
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
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0564(void) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C4(void) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0620(s16 arg0) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0690(s16 arg0) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06FC(s16 arg0) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A076C(s16 arg0) {
    D_801AF7C8_Struct *state = D_801AF7C8;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
