#ifndef EFFECT_LIB_FUNC_801A0370_H
#define EFFECT_LIB_FUNC_801A0370_H

#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/interpolate.h"

/**
 * The body of func_801A0370 in effect 123, a handwritten function that many effects have a copy of. Each
 * copy's NON_MATCHING C calls this. It is effectInterpolateFrames, but adds the weighted difference of
 * the two frames to the first instead of weighting both.
 */
static inline void func_801A0370_1(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    SVECTOR *a;
    SVECTOR *b;
    VECTOR delta;
    SVECTOR step;
    u16 x;
    u16 y;
    u16 z;
    s32 count;
    s32 i;

    a = &anim->frames[frameA * anim->count];
    b = &anim->frames[frameB * anim->count];
    gte_lddp(t);
    // The original reads the count once, and a whole point before it stores one.
    count = anim->count;
    for (i = 0; i < count; i++) {
        x = a[i].vx;
        y = a[i].vy;
        z = a[i].vz;
        delta.vx = (u16)b[i].vx - x;
        delta.vy = (u16)b[i].vy - y;
        delta.vz = (u16)b[i].vz - z;
        gte_ldlvl(&delta);
        gte_gpf1();
        gte_stsv(&step);
        out[i].vx = x + step.vx;
        out[i].vy = y + step.vy;
        out[i].vz = z + step.vz;
    }
}

#endif /* EFFECT_LIB_FUNC_801A0370_H */
