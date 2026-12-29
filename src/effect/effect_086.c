/**
 * @file effect_086.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_086.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_086_7478.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_086_1F10.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0xE000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E2694 = 0;
    D_801E2698 = 0;
    func_800B2A00(&D_801E2D74, D_801E2CA4, 100, 2);
    entity = effectSpawnTask(&D_801E2D74, func_801ADB30, 100, NULL);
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
        func_800C3BE0(D_801B2718);
        func_800BB084(D_801B2938);
    }
    D_801E26A4 = D_801B2938;
    D_801E2C8C = D_801E26A4;
    D_801E26A4 += EFFECT_BANK_SIZE;
    D_801E2C94 = D_801E26A4;
    D_801E2C90 = D_801E26A4;
    D_801E26A4 += EFFECT_BANK_SIZE;
    D_801E2C98 = D_801E26A4;
    func_800B2A00(&D_801E2EE4, D_801E2D84, 88, 4);
    func_800B2A00(&D_801E29E4, D_801E2904, 72, 3);
    func_800B2A00(&D_801E9244, D_801E7864, 1104, 6);
    func_800B2A00(&D_801E5334, D_801E3174, 144, 60);
    func_800B2A00(&D_801E76E4, D_801E5344, 152, 60);
    func_800B2A00(&D_801E2C74, D_801E29F4, 64, 10);
    func_800B2A00(&D_801E7854, D_801E76F4, 352, 1);
    func_800B2A00(&D_801E2894, D_801E2834, 48, 2);
    return &D_801E2D74;
}

s32 func_801A027C(s16 arg0) {
    s32 changed = 0;

    if (D_801ADEFC->unk44 == D_801ADEFC->unk40 && D_801ADEFC->unk44 == arg0 - 1) {
        D_801ADEFC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02C0(EffectEntity *entity) {
    D_801ADEFC->unk46++;
    if (D_801ADEFC->unk40 != D_801ADEFC->unk42) {
        D_801ADEFC->unk40 = D_801ADEFC->unk42;
        D_801ADEFC->unk46 = 0;
        func_801AD67C(entity);
    }
    if (D_801ADEFC->unk42 != D_801ADEFC->unk44) {
        D_801ADEFC->unk42 = D_801ADEFC->unk44;
        func_801AD674(entity);
    }
}

s32 func_801A0344(s16 arg0) {
    return D_801ADEFC->unk40 >= arg0;
}

s32 func_801A0364(s16 arg0) {
    return D_801ADEFC->unk42 >= arg0;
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
    D_801ADEFC_Struct *state = D_801ADEFC;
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
    D_801ADEFC_Struct *state = D_801ADEFC;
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
    D_801ADEFC_Struct *state = D_801ADEFC;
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
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0580(void) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E0(void) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A063C(s16 arg0) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06AC(s16 arg0) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0718(s16 arg0) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0788(s16 arg0) {
    D_801ADEFC_Struct *state = D_801ADEFC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
