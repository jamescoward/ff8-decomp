/**
 * @file effect_088_1E44.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_088_1E44.h"

void func_801A2CBC(EffectEntity *entity);

void func_801A29B8(EffectEntity *entity);

void func_801A2970(EffectEntity *entity);

void func_801A30BC(EffectEntity *entity);

void func_801A309C(EffectEntity *entity);

void func_801A3044(EffectEntity *entity);

void func_801A24A4(EffectEntity *entity);

void func_801A21E8(EffectEntity *entity);

void func_801A21A0(EffectEntity *entity);

s32 func_801A2570(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A1E44);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A1F74);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A2074);

void func_801A21A0(EffectEntity *entity) {
    if (D_801E89F4 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A21E8);

void func_801A24A4(EffectEntity *entity) {
}

static s32 func_801A24AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A21A0, func_801A21E8, func_801A24A4 };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
        entity->unk038.vz++;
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A2570);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A282C);

static void func_801A2884(s32 arg0) {
    func_801A2570(arg0);
}

void func_801A28A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A28AC);

void func_801A2970(EffectEntity *entity) {
    if (D_801E89F4 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A29B8);

void func_801A2CBC(EffectEntity *entity) {
}

s32 func_801A2CC4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2970, func_801A29B8, func_801A2CBC };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
        entity->unk038.vz++;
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A2D88);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A3044);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A309C);

void func_801A30BC(EffectEntity *entity) {
}

static s32 func_801A30C4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A3044, func_801A309C, func_801A30BC };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
        entity->unk038.vz++;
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A3188);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A3470);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A37B0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A3D30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A4350);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A4674);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A4A18);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A4FD8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A5660);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A588C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A59E4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A5B00);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A6164);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A63CC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A6618);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A6870);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A6AF8);
