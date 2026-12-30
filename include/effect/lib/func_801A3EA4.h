#ifndef EFFECT_LIB_FUNC_801A3EA4_H
#define EFFECT_LIB_FUNC_801A3EA4_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect_params.h"

// How many joints one saved pose has, and the word that holds the address of the next packet.
#ifndef EFFECT_FUNC_801A3EA4_COUNT
#define EFFECT_FUNC_801A3EA4_COUNT 8
#endif
#ifndef EFFECT_FUNC_801A3EA4_HEAD
#define EFFECT_FUNC_801A3EA4_HEAD D_800FA5F0
#endif

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ s8 unk5[128];
    /** 0x88 */ struct {
        MATRIX unk0[EFFECT_FUNC_801A3EA4_COUNT * 2]; // as they are, then turned to the screen
    } unk88[2];
} func_801A3EA4_arg1; /* 0x488 with eight joints */

void func_801A3EA4(BattleEffectSlot *arg0, func_801A3EA4_arg1 *arg1);

#endif /* EFFECT_LIB_FUNC_801A3EA4_H */
