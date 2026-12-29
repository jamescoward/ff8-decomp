#ifndef EFFECT_EFFECT_023_1ED8_H
#define EFFECT_EFFECT_023_1ED8_H

#include "common.h"
#include "effect/lib/emit.h"
#include "effect.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/tint.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ u8 pad3E[0x40 - 0x3E];
} func_801A227C_arg0; /* 0x40 */

extern s32 D_801D8774;

s32 func_801A2540(EffectEntity *entity);

#endif /* EFFECT_EFFECT_023_1ED8_H */
