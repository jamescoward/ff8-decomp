#ifndef EFFECT_EFFECT_087_6550_H
#define EFFECT_EFFECT_087_6550_H

#include "common.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A6770_arg1;

void func_801A6770(s32 *arg0, func_801A6770_arg1 *arg1);

void func_801A6868(SVECTOR *arg0, func_801A6770_arg1 *arg1);

#endif /* EFFECT_EFFECT_087_6550_H */
