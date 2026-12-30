#ifndef EFFECT_EFFECT_210_H
#define EFFECT_EFFECT_210_H

#include "common.h"
#include "battle.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ s8 unk5[128];
    /** 0x88 */ struct {
        /** 0x00 */ MATRIX unk0[1];
        /** 0x20 */ MATRIX unk20[1];
    } unk88[2];
} func_801A0900_arg1; /* 0x108 */

void func_801A0900(BattleEffectSlot *arg0, func_801A0900_arg1 *arg1);

void func_801A0C44(func_801A0900_arg1 *arg0, s32 arg1, ...);

void func_801A0CD0(BattleEffectSlot *arg0, func_801A0900_arg1 *arg1);

void func_801A0DA8(BattleEffectSlot *arg0);

void func_801A21E8(void);

extern void *D_801BCAE8;

#endif /* EFFECT_EFFECT_210_H */
