/**
 * @file effect_083_1DEC.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_083_1DEC.h"
#include "character.h"

void func_801A244C(EffectEntity *entity);

void func_801A2190(EffectEntity *entity);

void func_801A2148(EffectEntity *entity);

s32 func_801A2518(s32 arg0);

static void func_801A1DEC(SVECTOR *arg0) {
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

static void func_801A1F1C(SVECTOR *arg0) {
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

static void func_801A201C(SVECTOR *arg0) {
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

void func_801A2148(EffectEntity *entity) {
    if (D_801DA964 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2190);

void func_801A244C(EffectEntity *entity) {
}

static s32 func_801A2454(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2148, func_801A2190, func_801A244C };

    handlers[entity->pc](entity);
    if (D_801DA964 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2518);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A27D4);

static void func_801A282C(s32 arg0) {
    func_801A2518(arg0);
}

void func_801A284C(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2854);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2918);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2C00);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2F40);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A34C0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A3AE0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A3E04);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A41A8);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A4768);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A4DF0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A501C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5680);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A58E8);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5B34);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5D8C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A6014);
