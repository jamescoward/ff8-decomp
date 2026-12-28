/**
 * @file effect_005_1880.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_005_1880.h"
#include "effect/lib/common.h"
#include "effect/lib/sprite.h"
#include "effect/effect_005_10C8.h"
#include "psxsdk/libc.h"

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

// The task keeps two halfwords at 0x60, where EffectEntity has bytes.
typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
} func_801A2680_arg0; /* 0x64 */

// The task keeps a vector at 0x60, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
} func_801A2338_arg0; /* 0x70 */

void func_801A2164(EffectEntity *entity);

static void func_801A2108(EffectEntity *entity);

static void func_801A20F4(EffectEntity *entity);

static s32 func_801A216C(EffectEntity *entity);

static s32 func_801A2338(EffectEntity *entity);

static s32 func_801A245C(EffectEntity *entity);

static s32 func_801A2680(EffectEntity *entity);

void func_801A1880(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

static EffectEntity *func_801A1918(EffectEntity *arg0, BattleSpriteAnim *arg1, s16 arg2, s16 arg3) {
    EffectEntity *child = effectSpawnTask(&D_801CFBE8, func_801A245C, 0x70, arg0);

    effectSlotAnchor0(child, &child->pos);
    child->unk04C = arg1;
    child->unk054 = arg3;
    child->unk052 = arg2;
    child->unk068 = ONE;
    return child;
}

static void func_801A19A4(EffectEntity *entity) {
    SVECTOR offset;
    EffectEntity *child;

    if (entity->unk024 == 0) {
        func_801A1918(entity, &D_801A302C, 2, -0x400);
    }
    if (entity->unk024 >= 11 && entity->unk024 < 22 && !(entity->unk024 & 1)) {
        child = func_801A1918(entity, &D_801A302C, 2, -0x400);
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

static void func_801A1B90(EffectEntity *entity) {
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
                child = func_801A1918(entity, &D_801A2B28, 15, -0x200);
            } else {
                child = func_801A1918(entity, &D_801A2CD4, 15, -0x200);
            }
            angle = rand() & 0xFFF;
            dist = rand() % radius;
            child->unk068 = entity->unk05E;
            child->unk06A = (((func_801A2680_arg0 *)entity)->unk60 - entity->unk05E) / 16;
            child->pos.vx += rsin(angle) * dist / ONE;
            child->pos.vz += rcos(angle) * dist / ONE;
            child->pos.vy -= rand() % height + 0x100;
        }
    }
}

static void func_801A1DD0(EffectEntity *entity) {
    func_801A2338_arg0 *child;
    EffectEntity *task;

    if (entity->unk024 >= 11 && entity->unk024 < 30) {
        task = effectSpawnTask(&D_801CFBE8, func_801A2338, 0x70, entity);
        child = (func_801A2338_arg0 *)task;
        effectSlotAnchor0(task, &task->pos);
        task->pos.vy += ((func_801A2680_arg0 *)entity)->unk62;
        child->unk60 = task->pos;
        task->unk04C = &D_801A2E80;
        task->unk052 = 15;
        task->unk068 = ONE;
        task->unk040.vy = rand() & 0xFFF;
        task->unk06C = (entity->unk024 - 10) / 3 + 8;
    }
}

static void func_801A1EC0(EffectEntity *entity) {
    EffectEntity *child;

    if (entity->unk024 >= 21 && entity->unk024 < 37) {
        child = effectSpawnTask(&D_801CFBE8, func_801A216C, 0x70, entity);
        child->unk04C = &D_801A3088;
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

static void func_801A1FC4(EffectEntity *entity) {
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
            spark = effectSpawnTask(&D_801D1FE8, func_801A10C8, sizeof(EffectSpark), entity);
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

static void func_801A20F4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2108(EffectEntity *entity) {
    entity->pos.vy += entity->unk05A;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2164(EffectEntity *entity) {
}

static s32 func_801A216C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A20F4, func_801A2108, func_801A2164 };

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

static void func_801A2214(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2228(EffectEntity *entity) {
    func_801A2338_arg0 *arg0 = (func_801A2338_arg0 *)entity;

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

void func_801A2330(EffectEntity *entity) {
}

static s32 func_801A2338(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2214, func_801A2228, func_801A2330 };

    handlers[entity->pc](entity);
    entity->unk068 += entity->unk06A;
    func_801A1880(entity, entity->unk068);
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

static void func_801A23F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A240C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2454(EffectEntity *entity) {
}

static s32 func_801A245C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A23F8, func_801A240C, func_801A2454 };

    handlers[entity->pc](entity);
    entity->unk068 += entity->unk06A;
    func_801A1880(entity, entity->unk068);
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

static void func_801A251C(EffectEntity *entity) {
    func_801A2680_arg0 *arg0 = (func_801A2680_arg0 *)entity;

    entity->unk058 = 0;
    entity->unk05A = 0;
    entity->unk05C = 1;
    entity->unk05E = 0x100;
    arg0->unk60 = ONE;
    arg0->unk62 = 0;
    entity->flags |= EFFECT_FLAG_UNK02;
    entity->pc++;
}

static void func_801A255C(EffectEntity *entity) {
    entity->unk05E += 0x180;
    entity->unk058 += 102;
    if (entity->unk024 > 10) {
        entity->pc++;
    }
}

static void func_801A2598(EffectEntity *entity) {
    func_801A2680_arg0 *arg0 = (func_801A2680_arg0 *)entity;

    entity->unk058 -= 76;
    entity->unk05A += 64;
    arg0->unk62 -= 38;
    if (entity->unk024 > 20) {
        entity->unk05C = 1;
        arg0->unk60 = 16;
        entity->pc++;
    }
}

static void func_801A25EC(EffectEntity *entity) {
    entity->unk05E -= 255;
    if (entity->unk024 > 30) {
        entity->unk010->unk063 = 0;
        func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
        entity->flags &= ~EFFECT_FLAG_UNK02;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2678(EffectEntity *entity) {
}

static s32 func_801A2680(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A251C, func_801A255C, func_801A2598, func_801A25EC,
                                  func_801A2678 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK02) {
        func_801A1B90(entity);
        func_801A19A4(entity);
        func_801A1DD0(entity);
        func_801A1EC0(entity);
        func_801A1FC4(entity);
    }
    if (entity->unk024 == 0) {
        func_800C4764(D_801A2A28, 0, 128);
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

static void func_801A279C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A27B0(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C4048, func_801A2680, 0x64, entity);
    entity->pc++;
}

static void func_801A2808(EffectEntity *entity) {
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

static void func_801A2858(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2888(EffectEntity *entity) {
}

s32 func_801A2890(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A279C, func_801A27B0, func_801A2808, func_801A2858,
                                  func_801A2888 };

    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801C3DD0;
    } else {
        g_effectPrimCursor = D_801C3DD4;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801C4048);
    entity->unk05E += func_800B2B68(&D_801C7898);
    entity->unk05E += func_800B2B68(&D_801CFBE8);
    entity->unk05E += func_800B2B68(&D_801D1FE8);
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
