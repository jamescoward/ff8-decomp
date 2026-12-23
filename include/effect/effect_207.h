#ifndef EFFECT_EFFECT_207_H
#define EFFECT_EFFECT_207_H

#include "common.h"
#include "psxsdk/libgpu.h"
#include "effect/lib/emit.h"

// EffectPrimBuild with 0x14 more bytes from 0x20 on, which moves the stream cursor to 0x34.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ RECT unk24;
    /** 0x2C */ RECT unk2C;
    /** 0x34 */ s32 *unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ u32 unk44;
    /** 0x48 */ u8 pad48[0x6C - 0x48];
} func_801A2890_arg0;

EffectTri *func_801A2890(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A4FD4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

#endif /* EFFECT_EFFECT_207_H */
