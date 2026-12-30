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
#include "effect/lib/tint.h"
#include "psxsdk/libgte.h"

#define FUNC_801A25D4_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A25D4_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A25D4_arg0;

#define FUNC_801A224C_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A224C_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A224C_arg0;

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

#ifdef NON_MATCHING
s32 func_801A20A0(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    BattleEffectSlot *target;
    s32 i;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 max;

    for (i = 0, max = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
        target = &D_800EF2D0[entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0];
        dx = target->pos.vx - slot->pos.vx;
        dz = target->pos.vz - slot->pos.vz;
        dist = SquareRoot0(dx * dx + dz * dz);
        if (dist > max) {
            max = dist;
        }
    }
    return max;
}
#else
INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A20A0);
#endif

void func_801A2204(EffectEntity *entity) {
    if (D_801D7154 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A224C(EffectEntity *entity) {
    func_801A224C_arg0 *script = (func_801A224C_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801D7154 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801D7154 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A224C_prim *quad = (func_801A224C_prim *)D_800FA5F0;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A224C_XY(0, 0);
        quad->xy1 = FUNC_801A224C_XY(160, 0);
        quad->xy2 = FUNC_801A224C_XY(0, 120);
        quad->xy3 = FUNC_801A224C_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A224C_XY(160, 0);
        quad->xy1 = FUNC_801A224C_XY(320, 0);
        quad->xy2 = FUNC_801A224C_XY(160, 120);
        quad->xy3 = FUNC_801A224C_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A224C_XY(0, 120);
        quad->xy1 = FUNC_801A224C_XY(160, 120);
        quad->xy2 = FUNC_801A224C_XY(0, 240);
        quad->xy3 = FUNC_801A224C_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A224C_XY(160, 120);
        quad->xy1 = FUNC_801A224C_XY(320, 120);
        quad->xy2 = FUNC_801A224C_XY(160, 240);
        quad->xy3 = FUNC_801A224C_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        D_800FA5F0 = (s32)(mode + 1);
    }
}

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

void func_801A25D4(EffectEntity *entity) {
    func_801A25D4_arg0 *script = (func_801A25D4_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801D7154 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801D7154 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A25D4_prim *quad = (func_801A25D4_prim *)D_800FA5F0;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A25D4_XY(0, 0);
        quad->xy1 = FUNC_801A25D4_XY(160, 0);
        quad->xy2 = FUNC_801A25D4_XY(0, 120);
        quad->xy3 = FUNC_801A25D4_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A25D4_XY(160, 0);
        quad->xy1 = FUNC_801A25D4_XY(320, 0);
        quad->xy2 = FUNC_801A25D4_XY(160, 120);
        quad->xy3 = FUNC_801A25D4_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A25D4_XY(0, 120);
        quad->xy1 = FUNC_801A25D4_XY(160, 120);
        quad->xy2 = FUNC_801A25D4_XY(0, 240);
        quad->xy3 = FUNC_801A25D4_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A25D4_XY(160, 120);
        quad->xy1 = FUNC_801A25D4_XY(320, 120);
        quad->xy2 = FUNC_801A25D4_XY(160, 240);
        quad->xy3 = FUNC_801A25D4_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        D_800FA5F0 = (s32)(mode + 1);
    }
}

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
