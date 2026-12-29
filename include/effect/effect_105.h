#ifndef EFFECT_EFFECT_105_H
#define EFFECT_EFFECT_105_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x00 */ BattleEffectPrim prim;
    /** 0x58 */ u16 unk58;
    /** 0x5A */ u16 unk5A;
    /** 0x5C */ RECT unk5C;
    /** 0x64 */ RECT unk64;
} func_801A0A38_arg0;

void *func_801A0A38(func_801A0A38_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#endif /* EFFECT_EFFECT_105_H */
