/**
 * @file effect_288_3024.c
 * @brief Rapture
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_288_3024.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12[2];
    /** 0x14 */ s32 unk14;
} func_801A389C_arg0;

extern u8 D_801A7DF8[];
extern EffectAnimSet *D_801A8054;
extern func_800B2A84_List D_801A8088;
extern func_801A389C_arg0 D_801A8098;
extern u8 *D_801A80D4;
extern u8 D_801A80D8[];

s32 func_801A389C(func_801A389C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_288/nonmatchings/effect_288_3024", func_801A3024);

INCLUDE_ASM("asm/ovl/effect_288/nonmatchings/effect_288_3024", func_801A30F4);

INCLUDE_ASM("asm/ovl/effect_288/nonmatchings/effect_288_3024", func_801A3270);

INCLUDE_ASM("asm/ovl/effect_288/nonmatchings/effect_288_3024", func_801A3324);

INCLUDE_ASM("asm/ovl/effect_288/nonmatchings/effect_288_3024", func_801A389C);

func_800B2A84_List *func_801A3BBC(EffectAnimSet *arg0) {
    func_801A389C_arg0 *task;

    func_800BB084(D_801A80D8);
    D_801A80D4 = D_801A80D8;
    D_801A8054 = arg0;
    func_800B2A00(&D_801A8088, &D_801A8098, sizeof(D_801A8098), 1);
    task = func_800B2A84(&D_801A8088, func_801A389C);
    effectFillWords((s32 *)&task->unkC, 0, 3); // clears unkC to unk14 as three words
    func_800C3BE0(D_801A7DF8);
    return &D_801A8088;
}
