/**
 * @file effect_216_6F7C.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_216_6F7C.h"
#include "battle/bc_object1.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

extern s32 D_801AF708[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ s8 unk1C;
    /** 0x1D */ s8 unk1D;
    /** 0x1E */ s8 unk1E;
    /** 0x1F */ s8 unk1F;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x2];
} func_801A5028_arg0;

s32 func_801A7D10(func_801A5028_arg0 *arg0, s32 *arg1);

extern s16 D_801C3C50;

extern SVECTOR D_801C3C4C;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A9D8C_arg1;

POLY_F4 *func_801A7628(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A8364_vec;

typedef struct {
    /** 0x0 */ func_801A8364_vec unk0;
    /** 0x6 */ func_801A8364_vec unk6;
} func_801A8364_arg0;

void func_801A6FB4(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C3C48_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C3C48_Entry unk8[0];
} D_801C3C48_Struct;

extern D_801C3C48_Struct *D_801C3C48;

void func_801A70BC(void);

void func_801A6F7C(D_801C3C48_Struct *arg0) {
    D_801C3C48 = arg0;
    arg0->unk0 = 0;
    D_801C3C48->unk1 = 0;
    D_801C3C48->unk3 = D_801C3C48->unk4 = 0;
    D_801C3C48->unk2 = 1;
}

void func_801A6FB4(s32 arg0) {
    D_801C3C48_Entry *entry = &D_801C3C48->unk8[D_801C3C48->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801C3C48->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801C3C48->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801C3C48->unk2);
        D_801C3C48->unk1 = entry->unk0 - 3;
    } else {
        D_801C3C48->unk1 = 0;
    }
    D_801C3C48->unk4++;
    D_801C3C48->unk0 = 0;
}

void func_801A7084(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C3C48_Struct *queue = D_801C3C48;
    D_801C3C48_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A70BC(void) {
    D_801C3C48_Entry *entry;

    if (D_801C3C48->unk0 == 0) {
        if (D_801C3C48->unk4 < D_801C3C48->unk3) {
            entry = &D_801C3C48->unk8[D_801C3C48->unk4];
            if (D_801C3C48->unk1 != 0) {
                D_801C3C48->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A6FB4);
                D_801C3C48->unk0 = 1;
            }
        } else if (D_801C3C48->unk1 != 0) {
            D_801C3C48->unk1--;
        }
    }
}

s32 func_801A7168(void) {
    if (D_801C3C48->unk3 != D_801C3C48->unk4 || D_801C3C48->unk0 != 0 || D_801C3C48->unk2 == 0 || D_801C3C48->unk1 != 0) {
        func_801A70BC();
        return 1;
    }
    D_801C3C48->unk3 = D_801C3C48->unk4 = 0;
    D_801C3C48->unk2 = 1;
    return 0;
}

s32 func_801A71F0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

s32 func_801A7284(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

static MATRIX *func_801A7318(BattleEffectSlot *arg0, s32 arg1) {
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    return &joints[arg1].mtx;
}

s32 func_801A7338(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;
    EffectJoint *parent;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        parent = &joints[joint->unk000];
        D_801C3C50 = (parent->unk002 * arg2) >> 12;
    } else {
        D_801C3C50 = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&D_801C3C4C);
    gte_rt();
    gte_stsv(arg3);
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7424);

POLY_F4 *func_801A7628(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A76E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A7628(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A7628(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A7628(arg1, arg2, arg3, ONE, arg7);
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7798);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7898);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A79C8);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7B28);

void func_801A7C64(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 angle;
    s32 i = 5;

    do {
        *words = 0;
        i--;
        words++;
    } while (i != 0);
    angle = -arg0;
    sine = (rsin(angle) * arg1) >> 12;
    cosine = (rcos(angle) * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7D10);

s32 func_801A7ED0(func_801A5028_arg0 *arg0) {
    return func_801A7D10(arg0, D_801AF708);
}

s32 func_801A7EF4(func_801A5028_arg0 *arg0) {
    return func_801A7D10(arg0, D_801AF708);
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A7F18);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A80F0);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8194);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8240);

void func_801A8364(func_801A8364_arg0 *arg0, func_801A8364_arg0 *arg1, s32 arg2) {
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

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A845C);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A8698);

void func_801A9D8C(s32 *arg0, func_801A9D8C_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0;
    vertex = (SVECTOR *)(arg0 + 2);
    count = total - 1;
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A9E84);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801AA2E0);

INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801AA9C0);
