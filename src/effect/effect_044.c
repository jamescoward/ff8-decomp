/**
 * @file effect_044.c
 * @brief Junk
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_044.h"
#include "effect/effect_044_131C.h"
#include "battle/bc_object1.h"

void func_801A0058(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B06B4_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B06B4_Entry unk8[0];
} D_801B06B4_Struct;

extern D_801B06B4_Struct *D_801B06B4;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A25A0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0058);

void func_801A0128(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B06B4_Struct *queue = D_801B06B4;
    D_801B06B4_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A0160(void) {
    D_801B06B4_Entry *entry;

    if (D_801B06B4->unk0 == 0) {
        if (D_801B06B4->unk4 < D_801B06B4->unk3) {
            entry = &D_801B06B4->unk8[D_801B06B4->unk4];
            if (D_801B06B4->unk1 != 0) {
                D_801B06B4->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A0058);
                D_801B06B4->unk0 = 1;
            }
        } else if (D_801B06B4->unk1 != 0) {
            D_801B06B4->unk1--;
        }
    }
}

s32 func_801A020C(void) {
    if (D_801B06B4->unk3 != D_801B06B4->unk4 || D_801B06B4->unk0 != 0 || D_801B06B4->unk2 == 0 || D_801B06B4->unk1 != 0) {
        func_801A0160();
        return 1;
    }
    D_801B06B4->unk3 = D_801B06B4->unk4 = 0;
    D_801B06B4->unk2 = 1;
    return 0;
}

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B06B4->unk4 && D_801B06B4->unk2 != 0 && D_801B06B4->unk1 == 0) || arg0 + 1 < D_801B06B4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B06B4->unk4 && D_801B06B4->unk2 != 0 && D_801B06B4->unk1 == 0) || arg0 + 1 < D_801B06B4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}
