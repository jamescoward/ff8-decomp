/**
 * @file effect_118_32F8.c
 * @brief Aero
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_118_32F8.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A37F0_arg0;

extern u8 D_801A95D0[];
extern func_800B2A84_List D_801AA324;
extern u8 D_801AA334[];
extern EffectAnimSet *D_801DC8BC;
extern func_801A37F0_arg0 D_801DC8C8;
extern u8 *D_801DC8DC;

s32 func_801A37F0(func_801A37F0_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_118/nonmatchings/effect_118_32F8", func_801A32F8);

INCLUDE_ASM("asm/ovl/effect_118/nonmatchings/effect_118_32F8", func_801A35B8);

INCLUDE_ASM("asm/ovl/effect_118/nonmatchings/effect_118_32F8", func_801A37F0);

func_800B2A84_List *func_801A3A20(EffectAnimSet *arg0) {
    func_801A37F0_arg0 *task;

    D_801DC8DC = D_801AA334;
    D_801DC8BC = arg0;
    func_800B2A00(&D_801AA324, &D_801DC8C8, sizeof(D_801DC8C8), 1);
    task = func_800B2A84(&D_801AA324, func_801A37F0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A95D0);
        func_800BB084(D_801AA334);
    }
    return &D_801AA324;
}
