/**
 * @file effect_037_0CCC.c
 * @brief Drink Magic
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect/lib/common.h"
#include "effect/effect_037_0CCC.h"

void func_801A0CCC(EffectEntity *entity, s16 arg1) {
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
