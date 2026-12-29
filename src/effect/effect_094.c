/**
 * @file effect_094.c
 * @brief Angelo Reverse
 */
#include "common.h"
#include "effect/effect_094_B47C.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_094_D458.h"
#include "effect/effect_094.h"
#include "effect/effect_094_1F10.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DD220 = 0;
    D_801DD224 = 0;
    func_800B2A00(&D_801DD9F0, D_801DD920, 100, 2);
    entity = effectSpawnTask(&D_801DD9F0, func_801AF660, 100, NULL);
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
        func_800C3BE0(D_801AFB6C);
        func_800BB084(D_801AFD60);
    }
    D_801DD230 = D_801AFD60;
    D_801DD908 = D_801DD230;
    D_801DD230 += EFFECT_BANK_SIZE;
    D_801DD910 = D_801DD230;
    D_801DD90C = D_801DD230;
    D_801DD230 += EFFECT_BANK_SIZE;
    D_801DD914 = D_801DD230;
    func_800B2A00(&D_801DDB60, D_801DDA00, 88, 4);
    func_800B2A00(&D_801DD380, D_801DD2A0, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801DD640, 676, 1);
    func_800B2A00(&D_801DFA60, D_801DF760, 380, 2);
    func_800B2A00(&D_801DF330, D_801DE570, 176, 20);
    func_800B2A00(&D_801DF600, D_801DF340, 88, 8);
    func_800B2A00(&D_801DD610, D_801DD390, 64, 10);
    func_800B2A00(&D_801DF750, D_801DF610, 320, 1);
    return &D_801DD9F0;
}

s32 func_801A027C(s16 arg0) {
    s32 changed = 0;

    if (D_801AF9BC->unk44 == D_801AF9BC->unk40 && D_801AF9BC->unk44 == arg0 - 1) {
        D_801AF9BC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02C0(EffectEntity *entity) {
    D_801AF9BC->unk46++;
    if (D_801AF9BC->unk40 != D_801AF9BC->unk42) {
        D_801AF9BC->unk40 = D_801AF9BC->unk42;
        D_801AF9BC->unk46 = 0;
        func_801AF194(entity);
    }
    if (D_801AF9BC->unk42 != D_801AF9BC->unk44) {
        D_801AF9BC->unk42 = D_801AF9BC->unk44;
        func_801AF18C(entity);
    }
}

s32 func_801A0344(s16 arg0) {
    return D_801AF9BC->unk40 >= arg0;
}

s32 func_801A0364(s16 arg0) {
    return D_801AF9BC->unk42 >= arg0;
}

void func_801A0384(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03B8(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03F8(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0458(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04B4(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A051C(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0580(void) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E0(void) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A063C(s16 arg0) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06AC(s16 arg0) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0718(s16 arg0) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0788(s16 arg0) {
    D_801AF9BC_Struct *state = D_801AF9BC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
