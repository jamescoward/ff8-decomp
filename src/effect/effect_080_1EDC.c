/**
 * @file effect_080_1EDC.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_080_1EDC.h"
#include "character.h"

void func_801A253C(EffectEntity *entity);

void func_801A2280(EffectEntity *entity);

void func_801A2238(EffectEntity *entity);

s32 func_801A2608(s32 arg0);

static void func_801A1EDC(SVECTOR *arg0) {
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

static void func_801A200C(SVECTOR *arg0) {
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

static void func_801A210C(SVECTOR *arg0) {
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

void func_801A2238(EffectEntity *entity) {
    if (D_801DA758 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2280);

void func_801A253C(EffectEntity *entity) {
}

static s32 func_801A2544(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2238, func_801A2280, func_801A253C };

    handlers[entity->pc](entity);
    if (D_801DA758 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2608);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A28C4);

static void func_801A291C(s32 arg0) {
    func_801A2608(arg0);
}

void func_801A293C(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2944);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2A08);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2CF0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A3030);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A367C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A3D68);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A408C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A4430);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A4ABC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5210);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A543C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5AA0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5D08);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5F54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A61AC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A6434);
