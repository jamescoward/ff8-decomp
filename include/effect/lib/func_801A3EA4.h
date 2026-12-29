#ifndef EFFECT_LIB_FUNC_801A3EA4_H
#define EFFECT_LIB_FUNC_801A3EA4_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ s8 unk5[128];
    /** 0x88 */ struct {
        /** 0x000 */ MATRIX unk0[8];
        /** 0x100 */ MATRIX unk100[8];
    } unk88[2];
} func_801A3EA4_arg1; /* 0x488 */

void func_801A3EA4(BattleEffectSlot *arg0, func_801A3EA4_arg1 *arg1);

#endif /* EFFECT_LIB_FUNC_801A3EA4_H */
