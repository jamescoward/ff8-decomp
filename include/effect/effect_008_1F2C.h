#ifndef EFFECT_EFFECT_008_1F2C_H
#define EFFECT_EFFECT_008_1F2C_H

#include "common.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"

extern s32 D_801E26FC;

s32 func_801A2594(EffectEntity *entity);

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
} func_801A548C_arg0;

void func_801A548C(func_801A548C_arg0 *arg0);

EffectTri *func_801A5260(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

#endif /* EFFECT_EFFECT_008_1F2C_H */
