#ifndef EFFECT_EFFECT_055_50D8_H
#define EFFECT_EFFECT_055_50D8_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"

// The task that func_801A51EC draws keeps a scale, a colour, a rotation and a mesh where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x5E - 0x5A];
    /** 0x5E */ s16 unk5E;
} func_801A51EC_arg0; /* 0x60 */

void func_801A51EC(func_801A51EC_arg0 *arg0);

#endif /* EFFECT_EFFECT_055_50D8_H */
