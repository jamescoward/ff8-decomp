/**
 * @file effect_108_1038.c
 * @brief Berserk
 */
#include "common.h"
#include "effect/effect_108_1038.h"
#include "effect/lib/fill.h"

#define D_801DDBC4_UNK700_COUNT 3

#define D_801DDBC4_UNK0_COUNT 64

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A3028_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10[4];
    /** 0x14 */ BattleEffectSlot *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s32 unk20[(0x348 - 0x20) / 4];
} func_801A30D4_arg0;

typedef struct {
    /** 0x000 */ func_801A3028_arg0 unk0[D_801DDBC4_UNK0_COUNT];
    /** 0x700 */ func_801A30D4_arg0 unk700[D_801DDBC4_UNK700_COUNT];
    /** 0x10D8 */ u8 unk10D8[0x10000];
    /** 0x110D8 */ u8 unk110D8[0x20E20 - 0x110D8];
} D_801DDBC4_Struct;

extern D_801DDBC4_Struct *D_801DDBC4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2A28_arg0;

extern func_801A2A28_arg0 D_801DDBB0;

extern EffectAnimSet *D_801DDBA4;

extern D_801DDBC4_Struct D_801A8610;

extern func_800B2A84_List D_801A8600;

extern u8 D_801A7B1C[];

s32 func_801A2A28(func_801A2A28_arg0 *arg0);

void func_801A1038(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

static void func_801A1064(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

static void func_801A10D8(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rsin(arg0->vy);

    arg1->vz = -rcos(arg0->vy);
    arg1->vy = (rsin(arg0->vz) * scale) >> 12;
    arg1->vx = (-rcos(arg0->vz) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A1168);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A1534);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A18E8);

s32 func_801A1A7C(s32 arg0, s32 arg1, func_801A1A7C_arg2 *arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 *src;
    s32 *dst;
    s32 i;

    if (arg1 < arg0) {
        // The entries move up by one slot and the ranges overlap, so the copy has to run from
        // the end. It goes word by word because assigning whole entries doesn't match.
        dst = (s32 *)&arg2[arg1 + 1];
        src = (s32 *)&arg2[arg1];
        i = arg1 * (sizeof(arg2[0]) / sizeof(s32));
        while (--i != -1) {
            *--dst = *--src;
        }
        arg1++;
    }
    arg2->unk0 = arg3;
    arg2->unk2 = arg4;
    arg2->unk4 = arg5;
    arg2->unk6 = arg6;
    arg2->unk18 = arg7;
    arg2->unk1A = arg8;
    arg2->unk1C = arg9;
    return arg1;
}

static void func_801A1B20(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->vx = (rcos(arg1) * arg3) >> 14;
    arg0->vy = (rsin(arg1) * arg3) >> 14;
    arg0->vz = (arg2 >> 2) - arg2;
}

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A1BA4);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2130);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2358);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2468);

INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2A28);

func_800B2A84_List *func_801A2CD8(EffectAnimSet *arg0) {
    func_801A2A28_arg0 *task;

    D_801DDBC4 = &D_801A8610;
    D_801DDBA4 = arg0;
    func_800B2A00(&D_801A8600, &D_801DDBB0, sizeof(func_801A2A28_arg0), 1);
    task = func_800B2A84(&D_801A8600, func_801A2A28);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2A28_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A7B1C);
        func_800BB084(&D_801A8610);
    }
    return &D_801A8600;
}
