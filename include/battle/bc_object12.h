#ifndef BATTLE_BC_OBJECT12_H
#define BATTLE_BC_OBJECT12_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"

extern u8 D_800E3F52;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
    /** 0xC */ u8 unkC;
} func_800BF7E8_arg0;

s32 func_800BF7E8(func_800BF7E8_arg0 *arg0);

#define FUNC_800BF888_FLAG_UNK08 0x8

u8 *func_800C0134(void);
/**
 * @file
 * @brief Battle animation part lists.
 */

#define FUNC_800C2AB0_ARG1_UNK1000 0x1000

void func_800C2AB0(struct BattleEffectSlot *slot, s32 arg1);

void func_800C02D4(u8 arg0, u16 arg1);

void func_800BF888(SubEntry *arg0);

/** @brief Hand one animation part, stride 0x18, to the model renderer. */
void func_800BFE1C(SubEntry *arg0);

void func_800C00D8(SubEntry *ptr, s32 count);

MATRIX *func_800C0AE4(s16 arg0, MATRIX *arg1);

struct func_800B4E54_arg0;

s32 func_800BF5C4(struct func_800B4E54_arg0 *arg0);

#endif /* BATTLE_BC_OBJECT12_H */
