/**
 * @file effect_087_1F20.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_087_1F20.h"
#include "character.h"

void func_801A2580(EffectEntity *entity);

void func_801A22C4(EffectEntity *entity);

void func_801A227C(EffectEntity *entity);

s32 func_801A264C(s32 arg0);

static void func_801A1F20(SVECTOR *arg0) {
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

static void func_801A2050(SVECTOR *arg0) {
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

static void func_801A2150(SVECTOR *arg0) {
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

void func_801A227C(EffectEntity *entity) {
    if (D_801E979C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A22C4);

void func_801A2580(EffectEntity *entity) {
}

static s32 func_801A2588(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A227C, func_801A22C4, func_801A2580 };

    handlers[entity->pc](entity);
    if (D_801E979C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A264C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2908);

static void func_801A2960(s32 arg0) {
    func_801A264C(arg0);
}

void func_801A2980(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2988);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2A4C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2D34);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3074);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A35F4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3C14);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3F38);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A42DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A489C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A4F24);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5150);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A52A8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A53C8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5A2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5C94);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5EE0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A6138);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A63C0);
