/**
 * @file effect_137.c
 * @brief Oil Blast
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_137_40B4.h"
#include "effect/effect_137.h"

u8 *func_801A0340(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0798(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0994(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0BF4(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A4AC0(arg0);
}

void func_801A0020(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A00A8);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A01B8);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0340);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0798);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0994);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137", func_801A0BF4);

u8 *func_801A106C(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A106C_arg0_unk0 *header;
    u8 *result;

    arg0->unk18 = arg0->unk0->unk8;
    header = arg0->unk0;
    // adding the size to the header before taking the field's address is needed for the match
    header = (func_801A106C_arg0_unk0 *)((u8 *)header + header->unk0);
    arg0->unk1C = &header->unk8[1];
    result = func_801A0340(arg0, arg1, arg2, arg3);
    result = func_801A0798(arg0, arg1, arg2, result);
    result = func_801A0994(arg0, arg1, arg2, result);
    arg0->unk1C++;
    return func_801A0BF4(arg0, arg1, arg2, result);
}
