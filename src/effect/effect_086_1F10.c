/**
 * @file effect_086_1F10.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_086_1F10.h"
#include "character.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tint.h"

#define FUNC_801A263C_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A263C_prim;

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
} func_801A263C_arg0;

#define FUNC_801A22B4_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A22B4_prim;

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
} func_801A22B4_arg0;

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
} func_801A5D84_arg0;

#define BATTLE_SPRITE_UV_MAX 0xFF

#define EFFECT_REJECT_FLAG_UNK01 0x1
#define EFFECT_REJECT_FLAG_UNK02 0x2
#define EFFECT_REJECT_FLAG_UNK04 0x4
#define EFFECT_REJECT_FLAG_UNK08 0x8
#define EFFECT_REJECT_FLAG_UNK10 0x10
#define EFFECT_REJECT_FLAG_UNK20 0x20
#define EFFECT_REJECT_FLAG_UNK40 0x40
#define EFFECT_REJECT_FLAG_UNK80 0x80

#define EFFECT_LIMIT_UNK321 321
#define EFFECT_LIMIT_UNK217 217

#define EFFECT_GTE_FLAG_UNK20000 0x20000
#define EFFECT_GTE_FLAG_UNK40000 0x40000

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
    /** 0x14 */ u16 x3;
    /** 0x16 */ u16 y3;
} func_801A2D24_prim; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801A3C04_prim; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801A3F28_prim; /* 0x24 */

typedef union {
    u32 word;
    u8 byte[4];
} func_801A3064_uv; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3064_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3064_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3064_uv uv2;
} func_801A3064_prim; /* 0x20 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3064_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3064_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3064_uv uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ func_801A3064_uv uv3;
} func_801A35E4_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3064_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3064_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3064_uv uv2;
} func_801A42CC_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3064_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3064_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3064_uv uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ func_801A3064_uv uv3;
} func_801A488C_prim; /* 0x34 */

static EffectTri *func_801A2A3C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2D24(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3064(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A35E4(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3C04(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3F28(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A42CC(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A488C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static void func_801A2970(EffectEntity *entity);

static void func_801A2950(EffectEntity *entity);

void func_801A2570(EffectEntity *entity);

void func_801A22B4(EffectEntity *entity);

void func_801A226C(EffectEntity *entity);

void func_801A263C(EffectEntity *entity);

void func_801A28F8(EffectEntity *entity);

typedef union {
    u32 word;
    CVECTOR cv;
} func_801A4F14_rgb;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ func_801A4F14_rgb rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3064_uv uv0;
    /** 0x10 */ func_801A4F14_rgb rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3064_uv uv1;
    /** 0x1C */ func_801A4F14_rgb rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3064_uv uv2;
    /** 0x28 */ func_801A4F14_rgb rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ func_801A3064_uv uv3;
} func_801A4F14_prim; /* 0x34 */

void func_801A1F10(SVECTOR *arg0) {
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

static void func_801A2040(SVECTOR *arg0) {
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

static void func_801A2140(SVECTOR *arg0) {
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

void func_801A226C(EffectEntity *entity) {
    if (D_801E2694 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A22B4(EffectEntity *entity) {
    func_801A22B4_arg0 *script = (func_801A22B4_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801E2694 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E2694 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A22B4_prim *quad = (func_801A22B4_prim *)D_800FA5F0;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A22B4_XY(0, 0);
        quad->xy1 = FUNC_801A22B4_XY(160, 0);
        quad->xy2 = FUNC_801A22B4_XY(0, 120);
        quad->xy3 = FUNC_801A22B4_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A22B4_XY(160, 0);
        quad->xy1 = FUNC_801A22B4_XY(320, 0);
        quad->xy2 = FUNC_801A22B4_XY(160, 120);
        quad->xy3 = FUNC_801A22B4_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A22B4_XY(0, 120);
        quad->xy1 = FUNC_801A22B4_XY(160, 120);
        quad->xy2 = FUNC_801A22B4_XY(0, 240);
        quad->xy3 = FUNC_801A22B4_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A22B4_XY(160, 120);
        quad->xy1 = FUNC_801A22B4_XY(320, 120);
        quad->xy2 = FUNC_801A22B4_XY(160, 240);
        quad->xy3 = FUNC_801A22B4_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        D_800FA5F0 = (s32)(mode + 1);
    }
}

void func_801A2570(EffectEntity *entity) {
}

static s32 func_801A2578(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A226C, func_801A22B4, func_801A2570 };

    handlers[entity->pc](entity);
    if (D_801E2694 == 0) {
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

void func_801A263C(EffectEntity *entity) {
    func_801A263C_arg0 *script = (func_801A263C_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801E2694 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801E2694 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A263C_prim *quad = (func_801A263C_prim *)D_800FA5F0;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A263C_XY(0, 0);
        quad->xy1 = FUNC_801A263C_XY(160, 0);
        quad->xy2 = FUNC_801A263C_XY(0, 120);
        quad->xy3 = FUNC_801A263C_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A263C_XY(160, 0);
        quad->xy1 = FUNC_801A263C_XY(320, 0);
        quad->xy2 = FUNC_801A263C_XY(160, 120);
        quad->xy3 = FUNC_801A263C_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A263C_XY(0, 120);
        quad->xy1 = FUNC_801A263C_XY(160, 120);
        quad->xy2 = FUNC_801A263C_XY(0, 240);
        quad->xy3 = FUNC_801A263C_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A263C_XY(160, 120);
        quad->xy1 = FUNC_801A263C_XY(320, 120);
        quad->xy2 = FUNC_801A263C_XY(160, 240);
        quad->xy3 = FUNC_801A263C_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        D_800FA5F0 = (s32)(mode + 1);
    }
}

void func_801A28F8(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A263C(entity);
        entity->pc++;
    }
}

static void func_801A2950(EffectEntity *entity) {
    func_801A263C(entity);
}

static void func_801A2970(EffectEntity *entity) {
}

s32 func_801A2978(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28F8, func_801A2950, func_801A2970 };

    handlers[entity->pc](entity);
    if (D_801E2694 == 0) {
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

static EffectTri *func_801A2A3C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A2A3C_entry *tri;
    EffectTri *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 4);
        prim->rgb = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = tri;
    return prim;
}

static EffectTri *func_801A2D24(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A2A3C_entry *quad;
    func_801A2D24_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A2D24_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 5);
        prim->rgb = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3064(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *tri;
    func_801A3064_prim *prim;
    func_801A3064_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3064_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.texTri;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 7);
        prim->rgb = tri->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = tri->uv0;
        prim->uv1.word = tri->uv1;
        prim->uv2.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3064_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3064_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A35E4(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    func_801A35E4_prim *prim;
    func_801A35E4_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A35E4_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.texQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb = quad->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A35E4_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A35E4_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texQuad = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3C04(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3C04_entry *tri;
    func_801A3C04_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3C04_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry14;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 6);
        prim->rgb0 = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->unkC, &tri->unk10, &prim->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                    } else {
                        prim->rgb1 = tri->unkC;
                        prim->rgb2 = tri->unk10;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry14 = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3F28(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3F28_entry *quad;
    func_801A3F28_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3F28_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry18;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 8);
        prim->rgb0 = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->unkC, &quad->unk10, &quad->unk14);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->unkC;
                        prim->rgb2 = quad->unk10;
                        prim->rgb3 = quad->unk14;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry18 = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A42CC(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A42CC_prim *prim;
    func_801A42CC_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A42CC_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.gouraudTexTri;
    // A for loop here gives i and verts each other's registers.
    i = 0;
    if (count > 0) {
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
            gte_rtpt();
            setlen(prim, 9);
            prim->rgb0 = tri->colour0;
            if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 |= EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0;
            prim->uv1.word = tri->uv1;
            prim->uv2.word = tri->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
                gte_nclip();
                reject = 0;
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                        reject = EFFECT_REJECT_FLAG_UNK01;
                    }
                    if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK02;
                    }
                    if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK04;
                    }
                    if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK10;
                    }
                    if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK20;
                    }
                    if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK40;
                    }
                    if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                            (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                        (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                            (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                        gte_stotz(&arg0->unk38);
                        if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->rgb0);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb1 = tri->colour1;
                            prim->rgb2 = tri->colour2;
                        }
                        arg0->unk38 += arg0->unk10;
                        if (arg0->unk38 < 0) {
                            arg0->unk38 = 0;
                        }
                        ot = &arg1[arg0->unk38 >> arg2];
                        if ((arg0->unk1A | arg0->unk18) != 0) {
                            if (arg0->unk18 != 0) {
                                uv0 = prim->uv0.byte[0] + arg0->unk18;
                                uv1 = prim->uv1.byte[0] + arg0->unk18;
                                uv2 = prim->uv2.byte[0] + arg0->unk18;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                    prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                    prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                } else {
                                    prim->uv0.byte[0] = uv0;
                                    prim->uv1.byte[0] = uv1;
                                    prim->uv2.byte[0] = uv2;
                                }
                            }
                            if (arg0->unk1A != 0) {
                                uv0 = prim->uv0.byte[1] + arg0->unk1A;
                                uv1 = prim->uv1.byte[1] + arg0->unk1A;
                                uv2 = prim->uv2.byte[1] + arg0->unk1A;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                    prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                    prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                } else {
                                    prim->uv0.byte[1] = uv0;
                                    prim->uv1.byte[1] = uv1;
                                    prim->uv2.byte[1] = uv2;
                                }
                            }
                            poly = prim++;
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A42CC_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk1C);
                            addPrim(ot, twin);
                            addPrim(ot, poly);
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A42CC_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk24);
                            addPrim(ot, twin);
                        } else {
                            addPrim(ot, prim);
                            prim++;
                        }
                    }
                }
            }
            i++;
            tri++;
        } while (i < count);
    }
    arg0->unk2C.gouraudTexTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A488C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A488C_prim *prim;
    func_801A488C_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A488C_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.gouraudTexQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0 = quad->colour0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->colour1;
                        prim->rgb2 = quad->colour2;
                        prim->rgb3 = quad->colour3;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A488C_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A488C_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.gouraudTexQuad = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A4F14(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A4F14_prim *prim;
    func_801A4F14_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;
    s16 level0;
    s16 level1;
    s16 level2;
    s16 level3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A4F14_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.gouraudTexQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0.word = quad->colour0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0.word |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0.word &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1.word, &prim->rgb2.word, &prim->rgb3.word);
                        gte_ldrgb(&prim->rgb0.word);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0.word);
                    } else {
                        prim->rgb1.word = quad->colour1;
                        prim->rgb2.word = quad->colour2;
                        prim->rgb3.word = quad->colour3;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4F14_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4F14_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        level0 = prim->rgb0.cv.r - arg0->unk64;
                        level1 = prim->rgb1.cv.r - arg0->unk64;
                        level2 = prim->rgb2.cv.r - arg0->unk64;
                        level3 = prim->rgb3.cv.r - arg0->unk64;
                        if (level0 >= 0 && level1 >= 0 && level2 >= 0 && level3 >= 0) {
                            if (level0 > 8) {
                                level0 = 8;
                            }
                            if (level1 > 8) {
                                level1 = 8;
                            }
                            if (level2 > 8) {
                                level2 = 8;
                            }
                            if (level3 > 8) {
                                level3 = 8;
                            }
                            prim->rgb0.cv.r = prim->rgb0.cv.g = prim->rgb0.cv.b = level0 * 16;
                            prim->rgb1.cv.r = prim->rgb1.cv.g = prim->rgb1.cv.b = level1 * 16;
                            prim->rgb2.cv.r = prim->rgb2.cv.g = prim->rgb2.cv.b = level2 * 16;
                            prim->rgb3.cv.r = prim->rgb3.cv.g = prim->rgb3.cv.b = level3 * 16;
                            addPrim(ot, prim);
                            prim++;
                        }
                    }
                }
            }
        }
    }
    arg0->unk2C.gouraudTexQuad = quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A569C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk14 & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk2C.word = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2A3C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2D24(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3064(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A35E4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3C04(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3F28(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A42CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A488C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    return arg3;
}

static EffectTri *func_801A58C8(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk14 & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk2C.word = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    arg0->unk2C.word += 7;
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4F14(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    return arg3;
}

static void func_801A5968(func_801A5968_arg0 *arg0) {
    MATRIX mtx;
    func_801A569C_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A569C_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    D_800FA5F0 = (s32)func_801A569C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A569C_arg0));
}

void func_801A5AC0(EffectEntity *entity) {
    func_801A5968_arg0 *arg0 = (func_801A5968_arg0 *)entity;
    MATRIX mtx;
    func_801A569C_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    TransposeMatrix(&D_800F02C8, &mtx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A569C_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    D_800FA5F0 = (s32)func_801A569C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A569C_arg0));
}

void func_801A5C04(func_801A5968_arg0 *arg0, RECT *arg1, u16 arg2, u16 arg3) {
    MATRIX mtx;
    func_801A569C_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A569C_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = arg2;
    prim->unk1A = arg3;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24 = *arg1;
    prim->unk10 = arg0->unk52;
    D_800FA5F0 = (s32)func_801A569C(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A569C_arg0));
}

void func_801A5D84(func_801A5D84_arg0 *arg0) {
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
