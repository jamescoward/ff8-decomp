/**
 * @file effect_088_1E44.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_088_1E44.h"
#include "character.h"
#include "effect/lib/tint.h"
#include "effect/lib/common.h"

#define FUNC_801A2570_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A2570_prim;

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
} func_801A2570_arg0;

#define FUNC_801A21E8_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A21E8_prim;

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
} func_801A21E8_arg0;

#define FUNC_801A2D88_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A2D88_prim;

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
    /** 0x3C */ s16 unk3C;
} func_801A2D88_arg0;

void func_801A28A4(EffectEntity *entity);

static void func_801A2884(EffectEntity *entity);

void func_801A282C(EffectEntity *entity);

void func_801A2D88(EffectEntity *entity);

void func_801A2CBC(EffectEntity *entity);

void func_801A29B8(EffectEntity *entity);

void func_801A2970(EffectEntity *entity);

void func_801A30BC(EffectEntity *entity);

void func_801A309C(EffectEntity *entity);

void func_801A3044(EffectEntity *entity);

void func_801A24A4(EffectEntity *entity);

void func_801A21E8(EffectEntity *entity);

void func_801A21A0(EffectEntity *entity);

void func_801A2570(EffectEntity *entity);

#define FUNC_801A29B8_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A29B8_prim;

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
    /** 0x3C */ s16 unk3C;
} func_801A29B8_arg0;

static void func_801A1E44(SVECTOR *arg0) {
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

static void func_801A1F74(SVECTOR *arg0) {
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

void func_801A2074(SVECTOR *arg0) {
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

void func_801A21A0(EffectEntity *entity) {
    if (D_801E89F4 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A21E8(EffectEntity *entity) {
    func_801A21E8_arg0 *script = (func_801A21E8_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801E89F4 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E89F4 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A21E8_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A21E8_XY(0, 0);
        quad->xy1 = FUNC_801A21E8_XY(160, 0);
        quad->xy2 = FUNC_801A21E8_XY(0, 120);
        quad->xy3 = FUNC_801A21E8_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A21E8_XY(160, 0);
        quad->xy1 = FUNC_801A21E8_XY(320, 0);
        quad->xy2 = FUNC_801A21E8_XY(160, 120);
        quad->xy3 = FUNC_801A21E8_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A21E8_XY(0, 120);
        quad->xy1 = FUNC_801A21E8_XY(160, 120);
        quad->xy2 = FUNC_801A21E8_XY(0, 240);
        quad->xy3 = FUNC_801A21E8_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A21E8_XY(160, 120);
        quad->xy1 = FUNC_801A21E8_XY(320, 120);
        quad->xy2 = FUNC_801A21E8_XY(160, 240);
        quad->xy3 = FUNC_801A21E8_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A24A4(EffectEntity *entity) {
}

static s32 func_801A24AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A21A0, func_801A21E8, func_801A24A4 };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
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

void func_801A2570(EffectEntity *entity) {
    func_801A2570_arg0 *script = (func_801A2570_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801E89F4 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E89F4 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A2570_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2570_XY(0, 0);
        quad->xy1 = FUNC_801A2570_XY(160, 0);
        quad->xy2 = FUNC_801A2570_XY(0, 120);
        quad->xy3 = FUNC_801A2570_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2570_XY(160, 0);
        quad->xy1 = FUNC_801A2570_XY(320, 0);
        quad->xy2 = FUNC_801A2570_XY(160, 120);
        quad->xy3 = FUNC_801A2570_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2570_XY(0, 120);
        quad->xy1 = FUNC_801A2570_XY(160, 120);
        quad->xy2 = FUNC_801A2570_XY(0, 240);
        quad->xy3 = FUNC_801A2570_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2570_XY(160, 120);
        quad->xy1 = FUNC_801A2570_XY(320, 120);
        quad->xy2 = FUNC_801A2570_XY(160, 240);
        quad->xy3 = FUNC_801A2570_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A282C(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2570(entity);
        entity->pc++;
    }
}

static void func_801A2884(EffectEntity *entity) {
    func_801A2570(entity);
}

void func_801A28A4(EffectEntity *entity) {
}

s32 func_801A28AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A282C, func_801A2884, func_801A28A4 };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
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

void func_801A2970(EffectEntity *entity) {
    if (D_801E89F4 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A29B8(EffectEntity *entity) {
    func_801A29B8_arg0 *script = (func_801A29B8_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk3C >= step.b && D_801E89F4 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E89F4 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        DR_MODE *mode = (DR_MODE *)g_effectPrimCursor;
        func_801A29B8_prim *quad;
        u32 *ot = &D_800FA5E8->frontOT[2];

        SetDrawMode(mode, 0, 0, GetTPage(0, 2, 640, 0), NULL);
        AddPrim(ot, mode);
        mode++;
        quad = (func_801A29B8_prim *)mode;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A29B8_XY(0, 0);
        quad->xy1 = FUNC_801A29B8_XY(160, 0);
        quad->xy2 = FUNC_801A29B8_XY(0, 120);
        quad->xy3 = FUNC_801A29B8_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A29B8_XY(160, 0);
        quad->xy1 = FUNC_801A29B8_XY(320, 0);
        quad->xy2 = FUNC_801A29B8_XY(160, 120);
        quad->xy3 = FUNC_801A29B8_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A29B8_XY(0, 120);
        quad->xy1 = FUNC_801A29B8_XY(160, 120);
        quad->xy2 = FUNC_801A29B8_XY(0, 240);
        quad->xy3 = FUNC_801A29B8_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A29B8_XY(160, 120);
        quad->xy1 = FUNC_801A29B8_XY(320, 120);
        quad->xy2 = FUNC_801A29B8_XY(160, 240);
        quad->xy3 = FUNC_801A29B8_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 2, 640, 0), NULL);
        AddPrim(ot, mode);
        mode++;
        g_effectPrimCursor = mode;
    }
}

void func_801A2CBC(EffectEntity *entity) {
}

s32 func_801A2CC4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2970, func_801A29B8, func_801A2CBC };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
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

void func_801A2D88(EffectEntity *entity) {
    func_801A2D88_arg0 *script = (func_801A2D88_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk3C >= step.b && D_801E89F4 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E89F4 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A2D88_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2D88_XY(0, 0);
        quad->xy1 = FUNC_801A2D88_XY(160, 0);
        quad->xy2 = FUNC_801A2D88_XY(0, 120);
        quad->xy3 = FUNC_801A2D88_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2D88_XY(160, 0);
        quad->xy1 = FUNC_801A2D88_XY(320, 0);
        quad->xy2 = FUNC_801A2D88_XY(160, 120);
        quad->xy3 = FUNC_801A2D88_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2D88_XY(0, 120);
        quad->xy1 = FUNC_801A2D88_XY(160, 120);
        quad->xy2 = FUNC_801A2D88_XY(0, 240);
        quad->xy3 = FUNC_801A2D88_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2D88_XY(160, 120);
        quad->xy1 = FUNC_801A2D88_XY(320, 120);
        quad->xy2 = FUNC_801A2D88_XY(160, 240);
        quad->xy3 = FUNC_801A2D88_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A3044(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2D88(entity);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_1E44", func_801A309C);

void func_801A30BC(EffectEntity *entity) {
}

static s32 func_801A30C4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A3044, func_801A309C, func_801A30BC };

    handlers[entity->pc](entity);
    if (D_801E89F4 == 0) {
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
