#ifndef EFFECT_EFFECT_116_H
#define EFFECT_EFFECT_116_H

#include "common.h"

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B364C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B364C_Entry unk8[0];
} D_801B364C_Struct;

extern s32 D_8019B3C8;

void func_80190060(D_801B364C_Struct *arg0);

void func_801901C0(s16 arg0, u8 *arg1, s16 arg2);

#endif /* EFFECT_EFFECT_116_H */
