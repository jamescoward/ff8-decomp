/**
 * @file effect_047_1D78.c
 * @brief Curse
 */
#include "common.h"
#include "effect/effect_047_1D78.h"
#include "effect/lib/entity.h"
#include "character.h"

void func_801A242C(EffectEntity *entity);

void func_801A2170(EffectEntity *entity);

void func_801A2128(EffectEntity *entity);

s32 func_801A24F8(s32 arg0);

static void func_801A1D78(SVECTOR *arg0) {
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

static void func_801A1EA8(SVECTOR *arg0) {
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

static void func_801A1FA8(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A20D4);

void func_801A2128(EffectEntity *entity) {
    if (D_801D93D0 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A2170);

void func_801A242C(EffectEntity *entity) {
}

static s32 func_801A2434(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2128, func_801A2170, func_801A242C };

    handlers[entity->pc](entity);
    if (D_801D93D0 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A24F8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A27B4);

static void func_801A280C(s32 arg0) {
    func_801A24F8(arg0);
}

void func_801A282C(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A2834);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A28F8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A2BE0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A356C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A3C58);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A3F7C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A49AC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A5100);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A532C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A544C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A5AB0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A5D18);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A5F64);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A61BC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_1D78", func_801A6444);
