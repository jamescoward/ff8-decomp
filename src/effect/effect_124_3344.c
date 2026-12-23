/**
 * @file effect_124_3344.c
 * @brief Flare
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_124_3344.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4774_arg0;

extern u8 D_801AEFFC[];
extern func_800B2A84_List D_801B73D0;
extern u8 D_801B73E0[];
extern EffectAnimSet *D_801D0008;
extern func_801A4774_arg0 D_801D0010;
extern u8 *D_801D0024;

s32 func_801A4774(func_801A4774_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A3344);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A3878);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A3A7C);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A3D6C);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A3F20);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A4164);

INCLUDE_ASM("asm/ovl/effect_124/nonmatchings/effect_124_3344", func_801A4774);

func_800B2A84_List *func_801A4A68(EffectAnimSet *arg0) {
    func_801A4774_arg0 *task;

    D_801D0024 = D_801B73E0;
    D_801D0008 = arg0;
    func_800B2A00(&D_801B73D0, &D_801D0010, sizeof(D_801D0010), 1);
    task = func_800B2A84(&D_801B73D0, func_801A4774);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801AEFFC);
        func_800BB084(D_801B73E0);
    }
    return &D_801B73D0;
}
