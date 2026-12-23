/**
 * @file effect_277_3008.c
 * @brief Funguar Laser
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_277_3008.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3D00_arg0;

extern u8 D_801AB74C[];
extern func_800B2A84_List D_801ABA8C;
extern u8 D_801ABA9C[];
extern EffectAnimSet *D_801D46BC;
extern BattleEffectSlot *D_801D46C0;
extern func_801A3D00_arg0 D_801D46CC;
extern u8 *D_801D46E4;

s32 func_801A3D00(func_801A3D00_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3008);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A30E4);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A31D8);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3240);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3360);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3584);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3D00);

func_800B2A84_List *func_801A3FD8(EffectAnimSet *arg0) {
    func_801A3D00_arg0 *task;

    func_800BB084(D_801ABA9C);
    D_801D46E4 = D_801ABA9C;
    D_801D46BC = arg0;
    D_801D46C0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABA8C, &D_801D46CC, sizeof(D_801D46CC), 1);
    task = func_800B2A84(&D_801ABA8C, func_801A3D00);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB74C);
    return &D_801ABA8C;
}
