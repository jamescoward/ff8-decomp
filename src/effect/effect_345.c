/**
 * @file effect_345.c
 * @brief LV5 Death
 */
#include "common.h"
#include "effect/effect_345_BA54.h"
#include "character.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_345_C564.h"
#include "effect/effect_345_1EF4.h"
#include "effect/effect_345.h"

extern u8 D_801E3624[];

extern u8 D_801DFF64[];

extern u8 D_801DFAF4[];

extern u8 D_801DEF84[];

extern func_800B2A84_List D_801DEF74;

extern u8 D_801DEEA4[];

extern u8 D_801DE3E4[];

extern u8 D_801DE134[];

extern u8 D_801DE044[];

extern s32 D_801DDFC8;

extern u8 D_801B0138[];

void *func_801A0000(EffectAnimSet *animSet) {
    u8 *bank0;
    EffectEntity *entity;
    u8 *bank1;
    u8 *frames;

    D_801DDFC4 = 0;
    D_801DDFC8 = 0;
    func_800B2A00(&D_801DEF74, D_801DEEA4, 0x64, 2);
    entity = effectSpawnTask(&D_801DEF74, func_801AFB30, 0x64, NULL);
    entity->animSet = animSet;
    entity->unk02C = animSet->anims[entity->unk02A].unk000;
    entity->unk02D =
        entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = animSet->anims->unk010;
    entity->unk058 = animSet->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(animSet->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801B0138);
        func_800BB084(D_801B1118);
    }
    D_801DDFD4 = D_801B1118;
    bank0 = D_801B1118;
    D_801DEE8C = bank0;
    bank1 = bank0 + 0xE000;
    D_801DEE94 = (s32)(bank0 + 0xE000);
    D_801DDFD4 = bank0 + 0xE000;
    frames = bank1;
    D_801DEE90 = frames;
    frames += 0xE000;
    D_801DDFD4 = frames;
    D_801DEE98 = (s32)frames;
    func_800B2A00(&D_801DF0E4, D_801DEF84, 0x58, 4);
    func_800B2A00(&D_801DE124, D_801DE044, 0x48, 3);
    func_800B2A00(&g_effectChildPool, D_801DE3E4, 0x2A4, 4);
    func_800B2A00(&D_801DFF54, D_801DFAF4, 0x70, 0xA);
    func_800B2A00(&D_801E3614, D_801DFF64, 0x118, 0x32);
    func_800B2A00(&D_801DE3B4, D_801DE134, 0x40, 0xA);
    func_800B2A00(&D_801E39E4, D_801E3624, 0x140, 3);
    return &D_801DEF74;
}

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AFE80->unk44 == D_801AFE80->unk40 && D_801AFE80->unk44 == arg0 - 1) {
        D_801AFE80->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A4(EffectEntity *entity) {
    D_801AFE80->unk46++;
    if (D_801AFE80->unk40 != D_801AFE80->unk42) {
        D_801AFE80->unk40 = D_801AFE80->unk42;
        D_801AFE80->unk46 = 0;
        func_801AF708(entity);
    }
    if (D_801AFE80->unk42 != D_801AFE80->unk44) {
        D_801AFE80->unk42 = D_801AFE80->unk44;
        func_801AF700(entity);
    }
}

s32 func_801A0328(s16 arg0) {
    return D_801AFE80->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AFE80->unk42 >= arg0;
}

void func_801A0368(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A039C(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03DC(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFE80_Struct *state = D_801AFE80;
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
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFE80_Struct *state = D_801AFE80;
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
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0500(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0564(void) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C4(void) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0620(s16 arg0) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0690(s16 arg0) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06FC(s16 arg0) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A076C(s16 arg0) {
    D_801AFE80_Struct *state = D_801AFE80;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
