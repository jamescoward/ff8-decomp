/**
 * @file effect_291_2990.c
 * @brief Pandemona Summon (Tornado Zone)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_291_2990.h"
#include "battle/bc_object1.h"

#define FUNC_80193194_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193194_arg1;

#define FUNC_8019312C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019312C_arg1;

void func_80193A48(void);

static void func_80193A28(void);

void func_80193AA8(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B3C64_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B3C64_Entry unk8[0];
} D_801B3C64_Struct;

extern D_801B3C64_Struct *D_801B3C64;

void func_80193BB0(void);

void func_80192990(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_80192A20(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80192B24);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80192FAC);

static void func_8019312C(s32 arg0, func_8019312C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019312C_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_80193194(s32 arg0, func_80193194_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80193194_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801931FC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193408);

static void func_80193A28(void) {
    func_800C5338(0x1);
}

void func_80193A48(void) {
    func_800C5338(0);
}

void func_80193A68(D_801B3C64_Struct *arg0) {
    D_801B3C64 = arg0;
    D_801B3C64->unk0 = 0;
    D_801B3C64->unk1 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    D_8019B358 = 0;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193AA8);

void func_80193B78(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B3C64_Struct *queue = D_801B3C64;
    D_801B3C64_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80193BB0(void) {
    D_801B3C64_Entry *entry;

    if (D_801B3C64->unk0 == 0) {
        if (D_801B3C64->unk4 < D_801B3C64->unk3) {
            entry = &D_801B3C64->unk8[D_801B3C64->unk4];
            if (D_801B3C64->unk1 != 0) {
                D_801B3C64->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80193AA8);
                D_801B3C64->unk0 = 1;
            }
        } else if (D_801B3C64->unk1 != 0) {
            D_801B3C64->unk1--;
        }
    }
}

s32 func_80193C5C(void) {
    if (D_801B3C64->unk3 != D_801B3C64->unk4 || D_801B3C64->unk0 != 0 || D_801B3C64->unk2 == 0 || D_801B3C64->unk1 != 0) {
        func_80193BB0();
        func_80193A28();
        D_8019B358 = 1;
        return 1;
    }
    func_80193A48();
    D_8019B358 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    return 0;
}

s32 func_80193D14(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    if (passed != 0) {
        func_80193A48();
    } else {
        func_80193A28();
    }
    D_8019B358 = passed == 0;
    return passed;
}

s32 func_80193DD4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193E68);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019406C);

static void func_80194100(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80194130(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194190);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194424);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801944D0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194604);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801946D0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801947A0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194864);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194928);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194A6C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194B88);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194C4C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194FCC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195288);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801952B0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019535C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801955A8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801955B0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195624);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195678);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195A14);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195AD8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195C28);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195D10);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195DC8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801962C4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801968D8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801969A8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196A1C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D18);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D8C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801970D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80197190);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801973D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AAE0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB08);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB2C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019B1B8);
