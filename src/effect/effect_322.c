/**
 * @file effect_322.c
 * @brief Zan
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_322_341C.h"
#include "effect/effect_322.h"
#include "battle/bc_object1.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

void func_801A0058(s32 arg0);

extern D_801A7918_Struct *D_801A7918;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A46CC(arg0);
}

void func_801A0020_322(D_801A7918_Struct *arg0) {
    D_801A7918 = arg0;
    arg0->unk0 = 0;
    D_801A7918->unk1 = 0;
    D_801A7918->unk3 = D_801A7918->unk4 = 0;
    D_801A7918->unk2 = 1;
}

void func_801A0058(s32 arg0) {
    D_801A7918_Entry *entry = &D_801A7918->unk8[D_801A7918->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801A7918->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801A7918->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801A7918->unk2);
        D_801A7918->unk1 = entry->unk0 - 3;
    } else {
        D_801A7918->unk1 = 0;
    }
    D_801A7918->unk4++;
    D_801A7918->unk0 = 0;
}

void func_801A0128(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A7918_Struct *queue = D_801A7918;
    D_801A7918_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A0160(void) {
    D_801A7918_Entry *entry;

    if (D_801A7918->unk0 == 0) {
        if (D_801A7918->unk4 < D_801A7918->unk3) {
            entry = &D_801A7918->unk8[D_801A7918->unk4];
            if (D_801A7918->unk1 != 0) {
                D_801A7918->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A0058);
                D_801A7918->unk0 = 1;
            }
        } else if (D_801A7918->unk1 != 0) {
            D_801A7918->unk1--;
        }
    }
}

s32 func_801A020C(void) {
    if (D_801A7918->unk3 != D_801A7918->unk4 || D_801A7918->unk0 != 0 || D_801A7918->unk2 == 0 || D_801A7918->unk1 != 0) {
        func_801A0160();
        return 1;
    }
    D_801A7918->unk3 = D_801A7918->unk4 = 0;
    D_801A7918->unk2 = 1;
    return 0;
}

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A7918->unk4 && D_801A7918->unk2 != 0 && D_801A7918->unk1 == 0) || arg0 + 1 < D_801A7918->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A7918->unk4 && D_801A7918->unk2 != 0 && D_801A7918->unk1 == 0) || arg0 + 1 < D_801A7918->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}
