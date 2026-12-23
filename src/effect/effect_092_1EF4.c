/**
 * @file effect_092_1EF4.c
 * @brief Angelo Search
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_092_1EF4.h"
#include "character.h"

void func_801A2554(EffectEntity *entity);

void func_801A2298(EffectEntity *entity);

void func_801A2250(EffectEntity *entity);

s32 func_801A2620(s32 arg0);

static void func_801A1EF4(SVECTOR *arg0) {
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

static void func_801A2024(SVECTOR *arg0) {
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

static void func_801A2124(SVECTOR *arg0) {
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

void func_801A2250(EffectEntity *entity) {
    if (D_801D9330 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2298);

void func_801A2554(EffectEntity *entity) {
}

static s32 func_801A255C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2250, func_801A2298, func_801A2554 };

    handlers[entity->pc](entity);
    if (D_801D9330 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2620);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A28DC);

static void func_801A2934(s32 arg0) {
    func_801A2620(arg0);
}

void func_801A2954(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A295C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2A20);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2D08);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3048);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A35C8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3BE8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3F0C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A42B0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A4870);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A4EF8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5124);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A527C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A53C0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A54E0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5B44);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5DAC);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5FF8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A6250);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A64D8);
