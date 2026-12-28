/**
 * @file effect_103.c
 * @brief Blizzara
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_103_10B4.h"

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

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2C90(arg0);
}

static void *func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0020_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0050);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0080);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A00D0);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0100);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0130);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0834);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0864);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0A78);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0AA8);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0B08);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0B38);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0B68);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0B98);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0D80);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0DB0);

INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103", func_801A0F74);
