/**
 * @file effect_116.c
 * @brief Quezacotl Summon (Thunder Storm)
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_116.h"
#include "effect/effect_116_30F0.h"

// The mesh stream has one count word for each kind of primitive, and the first six kinds are skipped.
#define FUNC_80190FC0_SKIPPED_COUNTS 6

extern D_801B364C_Struct *D_801B364C;

static void func_801900A0(s32 arg0);

EffectTri *func_801905E8(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

EffectTri *func_80190A80(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    return func_8019B25C(arg0);
}

static void func_80190020(void) {
    func_800C5338(0x1);
}

void func_80190040(void) {
    func_800C5338(0);
}

void func_80190060(D_801B364C_Struct *arg0) {
    D_801B364C = arg0;
    D_801B364C->unk0 = 0;
    D_801B364C->unk1 = 0;
    D_801B364C->unk3 = D_801B364C->unk4 = 0;
    D_801B364C->unk2 = 1;
    D_8019B3C8 = 0;
}

static void func_801900A0(s32 arg0) {
    D_801B364C_Entry *entry = &D_801B364C->unk8[D_801B364C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B364C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B364C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B364C->unk2);
        D_801B364C->unk1 = entry->unk0 - 3;
    } else if (entry->unk0 == 16) {
        func_800BB084(D_801B3648->unk2C6A4);
        func_800BB084(D_801B3648->unk348C4);
        func_800BB084(D_801B3648->unk38AE4);
        D_801B364C->unk1 = 0;
    } else {
        D_801B364C->unk1 = 0;
    }
    D_801B364C->unk4++;
    D_801B364C->unk0 = 0;
}

void func_801901C0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B364C_Struct *queue = D_801B364C;
    D_801B364C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801901F8(void) {
    D_801B364C_Entry *entry;

    if (D_801B364C->unk0 == 0) {
        if (D_801B364C->unk4 < D_801B364C->unk3) {
            entry = &D_801B364C->unk8[D_801B364C->unk4];
            if (D_801B364C->unk1 != 0) {
                D_801B364C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801900A0);
                D_801B364C->unk0 = 1;
            }
        } else if (D_801B364C->unk1 != 0) {
            D_801B364C->unk1--;
        }
    }
}

s32 func_801902A4(void) {
    if (D_801B364C->unk3 != D_801B364C->unk4 || D_801B364C->unk0 != 0 || D_801B364C->unk2 == 0 || D_801B364C->unk1 != 0) {
        func_801901F8();
        func_80190020();
        D_8019B3C8 = 1;
        return 1;
    }
    func_80190040();
    D_8019B3C8 = 0;
    D_801B364C->unk3 = D_801B364C->unk4 = 0;
    D_801B364C->unk2 = 1;
    return 0;
}

s32 func_8019035C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B364C->unk4 && D_801B364C->unk2 != 0 && D_801B364C->unk1 == 0) || arg0 + 1 < D_801B364C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801901F8();
    }
    if (passed != 0) {
        func_80190040();
    } else {
        func_80190020();
    }
    D_8019B3C8 = passed == 0;
    return passed;
}

s32 func_8019041C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B364C->unk4 && D_801B364C->unk2 != 0 && D_801B364C->unk1 == 0) || arg0 + 1 < D_801B364C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801901F8();
    }
    return passed;
}

void func_801904B0(void) {
    s32 i;

    for (i = 0; i < D_801B1770->anims->unk010; i++) {
        D_800EF2D0[D_801B1770->anims->parts[i].half[0].unk0].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
}

void func_8019054C(void) {
    s32 i;

    for (i = 0; i < D_801B1770->anims->unk010; i++) {
        D_800EF2D0[D_801B1770->anims->parts[i].half[0].unk0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
}

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_801905E8);

INCLUDE_ASM("asm/ovl/effect_116/nonmatchings/effect_116", func_80190A80);

EffectTri *func_80190FC0(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + *arg0->unk0) + FUNC_80190FC0_SKIPPED_COUNTS;
    arg3 = func_801905E8(arg0, arg1, arg2, arg3);
    return func_80190A80(arg0, arg1, arg2, arg3);
}
