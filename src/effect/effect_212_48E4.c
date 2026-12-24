/**
 * @file effect_212_48E4.c
 * @brief Burning Rave (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_212_48E4.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"

extern BattleEffectSlot *D_801D36D4;

void func_801A491C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801D376C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801D376C_Entry unk8[0];
} D_801D376C_Struct;

extern D_801D376C_Struct *D_801D376C;

void func_801A4A24(void);

void func_801A48E4(D_801D376C_Struct *arg0) {
    D_801D376C = arg0;
    arg0->unk0 = 0;
    D_801D376C->unk1 = 0;
    D_801D376C->unk3 = D_801D376C->unk4 = 0;
    D_801D376C->unk2 = 1;
}

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A491C);

void func_801A49EC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801D376C_Struct *queue = D_801D376C;
    D_801D376C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A4A24(void) {
    D_801D376C_Entry *entry;

    if (D_801D376C->unk0 == 0) {
        if (D_801D376C->unk4 < D_801D376C->unk3) {
            entry = &D_801D376C->unk8[D_801D376C->unk4];
            if (D_801D376C->unk1 != 0) {
                D_801D376C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A491C);
                D_801D376C->unk0 = 1;
            }
        } else if (D_801D376C->unk1 != 0) {
            D_801D376C->unk1--;
        }
    }
}

s32 func_801A4AD0(void) {
    if (D_801D376C->unk3 != D_801D376C->unk4 || D_801D376C->unk0 != 0 || D_801D376C->unk2 == 0 || D_801D376C->unk1 != 0) {
        func_801A4A24();
        return 1;
    }
    D_801D376C->unk3 = D_801D376C->unk4 = 0;
    D_801D376C->unk2 = 1;
    return 0;
}

s32 func_801A4B58(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

s32 func_801A4BEC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4C80);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4CB8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4CF8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4D58);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4F44);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4F94);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5028);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A51F8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A53B0);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A556C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5590);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A55B4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A55D8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A576C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A58E4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A59F4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5B10);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5C2C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5D84);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5E7C);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A62C4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A63BC);

void func_801A65E0(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801D36D4->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801D36D4->unk060);
    CompMatrix(&D_801D36D4->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A66D4);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A7AF8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A80F4);
