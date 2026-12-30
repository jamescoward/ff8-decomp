#ifndef EFFECT_EFFECT_100_1934_H
#define EFFECT_EFFECT_100_1934_H

#include "common.h"
#include "effect.h"
#include "effect/lib/emit.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ s16 *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_80191CC4_arg0;

s32 func_80191D28(EffectEntity *entity);
void func_80191934(SVECTOR *arg0);

void func_80191C90(EffectEntity *entity);

void func_80191CC4(EffectEntity *entity);

EffectTri *func_80193B58(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

#endif /* EFFECT_EFFECT_100_1934_H */
