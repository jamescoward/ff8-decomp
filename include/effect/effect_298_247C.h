#ifndef EFFECT_EFFECT_298_247C_H
#define EFFECT_EFFECT_298_247C_H

#include "common.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR *unk34;
} func_801A2610_arg2; /* 0x38 */

void func_801A247C(SVECTOR *arg0, MATRIX *arg1);

void func_801A250C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out);

void func_801A2610(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_298_247C_H */
