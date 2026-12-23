/**
 * @file effect_099_1DA4.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_1DA4.h"
#include "effect/lib/common.h"
#include "character.h"

void func_8019253C(EffectEntity *entity);

void func_80192280(EffectEntity *entity);

void func_80192238(EffectEntity *entity);

void func_80192190(EffectEntity *entity);

void func_80192134(EffectEntity *entity);

void func_80192100(EffectEntity *entity);

s32 func_80192608(s32 arg0);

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

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192100);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192134);

void func_80192190(EffectEntity *entity) {
}

s32 func_80192198(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80192100, func_80192134, func_80192190 };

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

void func_80192238(EffectEntity *entity) {
    if (D_801CDBC8 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192280);

void func_8019253C(EffectEntity *entity) {
}

s32 func_80192544(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80192238, func_80192280, func_8019253C };

    handlers[entity->pc](entity);
    if (D_801CDBC8 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192608);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_801928C4);

static void func_8019291C(s32 arg0) {
    func_80192608(arg0);
}

void func_8019293C(void) {
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192944);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192A08);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192B28);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_8019311C);

void func_801936DC(EffectEntity *arg0, s16 arg1) {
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
