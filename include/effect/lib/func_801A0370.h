#ifndef EFFECT_LIB_FUNC_801A0370_H
#define EFFECT_LIB_FUNC_801A0370_H

#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A0370.h"
#include "effect/lib/interpolate.h"

/**
 * The body of func_801A0370 in effect 123, which many effects have a copy of. It is
 * effectInterpolateFrames, but adds the weighted difference of the two frames to the first instead of
 * weighting both.
 */
static inline void func_801A0370_1(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    SVECTOR *a;
    SVECTOR *b;
    s32 n;

    if (frameA == 0) {
        a = anim->frames;
    } else {
        a = &anim->frames[frameA * anim->count];
    }
    if (frameB == 0) {
        b = anim->frames;
    } else {
        b = &anim->frames[frameB * anim->count];
    }
    gte_lddp(t);
    n = anim->count;
    // An ascending loop doesn't match.
    while (--n != -1) {
        gte_func_801A0370_ld(b, a);
        gte_gpf1();
        a++;
        b++;
        gte_func_801A0370_st(out);
    }
}

#endif /* EFFECT_LIB_FUNC_801A0370_H */
