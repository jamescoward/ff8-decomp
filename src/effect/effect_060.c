#include "common.h"
#include "effect/effect_060_D420.h"
#include "character.h"
#include "effect/effect_060.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_060_1ED8.h"
#include "effect/effect_060_6CB0.h"
#include "effect/effect_060_B444.h"
#include "effect/effect_060_C5E4.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D8700 = 0;
    D_801D8704 = 0;
    func_800B2A00(&D_801D9170, D_801D90A0, 100, 2);
    entity = effectSpawnTask(&D_801D9170, func_801AF3CC, 100, NULL);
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
        func_800C3BE0(D_801AF9B0);
        func_800BB084(D_801AFCC4);
    }
    D_801D8710 = D_801AFCC4;
    D_801D9088 = D_801D8710;
    D_801D8710 += EFFECT_BANK_SIZE;
    D_801D9090 = D_801D8710;
    D_801D908C = D_801D8710;
    D_801D8710 += EFFECT_BANK_SIZE;
    D_801D9094 = D_801D8710;
    func_800B2A00(&D_801D92E0, D_801D9180, 88, 4);
    func_800B2A00(&D_801D8860, D_801D8780, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801D8B20, 676, 2);
    func_800B2A00(&D_801DB6E0, D_801DB230, 396, 3);
    func_800B2A00(&D_801DB220, D_801D96C0, 140, 50);
    func_800B2A00(&D_801D8AF0, D_801D8870, 64, 10);
    return &D_801D9170;
}

s32 func_801A0244(s16 arg0) {
    s32 changed = 0;

    if (D_801AF71C->unk44 == D_801AF71C->unk40 && D_801AF71C->unk44 == arg0 - 1) {
        D_801AF71C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A0288(EffectEntity *entity) {
    D_801AF71C->unk46++;
    if (D_801AF71C->unk40 != D_801AF71C->unk42) {
        D_801AF71C->unk40 = D_801AF71C->unk42;
        D_801AF71C->unk46 = 0;
        func_801AEEBC(entity);
    }
    if (D_801AF71C->unk42 != D_801AF71C->unk44) {
        D_801AF71C->unk42 = D_801AF71C->unk44;
        func_801AEEB4(entity);
    }
}

s32 func_801A030C(s16 arg0) {
    return D_801AF71C->unk40 >= arg0;
}

s32 func_801A032C(s16 arg0) {
    return D_801AF71C->unk42 >= arg0;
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
    D_801AF71C_Struct *state = D_801AF71C;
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
    D_801AF71C_Struct *state = D_801AF71C;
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
    D_801AF71C_Struct *state = D_801AF71C;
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
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0548(void) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05A8(void) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0604(s16 arg0) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0674(s16 arg0) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06E0(s16 arg0) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0750(s16 arg0) {
    D_801AF71C_Struct *state = D_801AF71C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
