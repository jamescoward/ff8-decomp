#ifndef EFFECT_EFFECT_119_H
#define EFFECT_EFFECT_119_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18[4];
} func_801A0020_arg1; /* 0x38 */

// A BattleEffectPrim whose last words func_801A0A58 and its helpers use for a cursor and four vectors.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ u8 pad8[0x20 - 0x8];
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0x34 - 0x24];
    /** 0x34 */ SVECTOR unk34[4];
} func_801A0020_arg0;

void func_801A0A58(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1, s32 arg2, SVECTOR *arg3);

#endif /* EFFECT_EFFECT_119_H */
