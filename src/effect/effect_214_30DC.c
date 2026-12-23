/**
 * @file effect_214_30DC.c
 * @brief Gravija
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_214_30DC.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4EA4_arg0;

extern u8 D_801AB184[];
extern func_800B2A84_List D_801AB33C;
extern u8 D_801AD4F0[];
extern EffectAnimSet *D_801CEE60;
extern BattleEffectSlot *D_801CEE64;
extern func_801A4EA4_arg0 D_801CEE70;
extern u8 *D_801CEE88;

s32 func_801A4EA4(func_801A4EA4_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A30DC);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A3290);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A379C);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A3980);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A3BCC);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A41B0);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A425C);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A43B8);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4864);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4A0C);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4C78);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4CD0);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4E60);

INCLUDE_ASM("asm/ovl/effect_214/nonmatchings/effect_214_30DC", func_801A4EA4);

func_800B2A84_List *func_801A514C(EffectAnimSet *arg0) {
    func_801A4EA4_arg0 *task;

    func_800BB084(D_801AD4F0);
    D_801CEE88 = D_801AD4F0;
    D_801CEE60 = arg0;
    D_801CEE64 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB33C, &D_801CEE70, sizeof(D_801CEE70), 1);
    task = func_800B2A84(&D_801AB33C, func_801A4EA4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB184);
    return &D_801AB33C;
}
