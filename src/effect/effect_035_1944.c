/**
 * @file effect_035_1944.c
 * @brief Life
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_035_1944.h"
#include "effect/lib/sprite.h"
#include "effect/effect_035_10F4.h"
#include "effect/effect_035_1864.h"
#include "effect/lib/common.h"
#include "psxsdk/libc.h"

void func_801A26A4(EffectEntity *entity);

static void func_801A2618(EffectEntity *entity);

static void func_801A25C4(EffectEntity *entity);

static void func_801A2588(EffectEntity *entity);

static void func_801A2548(EffectEntity *entity);

static void func_801A1FF0(EffectEntity *entity);

static void func_801A1EEC(EffectEntity *entity);

static void func_801A1DFC(EffectEntity *entity);

static void func_801A1BBC(EffectEntity *entity);

static void func_801A19D0(EffectEntity *entity);

static s32 func_801A2198(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
} func_801A2364_arg0;

static s32 func_801A2364(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
} func_801A26AC_arg0;

static EffectEntity *func_801A1944(EffectEntity *arg0, BattleSpriteAnim *arg1, s16 arg2, s16 arg3);

static s32 func_801A2488(EffectEntity *entity);

void func_801A2480(EffectEntity *entity);

static void func_801A2438(EffectEntity *entity);

static void func_801A2424(EffectEntity *entity);

void func_801A235C(EffectEntity *entity);

static void func_801A2254(EffectEntity *entity);

static void func_801A2240(EffectEntity *entity);

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A28B4(EffectEntity *entity);

static void func_801A2884(EffectEntity *entity);

static void func_801A2834(EffectEntity *entity);

static void func_801A27DC(EffectEntity *entity);

static void func_801A27C8(EffectEntity *entity);

void func_801A2190(EffectEntity *entity);

static void func_801A2134(EffectEntity *entity);

static void func_801A2120(EffectEntity *entity);

s32 func_801A26AC(EffectEntity *entity);

static EffectEntity *func_801A1944(EffectEntity *arg0, BattleSpriteAnim *arg1, s16 arg2, s16 arg3) {
    EffectEntity *child = effectSpawnTask(&D_801D0244, func_801A2488, 0x70, arg0);

    effectSlotAnchor0(child, &child->pos);
    child->unk04C = arg1;
    child->unk054 = arg3;
    child->unk052 = arg2;
    child->unk068 = ONE;
    return child;
}

static void func_801A19D0(EffectEntity *entity) {
    SVECTOR offset;
    EffectEntity *child;

    if (entity->unk024 == 0) {
        func_801A1944(entity, &D_801A3058, 2, -0x400);
    }
    if (entity->unk024 >= 11 && entity->unk024 < 22 && !(entity->unk024 & 1)) {
        child = func_801A1944(entity, &D_801A3058, 2, -0x400);
        offset.vx = (rand() & 0x7FFF) % (entity->unk058 / 2 + 1);
        offset.vy = (rand() & 0x7FFF) % (entity->unk05A + 1);
        offset.vz = (rand() & 0x7FFF) % (entity->unk058 / 2 + 1);
        if (rand() & 1) {
            offset.vx *= -1;
        }
        if (rand() & 1) {
            offset.vz *= -1;
        }
        child->pos.vx += offset.vx;
        child->pos.vy -= offset.vy;
        child->pos.vz += offset.vz;
    }
}

static void func_801A1BBC(EffectEntity *entity) {
    EffectEntity *child;
    s16 height;
    s16 radius;
    s16 angle;
    s16 dist;
    s32 i;

    if (entity->unk024 < 31) {
        height = entity->unk05A;
        if (height == 0) {
            height = 1;
        }
        for (i = 0; i < entity->unk05C; i++) {
            radius = (rand() & 1) ? entity->unk058 / 2 : entity->unk058;
            if (radius == 0) {
                radius = 1;
            }
            if (rand() & 1) {
                child = func_801A1944(entity, &D_801A2B54, 15, -0x200);
            } else {
                child = func_801A1944(entity, &D_801A2D00, 15, -0x200);
            }
            angle = rand() & 0xFFF;
            dist = rand() % radius;
            child->unk068 = entity->unk05E;
            child->unk06A = (((func_801A26AC_arg0 *)entity)->unk60 - entity->unk05E) / 16;
            child->pos.vx += rsin(angle) * dist / ONE;
            child->pos.vz += rcos(angle) * dist / ONE;
            child->pos.vy -= rand() % height + 0x100;
        }
    }
}

static void func_801A1DFC(EffectEntity *entity) {
    func_801A2364_arg0 *child;
    EffectEntity *task;

    if (entity->unk024 >= 11 && entity->unk024 < 30) {
        task = effectSpawnTask(&D_801D0244, func_801A2364, 0x70, entity);
        child = (func_801A2364_arg0 *)task;
        effectSlotAnchor0(task, &task->pos);
        task->pos.vy += ((func_801A26AC_arg0 *)entity)->unk62;
        child->unk60 = task->pos;
        task->unk04C = &D_801A2EAC;
        task->unk052 = 15;
        task->unk068 = ONE;
        task->unk040.vy = rand() & 0xFFF;
        task->unk06C = (entity->unk024 - 10) / 3 + 8;
    }
}

static void func_801A1EEC(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 >= 21 && entity->unk024 < 37) {
        child = effectSpawnTask(&D_801D0244, func_801A2198, 0x70, entity);
        child->unk04C = &D_801A30B4;
        child->unk052 = 9;
        child->unk068 = ONE;
        child->unk040.vy = rand() & 0xFFF;
        effectSlotAnchor0(child, &child->pos);
        child->pos.vx += rsin(child->unk040.vy) / 8;
        child->pos.vz += rcos(child->unk040.vy) / 8;
        child->pos.vy -= (rand() & 0x1FF) + 0x80;
        child->unk05A = (rand() & 0xF) + 16;
    }
}

static void func_801A1FF0(EffectEntity *entity) {
    EffectSpark *spark;
    s32 count;
    s32 i;

    if (entity->unk024 >= 4 && entity->unk024 < 16) {
        if (entity->unk024 >= 15) {
            count = 1;
        } else if (entity->unk024 >= 11) {
            count = 3;
        } else if (entity->unk024 >= 6) {
            count = 2;
        } else {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            spark = effectSpawnTask(&D_801D2644, func_801A10F4, sizeof(EffectSpark), entity);
            spark->unk056 = 8;
            spark->r = 16;
            spark->g = 16;
            spark->b = 16;
            spark->unk050 = 16;
            spark->unk051 = 5;
            spark->unk052 = 8;
            spark->unk03C = 0x100;
            spark->unk03E = 16;
            spark->unk040 = 64;
            spark->unk042 = 16;
            if (rand() & 1) {
                spark->unk058 = 64;
            } else {
                spark->unk058 = -64;
            }
        }
    }
}

static void func_801A2120(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2134(EffectEntity *entity) {
    entity->pos.vy += entity->unk05A;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2190(EffectEntity *entity) {
}

static s32 func_801A2198(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2120, func_801A2134, func_801A2190 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A2240(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2254(EffectEntity *entity) {
    func_801A2364_arg0 *arg0 = (func_801A2364_arg0 *)entity;

    entity->unk040.vy = (entity->unk040.vy + 0x80) & 0xFFF;
    entity->pos.vx = arg0->unk60.vx;
    entity->pos.vz = arg0->unk60.vz;
    entity->pos.vx += rsin(entity->unk040.vy) / entity->unk06C;
    entity->pos.vz += rcos(entity->unk040.vy) / entity->unk06C;
    entity->pos.vy -= 0x40;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A235C(EffectEntity *entity) {
}

static s32 func_801A2364(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2240, func_801A2254, func_801A235C };

    handlers[entity->pc](entity);
    entity->unk068 += entity->unk06A;
    func_801A1864(entity, entity->unk068);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A2424(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2438(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2480(EffectEntity *entity) {
}

static s32 func_801A2488(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2424, func_801A2438, func_801A2480 };

    handlers[entity->pc](entity);
    entity->unk068 += entity->unk06A;
    func_801A1864(entity, entity->unk068);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A2548(EffectEntity *entity) {
    func_801A26AC_arg0 *arg0 = (func_801A26AC_arg0 *)entity;

    entity->unk058 = 0;
    entity->unk05A = 0;
    entity->unk05C = 1;
    entity->unk05E = 0x100;
    arg0->unk60 = ONE;
    arg0->unk62 = 0;
    entity->flags |= EFFECT_FLAG_UNK02;
    entity->pc++;
}

static void func_801A2588(EffectEntity *entity) {
    entity->unk05E += 0x180;
    entity->unk058 += 102;
    if (entity->unk024 > 10) {
        entity->pc++;
    }
}

static void func_801A25C4(EffectEntity *entity) {
    func_801A26AC_arg0 *arg0 = (func_801A26AC_arg0 *)entity;

    entity->unk058 -= 76;
    entity->unk05A += 64;
    arg0->unk62 -= 38;
    if (entity->unk024 > 20) {
        entity->unk05C = 1;
        arg0->unk60 = 16;
        entity->pc++;
    }
}

static void func_801A2618(EffectEntity *entity) {
    entity->unk05E -= 255;
    if (entity->unk024 > 30) {
        entity->unk010->unk063 = 0;
        func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
        entity->flags &= ~EFFECT_FLAG_UNK02;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A26A4(EffectEntity *entity) {
}

s32 func_801A26AC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A2548, func_801A2588, func_801A25C4, func_801A2618,
                                  func_801A26A4 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK02) {
        func_801A1BBC(entity);
        func_801A19D0(entity);
        func_801A1DFC(entity);
        func_801A1EEC(entity);
        func_801A1FF0(entity);
    }
    if (entity->unk024 == 0) {
        func_800C4764(D_801A2A54, 0, 128);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A27C8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A27DC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C46A4, func_801A26AC, 0x64, entity);
    entity->pc++;
}

static void func_801A2834(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A2884(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A28B4(EffectEntity *entity) {
}

s32 func_801A28BC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A27C8, func_801A27DC, func_801A2834, func_801A2884,
                                  func_801A28B4 };

    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801C442C;
    } else {
        g_effectPrimCursor = D_801C4430;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801C46A4);
    entity->unk05E += func_800B2B68(&D_801C7EF4);
    entity->unk05E += func_800B2B68(&D_801D0244);
    entity->unk05E += func_800B2B68(&D_801D2644);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}
