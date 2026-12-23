/**
 * @file effect_088_1E44.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_088_1E44.h"
#include "character.h"

void func_801A2D88(EffectEntity *entity);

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

static void func_801A1E44(SVECTOR *arg0) {
    SVECTOR unused;
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;

    for (i = 3; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            if (count == 0) {
                minX = maxX = slot->pos.vx;
                minZ = maxZ = slot->pos.vz;
            } else {
                if (slot->pos.vx < minX) {
                    minX = slot->pos.vx;
                } else if (slot->pos.vx > maxX) {
                    maxX = slot->pos.vx;
                }
                if (slot->pos.vz < minZ) {
                    minZ = slot->pos.vz;
                } else if (slot->pos.vz > maxZ) {
                    maxZ = slot->pos.vz;
                }
            }
            count++;
        }
    }
    arg0->vx = (minX + maxX) / 2;
    arg0->vy = 0;
    arg0->vz = (minZ + maxZ) / 2;
}

static void func_801A1F74(SVECTOR *arg0) {
    SVECTOR unused;
    s16 count = 0;
    s32 i;

    arg0->vx = 0;
    arg0->vy = 0;
    arg0->vz = 0;

    for (i = 3; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            arg0->vx += D_800EF2D0[i].pos.vx;
            arg0->vz += D_800EF2D0[i].pos.vz;
            count++;
        }
    }
    if (count != 0) {
        arg0->vx /= count;
        arg0->vz /= count;
    }
}

void func_801A2074(SVECTOR *arg0) {
    SVECTOR unused;
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            if (count == 0) {
                minX = maxX = slot->pos.vx;
                minZ = maxZ = slot->pos.vz;
            } else {
                if (slot->pos.vx < minX) {
                    minX = slot->pos.vx;
                } else if (slot->pos.vx > maxX) {
                    maxX = slot->pos.vx;
                }
                if (slot->pos.vz < minZ) {
                    minZ = slot->pos.vz;
                } else if (slot->pos.vz > maxZ) {
                    maxZ = slot->pos.vz;
                }
            }
            count++;
        }
    }
    arg0->vx = (minX + maxX) / 2;
    arg0->vy = 0;
    arg0->vz = (minZ + maxZ) / 2;
}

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

void func_801A3044(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2D88(entity);
        entity->pc++;
    }
}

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
