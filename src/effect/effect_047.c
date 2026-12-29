/**
 * @file effect_047.c
 * @brief Curse
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_047_B668.h"
#include "effect/effect_047.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_047_C808.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_047_1D78.h"
#include "effect/effect_047_6ED4.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0x4000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D93D0 = 0;
    D_801D93D4 = 0;
    func_800B2A00(&D_801D9D90, D_801D9CC0, 100, 2);
    entity = effectSpawnTask(&D_801D9D90, func_801AFA14, 100, NULL);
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
        func_800C3BE0(D_801AFF44);
        func_800BB084(D_801B0144);
    }
    D_801D93E0 = D_801B0144;
    D_801D9CA8 = D_801D93E0;
    D_801D93E0 += EFFECT_BANK_SIZE;
    D_801D9CB0 = D_801D93E0;
    D_801D9CAC = D_801D93E0;
    D_801D93E0 += EFFECT_BANK_SIZE;
    D_801D9CB4 = D_801D93E0;
    func_800B2A00(&D_801D9F00, D_801D9DA0, 88, 4);
    func_800B2A00(&D_801D9720, D_801D9640, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801D99E0, 676, 1);
    func_800B2A00(&D_801DCC70, D_801DC4D0, 648, 3);
    func_800B2A00(&D_801DC4C0, D_801DA260, 176, 50);
    func_800B2A00(&D_801D99B0, D_801D9730, 64, 10);
    func_800B2A00(&D_801D95D0, D_801D9570, 48, 2);
    return &D_801D9D90;
}

s32 func_801A025C(s16 arg0) {
    s32 changed = 0;

    if (D_801AFD8C->unk44 == D_801AFD8C->unk40 && D_801AFD8C->unk44 == arg0 - 1) {
        D_801AFD8C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A0(EffectEntity *entity) {
    D_801AFD8C->unk46++;
    if (D_801AFD8C->unk40 != D_801AFD8C->unk42) {
        D_801AFD8C->unk40 = D_801AFD8C->unk42;
        D_801AFD8C->unk46 = 0;
        func_801AF4C8(entity);
    }
    if (D_801AFD8C->unk42 != D_801AFD8C->unk44) {
        D_801AFD8C->unk42 = D_801AFD8C->unk44;
        func_801AF4C0(entity);
    }
}

s32 func_801A0324(s16 arg0) {
    return D_801AFD8C->unk40 >= arg0;
}

s32 func_801A0344(s16 arg0) {
    return D_801AFD8C->unk42 >= arg0;
}

void func_801A0364(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0398(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03D8(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0438(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0494(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04FC(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0560(void) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C0(void) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A061C(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A068C(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06F8(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0768(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
