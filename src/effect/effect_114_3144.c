/**
 * @file effect_114_3144.c
 * @brief Zombie
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_114_3144.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4400_arg0;

extern u8 D_801A7C90[];
extern func_800B2A84_List D_801A86E8;
extern u8 D_801A86F8[];
extern EffectAnimSet *D_801DBD04;
extern func_801A4400_arg0 D_801DBD14;
extern u8 *D_801DBD2C;

s32 func_801A4400(func_801A4400_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3144);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3508);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A36A0);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3BB4);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3D74);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3F48);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A3F74);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A4188);

INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A4400);

func_800B2A84_List *func_801A460C(EffectAnimSet *arg0) {
    func_801A4400_arg0 *task;

    D_801DBD2C = D_801A86F8;
    D_801DBD04 = arg0;
    func_800B2A00(&D_801A86E8, &D_801DBD14, sizeof(D_801DBD14), 1);
    task = func_800B2A84(&D_801A86E8, func_801A4400);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A7C90);
        func_800BB084(D_801A86F8);
    }
    return &D_801A86E8;
}
