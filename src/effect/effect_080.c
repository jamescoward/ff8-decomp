/**
 * @file effect_080.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_080_B658.h"
#include "effect/effect_080.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_080_D638.h"

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A027C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0308);

s32 func_801A0350(s16 arg0) {
    s32 changed = 0;

    if (D_801B3164->unk44 == D_801B3164->unk40 && D_801B3164->unk44 == arg0 - 1) {
        D_801B3164->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A0394(EffectEntity *entity) {
    D_801B3164->unk46++;
    if (D_801B3164->unk40 != D_801B3164->unk42) {
        D_801B3164->unk40 = D_801B3164->unk42;
        D_801B3164->unk46 = 0;
        func_801B27F0(entity);
    }
    if (D_801B3164->unk42 != D_801B3164->unk44) {
        D_801B3164->unk42 = D_801B3164->unk44;
        func_801B27E8(entity);
    }
}

s32 func_801A0418(s16 arg0) {
    return D_801B3164->unk40 >= arg0;
}

s32 func_801A0438(s16 arg0) {
    return D_801B3164->unk42 >= arg0;
}

void func_801A0458(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A048C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A04CC(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A052C(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0588(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05F0(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0654(void) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06B4(void) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0710(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0780(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A07EC(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A085C(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
