/**
 * @file effect_020_2830.c
 * @brief NORG Pod Opening
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_020_2830.h"
#include "effect/lib/tint.h"
#include "effect/lib/common.h"

#define FUNC_801A2C00_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A2C00_prim;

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
} func_801A2C00_arg0;

#define FUNC_801A2878_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A2878_prim;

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
} func_801A2878_arg0;

void func_801A2C00(EffectEntity *entity);
void func_801A2830(EffectEntity *entity);
void func_801A2878(EffectEntity *entity);
void func_801A2EBC(EffectEntity *entity);
static void func_801A2F14(EffectEntity *entity);

void func_801A2830(EffectEntity *entity) {
    if (D_801D0300 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A2878(EffectEntity *entity) {
    func_801A2878_arg0 *script = (func_801A2878_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801D0300 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801D0300 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A2878_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2878_XY(0, 0);
        quad->xy1 = FUNC_801A2878_XY(160, 0);
        quad->xy2 = FUNC_801A2878_XY(0, 120);
        quad->xy3 = FUNC_801A2878_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2878_XY(160, 0);
        quad->xy1 = FUNC_801A2878_XY(320, 0);
        quad->xy2 = FUNC_801A2878_XY(160, 120);
        quad->xy3 = FUNC_801A2878_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2878_XY(0, 120);
        quad->xy1 = FUNC_801A2878_XY(160, 120);
        quad->xy2 = FUNC_801A2878_XY(0, 240);
        quad->xy3 = FUNC_801A2878_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2878_XY(160, 120);
        quad->xy1 = FUNC_801A2878_XY(320, 120);
        quad->xy2 = FUNC_801A2878_XY(160, 240);
        quad->xy3 = FUNC_801A2878_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

static void func_801A2B34(EffectEntity *entity) {
}

s32 func_801A2B3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2830, func_801A2878, func_801A2B34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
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

void func_801A2C00(EffectEntity *entity) {
    func_801A2C00_arg0 *script = (func_801A2C00_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801D0300 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801D0300 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A2C00_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2C00_XY(0, 0);
        quad->xy1 = FUNC_801A2C00_XY(160, 0);
        quad->xy2 = FUNC_801A2C00_XY(0, 120);
        quad->xy3 = FUNC_801A2C00_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2C00_XY(160, 0);
        quad->xy1 = FUNC_801A2C00_XY(320, 0);
        quad->xy2 = FUNC_801A2C00_XY(160, 120);
        quad->xy3 = FUNC_801A2C00_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2C00_XY(0, 120);
        quad->xy1 = FUNC_801A2C00_XY(160, 120);
        quad->xy2 = FUNC_801A2C00_XY(0, 240);
        quad->xy3 = FUNC_801A2C00_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2C00_XY(160, 120);
        quad->xy1 = FUNC_801A2C00_XY(320, 120);
        quad->xy2 = FUNC_801A2C00_XY(160, 240);
        quad->xy3 = FUNC_801A2C00_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A2EBC(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2C00(entity);
        entity->pc++;
    }
}

static void func_801A2F14(EffectEntity *entity) {
    func_801A2C00(entity);
}

static void func_801A2F34(EffectEntity *entity) {
}

s32 func_801A2F3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2EBC, func_801A2F14, func_801A2F34 };

    handlers[entity->pc](entity);
    if (D_801D0300 == 0) {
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
