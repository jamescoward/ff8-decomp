/**
 * @file effect_304_3080.c
 * @brief Boomerang Sword
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_304_3080.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3EE0_arg0;

extern u8 D_801A6EC4[];
extern func_800B2A84_List D_801A7068;
extern u8 D_801A7078[];
extern EffectAnimSet *D_801D0898;
extern BattleEffectSlot *D_801D089C;
extern func_801A3EE0_arg0 D_801D08A8;
extern u8 *D_801D08C0;

s32 func_801A3EE0(func_801A3EE0_arg0 *arg0);

void func_801A3080(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801D0898->anims->unk010; i++) {
        if (D_801D0898->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801D0898->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A3150);

INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A3264);

INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A32CC);

INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A3404);

INCLUDE_ASM("asm/ovl/effect_304/nonmatchings/effect_304_3080", func_801A3EE0);

func_800B2A84_List *func_801A42C8(EffectAnimSet *arg0) {
    func_801A3EE0_arg0 *task;

    func_800BB084(D_801A7078);
    D_801D08C0 = D_801A7078;
    D_801D0898 = arg0;
    D_801D089C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A7068, &D_801D08A8, sizeof(D_801D08A8), 1);
    task = func_800B2A84(&D_801A7068, func_801A3EE0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6EC4);
    return &D_801A7068;
}
