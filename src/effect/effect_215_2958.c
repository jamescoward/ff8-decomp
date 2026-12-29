/**
 * @file effect_215_2958.c
 * @brief My Final Heaven (Zell's Finisher)
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801C1570_Entry;

extern D_801C1570_Entry D_801C1570[];

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A544C_vec;

typedef struct {
    /** 0x0 */ func_801A544C_vec unk0;
    /** 0x6 */ func_801A544C_vec unk6;
} func_801A544C_arg0;

#define FUNC_801A38D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A38D4_arg1;

#define FUNC_801A386C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A386C_arg1;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C156C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C156C_Entry unk8[0];
} D_801C156C_Struct;

extern D_801C156C_Struct *D_801C156C;

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A2958);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A29D0);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A2A4C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A2AC4);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A2B50);

void func_801A2BDC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A2CE0);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A3164);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A36F0);

static void func_801A386C(s32 arg0, func_801A386C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A386C_END) {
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

static void func_801A38D4(s32 arg0, func_801A38D4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A38D4_END) {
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

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A393C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A3B28);

void func_801A40E4(D_801C156C_Struct *arg0) {
    D_801C156C = arg0;
    arg0->unk0 = 0;
    D_801C156C->unk1 = 0;
    D_801C156C->unk3 = D_801C156C->unk4 = 0;
    D_801C156C->unk2 = 1;
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A411C);

void func_801A41E8(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C156C_Struct *queue = D_801C156C;
    D_801C156C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4220);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A42C8);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4350);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A43E0);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4470);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4518);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A45BC);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4650);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4678);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4714);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A493C);

static void func_801A4944(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801C1570_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801C1570[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A49B8);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4A0C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4D9C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4E84);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A4FE8);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A51D0);

void func_801A544C(func_801A544C_arg0 *arg0, func_801A544C_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A5544);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A6BA4);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A6C78);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215_2958", func_801A72C0);
