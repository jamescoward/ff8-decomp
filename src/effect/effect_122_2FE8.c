/**
 * @file effect_122_2FE8.c
 * @brief Silence
 */
#include "common.h"
#include "effect/effect_122_2FE8.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A30FC_arg0;

extern u8 D_801A6B2C[];
extern func_800B2A84_List D_801A76B0;
extern u8 D_801A76C0[];
extern EffectAnimSet *D_801C80E4;
extern func_801A30FC_arg0 D_801C80F0;
extern u8 *D_801C8104;

s32 func_801A30FC(func_801A30FC_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_122/nonmatchings/effect_122_2FE8", func_801A2FE8);

INCLUDE_ASM("asm/ovl/effect_122/nonmatchings/effect_122_2FE8", func_801A30FC);

func_800B2A84_List *func_801A32CC(EffectAnimSet *arg0) {
    func_801A30FC_arg0 *task;

    D_801C8104 = D_801A76C0;
    D_801C80E4 = arg0;
    func_800B2A00(&D_801A76B0, &D_801C80F0, sizeof(func_801A30FC_arg0), 1);
    task = func_800B2A84(&D_801A76B0, func_801A30FC);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6B2C);
        func_800BB084(D_801A76C0);
    }
    return &D_801A76B0;
}
