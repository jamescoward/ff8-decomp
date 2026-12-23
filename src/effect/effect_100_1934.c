/**
 * @file effect_100_1934.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_100_1934.h"
#include "effect/lib/common.h"
#include "character.h"

void func_80191D20(EffectEntity *entity);

void func_80191CC4(EffectEntity *entity);

void func_80191C90(EffectEntity *entity);

void func_80191934(SVECTOR *arg0) {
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

static void func_80191A64(SVECTOR *arg0) {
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

static void func_80191B64(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191C90);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191CC4);

void func_80191D20(EffectEntity *entity) {
}

s32 func_80191D28(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80191C90, func_80191CC4, func_80191D20 };

    handlers[entity->pc](entity);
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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191DC8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801920C8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192420);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801927DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192BF4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192F30);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801932EC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801936DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80193B58);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80193E0C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80194400);

void func_801949C0(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}
