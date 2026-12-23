/**
 * @file effect_121_1A28.c
 * @brief Blind
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_121_1A28.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A1C0C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleEffectSlot *unk18;
    /** 0x1C */ s32 unk1C[520];
} func_801A1A28_arg0;

typedef struct {
    /** 0x0000 */ func_801A1A28_arg0 unk0[3];
    /** 0x18B4 */ SVECTOR unk18B4[80];
    /** 0x1B34 */ u8 unk1B34[2][0x18000];
} D_801A6F98_data;

extern EffectPoseModel D_801A1EA0;
extern u8 D_801A6600[];
extern func_800B2A84_List D_801A6F78;
extern func_800B2A84_List D_801A6F88;
extern D_801A6F98_data D_801A6F98;
extern s32 D_801D8ACC;
extern EffectAnimSet *D_801D8AD0;
extern func_801A1C0C_arg0 D_801D8ADC;
extern void *D_801D8AF0;
extern D_801A6F98_data *D_801D8AF4;

s32 func_801A1A28(func_801A1A28_arg0 *arg0);
static s32 func_801A1C0C(func_801A1C0C_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121_1A28", func_801A1A28);

static s32 func_801A1C0C(func_801A1C0C_arg0 *arg0) {
    func_801A1A28_arg0 *task;
    BattleEffectSlot *slot;
    s32 count;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D8AF0 = D_801D8AF4->unk1B34[0];
    } else {
        arg0->unk10 = 1;
        D_801D8AF0 = D_801D8AF4->unk1B34[1];
    }
    D_801D8ACC = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A6F78, D_801D8AF4->unk0, sizeof(D_801D8AF4->unk0[0]), 3);
        }
        if (arg0->unkE <= D_801D8AD0->anims->unk011) {
            slot = &D_800EF2D0[D_801D8AD0->anims[arg0->unkE].parts->half[0].unk0];
            task = func_800B2A84(&D_801A6F78, func_801A1A28);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk18 = slot;
                effectPoseInit(&D_801A1EA0, task->unk1C, sizeof(task->unk1C));
                arg0->unkE++;
            }
        }
    }
    count = func_800B2B68(&D_801A6F78);
    func_800C6DB4(D_801D8ACC, 0);
    if (arg0->unkF != 0 && count == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

void *func_801A1DE8(EffectAnimSet *arg0) {
    func_801A1C0C_arg0 *task;

    D_801D8AF4 = &D_801A6F98;
    D_801D8AD0 = arg0;
    func_800B2A00(&D_801A6F88, &D_801D8ADC, sizeof(D_801D8ADC), 1);
    task = func_800B2A84(&D_801A6F88, func_801A1C0C);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6600);
        func_800BB084(&D_801A6F98);
    }
    return &D_801A6F88;
}
