/**
 * @file effect_121_1A28.c
 * @brief Blind
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_121_1A28.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A1C0C_arg0;

extern u8 D_801A6600[];
extern func_800B2A84_List D_801A6F88;
extern u8 D_801A6F98[];
extern EffectAnimSet *D_801D8AD0;
extern func_801A1C0C_arg0 D_801D8ADC;
extern u8 *D_801D8AF4;

s32 func_801A1C0C(func_801A1C0C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121_1A28", func_801A1A28);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121_1A28", func_801A1C0C);

void *func_801A1DE8(EffectAnimSet *arg0) {
    func_801A1C0C_arg0 *task;

    D_801D8AF4 = D_801A6F98;
    D_801D8AD0 = arg0;
    func_800B2A00(&D_801A6F88, &D_801D8ADC, sizeof(D_801D8ADC), 1);
    task = func_800B2A84(&D_801A6F88, func_801A1C0C);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6600);
        func_800BB084(D_801A6F98);
    }
    return &D_801A6F88;
}
