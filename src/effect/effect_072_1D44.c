/**
 * @file effect_072_1D44.c
 * @brief Aqua Breath (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_072_1D44.h"
#include "character.h"

static void func_801A2908(EffectEntity *entity);

static void func_801A28E8(EffectEntity *entity);

void func_801A2508(EffectEntity *entity);

void func_801A224C(EffectEntity *entity);

void func_801A2204(EffectEntity *entity);

void func_801A25D4(EffectEntity *entity);

void func_801A2890(EffectEntity *entity);

void func_801A1D44(SVECTOR *arg0) {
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

static void func_801A1E74(SVECTOR *arg0) {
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

static void func_801A1F74(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A20A0);

void func_801A2204(EffectEntity *entity) {
    if (D_801D7154 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A224C);

void func_801A2508(EffectEntity *entity) {
}

static s32 func_801A2510(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2204, func_801A224C, func_801A2508 };

    handlers[entity->pc](entity);
    if (D_801D7154 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A25D4);

void func_801A2890(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A25D4(entity);
        entity->pc++;
    }
}

static void func_801A28E8(EffectEntity *entity) {
    func_801A25D4(entity);
}

static void func_801A2908(EffectEntity *entity) {
}

s32 func_801A2910(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2890, func_801A28E8, func_801A2908 };

    handlers[entity->pc](entity);
    if (D_801D7154 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A29D4);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2CBC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2FFC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A357C);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A3B9C);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4264);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4824);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4EAC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A50D8);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A51EC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5348);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A59AC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5C14);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5E60);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A60B8);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A6340);
