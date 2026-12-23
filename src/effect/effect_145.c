/**
 * @file effect_145.c
 * @brief Sleep
 */
#include "common.h"
#include "battle.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
} func_801A32DC_arg0;

#define FUNC_801A32DC_ARG0_UNKC_FLAG_1 0x1

extern func_800B2A84_List D_801BD860;
extern u8 D_801BD870[2][0x8000];
extern void *D_801CD870;

void func_801A31AC(void);
static s32 func_801A32DC(func_801A32DC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A0138);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A0ED0);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A119C);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A15D4);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A174C);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A1FCC);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A296C);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A31AC);

static s32 func_801A32DC(func_801A32DC_arg0 *arg0) {
    s32 running;

    D_801CD870 = (arg0->unkC & FUNC_801A32DC_ARG0_UNKC_FLAG_1) ? D_801BD870[1] : D_801BD870[0];
    running = func_800B2B68(&D_801BD860);
    func_801A31AC();
    arg0->unkC++;
    return running == 0 ? 2 : 0;
}
