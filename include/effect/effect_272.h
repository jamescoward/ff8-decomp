#ifndef EFFECT_EFFECT_272_H
#define EFFECT_EFFECT_272_H

#include "common.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u8 pad1C[0x22 - 0x1C];
    /** 0x22 */ u16 unk22;
    /** 0x24 */ RECT unk24;
    /** 0x2C */ RECT unk2C;
    /** 0x34 */ s32 *unk34;
    /** 0x38 */ u8 pad38[0x40 - 0x38];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
} func_801A11AC_arg0;

void *func_801A06B0(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A11AC(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#endif /* EFFECT_EFFECT_272_H */
