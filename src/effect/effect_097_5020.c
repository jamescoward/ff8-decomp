/**
 * @file effect_097_5020.c
 * @brief ChocoFire
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_097_5020.h"
#include "effect/lib/emit.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/vector.h"
#include "effect/effect_097_A944.h"

void func_80195020(EffectParticle *particle, EffectPoseStep *step) {
    EffectPrimBuild *prim;

    g_effectStackTop -= sizeof(EffectPrimBuild);
    prim = (EffectPrimBuild *)g_effectStackTop;
    prim->stream = particle->stream;
    prim->flags = 0;
    if (step->unk03A == 0) {
        prim->flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (particle->unk1CE != 0) {
        prim->color = particle->color;
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        prim->depth = particle->unk1CE;
    }
    if (particle->copies == 1) {
        u32 *ot;

        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        ot = D_800FA5E8->ot;

        g_effectPrimCursor = effectEmitStream(prim, ot, 2, g_effectPrimCursor);
    } else {
        s32 i;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            g_effectPrimCursor = effectEmitStream(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(EffectPrimBuild);
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_5020", effectParticleLateStep);

void effectParticleAdvance(EffectParticle *particle, EffectPoseStep *step) {
    VECTOR posed[4];
    VECTOR spinOffset;
    VECTOR spun;
    MATRIX m;
    s32 i;

    particle->angle = particle->angleBase;
    particle->angle.vx += step->unk0D8[particle->unk1CA];
    particle->angle.vy += step->unk0DC[particle->unk1CA];
    particle->angle.vz += step->unk0E0[particle->unk1CA];
    particle->angle.vx &= 0xFFF;
    particle->angle.vy &= 0xFFF;
    particle->angle.vz &= 0xFFF;
    particle->lastPos = particle->pos[0];
    switch (step->unk027) {
    case 0:
        for (i = 0; i < particle->copies; i++) {
            if (particle->spinRate != NULL || particle->spin != NULL) {
                particle->spin[i] += particle->spinRate[i];
                if (particle->unk1DA != 0) {
                    effectFadeValue(particle->unk1DA, &particle->spin[i]);
                }
                spinOffset.vx = 0;
                spinOffset.vy = -particle->spin[i];
                spinOffset.vz = 0;
                ApplyMatrixLV(&particle->poses[i], &spinOffset, &spun);
                particle->offset[i].vx += spun.vx;
                particle->offset[i].vy += spun.vy;
                particle->offset[i].vz += spun.vz;
            }
            particle->accel[i].vx += particle->jerk[i].vx;
            particle->accel[i].vy += particle->jerk[i].vy;
            particle->accel[i].vz += particle->jerk[i].vz;
            particle->vel[i].vx += particle->accel[i].vx;
            particle->vel[i].vy += particle->accel[i].vy;
            particle->vel[i].vz += particle->accel[i].vz;
            particle->vel[i].vy += particle->unk1DC;
            if (particle->unk1DA != 0) {
                effectFadeVector(particle->unk1DA, &particle->vel[i]);
            }
            particle->offset[i].vx += particle->vel[i].vx;
            particle->offset[i].vy += particle->vel[i].vy;
            particle->offset[i].vz += particle->vel[i].vz;
        }
        break;
    case 1:
        for (i = 0; i < particle->copies; i++) {
            particle->offset[i].vx = step->unk13C[particle->unk1CA] << 16;
            particle->offset[i].vy = step->unk140[particle->unk1CA] << 16;
            particle->offset[i].vz = step->unk144[particle->unk1CA] << 16;
            if (particle->owner != NULL) {
                m = particle->owner->mtx;
            }
            effectMatrixIdentity(&m);
            ApplyMatrixLV(&m, &particle->offset[i], &particle->offset[i]);
        }
        break;
    }
    if (step->unk026 == 1) {
        EffectEmitter *owner = particle->owner;

        switch (step->unk01D) {
        case 0:
            effectMatrixIdentity(&m);
            if (owner != NULL) {
                m = owner->mtx;
            }
            if (particle->angle.vz != 0) {
                effectMatrixRotZ(&m, particle->angle.vz);
            }
            if (particle->angle.vx != 0) {
                effectMatrixRotX(&m, particle->angle.vx);
            }
            if (particle->angle.vy != 0) {
                effectMatrixRotY(&m, particle->angle.vy);
            }
            break;
        case 1:
            effectMatrixIdentity(&m);
            if (owner != NULL) {
                m = owner->mtx;
            }
            if (particle->angle.vy != 0) {
                effectMatrixRotY(&m, particle->angle.vy);
            }
            if (particle->angle.vx != 0) {
                effectMatrixRotX(&m, particle->angle.vx);
            }
            if (particle->angle.vz != 0) {
                effectMatrixRotZ(&m, particle->angle.vz);
            }
            break;
        case 2:
            TransposeMatrix(D_801C9D74, &m);
            if (particle->angle.vz != 0) {
                effectMatrixRotZ(&m, particle->angle.vz);
            }
            if (particle->angle.vx != 0) {
                effectMatrixRotX(&m, particle->angle.vx);
            }
            if (particle->angle.vy != 0) {
                effectMatrixRotY(&m, particle->angle.vy);
            }
            break;
        case 3:
            TransposeMatrix(D_801C9D74, &m);
            if (particle->angle.vy != 0) {
                effectMatrixRotY(&m, particle->angle.vy);
            }
            if (particle->angle.vx != 0) {
                effectMatrixRotX(&m, particle->angle.vx);
            }
            if (particle->angle.vz != 0) {
                effectMatrixRotZ(&m, particle->angle.vz);
            }
            break;
        }
        for (i = 0; i < particle->copies; i++) {
            ApplyMatrixLV(&m, &particle->offset[i], &posed[i]);
        }
    } else {
        for (i = 0; i < particle->copies; i++) {
            posed[i] = particle->offset[i];
        }
    }
    switch (step->unk022) {
    case 0:
        for (i = 0; i < particle->copies; i++) {
            particle->pos[i] = posed[i];
        }
        break;
    case 1: {
        EffectEmitter *owner = particle->owner;

        if (owner != NULL) {
            for (i = 0; i < particle->copies; i++) {
                particle->pos[i] = owner->pos;
                particle->pos[i].vx += posed[i].vx;
                particle->pos[i].vy += posed[i].vy;
                particle->pos[i].vz += posed[i].vz;
            }
        }
        break;
    }
    }
    if (step->unk01B == 1) {
        for (i = 0; i < particle->copies; i++) {
            particle->pos[i].vy = 0;
        }
    }
}

void effectParticleAgeHold(EffectParticle *particle, EffectPoseStep *step) {
    switch (step->mode) {
    case 0:
        particle->unk1D0++;
        if (particle->unk1D1 < particle->unk1D0) {
            particle->unk1D0 = 0;
            particle->unk1D2 = 1;
        }
        break;
    case 2:
        particle->unk1D0++;
        if (particle->unk1D4 < particle->unk1D0) {
            if (particle->unk1D5 != 0) {
                particle->unk1D5--;
                particle->unk1D0 = particle->unk1D3;
            }
        }
        if (particle->unk1D0 > particle->unk1D1) {
            particle->unk1D0 = 0;
            particle->unk1D2 = 1;
        }
        break;
    case 1:
        particle->unk1D0++;
        if (particle->unk1D1 < particle->unk1D0) {
            particle->unk1D0 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_5020", effectParticlePose);
