#ifndef EFFECT_EFFECT_022_0D00_H
#define EFFECT_EFFECT_022_0D00_H

#include "effect.h"

typedef struct {
    /** 0x00 */ u8 pad00[0x14];
    /** 0x14 */ u16 unk14[1];
} func_801A0DD0_arg0;

void func_801A0D00(EffectEntity *arg0, s16 arg1);
void func_801A0DD0(func_801A0DD0_arg0 *arg0, func_801A0DD0_arg0 *arg1, func_801A0DD0_arg0 *arg2, s16 arg3, s16 arg4);
void func_801A1508(EffectRender *arg0, s32 *arg1, EffectRenderPart *arg2, EffectMeshVertex *arg3, BattleEffectSlot *arg4, s32 arg5);
void func_801A1E00(EffectRender *arg0);

#endif /* EFFECT_EFFECT_022_0D00_H */
