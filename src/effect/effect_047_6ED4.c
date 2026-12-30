/**
 * @file effect_047_6ED4.c
 * @brief Curse
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"
#include "effect/lib/pose.h"
#include "effect/lib/emit.h"
#include "effect/lib/particle.h"
#include "effect/effect_047_1D78.h"
#include "effect/effect_047_6ED4.h"

void effectBuildMeshPacket(EffectParticle *particle, EffectPoseStep *step) {
    func_801A4EC0_arg0 *prim;

    g_effectStackTop -= sizeof(func_801A4EC0_arg0);
    prim = (func_801A4EC0_arg0 *)g_effectStackTop;
    prim->unk0 = particle->stream;
    prim->unk14 = 0;
    if (step->unk03A == 0) {
        prim->unk14 = FUNC_801A5100_ARG0_FLAG_10 | FUNC_801A5100_ARG0_FLAG_20;
    }
    if (particle->unk1CE != 0) {
        prim->unk8 = particle->color;
        prim->unk14 |= FUNC_801A5100_ARG0_FLAG_40 | FUNC_801A5100_ARG0_FLAG_80;
        prim->unkC = particle->unk1CE;
    }
    prim->unk10 = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    if (particle->copies == 1) {
        u32 *ot; // loading the ordering table into a local first is needed for the match

        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        ot = D_800FA5E8->ot;
        g_effectPrimCursor = func_801A5100(prim, ot, 2, g_effectPrimCursor);
    } else {
        s32 i;
        u32 *ot;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            ot = D_800FA5E8->ot;
            g_effectPrimCursor = func_801A5100(prim, ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(func_801A4EC0_arg0);
}
