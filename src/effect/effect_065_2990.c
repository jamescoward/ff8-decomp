/**
 * @file effect_065_2990.c
 * @brief Great Attractor
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_065_2990.h"
#include "effect/lib/func_801A0370.h"
#include "battle/bc_object1.h"

#define FUNC_801A3248_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A3248_arg1;

#define FUNC_801A31E0_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A31E0_arg1;

void func_801A3AFC(void);

static void func_801A3ADC(void);

extern s32 D_801B1B10;

void func_801A3B5C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B1C78_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B1C78_Entry unk8[0];
} D_801B1C78_Struct;

extern D_801B1C78_Struct *D_801B1C78;

void func_801A3C64(void);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A2990);

void func_801A2A20(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A2AB0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A3060);

static void func_801A31E0(s32 arg0, func_801A31E0_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A31E0_END) {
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

static void func_801A3248(s32 arg0, func_801A3248_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A3248_END) {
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

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A32B0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A34BC);

static void func_801A3ADC(void) {
    func_800C5338(0x1);
}

void func_801A3AFC(void) {
    func_800C5338(0);
}

void func_801A3B1C(D_801B1C78_Struct *arg0) {
    D_801B1C78 = arg0;
    D_801B1C78->unk0 = 0;
    D_801B1C78->unk1 = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    D_801AAF4C = 0;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A3B5C);

void func_801A3C2C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B1C78_Struct *queue = D_801B1C78;
    D_801B1C78_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3C64(void) {
    D_801B1C78_Entry *entry;

    if (D_801B1C78->unk0 == 0) {
        if (D_801B1C78->unk4 < D_801B1C78->unk3) {
            entry = &D_801B1C78->unk8[D_801B1C78->unk4];
            if (D_801B1C78->unk1 != 0) {
                D_801B1C78->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3B5C);
                D_801B1C78->unk0 = 1;
            }
        } else if (D_801B1C78->unk1 != 0) {
            D_801B1C78->unk1--;
        }
    }
}

s32 func_801A3D10(void) {
    if (D_801B1C78->unk3 != D_801B1C78->unk4 || D_801B1C78->unk0 != 0 || D_801B1C78->unk2 == 0 || D_801B1C78->unk1 != 0) {
        func_801A3C64();
        func_801A3ADC();
        D_801AAF4C = 1;
        return 1;
    }
    func_801A3AFC();
    D_801AAF4C = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    return 0;
}

s32 func_801A3DC8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    if (passed != 0) {
        func_801A3AFC();
    } else {
        func_801A3ADC();
    }
    D_801AAF4C = passed == 0;
    return passed;
}

s32 func_801A3E88(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A3F1C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4204);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A42C0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4390);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A43F8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A442C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A445C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4494);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A44D0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4510);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4568);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A46A8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A47CC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4880);

static void func_801A4974(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A49FC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4AB4);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4B08);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4BD0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4E14);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4E88);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4EDC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A52F4);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A53BC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5404);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A587C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5A64);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5AF8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5B38);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5B88);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5C1C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5EA8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5FF8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6090);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6148);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A61E0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6850);

static s32 func_801A6A80(void) {

    D_801B1B10 = (D_801B1B10 * 128 - D_801B1B10 - D_801B1B10 - D_801B1B10 + 14) & 0x7FFF;
    return D_801B1B10;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6AAC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6F54);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A70EC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7298);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A75D0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A766C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A772C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A77D8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A789C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A79E0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7A64);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7DD0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A8020);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A82A0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A830C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A8400);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801AA928);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801AAE78);
