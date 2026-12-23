/**
 * @file effect_070_5440.c
 * @brief Shockwave Pulsar
 */
#include "common.h"
#include "effect/effect_070_5440.h"
#include "battle/bc_object1.h"

void func_801A5478(s32 arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B8CDC_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B8CDC_Struct_Unk8 unk8[1];
} D_801B8CDC_Struct;

extern D_801B8CDC_Struct *D_801B8CDC;

void func_801A5580(void);

void func_801A5440(D_801B8CDC_Struct *arg0) {
    D_801B8CDC = arg0;
    arg0->unk0 = 0;
    D_801B8CDC->unk1 = 0;
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
}

void func_801A5478(s32 arg0) {
    D_801B8CDC_Struct_Unk8 *entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B8CDC->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B8CDC->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B8CDC->unk2);
        D_801B8CDC->unk1 = entry->unk0 - 3;
    } else {
        D_801B8CDC->unk1 = 0;
    }
    D_801B8CDC->unk4++;
    D_801B8CDC->unk0 = 0;
}

void func_801A5548(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B8CDC_Struct *list = D_801B8CDC;
    D_801B8CDC_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5580(void) {
    D_801B8CDC_Struct_Unk8 *entry;

    if (D_801B8CDC->unk0 != 0) {
        return;
    }
    if (D_801B8CDC->unk4 < D_801B8CDC->unk3) {
        entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];
        if (D_801B8CDC->unk1 != 0) {
            D_801B8CDC->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5478);
            D_801B8CDC->unk0 = 1;
        }
    } else if (D_801B8CDC->unk1 != 0) {
        D_801B8CDC->unk1--;
    }
}

s32 func_801A562C(void) {
    if (D_801B8CDC->unk3 != D_801B8CDC->unk4 || D_801B8CDC->unk0 != 0 || D_801B8CDC->unk2 == 0 || D_801B8CDC->unk1 != 0) {
        func_801A5580();
        return 1;
    }
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
    return 0;
}

static s32 func_801A56B4(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

static s32 func_801A5748(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A57DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5814);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5850);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A58A8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5964);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5A34);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5A6C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5EE4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A60BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A613C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61F4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A62D0);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6394);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A64FC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A65DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6800);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A69F8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6A68);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6D08);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6F64);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A705C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A7DB8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A82A8);
