/**
 * @file effect_140_2990.c
 * @brief Phoenix Pinion (Rebirth Flame)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_140_2990.h"
#include "battle/bc_object1.h"

#define FUNC_801932D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801932D4_arg1;

#define FUNC_8019326C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019326C_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80193B68_arg2;

void func_801947AC(void);

static void func_8019478C(void);

void func_8019480C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B28C0_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B28C0_Entry unk8[0];
} D_801B28C0_Struct;

extern D_801B28C0_Struct *D_801B28C0;

void func_80194968(void);

void func_80192990(MATRIX *arg0, MATRIX *arg1) {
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

void func_80192AB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192B44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80192C48);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801930EC);

static void func_8019326C(s32 arg0, func_8019326C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019326C_END) {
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

static void func_801932D4(s32 arg0, func_801932D4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801932D4_END) {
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

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019333C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193548);

static void func_80193B68(BattleEffectSlot *arg0, EffectMesh *arg1, func_80193B68_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80193BE4(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80193C14(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193C74);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193D6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801942F8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801944A8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801946B4);

static void func_8019478C(void) {
    func_800C5338(0x1);
}

void func_801947AC(void) {
    func_800C5338(0);
}

void func_801947CC(D_801B28C0_Struct *arg0) {
    D_801B28C0 = arg0;
    D_801B28C0->unk0 = 0;
    D_801B28C0->unk1 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    D_80197584 = 0;
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019480C);

void func_80194930(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B28C0_Struct *queue = D_801B28C0;
    D_801B28C0_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80194968(void) {
    D_801B28C0_Entry *entry;

    if (D_801B28C0->unk0 == 0) {
        if (D_801B28C0->unk4 < D_801B28C0->unk3) {
            entry = &D_801B28C0->unk8[D_801B28C0->unk4];
            if (D_801B28C0->unk1 != 0) {
                D_801B28C0->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_8019480C);
                D_801B28C0->unk0 = 1;
            }
        } else if (D_801B28C0->unk1 != 0) {
            D_801B28C0->unk1--;
        }
    }
}

s32 func_80194A14(void) {
    if (D_801B28C0->unk3 != D_801B28C0->unk4 || D_801B28C0->unk0 != 0 || D_801B28C0->unk2 == 0 || D_801B28C0->unk1 != 0) {
        func_80194968();
        func_8019478C();
        D_80197584 = 1;
        return 1;
    }
    func_801947AC();
    D_80197584 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    return 0;
}

s32 func_80194ACC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    if (passed != 0) {
        func_801947AC();
    } else {
        func_8019478C();
    }
    D_80197584 = passed == 0;
    return passed;
}

s32 func_80194B8C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    return passed;
}

void func_80194C20(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194CD8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194DFC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194F6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195064);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801953D4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195830);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195868);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195970);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195B5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195BB0);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80196D5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80197050);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801973F4);
