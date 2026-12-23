#ifndef EFFECT_EFFECT_207_H
#define EFFECT_EFFECT_207_H

#include "common.h"
#include "effect/lib/emit.h"

// EffectPrimBuild with 0x14 more bytes from 0x20 on, which moves the stream cursor to 0x34.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ u8 padC[0x1C - 0xC];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u8 pad20[0x34 - 0x20];
    /** 0x34 */ s32 *unk34;
    /** 0x38 */ u8 pad38[0x6C - 0x38];
} func_801A2890_arg0;

EffectTri *func_801A2890(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A4FD4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

#endif /* EFFECT_EFFECT_207_H */
