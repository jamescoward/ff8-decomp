/**
 * @file effect_074_1EF4.c
 * @brief LV?Death (Quistis)
 */
#include "common.h"
#include "effect/effect_074_1EF4.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "character.h"

static void func_801A2954(EffectEntity *entity);

static void func_801A2934(EffectEntity *entity);

void func_801A2554(EffectEntity *entity);

void func_801A2298(EffectEntity *entity);

void func_801A2250(EffectEntity *entity);

void func_801A2620(EffectEntity *entity);

void func_801A28DC(EffectEntity *entity);

static void func_801A1EF4(SVECTOR *arg0) {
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

static void func_801A2024(SVECTOR *arg0) {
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

static void func_801A2124(SVECTOR *arg0) {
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

void func_801A2250(EffectEntity *entity) {
    if (D_801DED60 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A2298);

void func_801A2554(EffectEntity *entity) {
}

static s32 func_801A255C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2250, func_801A2298, func_801A2554 };

    handlers[entity->pc](entity);
    if (D_801DED60 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A2620);

void func_801A28DC(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2620(entity);
        entity->pc++;
    }
}

static void func_801A2934(EffectEntity *entity) {
    func_801A2620(entity);
}

static void func_801A2954(EffectEntity *entity) {
}

s32 func_801A295C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28DC, func_801A2934, func_801A2954 };

    handlers[entity->pc](entity);
    if (D_801DED60 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A2A20);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A2D08);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A3048);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A3694);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A3D80);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A40A4);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A4448);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A4AD4);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A5228);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A5454);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A55AC);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A5718);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A5838);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A5E9C);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A6104);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A6350);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A65A8);

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074_1EF4", func_801A6830);
