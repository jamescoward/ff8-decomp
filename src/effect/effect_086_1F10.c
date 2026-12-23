/**
 * @file effect_086_1F10.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_086_1F10.h"
#include "character.h"

static void func_801A2970(EffectEntity *entity);

static void func_801A2950(EffectEntity *entity);

void func_801A2570(EffectEntity *entity);

void func_801A22B4(EffectEntity *entity);

void func_801A226C(EffectEntity *entity);

void func_801A263C(EffectEntity *entity);

void func_801A28F8(EffectEntity *entity);

void func_801A1F10(SVECTOR *arg0) {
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

static void func_801A2040(SVECTOR *arg0) {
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

static void func_801A2140(SVECTOR *arg0) {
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

void func_801A226C(EffectEntity *entity) {
    if (D_801E2694 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A22B4);

void func_801A2570(EffectEntity *entity) {
}

static s32 func_801A2578(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A226C, func_801A22B4, func_801A2570 };

    handlers[entity->pc](entity);
    if (D_801E2694 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A263C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A28F8);

static void func_801A2950(EffectEntity *entity) {
    func_801A263C(entity);
}

static void func_801A2970(EffectEntity *entity) {
}

s32 func_801A2978(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28F8, func_801A2950, func_801A2970 };

    handlers[entity->pc](entity);
    if (D_801E2694 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A2A3C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A2D24);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A3064);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A35E4);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A3C04);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A3F28);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A42CC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A488C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A4F14);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A569C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A58C8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A5968);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A5AC0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A5C04);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A5D84);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A5EA4);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A6508);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A6770);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A69BC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A6C14);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_1F10", func_801A6E9C);
