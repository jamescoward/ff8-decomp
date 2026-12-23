/**
 * @file effect_251_4158.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_251_4158.h"
#include "effect/lib/func_801A0370.h"
#include "battle/bc_object1.h"

#define FUNC_801A4B0C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A4B0C_arg1;

#define FUNC_801A4AA4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A4AA4_arg1;

void func_801A53C0(void);

static void func_801A53A0(void);

void func_801A5420(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B6D20_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B6D20_Entry unk8[0];
} D_801B6D20_Struct;

extern D_801B6D20_Struct *D_801B6D20;

void func_801A5528(void);

void func_801A4158(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_801A427C(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A430C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4410);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4924);

static void func_801A4AA4(s32 arg0, func_801A4AA4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A4AA4_END) {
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

static void func_801A4B0C(s32 arg0, func_801A4B0C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A4B0C_END) {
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

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4D80);

static void func_801A53A0(void) {
    func_800C5338(0x1);
}

void func_801A53C0(void) {
    func_800C5338(0);
}

void func_801A53E0(D_801B6D20_Struct *arg0) {
    D_801B6D20 = arg0;
    D_801B6D20->unk0 = 0;
    D_801B6D20->unk1 = 0;
    D_801B6D20->unk3 = D_801B6D20->unk4 = 0;
    D_801B6D20->unk2 = 1;
    D_801A7274 = 0;
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5420);

void func_801A54F0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B6D20_Struct *queue = D_801B6D20;
    D_801B6D20_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5528(void) {
    D_801B6D20_Entry *entry;

    if (D_801B6D20->unk0 == 0) {
        if (D_801B6D20->unk4 < D_801B6D20->unk3) {
            entry = &D_801B6D20->unk8[D_801B6D20->unk4];
            if (D_801B6D20->unk1 != 0) {
                D_801B6D20->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5420);
                D_801B6D20->unk0 = 1;
            }
        } else if (D_801B6D20->unk1 != 0) {
            D_801B6D20->unk1--;
        }
    }
}

s32 func_801A55D4(void) {
    if (D_801B6D20->unk3 != D_801B6D20->unk4 || D_801B6D20->unk0 != 0 || D_801B6D20->unk2 == 0 || D_801B6D20->unk1 != 0) {
        func_801A5528();
        func_801A53A0();
        D_801A7274 = 1;
        return 1;
    }
    func_801A53C0();
    D_801A7274 = 0;
    D_801B6D20->unk3 = D_801B6D20->unk4 = 0;
    D_801B6D20->unk2 = 1;
    return 0;
}

s32 func_801A568C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B6D20->unk4 && D_801B6D20->unk2 != 0 && D_801B6D20->unk1 == 0) || arg0 + 1 < D_801B6D20->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5528();
    }
    if (passed != 0) {
        func_801A53C0();
    } else {
        func_801A53A0();
    }
    D_801A7274 = passed == 0;
    return passed;
}

s32 func_801A574C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B6D20->unk4 && D_801B6D20->unk2 != 0 && D_801B6D20->unk1 == 0) || arg0 + 1 < D_801B6D20->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5528();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A57E0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A584C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A58F8);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A592C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A595C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5A18);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5B28);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5C20);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5E0C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A603C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A6D88);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A716C);
