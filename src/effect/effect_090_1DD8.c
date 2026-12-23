/**
 * @file effect_090_1DD8.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "effect/effect_090_1DD8.h"
#include "character.h"

static void func_80191DD8(SVECTOR *arg0) {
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

static void func_80191F08(SVECTOR *arg0) {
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

static void func_80192008(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80192134);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_8019241C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_8019275C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80192DA8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80193494);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_801937B8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80193B5C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_801941E8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_8019493C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80194B68);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_801951CC);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80195434);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80195680);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_801958D8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_1DD8", func_80195B60);
