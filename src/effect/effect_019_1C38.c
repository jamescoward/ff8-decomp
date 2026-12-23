/**
 * @file effect_019_1C38.c
 * @brief Raldo Ball
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "effect/effect_019_1C38.h"
#include "character.h"

void func_801A2298(EffectEntity *entity);

void func_801A1FDC(EffectEntity *entity);

void func_801A1F94(EffectEntity *entity);

s32 func_801A2364(s32 arg0);

static void func_801A1C38(SVECTOR *arg0) {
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

static void func_801A1D68(SVECTOR *arg0) {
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

static void func_801A1E68(SVECTOR *arg0) {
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

void func_801A1F94(EffectEntity *entity) {
    if (D_801D8840 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A1FDC);

void func_801A2298(EffectEntity *entity) {
}

s32 func_801A22A0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1F94, func_801A1FDC, func_801A2298 };

    handlers[entity->pc](entity);
    if (D_801D8840 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A2364);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A2620);

static void func_801A2678(s32 arg0) {
    func_801A2364(arg0);
}

void func_801A2698(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A26A0);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A2764);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A2A4C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A2D8C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A330C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A392C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A3C50);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A3FF4);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A45B4);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A4C3C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A4E68);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A4F88);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A55EC);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A5854);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A5AA0);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A5CF8);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_1C38", func_801A5F80);
