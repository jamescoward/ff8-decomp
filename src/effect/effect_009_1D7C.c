/**
 * @file effect_009_1D7C.c
 * @brief Doom Activation
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "effect/effect_009_1D7C.h"
#include "character.h"

void func_801A23DC(EffectEntity *entity);

void func_801A2120(EffectEntity *entity);

void func_801A20D8(EffectEntity *entity);

s32 func_801A24A8(s32 arg0);

static void func_801A1D7C(SVECTOR *arg0) {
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

static void func_801A1EAC(SVECTOR *arg0) {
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

static void func_801A1FAC(SVECTOR *arg0) {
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

void func_801A20D8(EffectEntity *entity) {
    if (D_801D3904 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A2120);

void func_801A23DC(EffectEntity *entity) {
}

s32 func_801A23E4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A20D8, func_801A2120, func_801A23DC };

    handlers[entity->pc](entity);
    if (D_801D3904 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A24A8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A2764);

static void func_801A27BC(s32 arg0) {
    func_801A24A8(arg0);
}

void func_801A27DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A27E4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A28A8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A2B90);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A2ED0);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A351C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A3C08);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A3F2C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A42D0);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A495C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A50B0);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A52DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A53FC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5A60);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5CC8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5F14);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A616C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A63F4);
