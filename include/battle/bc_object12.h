#ifndef BATTLE_BC_OBJECT12_H
#define BATTLE_BC_OBJECT12_H

#include "common.h"
#include "psxsdk/libgte.h"

struct func_800B42B4_arg1;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 pad1[2];
    /** 0x3 */ u8 unk3;
} func_800BF888_arg0;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
    /** 0xC */ u8 unkC;
} func_800BF7E8_arg0;

s32 func_800BF7E8(func_800BF7E8_arg0 *arg0);

s32 func_800BF5C4(struct func_800B42B4_arg1 *arg0);

#define FUNC_800BF888_FLAG_UNK08 0x8

u8 *func_800C0134(void);

/**
 * @file
 * @brief Battle animation part lists.
 */

void func_800C2AB0(struct BattleEffectSlot *slot, s32 arg1);

void func_800C02D4(u8 arg0, u16 arg1);

void func_800BF888(func_800BF888_arg0 *arg0);

/** @brief Hand one animation part, stride 0x18, to the model renderer. */
void func_800BFE1C(void *part);

MATRIX *func_800C0AE4(s16 arg0, MATRIX *arg1);

s32 func_800C112C(s16 arg0);

#endif /* BATTLE_BC_OBJECT12_H */
