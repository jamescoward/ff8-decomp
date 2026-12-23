/**
 * @file effect_079_1F2C.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/effect_079_1F2C.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "character.h"

static void func_801A298C(EffectEntity *entity);

static void func_801A296C(EffectEntity *entity);

void func_801A258C(EffectEntity *entity);

void func_801A22D0(EffectEntity *entity);

void func_801A2288(EffectEntity *entity);

void func_801A2658(EffectEntity *entity);

void func_801A2914(EffectEntity *entity);

static void func_801A1F2C(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;
    // Slots 0 to 2 are the party and the enemies start at slot 3.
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

static void func_801A205C(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    s16 count = 0;
    s32 i;

    arg0->vx = 0;
    arg0->vy = 0;
    arg0->vz = 0;
    // Slots 0 to 2 are the party and the enemies start at slot 3.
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

static void func_801A215C(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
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

void func_801A2288(EffectEntity *entity) {
    if (D_801DE14C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A22D0);

void func_801A258C(EffectEntity *entity) {
}

static s32 func_801A2594(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2288, func_801A22D0, func_801A258C };

    handlers[entity->pc](entity);
    if (D_801DE14C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2658);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2914);

static void func_801A296C(EffectEntity *entity) {
    func_801A2658(entity);
}

static void func_801A298C(EffectEntity *entity) {
}

s32 func_801A2994(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2914, func_801A296C, func_801A298C };

    handlers[entity->pc](entity);
    if (D_801DE14C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2A58);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2D40);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3080);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3600);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3C20);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3F44);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A42E8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A48A8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A4F30);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A515C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A527C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A58E0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5B48);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5D94);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5FEC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A6274);
