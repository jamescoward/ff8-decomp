/**
 * @file effect_023.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_D4B0.h"
#include "effect/effect_023.h"
#include "character.h"

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A0000);

s32 func_801A0244(s16 arg0) {
    s32 changed = 0;

    if (D_801AF5F0->unk44 == D_801AF5F0->unk40 && D_801AF5F0->unk44 == arg0 - 1) {
        D_801AF5F0->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A0288);

s32 func_801A030C(s16 arg0) {
    return D_801AF5F0->unk40 >= arg0;
}

s32 func_801A032C(s16 arg0) {
    return D_801AF5F0->unk42 >= arg0;
}

void func_801A034C(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0380(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03C0(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0420(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A047C(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04E4(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0548(void) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05A8(void) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0604(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0674(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06E0(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0750(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A07BC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A090C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A09B8);

void func_801A09D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A09E0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", func_801A0ADC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", effectMatrixIdentity);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", effectMatrixRotX);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023", effectMatrixRotY);
