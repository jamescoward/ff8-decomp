/**
 * @file effect_137_40B4.c
 * @brief Oil Blast
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "effect/effect_137.h"
#include "effect/effect_137_40B4.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ u8 pad24[0x2C - 0x24];
    /** 0x02C */ SVECTOR unk2C;
    /** 0x034 */ SVECTOR unk34;
    /** 0x03C */ SVECTOR unk3C;
    /** 0x044 */ MATRIX unk44;
    /** 0x064 */ MATRIX unk64;
    /** 0x084 */ s32 unk84[0x40 / 4];
    /** 0x0C4 */ s32 unkC4[0x40 / 4];
    /** 0x104 */ s32 unk104[0x1A0 / 4];
    /** 0x2A4 */ s32 unk2A4[0x2FC / 4];
} func_801A40B4_arg0; /* 0x5A0 */

#define D_801ADEAC_UNK0_COUNT 60
#define D_801ADEAC_UNK870_COUNT 32
#define D_801ADEAC_UNKDF0_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A00A8_arg0 unk0[D_801ADEAC_UNK0_COUNT];
    /** 0x0870 */ func_801A01B8_arg0 unk870[D_801ADEAC_UNK870_COUNT];
    /** 0x0DF0 */ func_801A40B4_arg0 unkDF0[D_801ADEAC_UNKDF0_COUNT];
    /** 0x1390 */ SVECTOR unk1390[89];
    /** 0x1658 */ u8 unk1658[2][0x10000];
} D_801ADEAC_data;

extern D_801ADEAC_data *D_801D6EF4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4908_arg0;

extern func_801A4908_arg0 D_801D6EDC;

extern BattleEffectSlot *D_801D6ED0;

extern EffectAnimSet *D_801D6ECC;

extern D_801ADEAC_data D_801ADEAC;

extern func_800B2A84_List D_801ABE78;

extern u8 D_801ABAF8[];

extern func_800B2A84_List D_801ABE48;

extern func_800B2A84_List D_801ABE58;

extern func_800B2A84_List D_801ABE68;

s32 func_801A40B4(func_801A40B4_arg0 *arg0);

s32 func_801A4908(func_801A4908_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_137/nonmatchings/effect_137_40B4", func_801A40B4);

s32 func_801A4908(func_801A4908_arg0 *arg0) {
    func_801A40B4_arg0 *task;
    BattleEffectSlot *slot;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D6EF0 = D_801D6EF4->unk1658[0];
    } else {
        arg0->unk10 = 1;
        D_801D6EF0 = D_801D6EF4->unk1658[1];
    }
    if (arg0->unkC == 1) {
        slot = &D_800EF2D0[D_801D6ECC->anims->parts->half[0].unk0];
        arg0->unkE = 1;
        func_800B2A00(&D_801ABE68, D_801D6EF4->unkDF0, sizeof(func_801A40B4_arg0), D_801ADEAC_UNKDF0_COUNT);
        func_800B2A00(&D_801ABE58, D_801D6EF4->unk870, sizeof(func_801A01B8_arg0), D_801ADEAC_UNK870_COUNT);
        func_800B2A00(&D_801ABE48, D_801D6EF4->unk0, sizeof(func_801A00A8_arg0), D_801ADEAC_UNK0_COUNT);
        task = func_800B2A84(&D_801ABE68, func_801A40B4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A40B4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk10 = slot;
        func_800B3960(slot, FUNC_800B3960_UNK_F0 + 1, 0, &task->unk1C);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801ABE68);
        func_800B2B68(&D_801ABE58);
        func_800B2B68(&D_801ABE48);
        if (arg0->unkE != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4AC0(EffectAnimSet *arg0) {
    func_801A4908_arg0 *task;

    func_800BB084(&D_801ADEAC);
    D_801D6EF4 = &D_801ADEAC;
    D_801D6ECC = arg0;
    D_801D6ED0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABE78, &D_801D6EDC, sizeof(D_801D6EDC), 1);
    task = func_800B2A84(&D_801ABE78, func_801A4908);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801ABAF8);
    return &D_801ABE78;
}
