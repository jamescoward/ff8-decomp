/**
 * @file effect_103_10B4.c
 * @brief Blizzara
 */
#include "common.h"
#include "effect/effect_103_10B4.h"
#include "effect/lib/fill.h"

#define D_801E15C4_UNK700_COUNT 3

#define D_801E15C4_UNK0_COUNT 64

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
    /** 0x000 */ func_801A3028_arg0 unk0[D_801E15C4_UNK0_COUNT];
    /** 0x700 */ func_801A30D4_arg0 unk700[D_801E15C4_UNK700_COUNT];
    /** 0x10D8 */ u8 unk10D8[0x10000];
    /** 0x110D8 */ u8 unk110D8[0x20E20 - 0x110D8];
} D_801E15C4_Struct;

extern D_801E15C4_Struct *D_801E15C4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A280C_arg0;

extern func_801A280C_arg0 D_801E15AC;

extern EffectAnimSet *D_801E159C;

extern D_801E15C4_Struct D_801A7EC8;

extern func_800B2A84_List D_801A7E68;

extern u8 D_801A6F64[];

s32 func_801A280C(func_801A280C_arg0 *arg0);

void func_801A10B4(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

void func_801A10E0(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sine = rsin(arg0) * arg2 >> 12;
    s32 cosine = rcos(arg0) * arg2 >> 12;

    arg1->m[0][0] = cosine;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sine;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = arg2;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sine;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cosine;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A1180);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A13B0);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A158C);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A1760);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A1868);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A18E8);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A1B84);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A280C);

func_800B2A84_List *func_801A2C90(EffectAnimSet *arg0) {
    func_801A280C_arg0 *task;

    D_801E15C4 = &D_801A7EC8;
    D_801E159C = arg0;
    func_800B2A00(&D_801A7E68, &D_801E15AC, sizeof(func_801A280C_arg0), 1);
    task = func_800B2A84(&D_801A7E68, func_801A280C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A280C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6F64);
        func_800BB084(&D_801A7EC8);
    }
    return &D_801A7E68;
}
