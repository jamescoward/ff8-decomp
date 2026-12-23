#include "common.h"
#include "effect/effect_303_30B0.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801A92A4_Struct;

extern D_801A92A4_Struct *D_801A92A4;

void func_801A41C4(void);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A30B0);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A30DC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3484);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3810);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3AB8);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3E90);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4084);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A40BC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A418C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A41C4);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4270);

static s32 func_801A42F8(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

static s32 func_801A438C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4420);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4FDC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A518C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A530C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A559C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5690);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5738);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5850);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5AA8);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5B68);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5F90);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A61D8);
