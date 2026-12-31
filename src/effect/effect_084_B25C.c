/**
 * @file effect_084_B25C.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_084_B25C.h"
#include "effect/effect_084_D6C8.h"
#include "effect/lib/particlealloc.h"
#include "effect/lib/vector.h"
#include "effect/lib/draw.h"
#include "effect/lib/rotz.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /* 0x00 */ MATRIX unk00;
    /* 0x20 */ SVECTOR unk20;
    /* 0x28 */ SVECTOR unk28;
    /* 0x30 */ SVECTOR unk30;
    /* 0x38 */ VECTOR unk38;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
} func_801AB2C4_scratch; /* 0x50 */

#define D_801DE1B0_COUNT 14

extern s16 D_801DE1B0[D_801DE1B0_COUNT];

static void func_801AB2C4(EffectEmitter *emitter, EffectPoseStep *step, s32 copies);

void func_801AB25C(EffectEmitter *emitter) {
    emitter->life--;
    if (emitter->life <= 0) {
        effectListRemove((EffectParticle *)emitter);
        emitter->inUse = 0;
        g_effectDrawList->count--;
    }
}

static void func_801AB2C4(EffectEmitter *emitter, EffectPoseStep *step, s32 copies) {
    func_801AB2C4_scratch *s;
    EffectParticle *particle;
    BattleEffectSlot *slot;
    SVECTOR pt;
    s32 i;

    g_effectStackTop -= sizeof(func_801AB2C4_scratch);
    s = (func_801AB2C4_scratch *)g_effectStackTop;
    particle = effectParticleAlloc(emitter, emitter->unk06A);
    particle->copies = copies;
    s->unk4E = emitter->unk060;
    if (step->mode < 3) {
        particle->stream = g_effectDrawList->unk228[emitter->unk06A];
        particle->unk1D1 = effectEmitterCountStep(particle->stream);
        if (step->mode == 2) {
            particle->unk1D3 = step->unk017;
            particle->unk1D4 = step->unk018;
            particle->unk1D5 = effectRandBetween(step->unk019, step->unk01A);
        }
    }
    particle->unk1DA = step->unk064;
    for (i = 0; i < copies; i++) {
        slot = &D_801B4E68->unk18->parts.unk30;
        func_800B3960(slot, D_801DE1B0[rand() % D_801DE1B0_COUNT], 0, &pt);
        emitter->pos.vx = pt.vx << 16;
        emitter->pos.vy = pt.vy << 16;
        emitter->pos.vz = pt.vz << 16;
        particle->pos[i] = emitter->pos;
        if (step->unk022 == 0) {
            particle->offset[i] = emitter->pos;
        }
        if (step->unk034 == 1) {
            s->unk28.vx = rand() & 0xFFF;
            s->unk28.vy = rand() & 0xFFF;
            s->unk28.vz = rand() & 0xFFF;
            effectMatrixIdentity(&s->unk00);
            if (s->unk28.vz != 0) {
                effectMatrixRotZ(&s->unk00, s->unk28.vz);
            }
            if (s->unk28.vx != 0) {
                effectMatrixRotX(&s->unk00, s->unk28.vx);
            }
            if (s->unk28.vy != 0) {
                effectMatrixRotY(&s->unk00, s->unk28.vy);
            }
            if (step->unk033 == 0) {
                s->unk48 = step->unk0CC[s->unk4E];
                s->unk4A = step->unk0D0[s->unk4E];
                s->unk4C = step->unk0D4[s->unk4E];
                if (s->unk48 != 0) {
                    s->unk48 = rand() % s->unk48;
                }
                if (s->unk4A != 0) {
                    s->unk4A = rand() % s->unk4A;
                }
                if (s->unk4C != 0) {
                    s->unk4C = rand() % s->unk4C;
                }
            } else {
                s->unk48 = step->unk0CC[s->unk4E];
                s->unk4A = step->unk0D0[s->unk4E];
                s->unk4C = step->unk0D4[s->unk4E];
            }
            s->unk20.vx = 0;
            s->unk20.vy = -0x1000;
            s->unk20.vz = 0;
            gte_SetRotMatrix(&s->unk00);
            gte_ldv0(&s->unk20);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&s->unk20);
            s->unk38.vx = s->unk20.vx * s->unk48 << 4;
            s->unk38.vy = s->unk20.vy * s->unk4A << 4;
            s->unk38.vz = s->unk20.vz * s->unk4C << 4;
            particle->offset[i].vx += s->unk38.vx;
            particle->offset[i].vy += s->unk38.vy;
            particle->offset[i].vz += s->unk38.vz;
        } else if (step->unk034 == 2) {
            s->unk28.vx = rand() & 0xFFF;
            s->unk28.vy = 0;
            s->unk28.vz = 0x400;
            effectMatrixIdentity(&s->unk00);
            if (s->unk28.vz != 0) {
                effectMatrixRotZ(&s->unk00, s->unk28.vz);
            }
            if (s->unk28.vx != 0) {
                effectMatrixRotX(&s->unk00, s->unk28.vx);
            }
            if (s->unk28.vy != 0) {
                effectMatrixRotY(&s->unk00, s->unk28.vy);
            }
            if (step->unk033 == 0) {
                s->unk48 = step->unk0CC[s->unk4E];
                s->unk4A = step->unk0D0[s->unk4E];
                s->unk4C = step->unk0D4[s->unk4E];
                if (s->unk48 != 0) {
                    s->unk48 = rand() % s->unk48;
                }
                if (s->unk4A != 0) {
                    s->unk4A = rand() % s->unk4A;
                }
                if (s->unk4C != 0) {
                    s->unk4C = rand() % s->unk4C;
                }
            } else if (step->unk033 != 1) {
                s->unk48 = step->unk0CC[s->unk4E];
                s->unk4A = step->unk0D0[s->unk4E];
                s->unk4C = step->unk0D4[s->unk4E];
                if (s->unk48 != 0) {
                    s->unk48 = rand() % s->unk48;
                }
                if (s->unk4A != 0) {
                    s->unk4A = rand() % s->unk4A;
                }
                if (s->unk4C != 0) {
                    s->unk4C = rand() % s->unk4C;
                }
            } else {
                s->unk48 = step->unk0CC[s->unk4E];
                s->unk4A = step->unk0D0[s->unk4E];
                if (s->unk4A != 0) {
                    s->unk4A = rand() % s->unk4A;
                }
                s->unk4C = step->unk0D4[s->unk4E];
            }
            if (rand() & 1) {
                s32 speed = s->unk4A; // negating s->unk4A in place compiles to different code

                s->unk4A = -speed;
            }
            s->unk20.vx = 0;
            s->unk20.vy = -0x1000;
            s->unk20.vz = 0;
            gte_SetRotMatrix(&s->unk00);
            gte_ldv0(&s->unk20);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&s->unk20);
            s->unk38.vx = s->unk20.vx * s->unk48 << 4;
            s->unk38.vy = s->unk4A << 16;
            s->unk38.vz = s->unk20.vz * s->unk4C << 4;
            particle->offset[i].vx += s->unk38.vx;
            particle->offset[i].vy += s->unk38.vy;
            particle->offset[i].vz += s->unk38.vz;
        }
        switch (step->unk021) {
        case 0:
            effectJitterSVector(&s->unk30, &step->unk03C, &step->unk044);
            break;
        case 1:
            s->unk30 = s->unk28;
            break;
        }
        effectMatrixIdentity(&particle->poses[i]);
        if (s->unk30.vz != 0) {
            effectMatrixRotZ(&particle->poses[i], s->unk30.vz);
        }
        if (s->unk30.vx != 0) {
            effectMatrixRotX(&particle->poses[i], s->unk30.vx);
        }
        if (s->unk30.vy != 0) {
            effectMatrixRotY(&particle->poses[i], s->unk30.vy);
        }
        gte_MulMatrix0(&emitter->mtx, &particle->poses[i], &particle->poses[i]);
        if (step->unk027 == 0) {
            particle->spin[i] = effectRandProduct(step->unk04C, step->unk050);
            particle->spinRate[i] = effectRandProduct(step->unk054, step->unk058);
        }
    }
    effectJitterSVector(&particle->angleBase, &step->unk148, &step->unk150);
    if (step->kind == 1 || step->kind == 2) {
        particle->unk1C8 = effectRandBetween(step->unk01F, step->unk020);
    }
    if (step->unk027 == 0) {
        particle->unk1DC = effectRandProduct(step->unk05C, step->unk060);
        for (i = 0; i < copies; i++) {
            effectRandVector(&particle->vel[i], &step->unk068, &step->unk078);
            effectRandVector(&particle->accel[i], &step->unk088, &step->unk098);
            effectRandVector(&particle->jerk[i], &step->unk0A8, &step->unk0B8);
        }
    }
    effectStepFireSlots(particle, step);
    g_effectStackTop += sizeof(func_801AB2C4_scratch);
}

void func_801ABDFC(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    s32 age = emitter->unk060;
    s32 want;
    s32 full;
    s32 rest;
    s32 i;

    if (age < 40) {
        want = step->unk0C8[age];
        if (want != 0) {
            full = want / step->unk036;
            rest = want % step->unk036;
            for (i = 0; i < full; i++) {
                func_801AB2C4(emitter, step, step->unk036);
            }
            if (rest > 0) {
                func_801AB2C4(emitter, step, rest);
            }
        }
    }
}

void effectEmitterStep(EffectEmitter *emitter) {
    if (emitter->unk062 == 0) {
        effectEmitterSetup(emitter);
        emitter->unk062++;
    }
    switch (emitter->kind) {
    case EMITTER_KIND_3:
        effectEmitterOnOwner(emitter);
        break;
    case EMITTER_KIND_4:
        effectEmitterSlide(emitter);
        break;
    }
    func_801ABDFC(emitter);
    emitter->unk060++;
    func_801AB25C(emitter);
}

void effectEmitterOnStrand(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    SVECTOR offset;
    SVECTOR turned;
    MATRIX m;

    switch (step->anchor) {
    case 0:
        emitter->pos = g_effectDrawList->strands[1][emitter->unk06B];
        break;
    case 1:
        emitter->pos = g_effectDrawList->strands[2][emitter->unk06B];
        break;
    case 2:
        emitter->pos = g_effectDrawList->strands[3][emitter->unk06B];
        break;
    case 3:
        emitter->pos = g_effectDrawList->strands[4][emitter->unk06B];
        break;
    }
    offset.vx = step->offsetX / 0x10000;
    offset.vy = step->offsetY / 0x10000;
    offset.vz = step->offsetZ / 0x10000;
    m = emitter->mtx;
    gte_SetRotMatrix(&m);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&turned);
    emitter->pos.vx += turned.vx << 16;
    emitter->pos.vy += turned.vy << 16;
    emitter->pos.vz += turned.vz << 16;
}

void effectEmitterOnTrail(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    SVECTOR offset;
    SVECTOR turned;

    switch (step->anchor) {
    case 0:
        emitter->pos = g_effectDrawList->trail[2];
        break;
    case 1:
        emitter->pos = g_effectDrawList->trail[3];
        break;
    case 2:
        emitter->pos = g_effectDrawList->trail[4];
        break;
    case 3:
        emitter->pos = g_effectDrawList->trail[5];
        break;
    }
    offset.vx = step->offsetX / 0x10000;
    offset.vy = step->offsetY / 0x10000;
    offset.vz = step->offsetZ / 0x10000;
    gte_SetRotMatrix(&emitter->mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&turned);
    emitter->pos.vx += turned.vx << 16;
    emitter->pos.vy += turned.vy << 16;
    emitter->pos.vz += turned.vz << 16;
}

void effectEmitterOnOwner(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    EffectParticle *owner = emitter->owner;

    if (owner != NULL) {
        SVECTOR offset;
        SVECTOR turned;

        if (step->midpoint == 1) {
            emitter->pos.vx = (owner->pos[0].vx + owner->lastPos.vx) / 2;
            emitter->pos.vy = (owner->pos[0].vy + owner->lastPos.vy) / 2;
            emitter->pos.vz = (owner->pos[0].vz + owner->lastPos.vz) / 2;
        } else {
            emitter->pos = owner->pos[0];
        }
        if (step->unk01C == 3) {
            emitter->mtx = owner->orient;
            offset.vx = step->offsetX / 0x10000;
            offset.vy = step->offsetY / 0x10000;
            offset.vz = step->offsetZ / 0x10000;
            gte_SetRotMatrix(&emitter->mtx);
            gte_ldv0(&offset);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&turned);
            emitter->pos.vx += turned.vx << 16;
            emitter->pos.vy += turned.vy << 16;
            emitter->pos.vz += turned.vz << 16;
        }
    }
}

void effectEmitterSlide(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    u8 kind;
    s32 index;
    SVECTOR from;
    SVECTOR to;
    SVECTOR offset;
    SVECTOR turned;
    s32 t;

    kind = step->unk100[emitter->unk060];
    index = step->unk108[emitter->unk060];
    switch (kind) {
    case 0:
        switch (index) {
        case 0:
            from.vx = g_effectDrawList->strands[1][emitter->unk06B].vx / 0x10000;
            from.vy = g_effectDrawList->strands[1][emitter->unk06B].vy / 0x10000;
            from.vz = g_effectDrawList->strands[1][emitter->unk06B].vz / 0x10000;
            break;
        case 1:
            from.vx = g_effectDrawList->strands[2][emitter->unk06B].vx / 0x10000;
            from.vy = g_effectDrawList->strands[2][emitter->unk06B].vy / 0x10000;
            from.vz = g_effectDrawList->strands[2][emitter->unk06B].vz / 0x10000;
            break;
        case 2:
            from.vx = g_effectDrawList->strands[3][emitter->unk06B].vx / 0x10000;
            from.vy = g_effectDrawList->strands[3][emitter->unk06B].vy / 0x10000;
            from.vz = g_effectDrawList->strands[3][emitter->unk06B].vz / 0x10000;
            break;
        case 3:
            from.vx = g_effectDrawList->strands[4][emitter->unk06B].vx / 0x10000;
            from.vy = g_effectDrawList->strands[4][emitter->unk06B].vy / 0x10000;
            from.vz = g_effectDrawList->strands[4][emitter->unk06B].vz / 0x10000;
            break;
        }
        break;
    case 1:
        switch (index) {
        case 0:
            from.vx = g_effectDrawList->trail[2].vx / 0x10000;
            from.vy = g_effectDrawList->trail[2].vy / 0x10000;
            from.vz = g_effectDrawList->trail[2].vz / 0x10000;
            break;
        case 1:
            from.vx = g_effectDrawList->trail[3].vx / 0x10000;
            from.vy = g_effectDrawList->trail[3].vy / 0x10000;
            from.vz = g_effectDrawList->trail[3].vz / 0x10000;
            break;
        case 2:
            from.vx = g_effectDrawList->trail[4].vx / 0x10000;
            from.vy = g_effectDrawList->trail[4].vy / 0x10000;
            from.vz = g_effectDrawList->trail[4].vz / 0x10000;
            break;
        case 3:
            from.vx = g_effectDrawList->trail[5].vx / 0x10000;
            from.vy = g_effectDrawList->trail[5].vy / 0x10000;
            from.vz = g_effectDrawList->trail[5].vz / 0x10000;
            break;
        }
        break;
    }
    offset.vx = step->unk110[emitter->unk060];
    offset.vy = step->unk114[emitter->unk060];
    offset.vz = step->unk118[emitter->unk060];
    gte_SetRotMatrix(&emitter->mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&turned);
    from.vx += turned.vx;
    from.vy += turned.vy;
    from.vz += turned.vz;
    kind = step->unk104[emitter->unk060];
    index = step->unk10C[emitter->unk060];
    switch (kind) {
    case 0:
        switch (index) {
        case 0:
            to.vx = g_effectDrawList->strands[1][emitter->unk06B].vx / 0x10000;
            to.vy = g_effectDrawList->strands[1][emitter->unk06B].vy / 0x10000;
            to.vz = g_effectDrawList->strands[1][emitter->unk06B].vz / 0x10000;
            break;
        case 1:
            to.vx = g_effectDrawList->strands[2][emitter->unk06B].vx / 0x10000;
            to.vy = g_effectDrawList->strands[2][emitter->unk06B].vy / 0x10000;
            to.vz = g_effectDrawList->strands[2][emitter->unk06B].vz / 0x10000;
            break;
        case 2:
            to.vx = g_effectDrawList->strands[3][emitter->unk06B].vx / 0x10000;
            to.vy = g_effectDrawList->strands[3][emitter->unk06B].vy / 0x10000;
            to.vz = g_effectDrawList->strands[3][emitter->unk06B].vz / 0x10000;
            break;
        case 3:
            to.vx = g_effectDrawList->strands[4][emitter->unk06B].vx / 0x10000;
            to.vy = g_effectDrawList->strands[4][emitter->unk06B].vy / 0x10000;
            to.vz = g_effectDrawList->strands[4][emitter->unk06B].vz / 0x10000;
            break;
        }
        break;
    case 1:
        switch (index) {
        case 0:
            to.vx = g_effectDrawList->trail[2].vx / 0x10000;
            to.vy = g_effectDrawList->trail[2].vy / 0x10000;
            to.vz = g_effectDrawList->trail[2].vz / 0x10000;
            break;
        case 1:
            to.vx = g_effectDrawList->trail[3].vx / 0x10000;
            to.vy = g_effectDrawList->trail[3].vy / 0x10000;
            to.vz = g_effectDrawList->trail[3].vz / 0x10000;
            break;
        case 2:
            to.vx = g_effectDrawList->trail[4].vx / 0x10000;
            to.vy = g_effectDrawList->trail[4].vy / 0x10000;
            to.vz = g_effectDrawList->trail[4].vz / 0x10000;
            break;
        case 3:
            to.vx = g_effectDrawList->trail[5].vx / 0x10000;
            to.vy = g_effectDrawList->trail[5].vy / 0x10000;
            to.vz = g_effectDrawList->trail[5].vz / 0x10000;
            break;
        }
        break;
    }
    offset.vx = step->unk11C[emitter->unk060];
    offset.vy = step->unk120[emitter->unk060];
    offset.vz = step->unk124[emitter->unk060];
    gte_SetRotMatrix(&emitter->mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&turned);
    to.vx += turned.vx;
    to.vy += turned.vy;
    to.vz += turned.vz;
    t = step->unk128[emitter->unk060];
    emitter->pos.vx = (from.vx << 16) + ((to.vx - from.vx) * t << 4);
    emitter->pos.vy = (from.vy << 16) + ((to.vy - from.vy) * t << 4);
    emitter->pos.vz = (from.vz << 16) + ((to.vz - from.vz) * t << 4);
}
