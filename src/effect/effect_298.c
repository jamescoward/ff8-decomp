#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_298_3408.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801AF9AC_Struct;

extern D_801AF9AC_Struct *D_801AF9AC;

void func_801A0160(void);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A7304(arg0);
}

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298", func_801A020C);

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AF9AC->unk4 && D_801AF9AC->unk2 != 0 && D_801AF9AC->unk1 == 0) || arg0 + 1 < D_801AF9AC->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AF9AC->unk4 && D_801AF9AC->unk2 != 0 && D_801AF9AC->unk1 == 0) || arg0 + 1 < D_801AF9AC->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}
