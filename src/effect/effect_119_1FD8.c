/**
 * @file effect_119_1FD8.c
 * @brief Stop
 */
#include "common.h"
#include "effect/effect_119_1FD8.h"
#include "effect/lib/fill.h"

#define D_801E62C4_UNK700_COUNT 3

#define D_801E62C4_UNK0_COUNT 64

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
    /** 0x000 */ func_801A3028_arg0 unk0[D_801E62C4_UNK0_COUNT];
    /** 0x700 */ func_801A30D4_arg0 unk700[D_801E62C4_UNK700_COUNT];
    /** 0x10D8 */ u8 unk10D8[0x10000];
    /** 0x110D8 */ u8 unk110D8[0x20E20 - 0x110D8];
} D_801E62C4_Struct;

extern D_801E62C4_Struct *D_801E62C4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A370C_arg0;

extern func_801A370C_arg0 D_801E62B0;

extern EffectAnimSet *D_801E62A4;

extern D_801E62C4_Struct D_801ADC34;

extern func_800B2A84_List D_801ADC24;

extern u8 D_801ACC78[];

s32 func_801A370C(func_801A370C_arg0 *arg0);

static s32 func_801A1FD8(CVECTOR *arg0, CVECTOR *arg1) {
    s32 done = 1;
    s32 left;

    left = arg0->r - arg1->r;
    if (left <= 0) {
        arg0->r = 0;
    } else {
        arg0->r = left;
        done = 0;
    }
    left = arg0->g - arg1->g;
    if (left <= 0) {
        arg0->g = 0;
    } else {
        arg0->g = left;
        done = 0;
    }
    left = arg0->b - arg1->b;
    if (left <= 0) {
        arg0->b = 0;
    } else {
        arg0->b = left;
        done = 0;
    }
    return done;
}

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A2058);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A2228);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A25F4);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A2A68);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A2E70);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A334C);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A3494);

INCLUDE_ASM("asm/ovl/effect_119/nonmatchings/effect_119_1FD8", func_801A370C);

func_800B2A84_List *func_801A38E4(EffectAnimSet *arg0) {
    func_801A370C_arg0 *task;

    D_801E62C4 = &D_801ADC34;
    D_801E62A4 = arg0;
    func_800B2A00(&D_801ADC24, &D_801E62B0, sizeof(func_801A370C_arg0), 1);
    task = func_800B2A84(&D_801ADC24, func_801A370C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A370C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801ACC78);
        func_800BB084(&D_801ADC34);
    }
    return &D_801ADC24;
}
