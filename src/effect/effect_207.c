/**
 * @file effect_207.c
 * @brief Maelstrom
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_207.h"
#include "effect/effect_207_6684.h"

EffectTri *func_801A0020(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A03A4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A0780(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A0D44(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A13B0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A1774(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A1BB8(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A21BC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A2ABC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A2DAC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A30F4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A367C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A3CA4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A3FD0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A437C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A4944(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A86B0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A03A4);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A0780);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A0D44);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A13B0);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A1774);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A1BB8);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A21BC);

EffectTri *func_801A2890(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk34 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A03A4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0780(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0D44(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A13B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A1774(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A1BB8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A21BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A2ABC);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A2DAC);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A30F4);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A367C);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A3CA4);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A3FD0);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A437C);

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207", func_801A4944);

EffectTri *func_801A4FD4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk34 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk34 != 0) {
        arg3 = func_801A2ABC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A2DAC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A30F4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A367C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A3CA4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A3FD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A437C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A4944(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    return arg3;
}
