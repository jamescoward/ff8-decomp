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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0000);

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
