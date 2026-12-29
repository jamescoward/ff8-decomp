/**
 * @file effect_082.c
 * @brief Ultimecia Blow Away Magic
 */
#include "common.h"
#include "effect/effect_082_C39C.h"
#include "effect/effect_082.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "effect/effect_082_1EBC.h"
#include "character.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D6DE4 = 0;
    D_801D6DE8 = 0;
    func_800B2A00(&D_801D7854, D_801D7784, 100, 2);
    entity = effectSpawnTask(&D_801D7854, func_801AD160, 100, NULL);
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
        func_800C3BE0(D_801AD5B4);
        func_800BB084(D_801AD7A8);
    }
    D_801D6DF4 = D_801AD7A8;
    D_801D776C = D_801D6DF4;
    D_801D6DF4 += EFFECT_BANK_SIZE;
    D_801D7774 = D_801D6DF4;
    D_801D7770 = D_801D6DF4;
    D_801D6DF4 += EFFECT_BANK_SIZE;
    D_801D7778 = D_801D6DF4;
    func_800B2A00(&D_801D79C4, D_801D7864, 88, 4);
    func_800B2A00(&D_801D6F44, D_801D6E64, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801D7204, 676, 2);
    func_800B2A00(&D_801D9534, D_801D79D4, 140, 50);
    func_800B2A00(&D_801D71D4, D_801D6F54, 64, 10);
    return &D_801D7854;
}

s32 func_801A0228(s16 arg0) {
    s32 changed = 0;

    if (D_801AD454->unk44 == D_801AD454->unk40 && D_801AD454->unk44 == arg0 - 1) {
        D_801AD454->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A026C(EffectEntity *entity) {
    D_801AD454->unk46++;
    if (D_801AD454->unk40 != D_801AD454->unk42) {
        D_801AD454->unk40 = D_801AD454->unk42;
        D_801AD454->unk46 = 0;
        func_801ACCDC(entity);
    }
    if (D_801AD454->unk42 != D_801AD454->unk44) {
        D_801AD454->unk42 = D_801AD454->unk44;
        func_801ACCD4(entity);
    }
}

s32 func_801A02F0(s16 arg0) {
    return D_801AD454->unk40 >= arg0;
}

s32 func_801A0310(s16 arg0) {
    return D_801AD454->unk42 >= arg0;
}

void func_801A0330(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0364(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03A4(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0404(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0460(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04C8(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A052C(void) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A058C(void) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E8(s16 arg0) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0658(s16 arg0) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06C4(s16 arg0) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0734(s16 arg0) {
    D_801AD454_Struct *state = D_801AD454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
