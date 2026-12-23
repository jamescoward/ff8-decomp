/**
 * @file effect_084_1F04.c
 * @brief Angel Wing
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_084_1F04.h"
#include "character.h"

static void func_801A2964(EffectEntity *entity);

static void func_801A2944(EffectEntity *entity);

void func_801A2564(EffectEntity *entity);

void func_801A22A8(EffectEntity *entity);

void func_801A2260(EffectEntity *entity);

void func_801A2630(EffectEntity *entity);

void func_801A28EC(EffectEntity *entity);

static void func_801A1F04(SVECTOR *arg0) {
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

static void func_801A2034(SVECTOR *arg0) {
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

static void func_801A2134(SVECTOR *arg0) {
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

void func_801A2260(EffectEntity *entity) {
    if (D_801E3A4C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A22A8);

void func_801A2564(EffectEntity *entity) {
}

static s32 func_801A256C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2260, func_801A22A8, func_801A2564 };

    handlers[entity->pc](entity);
    if (D_801E3A4C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2630);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A28EC);

static void func_801A2944(EffectEntity *entity) {
    func_801A2630(entity);
}

static void func_801A2964(EffectEntity *entity) {
}

s32 func_801A296C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28EC, func_801A2944, func_801A2964 };

    handlers[entity->pc](entity);
    if (D_801E3A4C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2A30);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2D18);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3058);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A35D8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3BF8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3F1C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A42C0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A4880);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A4F08);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5134);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A528C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A53D0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A54EC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A560C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5C70);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6124);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A637C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6604);
