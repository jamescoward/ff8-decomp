/**
 * @file effect_015_0CB0.c
 * @brief Draw
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect/lib/common.h"
#include "effect/effect_015_0CB0.h"

void func_801A0CB0(EffectEntity *entity, s16 arg1) {
    MATRIX m;
    SVECTOR rot;
    SVECTOR offset;
    SVECTOR rotated;

    if (arg1 == 0) {
        arg1 = 1;
    }
    rot.vy = rand() & 0xFFF;
    rot.vx = rand() & 0xFFF;
    effectMatrixIdentity(&m);
    effectMatrixRotY(&m, rot.vy);
    effectMatrixRotX(&m, rot.vx);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = rand() % arg1;
    ApplyMatrixSV(&m, &offset, &rotated);
    entity->pos.vx += rotated.vx * 2;
    entity->pos.vy += rotated.vy;
    entity->pos.vz += rotated.vz * 2;
}
