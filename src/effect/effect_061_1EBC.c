/**
 * @file effect_061_1EBC.c
 * @brief Revive
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_061_1EBC.h"
#include "character.h"

static void func_801A291C(EffectEntity *entity);

static void func_801A28FC(EffectEntity *entity);

void func_801A251C(EffectEntity *entity);

void func_801A2260(EffectEntity *entity);

void func_801A2218(EffectEntity *entity);

void func_801A25E8(EffectEntity *entity);

void func_801A28A4(EffectEntity *entity);

static void func_801A1EBC(SVECTOR *arg0) {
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

static void func_801A1FEC(SVECTOR *arg0) {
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

static void func_801A20EC(SVECTOR *arg0) {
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

void func_801A2218(EffectEntity *entity) {
    if (D_801D89BC == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A2260);

void func_801A251C(EffectEntity *entity) {
}

static s32 func_801A2524(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2218, func_801A2260, func_801A251C };

    handlers[entity->pc](entity);
    if (D_801D89BC == 0) {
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

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A25E8);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A28A4);

static void func_801A28FC(EffectEntity *entity) {
    func_801A25E8(entity);
}

static void func_801A291C(EffectEntity *entity) {
}

s32 func_801A2924(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28A4, func_801A28FC, func_801A291C };

    handlers[entity->pc](entity);
    if (D_801D89BC == 0) {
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

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A29E8);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A2CD0);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A3010);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A3590);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A3BB0);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A3ED4);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A4278);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A4838);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A4EC0);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A50EC);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A520C);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A5870);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A5AD8);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A5D24);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A5F7C);

INCLUDE_ASM("asm/ovl/effect_061/nonmatchings/effect_061_1EBC", func_801A6204);
