#ifndef EFFECT_EFFECT_298_H
#define EFFECT_EFFECT_298_H

#include "common.h"

s32 func_801A0294(s32 arg0);

void func_801A0128(s16 arg0, u8 *arg1, s16 arg2);

void func_801A0160(void);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801AF9AC_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801AF9AC_Entry unk8[0];
} D_801AF9AC_Struct;

void func_801A0020_298(D_801AF9AC_Struct *arg0);

#endif /* EFFECT_EFFECT_298_H */
