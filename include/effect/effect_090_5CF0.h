#ifndef EFFECT_EFFECT_090_5CF0_H
#define EFFECT_EFFECT_090_5CF0_H

#include "common.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_80195E84_arg1;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} func_80195F7C_arg1;

void func_80195E84(s32 *arg0, func_80195E84_arg1 *arg1);
void func_80196BF8(SVECTOR *arg0, func_80195F7C_arg1 *arg1);

#endif /* EFFECT_EFFECT_090_5CF0_H */
