/**
 * @file effect_009_1D7C.c
 * @brief Doom Activation
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "effect/effect_009_1D7C.h"
#include "character.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
} func_801A52DC_arg0;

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

void func_801A52DC(func_801A52DC_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A53FC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5A60);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5CC8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A5F14);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A616C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_1D7C", func_801A63F4);
