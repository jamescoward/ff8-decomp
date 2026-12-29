/**
 * @file effect_103.c
 * @brief Blizzara
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_103_10B4.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
} func_801A0130_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0130_entry unk4[1];
} func_801A0130_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0130_block *unkC;
} func_801A0130_arg0;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
} func_801A0050_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0050_entry unk4[1];
} func_801A0050_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0050_block *unkC;
} func_801A0050_arg0;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
} func_801A0020_entry; /* 0xC */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0020_entry unk4[1];
} func_801A0020_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0020_block *unkC;
} func_801A0020_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
} func_801A00D0_entry; /* 0x18 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A00D0_entry unk4[1];
} func_801A00D0_block;

/* Same cursor as func_801A0020_arg0, but these entries are 0x18 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A00D0_block *unkC;
} func_801A00D0_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x14];
} func_801A0100_entry; /* 0x14 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0100_entry unk4[1];
} func_801A0100_block;

/* Same cursor as func_801A0020_arg0, but these entries are 0x14 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0100_block *unkC;
} func_801A0100_arg0;

/* Same cursor as func_801A0020_arg0, but these entries are 0x14 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0100_block *unkC;
    /** 0x10 */ func_801A0100_block *unk10;
} func_801A0080_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
} func_801A0834_entry; /* 0x24 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0834_entry unk4[1];
} func_801A0834_block;

/* Same cursor as func_801A0020_arg0, but these entries are 0x24 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0834_block *unkC;
} func_801A0834_arg0;

static u8 *func_801A0B08(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2C90(arg0);
}

static void *func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0020_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0050(func_801A0050_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0050_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0080(func_801A0080_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0100_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    arg0->unk10 = (func_801A0100_block *)&arg0->unk10->unk4[arg0->unk10->unk0];
    return arg3;
}

static void *func_801A00D0(func_801A00D0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A00D0_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0100(func_801A0100_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0100_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0130(func_801A0130_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0130_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0160);

static void *func_801A0834(func_801A0834_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0834_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0864);

static u8 *func_801A0A78(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0AA8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0AD8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0B08(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0B38(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0B68(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0B98);

static u8 *func_801A0D80(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 9 + 1);
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0DB0);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0F74);
