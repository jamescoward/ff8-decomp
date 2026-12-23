/**
 * @file effect_095_1DA4.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "effect/lib/entity.h"
#include "effect/effect_095_1DA4.h"
#include "character.h"

void func_80191DA4(SVECTOR *arg0) {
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

static void func_80191ED4(SVECTOR *arg0) {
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

static void func_80191FD4(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80192100);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801923E8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80192728);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80192CA8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801932C8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801935EC);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80193990);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80193F50);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801945D8);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80194804);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801948E4);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80194C34);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80195098);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_801956FC);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80195964);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80195BB0);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80195E08);

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_1DA4", func_80196090);
