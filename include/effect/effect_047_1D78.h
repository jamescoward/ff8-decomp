#ifndef EFFECT_EFFECT_047_1D78_H
#define EFFECT_EFFECT_047_1D78_H

#include "common.h"
#include "effect/lib/emit.h"
#include "effect/lib/particle.h"

#define FUNC_801A5100_ARG0_FLAG_10 0x10
#define FUNC_801A5100_ARG0_FLAG_20 0x20
#define FUNC_801A5100_ARG0_FLAG_40 0x40
#define FUNC_801A5100_ARG0_FLAG_80 0x80

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s32 *unk2C;
    /** 0x30 */ u8 pad30[0x68 - 0x30];
} func_801A5100_arg0; /* 0x68 */

EffectTri *func_801A5100(func_801A5100_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

extern s32 D_801D93D0;

#endif /* EFFECT_EFFECT_047_1D78_H */
