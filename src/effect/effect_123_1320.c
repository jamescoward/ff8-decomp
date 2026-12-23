/**
 * @file effect_123_1320.c
 * @brief Slow
 */
#include "common.h"
#include "effect/effect_123_1320.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A157C_arg0;

extern u8 D_801A9CC4;
extern func_800B2A84_List D_801AABF0;
extern u8 D_801AAC00;
extern EffectAnimSet *D_801DC6B0;
extern func_801A157C_arg0 D_801DC6BC;
extern u8 *D_801DC6D0;

s32 func_801A157C(func_801A157C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_123/nonmatchings/effect_123_1320", func_801A1320);

INCLUDE_ASM("asm/ovl/effect_123/nonmatchings/effect_123_1320", func_801A157C);

func_800B2A84_List *func_801A178C(EffectAnimSet *arg0) {
    func_801A157C_arg0 *task;

    D_801DC6D0 = &D_801AAC00;
    D_801DC6B0 = arg0;
    func_800B2A00(&D_801AABF0, &D_801DC6BC, sizeof(D_801DC6BC), 1);
    task = func_800B2A84(&D_801AABF0, func_801A157C);
    // the fill clears everything after the node, as whole words
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(&D_801A9CC4);
        func_800BB084(&D_801AAC00);
    }
    return &D_801AABF0;
}
