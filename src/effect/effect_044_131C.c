/**
 * @file effect_044_131C.c
 * @brief Junk
 */
#include "common.h"
#include "effect/effect_044_131C.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B06B8_data;

extern D_801B06B8_data D_801B06B8;

extern D_801B06B8_data *D_801B06B0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2234_arg0;

extern func_801A2234_arg0 D_801B05E8;

extern func_800B2A84_List D_801B05D8;

extern BattleEffectSlot *D_801B0594;

extern EffectAnimSet *D_801B0590;

extern u8 D_801A26E4[];

s32 func_801A2234(func_801A2234_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A131C);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1414);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A159C);

void func_801A171C(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801B0590->anims->unk010; i++) {
        if (D_801B0590->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801B0590->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A17EC);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A186C);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1930);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1C94);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1D44);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A2234);

func_800B2A84_List *func_801A25A0(EffectAnimSet *arg0) {
    func_801A2234_arg0 *task;

    func_800BB084(&D_801B06B8);
    D_801B06B0 = &D_801B06B8;
    D_801B0590 = arg0;
    D_801B0594 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B05D8, &D_801B05E8, sizeof(D_801B05E8), 1);
    task = func_800B2A84(&D_801B05D8, func_801A2234);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A26E4);
    return &D_801B05D8;
}
