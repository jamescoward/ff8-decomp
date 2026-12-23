/**
 * @file effect_162.c
 * @brief Fated Circle
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801E937C;

extern u8 *D_801E9378;

extern func_800B2A84_List D_801E9368;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801E9368_Node;

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0140);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B05FC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B06D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0B2C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0FBC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B10A4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B115C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1228);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1348);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1A90);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1C80);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B204C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B21D0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B22D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2830);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2CC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3164);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B37B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3A88);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3C50);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3EC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4114);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B42B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4760);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4BA0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4FC0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B53DC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5440);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5550);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B556C);

static s32 func_801B61C8(D_801E9368_Node *arg0) {
    s32 done;

    D_801E937C = (s32)((arg0->unkC & 1) ? D_801E9378 + 0x8000 : D_801E9378);
    done = (func_800B2B68(&D_801E9368) == 0) * 2;
    arg0->unkC++;
    return done;
}
